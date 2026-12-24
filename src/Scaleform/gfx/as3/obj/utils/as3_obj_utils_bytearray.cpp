// Functions of Scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <cstdint>
#include <string.h>

// @f4 0x14229bb50
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_2 {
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

namespace Instances { namespace fl_utils {
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*Scaleform_GFx_AS3_ThunkFunc1_Method_289)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14229bb50
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 4, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_289)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_2

// @f4 0x14229bc30
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_3 {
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

namespace Instances { namespace fl_utils {
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*Scaleform_GFx_AS3_ThunkFunc1_Method_290)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14229bc30
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 6, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_290)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_3

// @f4 0x14229bd10
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_4 {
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

namespace Instances { namespace fl_utils {
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*Scaleform_GFx_AS3_ThunkFunc1_Method_291)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14229bd10
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 8, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_291)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_4

// @f4 0x14229bd80
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Utils_All_5 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_89;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_449)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Utils_All_4(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_449(Scaleform_GFx_AS3_ThunkFunc0_Method_part_89 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Utils_All_5

// @f4 0x14229bda0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Utils_All {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_76;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_111)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Utils_All(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_111(Scaleform_GFx_AS3_ThunkFunc2_Method_part_76 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Utils_All

// @f4 0x14229bdc0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Endian_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_utils_EndianCI;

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
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_utils_Endian_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_utils_Endian_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_utils
{
class Endian : public Traits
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

namespace fl_utils
{
class Endian : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Endian(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_utils_Endian_vftable;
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
class EndianClass : public Class
{
public:
    __declspec(nothrow) explicit EndianClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_utils_Endian_vftable;
        bigEndian = "bigEndian";
        littleEndian = "littleEndian";
    }

private:
    const char* bigEndian;
    const char* littleEndian;
};
}

namespace ClassTraits
{
namespace fl_utils
{
// src: PC_PDB_2019 0x14229bdc0
Pickable<Traits> Endian::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Endian), 0)) Endian(vm, Scaleform_GFx_AS3_fl_utils_EndianCI));
    InstanceTraits::fl_utils::Endian* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_utils::Endian), 0)) InstanceTraits::fl_utils::Endian;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_utils_EndianCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(EndianClass), 0)) EndianClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Endian_MakeClassTraits

// @f4 0x14229bf30
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Utils_All_2 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_78;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_115)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Utils_All_2(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_115(Scaleform_GFx_AS3_ThunkFunc2_Method_part_78 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Utils_All_2

// @f4 0x14229c160
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataInput_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14229c160)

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

struct VM_14229c160 {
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

extern "C" void* Scaleform_GFx_AS3_fl_utils_IDataInputCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataInput_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_14229c160* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(InstTraits* t, VM_14229c160* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataInput_MakeClassTraits(VM_14229c160& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_utils_IDataInputCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataInput_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_utils_IDataInputCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataInput_MakeClassTraits

// @f4 0x14229c4b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataOutput_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14229c4b0)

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

struct VM_14229c4b0 {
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

extern "C" void* Scaleform_GFx_AS3_fl_utils_IDataOutputCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataOutput_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_14229c4b0* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(InstTraits* t, VM_14229c4b0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataOutput_MakeClassTraits(VM_14229c4b0& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_utils_IDataOutputCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataOutput_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_utils_IDataOutputCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataOutput_MakeClassTraits

// @f4 0x14229c590
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Utils_All_11 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_91;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_457)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Utils_All_7(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_457(Scaleform_GFx_AS3_ThunkFunc0_Method_part_91 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Utils_All_11

// @f4 0x14229c690
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IExternalizable_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14229c690)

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

struct VM_14229c690 {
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

extern "C" void* Scaleform_GFx_AS3_fl_utils_IExternalizableCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_utils_IExternalizable_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_14229c690* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(InstTraits* t, VM_14229c690* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_utils_IExternalizable_MakeClassTraits(VM_14229c690& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_utils_IExternalizableCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_utils_IExternalizable_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_utils_IExternalizableCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IExternalizable_MakeClassTraits

// @f4 0x14229ca10
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_5 {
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
struct VM_14229ca10 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_314;

struct UnboxArg {
    VM_14229ca10* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14229ca10& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14229ca10
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_2(
    const void*,
    VM_14229ca10& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_314.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_314.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_5

// @f4 0x14229cc30
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Dictionary_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_utils_DictionaryCI;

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
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_utils_Dictionary_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_utils_Dictionary_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_utils
{
class Dictionary : public Traits
{
public:
    Dictionary(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, info);
        mFlags |= 1;
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_utils_Dictionary_vftable;
        mField = 10;
    }

private:
    char TraitState[0x68];
    uint64_t mFlags;
    int mField;
    char Tail[0x74];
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

namespace fl_utils
{
class Dictionary;
}
}

namespace ClassTraits
{
namespace fl_utils
{
class Dictionary : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Dictionary(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        mField = 10;
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_utils_Dictionary_vftable;
    }

    char TraitState[0x70];
    int mField;
    char Tail[0x54];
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
namespace fl_utils
{
// src: PC_PDB_2019 0x14229cc30
Pickable<Traits> Dictionary::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Dictionary), 0)) Dictionary(vm, Scaleform_GFx_AS3_fl_utils_DictionaryCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_utils::Dictionary), 0)) InstanceTraits::fl_utils::Dictionary(vm, Scaleform_GFx_AS3_fl_utils_DictionaryCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Class), 0)) Class(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Dictionary_MakeClassTraits

// @f4 0x14229cd20
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_7 {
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

namespace Instances { namespace fl_utils {
class Timer : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::Timer::*Scaleform_GFx_AS3_ThunkFunc1_Method_315)(Value& result, long a0);

// src: PC_PDB_2019 0x14229cd20
template <>
void ThunkFunc1<Instances::fl_utils::Timer, 4, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::Timer* obj = static_cast<Instances::fl_utils::Timer*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_315)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_7

// @f4 0x14229ce70
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Utils_All_4 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_77;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_113)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Utils_All_3(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_113(Scaleform_GFx_AS3_ThunkFunc2_Method_part_77 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Utils_All_4

// @f4 0x14229ce90
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Utils_All_22 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_92;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_469)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Utils_All_13(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_469(Scaleform_GFx_AS3_ThunkFunc0_Method_part_92 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Utils_All_22

// @f4 0x14229ceb0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_8 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_60;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_293)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_3(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_293(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_60, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_8

// @f4 0x14229cf10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_ByteArray_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_utils_ByteArrayCI;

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
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_utils_ByteArray_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_utils_ByteArray_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_utils
{
class ByteArray : public Traits
{
public:
    ByteArray(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, info);
        mFlags |= 1;
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_utils_ByteArray_vftable;
    }

private:
    char TraitState[0x68];
    uint64_t mFlags;
    char Tail[0x78];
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

namespace fl_utils
{
class ByteArray;
}
}

namespace ClassTraits
{
namespace fl_utils
{
class ByteArray : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    ByteArray(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_utils_ByteArray_vftable;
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
class ByteArrayClass : public Class
{
public:
    __declspec(nothrow) explicit ByteArrayClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_vftable;
        mValue = 3;
    }

private:
    int mValue;
};
}

namespace ClassTraits
{
namespace fl_utils
{
// src: PC_PDB_2019 0x14229cf10
Pickable<Traits> ByteArray::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(ByteArray), 0)) ByteArray(vm, Scaleform_GFx_AS3_fl_utils_ByteArrayCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_utils::ByteArray), 0)) InstanceTraits::fl_utils::ByteArray(vm, Scaleform_GFx_AS3_fl_utils_ByteArrayCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(ByteArrayClass), 0)) ByteArrayClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_ByteArray_MakeClassTraits

// @f4 0x14229d000
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Utils_All_23 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_93;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_470)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Utils_All_14(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_470(Scaleform_GFx_AS3_ThunkFunc0_Method_part_93 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Utils_All_23

// @f4 0x14229d020
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_9 {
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

namespace Instances { namespace fl_utils {
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*Scaleform_GFx_AS3_ThunkFunc1_Method_294)(Value& result, long a0);

// src: PC_PDB_2019 0x14229d020
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 30, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_294)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_9

// @f4 0x14229d090
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Utils_All_24 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_94;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_471)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Utils_All_15(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_471(Scaleform_GFx_AS3_ThunkFunc0_Method_part_94 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Utils_All_24

// @f4 0x14229d0b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_10 {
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

namespace Classes { namespace fl_utils {
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_utils::ByteArray::*Scaleform_GFx_AS3_ThunkFunc1_Method_304)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14229d0b0
template <>
void ThunkFunc1<Classes::fl_utils::ByteArray, 0, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Classes::fl_utils::ByteArray* obj = static_cast<Classes::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_304)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_10

// @f4 0x14229d2c0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_11 {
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
struct VM_14229d2c0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_295;

struct UnboxArg {
    VM_14229d2c0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14229d2c0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14229d2c0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_4(
    const void*,
    VM_14229d2c0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_295.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_295.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_11

// @f4 0x14229d460
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_13 {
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
struct VM_14229d460 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_296;

struct UnboxArg {
    VM_14229d460* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14229d460& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14229d460
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_5(
    const void*,
    VM_14229d460& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_296.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_296.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_13

// @f4 0x14229d4f0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_14 {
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

namespace Instances { namespace fl_utils {
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*Scaleform_GFx_AS3_ThunkFunc1_Method_297)(Value& result, long a0);

// src: PC_PDB_2019 0x14229d4f0
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 34, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_297)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_14

// @f4 0x14229d680
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Proxy_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_utils_ProxyCI;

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
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_utils_Proxy_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_utils
{
class Proxy : public Traits
{
public:
    Proxy(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, info);
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_vftable;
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

namespace fl_utils
{
class Proxy;
}
}

namespace ClassTraits
{
namespace fl_utils
{
class Proxy : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Proxy(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_utils_Proxy_vftable;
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
namespace fl_utils
{
// src: PC_PDB_2019 0x14229d680
Pickable<Traits> Proxy::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Proxy), 0)) Proxy(vm, Scaleform_GFx_AS3_fl_utils_ProxyCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_utils::Proxy), 0)) InstanceTraits::fl_utils::Proxy(vm, Scaleform_GFx_AS3_fl_utils_ProxyCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Class), 0)) Class(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Proxy_MakeClassTraits

// @f4 0x14229d8a0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_16 {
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

namespace Instances { namespace fl_utils {
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*Scaleform_GFx_AS3_ThunkFunc1_Method_299)(Value& result, long a0);

// src: PC_PDB_2019 0x14229d8a0
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 37, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_299)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_16

// @f4 0x14229d910
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_17 {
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

namespace Instances { namespace fl_utils {
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*Scaleform_GFx_AS3_ThunkFunc1_Method_300)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14229d910
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 38, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_300)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_17

// @f4 0x14229dd30
namespace ns_Scaleform_GFx_AS3_Value_ctor_AS3_Obj_Utils_All {
struct Value
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

void Scaleform_GFx_AS3_Value_AddRefWeakRef(Value* value);
void Scaleform_GFx_AS3_Value_AddRefInternal(Value* value);

Value* Scaleform_GFx_AS3_Value_ctor_AS3_Obj_Utils_All(Value* dest, Value* src)
{
    dest->flags = src->flags;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;
    dest->unk18 = src->unk18;

    uint32_t flags = src->flags;
    if ((int)(flags & 0x1F) > 9)
    {
        uint32_t shifted = flags >> 9;
        if ((uint8_t)shifted & 1)
            Scaleform_GFx_AS3_Value_AddRefWeakRef(src);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal(src);
    }

    return dest;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_AS3_Obj_Utils_All

// @f4 0x14229dd90
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Utils_All {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Utils_All(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Utils_All

// @f4 0x14229ddb0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Utils_All_2 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Utils_All_2(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Utils_All_2

// @f4 0x14229ddd0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Utils_All_3 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Utils_All_3(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Utils_All_3

// @f4 0x14229ddf0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Utils_All_4 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Utils_All_4(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Utils_All_4

// @f4 0x14229de10
namespace ns_Scaleform_HashNode_operator_eq_AS3_Obj_Utils_All {
struct Value;

struct Object;

struct Variant {
    int32_t bits;
    uint64_t value;
    uint64_t extra1;
    uint64_t extra2;
};
void Scaleform_GFx_AS3_Value_AddRefWeakRef(Value*);
void Scaleform_GFx_AS3_Value_AddRefInternal(Value*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
bool Scaleform_GFx_AS3_StrictEqual(Object* object, Variant* value);

static inline void ReleaseSource(Variant* value)
{
    int bitsCopy = value->bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_AddRefWeakRef((Value*)value);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal((Value*)value);
    }
}

static inline void ReleaseLocal(Variant* value)
{
    int bitsCopy = value->bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((void*)value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((void*)value);
    }
}

bool Scaleform_HashNode_operator_eq_AS3_Obj_Utils_All(Object* object, Variant* value)
{
    Variant local;
    local.value = value->value;
    local.bits = value->bits;
    local.extra1 = value->extra1;
    local.extra2 = value->extra2;
    ReleaseSource(value);
    bool result = Scaleform_GFx_AS3_StrictEqual(object, &local);
    ReleaseLocal(&local);
    return result;
}
}   // namespace ns_Scaleform_HashNode_operator_eq_AS3_Obj_Utils_All

// @f4 0x14229ded0
namespace ns_Scaleform_HashNode_NodeHashF_operator_call_AS3_Obj_Utils_All {
struct S { bool f; };
uint32_t Scaleform_GFx_AS3_Value_HashFunctor_operator_call(S* p);

uint32_t Scaleform_HashNode_NodeHashF_operator_call_AS3_Obj_Utils_All(void* unused)
{
    S s = S();
    return Scaleform_GFx_AS3_Value_HashFunctor_operator_call(&s);
}
}   // namespace ns_Scaleform_HashNode_NodeHashF_operator_call_AS3_Obj_Utils_All

// @f4 0x14229def0
namespace ns_Scaleform_HashNode_NodeHashF_operator_call_AS3_Obj_Utils_All_2 {
struct NodeRef
{
    void* m_p;
};

struct SmallFlag
{
    char m_value;
};

unsigned __int64 Scaleform_GFx_AS3_Value_HashFunctor_operator_call(void* pThis, const void* pData);

unsigned __int64 Scaleform_HashNode_NodeHashF_operator_call_AS3_Obj_Utils_All_2(void* pThis, const NodeRef& data)
{
    char temp[1] = {};
    return Scaleform_GFx_AS3_Value_HashFunctor_operator_call(&temp, data.m_p);
}
}   // namespace ns_Scaleform_HashNode_NodeHashF_operator_call_AS3_Obj_Utils_All_2

// @f4 0x14229df10
namespace ns_Scaleform_HashNode_NodeAltHashF_operator_call {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    struct HashFunctor
    {
        bool state;
    };
    uint32_t Flags;
    uint32_t pad04;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
};
}}}

uint64_t Scaleform_GFx_AS3_Value_HashFunctor_operator_call(Scaleform::GFx::AS3::Value::HashFunctor* functor, const Scaleform::GFx::AS3::Value* key);

namespace Scaleform {

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeAltHashF
    {
        template <class T>
        uint64_t operator()(const T& data) const;
    };
    C First;
    U Second;
};

// src: PC_PDB_2019 0x14229df10
template <>
template <>
uint64_t HashNode<GFx::AS3::Value, GFx::AS3::Value, GFx::AS3::Value::HashFunctor>::NodeAltHashF::operator()<GFx::AS3::Value>(const GFx::AS3::Value& data) const
{
    GFx::AS3::Value::HashFunctor hash = GFx::AS3::Value::HashFunctor();
    return Scaleform_GFx_AS3_Value_HashFunctor_operator_call(&hash, &data);
}

}
}   // namespace ns_Scaleform_HashNode_NodeAltHashF_operator_call

// @f4 0x14229df30
namespace ns_Scaleform_HashSetBase_Add_AS3_Obj_Utils_All {
// src: PC_PDB_2019 0x14229df30
// Scaleform HashSetBase<HashNode<AS3::Value, AS3::Value>>::Add: hashes the node's key and adds the node.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct HashFunctor
    {
        unsigned __int64 Scaleform_GFx_AS3_Value_HashFunctor_operator_call(const Value& v) const;   // the value hash (not bound to its name)
        unsigned __int64 operator()(const Value& v) const { return Scaleform_GFx_AS3_Value_HashFunctor_operator_call(v); }
    };

    uint8_t data[0x20];
};
}
}

typedef GFx::AS3::Value AS3Value;

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;

        unsigned __int64 GetHash() const { return HashF()(*pFirst); }
    };

    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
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

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key);

private:
    template <class K>
    __int64 findIndexAlt(const K& key) const;

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

typedef HashNode<AS3Value, AS3Value, AS3Value::HashFunctor> ValueNode;
typedef HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> NodeEntry;

template <>
template <>
void HashSetBase<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF, AllocatorLH<AS3Value, 2>, NodeEntry>::Add<ValueNode>(
    void* pmemAddr, const ValueNode& key)
{
    const unsigned __int64 hashValue = ValueNode::NodeHashF()(key);
    add(pmemAddr, key, hashValue);
}
}
}   // namespace ns_Scaleform_HashSetBase_Add_AS3_Obj_Utils_All

// @f4 0x14229df80
namespace ns_Scaleform_HashSet_Add_AS3_Obj_Utils_All {
namespace Scaleform {

namespace GFx { namespace AS3 {
class Value
{
public:
    struct HashFunctor
    {
        char state;
        uint64_t Scaleform_GFx_AS3_Value_HashFunctor_operator_call(const Value& v) const throw();
    };
    char data[0x20];
};
}}

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
        template <class R> uint64_t operator()(const R& data) const
        {
            GFx::AS3::Value::HashFunctor h = GFx::AS3::Value::HashFunctor();
            return h.Scaleform_GFx_AS3_Value_HashFunctor_operator_call(*data.pFirst);
        }
    };
    struct NodeAltHashF {};
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };
};

template <class T, int Id>
struct AllocatorLH {};

template <class T, class HashF>
class HashsetCachedNodeEntry {};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet;

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    void* pTable;

private:
    friend class HashSet<C, HashF, AltHashF, Allocator, Entry>;
    template <class K>
    void add(void* pheapAddr, const K& key, uint64_t hashValue);
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    template <class K>
    void Add(const K& key);
};

typedef HashNode<GFx::AS3::Value, GFx::AS3::Value, GFx::AS3::Value::HashFunctor> ValueNode;
typedef HashSet<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF,
    AllocatorLH<GFx::AS3::Value, 2>, HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> > ValueHashSet;

// src: PC_PDB_2019 0x14229df80
template <>
template <>
void ValueHashSet::Add<ValueNode::NodeRef>(const ValueNode::NodeRef& key)
{
    uint64_t hashValue = ValueNode::NodeHashF()(key);
    this->add(this, key, hashValue);
}

}
}   // namespace ns_Scaleform_HashSet_Add_AS3_Obj_Utils_All

// @f4 0x14229dfc0
namespace ns_Scaleform_HashSetBase_Add_AS3_Obj_Utils_All_2 {
struct Value
{
    char data[0x20];
};

struct HashFunctor
{

    uint64_t Scaleform_GFx_AS3_Value_HashFunctor_operator_call(const Value& v) const throw();
};

struct NodeRef
{
    const Value* pFirst;
    const Value* pSecond;
};

struct NodeHashF
{
    uint64_t operator()(const NodeRef& data) const
    {
        return HashFunctor().Scaleform_GFx_AS3_Value_HashFunctor_operator_call(*data.pFirst);
    }
};

class HashSet
{
public:
    void Scaleform_HashSetBase_add_AS3_Obj_Utils_All_2(void* pmemAddr, const NodeRef& key, uint64_t hashValue) throw();   // add
    void Scaleform_HashSetBase_Add_AS3_Obj_Utils_All(void* pmemAddr, const NodeRef& key);                        // Add
    void* pTable;
};

void HashSet::Scaleform_HashSetBase_Add_AS3_Obj_Utils_All(void* pmemAddr, const NodeRef& key)
{
    uint64_t hashValue = NodeHashF()(key);
    Scaleform_HashSetBase_add_AS3_Obj_Utils_All_2(pmemAddr, key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_Add_AS3_Obj_Utils_All_2

// @f4 0x14229e120
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_AdjustByteOrder_double {
namespace Scaleform { namespace Alg { namespace ByteUtil {
double SwapOrder(double value);
} } }

// Stand-in for the byte-array object: the inherited portion occupies the
// first 64 bytes, and the endian bitfields sit at offset 64.
class ByteOrderHelper {
    unsigned int unk00, unk04, unk08, unk0C;
    unsigned int unk10, unk14, unk18, unk1C;
    unsigned int unk20, unk24, unk28, unk2C;
    unsigned int unk30, unk34, unk38, unk3C;
public:
    unsigned int Encoding : 3;
    unsigned int Endian : 2;
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_AdjustByteOrder_double(double& v) const;
};

// src: PC_PDB_2019 0x14229e120
void ByteOrderHelper::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_AdjustByteOrder_double(double& v) const
{
    // Endian value 1 means native order; anything else needs a byte swap.
    if (Endian != 1)
        v = Scaleform::Alg::ByteUtil::SwapOrder(v);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_AdjustByteOrder_double

// @f4 0x14229e150
namespace ns_Scaleform_HashNode_CalcHash_AS3_Obj_Utils_All {
struct Value;

struct Variant {
    int32_t bits;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Result {
    uint8_t flag;
};
void Scaleform_GFx_AS3_Value_AddRefWeakRef(Value*);
void Scaleform_GFx_AS3_Value_AddRefInternal(Value*);
void* Scaleform_GFx_AS3_Value_HashFunctor_operator_call(Result* result, Variant* value);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

void* Scaleform_HashNode_CalcHash_AS3_Obj_Utils_All(Variant* source)
{
    Variant local;
    local.unk08 = source->unk08;
    int bits = source->bits;
    local.bits = bits;
    local.unk10 = source->unk10;
    local.unk18 = source->unk18;

    if ((bits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bits >> 9) & 1)
            Scaleform_GFx_AS3_Value_AddRefWeakRef((Value*)source);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal((Value*)source);
    }

    Result result = {};
    void* ret = Scaleform_GFx_AS3_Value_HashFunctor_operator_call(&result, &local);

    int localBits = local.bits;
    if ((localBits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)localBits >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((void*)&local);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((void*)&local);
    }

    return ret;
}
}   // namespace ns_Scaleform_HashNode_CalcHash_AS3_Obj_Utils_All

// @f4 0x14229e1f0
namespace ns_Scaleform_HashNode_CalcHash_Scaleform_GFx_AS3_Value {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
}
} // namespace GFx
} // namespace Scaleform

// The hash functor for an AS3 value; it carries no state.
struct HashFunctor {
    unsigned char m_state;   // +0x00
};

unsigned __int64 Scaleform_GFx_AS3_Value_HashFunctor_operator_call(const HashFunctor* pFunctor, const Scaleform::GFx::AS3::Value& data);

// src: PC_PDB_2019 0x14229e1f0
unsigned __int64 Scaleform_HashNode_CalcHash_Scaleform_GFx_AS3_Value(const Scaleform::GFx::AS3::Value& data)
{
    HashFunctor h = HashFunctor();
    return Scaleform_GFx_AS3_Value_HashFunctor_operator_call(&h, data);
}
}   // namespace ns_Scaleform_HashNode_CalcHash_Scaleform_GFx_AS3_Value

// @f4 0x14229e210
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Utils_All {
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
namespace fl
{
class XMLList : public Object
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

// src: PC_PDB_2019 0x14229e210
template <class C>
CheckResult VM::ConstructBuiltinObject(SPtr<C>& pobj, const char* gname, unsigned int argc, const Value* argv)
{
    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
}

template CheckResult VM::ConstructBuiltinObject<Instances::fl::XMLList>(SPtr<Instances::fl::XMLList>& pobj, const char* gname, unsigned int argc, const Value* argv);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Utils_All

// @f4 0x14229e250
namespace ns_Scaleform_HashSetBase_FindAlt_Scaleform_GFx_AS3_Value {
namespace Scaleform {

template <class T, int N> struct AllocatorLH {};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    int64_t NextInChain;                // 0x00
    uint64_t HashValue;                 // 0x08
    C Value;                            // 0x10
};

namespace GFx { namespace AS3 {

class Value
{
public:
    struct HashFunctor
    {
        uint64_t Scaleform_GFx_AS3_Value_HashFunctor_operator_call(const Value& key) const;
        uint64_t operator()(const Value& key) const { return Scaleform_GFx_AS3_Value_HashFunctor_operator_call(key); }
    };

    uint32_t Flags;
    char pad04[0x1c];
};

} }

template <class K, class C, class HashF>
struct HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF
    {
        uint64_t operator()(const GFx::AS3::Value& key) const { return HashF()(key); }
    };

    K First;
    C Second;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    struct Iterator
    {
        Iterator(HashSetBase* pset, int64_t index) : pSet(pset), Index(index) {}
        HashSetBase* pSet;
        int64_t Index;
    };

    template <class K>
    Iterator FindAlt(const K& key);

private:
    template <class K>
    int64_t findIndexCore(const K& key, uint64_t hashValue) const;

    TableType* pTable;
};

typedef HashNode<GFx::AS3::Value, GFx::AS3::Value, GFx::AS3::Value::HashFunctor> ValueNode;
typedef HashSetBase<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF, AllocatorLH<GFx::AS3::Value, 2>,
                    HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> > ValueHashSetBase;

// src: PC_PDB_2019 0x14229e250
template <>
template <>
ValueHashSetBase::Iterator ValueHashSetBase::FindAlt<GFx::AS3::Value>(const GFx::AS3::Value& key)
{
    if (pTable)
    {
        int64_t index = findIndexCore(key, ValueNode::NodeAltHashF()(key) & pTable->SizeMask);
        if (index >= 0)
            return Iterator(this, index);
    }
    return Iterator(0, 0);
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_FindAlt_Scaleform_GFx_AS3_Value

// @f4 0x14229e440
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Utils_All {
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

namespace Instances { namespace fl_utils {
class ByteArray
{
};
}}

// src: PC_PDB_2019 0x14229e440
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::ByteArray, 36, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Utils_All

// @f4 0x14229e4e0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Utils_All_2 {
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

namespace Instances { namespace fl_utils {
class ByteArray
{
};
}}

// src: PC_PDB_2019 0x14229e4e0
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::ByteArray, 40, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Utils_All_2

// @f4 0x14229e590
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Utils_All_3 {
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

namespace Instances { namespace fl_utils {
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e590
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 1, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Utils_All_3

// @f4 0x14229e5f0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Utils_All_4 {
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

namespace Instances { namespace fl_utils {
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e5f0
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 2, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Utils_All_4

// @f4 0x14229e650
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Utils_All_5 {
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

namespace Instances { namespace fl_utils {
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e650
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 3, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Utils_All_5

// @f4 0x14229e6b0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Utils_All_6 {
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

namespace Instances { namespace fl_utils {
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e6b0
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 4, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Utils_All_6

// @f4 0x14229e710
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Utils_All_7 {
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

namespace Instances { namespace fl_utils {
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e710
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 5, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Utils_All_7

// @f4 0x14229e7a0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Utils_All_8 {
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

namespace Instances { namespace fl_utils {
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e7a0
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 9, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Utils_All_8

// @f4 0x14229e800
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Utils_All_9 {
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

namespace Instances { namespace fl_utils {
class Proxy
{
};
}}

// src: PC_PDB_2019 0x14229e800
template <>
Value Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 9, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Utils_All_9

// @f4 0x14229e890
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Utils_All {
// src: PC_PDB_2019 0x14229e890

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
namespace fl_utils
{

class Proxy : public Object
{
};

}   // namespace fl_utils
}   // namespace Instances

template<class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.pV);
}

template void Value::Pick<Instances::fl_utils::Proxy>(Pickable<Instances::fl_utils::Proxy>);

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Utils_All

// @f4 0x14229e8a0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Utils_All_2 {
// src: PC_PDB_2019 0x14229e8a0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_utils::Dictionary>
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
namespace fl_utils
{

class Dictionary : public Object
{
};

}   // namespace fl_utils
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_utils::Dictionary>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_utils::Dictionary>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Utils_All_2

// @f4 0x14229e8b0
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_utils_Proxy {
// src: REASONED: the 14-byte Value::Pick forwarder that every named neighbour in this
// unit instantiates; this address itself is unnamed in the symbol map.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object;

class Value
{
public:
    void Pick(Object* pObject);
};

} // namespace AS3
} // namespace GFx

// The handle the generated accessors pass the object in.
template <class T>
class Pickable
{
public:
    T* pObject;
};

} // namespace Scaleform

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_utils_Proxy(Scaleform::GFx::AS3::Value* self,
                   Scaleform::Pickable<Scaleform::GFx::AS3::Object> v)
{
    self->Pick(v.pObject);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_utils_Proxy

// @f4 0x14229e8c0
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_utils_Timer {
// src: PC_PDB_2019 0x14229e8c0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_utils::Timer>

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

namespace Instances { namespace fl_utils {

class Timer : public Object
{
};

} } // namespace Instances::fl_utils

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_utils::Timer>(
    Pickable<GFx::AS3::Instances::fl_utils::Timer> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_utils_Timer

// @f4 0x14229ed10
namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_AS3_Value {
// src: PC_PDB_2019 0x14229ed10
// Scaleform HashSetBase<HashNode<AS3::Value, AS3::Value>>::findIndexAlt<Value>: -1 for an empty table, otherwise
// hashes the value and searches its bucket chain.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct HashFunctor
    {
        unsigned __int64 Scaleform_GFx_AS3_Value_HashFunctor_operator_call(const Value& v) const;   // the value hash (not bound to its name)
        unsigned __int64 operator()(const Value& v) const { return Scaleform_GFx_AS3_Value_HashFunctor_operator_call(v); }
    };

    uint8_t data[0x20];
};
}
}

typedef GFx::AS3::Value AS3Value;

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;

        unsigned __int64 GetHash() const { return HashF()(*pFirst); }
    };

    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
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

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key);

private:
    template <class K>
    __int64 findIndexAlt(const K& key) const;

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

typedef HashNode<AS3Value, AS3Value, AS3Value::HashFunctor> ValueNode;
typedef HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> NodeEntry;

template <>
template <>
__int64 HashSetBase<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF, AllocatorLH<AS3Value, 2>, NodeEntry>::findIndexAlt<AS3Value>(
    const AS3Value& key) const
{
    if (!pTable)
        return -1;
    unsigned __int64 hashValue = ValueNode::NodeAltHashF()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_AS3_Value

// @f4 0x14229ed70
namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_Obj_Utils_All {
namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
};

namespace GFx
{
namespace AS3
{

class Value
{
public:
    struct HashFunctor
    {
        size_t operator()(const Value& value) const { return 0; }
    };

private:
    char storage[32];
};

bool StrictEqual(const Value& left, const Value& right);

}
}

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
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    size_t HashValue;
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

typedef HashNode<GFx::AS3::Value, GFx::AS3::Value, GFx::AS3::Value::HashFunctor> ValueNode;
typedef HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> ValueEntry;
typedef HashSetBase<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF,
                    AllocatorLH<GFx::AS3::Value, 2>, ValueEntry> ValueHashSet;

// src: PC_PDB_2019 0x14229ed70
template <>
template <>
intptr_t ValueHashSet::findIndexCore<GFx::AS3::Value>(const GFx::AS3::Value& key, size_t hashValue) const
{
    intptr_t index = hashValue;
    const ValueEntry* entry = &pTable->Entries()[index];

    if (entry->NextInChain != ValueEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && GFx::AS3::StrictEqual(entry->Value.First, key))
                return index;

            index = entry->NextInChain;
            if (index == ValueEntry::EndOfChain)
                break;
            entry = &pTable->Entries()[index];
        }
    }

    return ValueEntry::EndOfChain;
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_Obj_Utils_All

// @f4 0x14229ee30
namespace ns_Scaleform_HashNode_ctor_AS3_Obj_Utils_All {
struct Value;

struct Variant {
    int32_t bits;
    uint64_t value;
    uint64_t extra;
    uint64_t extra2;

    inline void Release();
};

struct Object {
    Variant first;
    Variant second;
};
void Scaleform_GFx_AS3_Value_AddRefWeakRef(Value*);
void Scaleform_GFx_AS3_Value_AddRefInternal(Value*);

inline void Variant::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_AddRefWeakRef((Value*)this);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal((Value*)this);
    }
}

Object* Scaleform_HashNode_ctor_AS3_Obj_Utils_All(Object* self, Object* source)
{
    self->first.bits = source->first.bits;
    self->first.value = source->first.value;
    self->first.extra = source->first.extra;
    self->first.extra2 = source->first.extra2;
    source->first.Release();

    Variant* src2 = &source->second;
    self->second.bits = src2->bits;
    self->second.value = src2->value;
    self->second.extra = src2->extra;
    self->second.extra2 = src2->extra2;
    src2->Release();

    return self;
}
}   // namespace ns_Scaleform_HashNode_ctor_AS3_Obj_Utils_All

// @f4 0x14229eee0
namespace ns_Scaleform_HashNode_ctor_AS3_Obj_Utils_All_2 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    struct HashFunctor {};

    Value(const Value& src);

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

} } }

namespace Scaleform {

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };

    HashNode(const NodeRef& src);

    C First;
    U Second;
};

// src: PC_PDB_2019 0x14229eee0
template <class C, class U, class HashF>
HashNode<C, U, HashF>::HashNode(const NodeRef& src)
    : First(*src.pFirst), Second(*src.pSecond)
{
}

template struct HashNode<GFx::AS3::Value, GFx::AS3::Value, GFx::AS3::Value::HashFunctor>;

}
}   // namespace ns_Scaleform_HashNode_ctor_AS3_Obj_Utils_All_2

// @f4 0x14229efb0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_Obj_Utils_All {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

void Scaleform_HashNode_ctor_AS3_Obj_Utils_All(void*, void*, void*);

void* Scaleform_HashsetCachedNodeEntry_ctor_AS3_Obj_Utils_All(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg3;
    Scaleform_HashNode_ctor_AS3_Obj_Utils_All(&apArg1->m10, apArg2, apArg3);
    return apArg1;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_Obj_Utils_All

// @f4 0x14229efd0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_Obj_Utils_All_2 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

void Scaleform_HashNode_ctor_AS3_Obj_Utils_All_2(void*, void*, void*);

void* Scaleform_HashsetCachedNodeEntry_ctor_AS3_Obj_Utils_All_2(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg3;
    Scaleform_HashNode_ctor_AS3_Obj_Utils_All_2(&apArg1->m10, apArg2, apArg3);
    return apArg1;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_Obj_Utils_All_2

// @f4 0x14229eff0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_Obj_Utils_All_3 {
// src: PC_PDB_2019 0x14229eff0
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value
{
public:
    struct HashFunctor
    {
        unsigned int operator()(const Value &v) const;
    };
};

} // AS3
} // GFx

template<class K, class V, class H>
struct HashNode
{
    struct NodeHashF { };

    K Key;
    V Value;

    HashNode();
    HashNode(const HashNode &other);
};

template<class Node, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry &e);

    long long          NextInChain;
    unsigned long long HashValue;
    Node               Value;
};

typedef HashNode<Scaleform::GFx::AS3::Value,
                 Scaleform::GFx::AS3::Value,
                 Scaleform::GFx::AS3::Value::HashFunctor> AS3HashNode;
typedef HashsetCachedNodeEntry<AS3HashNode, AS3HashNode::NodeHashF> AS3CachedEntry;

template<class Node, class HashF>
HashsetCachedNodeEntry<Node, HashF>::HashsetCachedNodeEntry(const HashsetCachedNodeEntry &e)
    : NextInChain(e.NextInChain)
    , HashValue(e.HashValue)
    , Value(e.Value)
{
}

template class HashsetCachedNodeEntry<AS3HashNode, AS3HashNode::NodeHashF>;

} // Scaleform
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_Obj_Utils_All_3

// @f4 0x14229f060
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_IntervalTimer_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_AS3_IntervalTimer_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_IntervalTimer_ctor

// @f4 0x14229f0e0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_long_long_ctor {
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

struct UnboxArgV1_29f0e0 {
    void* vm;
    void* result;
    unsigned int argc;
    unsigned int unk14;
    long a0;
    UnboxArgV1_29f0e0(VM& vm_, Value& result_, unsigned int argc_, Value const* argv_, DefArgs1 const& da);
};

struct CheckResult {
};

CheckResult Scaleform_GFx_AS3_Value_Convert2Int32(Value const* self, CheckResult* result, long* out);

// src: PC_PDB_2019 0x14229f0e0
UnboxArgV1_29f0e0::UnboxArgV1_29f0e0(VM& vm_, Value& result_, unsigned int argc_, Value const* argv_, DefArgs1 const& da)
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_long_long_ctor

// @f4 0x14229f1e0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_AS3_Value_long_ctor_AS3_Obj_Utils_All {
struct CheckResult {
};

struct Value {
    unsigned long Flags;
    unsigned long long extra;
    unsigned long long value;
    void Scaleform_GFx_AS3_Value_Convert2Int32(CheckResult* cr, long* out) const;
};

struct DefArgs1_long {
    long _0;
};

class UnboxArgV1 {
public:
    void* m_base;
    void* m_base2;
    long a0;
    // src: PC_PDB_2019 0x14229f1e0
    UnboxArgV1(void* vm, Value& result, unsigned int argc,
               Value const* argv, DefArgs1_long const& da);
};

UnboxArgV1::UnboxArgV1(void* vm, Value& result, unsigned int argc,
                       Value const* argv, DefArgs1_long const& da)
    : m_base(vm), m_base2(&result), a0(da._0) {
    if (argc) {
        CheckResult cr;
        argv[0].Scaleform_GFx_AS3_Value_Convert2Int32(&cr, &a0);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_AS3_Value_long_ctor_AS3_Obj_Utils_All

// @f4 0x14229f220
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_ByteArray_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ConstructedObject* object);

extern const char Scaleform_GFx_AS3_ClassTraits_fl_utils_ByteArray_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_GFx_AS3_ClassTraits_fl_utils_ByteArray_ctor(ConstructedObject* object)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(object);
    object->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_utils_ByteArray_vftable;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_ByteArray_ctor

// @f4 0x14229f250
namespace ns_Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_vftable;
    apArg1->m50 = 3;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_ctor

// @f4 0x14229f280
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_ByteArray_ctor {
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_fl_utils_ByteArray_vftable[];
extern void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void);

uint64_t * Scaleform_GFx_AS3_InstanceTraits_fl_utils_ByteArray_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor();
  argument1[0xe] = argument1[0xe] | 1;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_InstanceTraits_fl_utils_ByteArray_vftable);
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_ByteArray_ctor

// @f4 0x14229f2b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits {
struct Object
{
    void* vtable;
    uint8_t unk08[0x40 - 0x08];
    uint32_t flags;
    uint32_t unk44;
    uint32_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

struct OtherObject
{
    uint8_t unk00[0x50];
    uint32_t unk50;
};

extern char Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_vftable;

void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object* object);
OtherObject* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(void* arg);

Object* Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object* object, void* arg)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(object);
    object->vtable = &Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_vftable;
    OtherObject* other = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(arg);

    uint32_t lowBits = other->unk50;
    uint32_t currentFlags = object->flags;
    currentFlags &= 0xffffffe0;
    lowBits &= 7;
    uint32_t newFlags = lowBits | currentFlags;

    object->unk44 = 0;
    object->unk48 = 0;
    object->flags = newFlags;
    (&object->unk50)[0] = 0;
    object->unk58 = 0;
    object->unk60 = 0;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits

// @f4 0x14229f310
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ctor_AS3_Obj_Utils_All {
extern const unsigned char Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_vftable[];

// The traits object is only passed through.
struct Traits;

struct ByteArray
{
	void* m_vtable;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	unsigned int m_encoding : 3;
	unsigned int m_endian : 2;
	unsigned int m_flagsRest : 27;
	unsigned int Position;
	unsigned int Length;
	unsigned char unk48;
	unsigned char unk49;
	unsigned char unk4a;
	unsigned char unk4b;
	unsigned long long m_word50;
	unsigned long long m_word58;
	unsigned long long m_word60;
};

void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(ByteArray* self, Traits* t);

// src: PC_PDB_2019 0x14229f310
void* Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ctor_AS3_Obj_Utils_All(ByteArray* self, Traits* t, unsigned int enc)
{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(self, t);
	self->m_vtable = (void*)Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_vftable;
	self->m_encoding = enc & 7;
	self->m_endian = 0;
	self->Position = 0;
	self->m_word50 = 0;
	self->m_word58 = 0;
	self->m_word60 = 0;
	return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ctor_AS3_Obj_Utils_All

// @f4 0x14229f370
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Dictionary_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_utils_Dictionary_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_utils_Dictionary_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_utils_Dictionary_vftable;
    apArg1->m78 = 0xa;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Dictionary_ctor

// @f4 0x14229f3a0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Dictionary_ctor {
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_fl_utils_Dictionary_vftable[];
extern void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void);

uint64_t * Scaleform_GFx_AS3_InstanceTraits_fl_utils_Dictionary_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor();
  argument1[0xe] = argument1[0xe] | 1;
  *(uint32_t *)(argument1 + 0xf) = 10;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_InstanceTraits_fl_utils_Dictionary_vftable);
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Dictionary_ctor

// @f4 0x14229f3d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void*);

void* Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_vftable;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_ctor

// @f4 0x14229f400
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Endian_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_utils_Endian_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_utils_Endian_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_utils_Endian_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Endian_ctor

// @f4 0x14229f430
namespace ns_Scaleform_GFx_AS3_Classes_fl_utils_Endian_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_utils_Endian_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_utils_Endian_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_utils_Endian_vftable);
  argument1[10] = (uint64_t)"bigEndian";
  argument1[0xb] = (uint64_t)"littleEndian";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_utils_Endian_ctor

// @f4 0x14229f470
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataInput_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataInput_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataInput_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataInput_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataInput_ctor

// @f4 0x14229f4a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataOutput_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataOutput_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataOutput_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataOutput_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataOutput_ctor

// @f4 0x14229f4d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IExternalizable_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_utils_IExternalizable_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_utils_IExternalizable_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_utils_IExternalizable_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IExternalizable_ctor

// @f4 0x14229f530
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Proxy_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_utils_Proxy_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_utils_Proxy_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_utils_Proxy_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Proxy_ctor

// @f4 0x14229f560
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ctor

// @f4 0x14229f590
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    __int64 m40; // +0x40
    __int64 m48; // +0x48
    __int64 m50; // +0x50
    __int64 m58; // +0x58
    __int64 m60; // +0x60
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_utils_Proxy_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void*);

void* Scaleform_GFx_AS3_Instances_fl_utils_Proxy_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_utils_Proxy_vftable;
    apArg1->m40 = -1;
    apArg1->m48 = -1;
    apArg1->m50 = -1;
    apArg1->m58 = -1;
    apArg1->m60 = -1;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_ctor

// @f4 0x14229f5e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Timer_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_utils_Timer_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_utils_Timer_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_utils_Timer_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Timer_ctor

// @f4 0x14229f610
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Timer_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_utils_Timer_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_utils_Timer_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_utils_Timer_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Timer_ctor

// @f4 0x14229f640
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_utils_Timer_vftable[];
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_Instances_fl_utils_Timer_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_utils_Timer_vftable;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_ctor

// @f4 0x14229f690
namespace ns_Scaleform_GFx_AS3_ZStream_ctor {
void inflateInit_2(void* self, const char* version, size_t size);

struct PluginInfo
{
    uint8_t unk00[0x58];
};

PluginInfo* Scaleform_GFx_AS3_ZStream_ctor(PluginInfo* self)
{
    memset(self, 0, 0x58);
    inflateInit_2(self, "1.2.7", 0x58);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ZStream_ctor

// @f4 0x14229f6f0
namespace ns_Scaleform_HashNode_dtor_AS3_Obj_Utils_All {
struct Node
{
    uint32_t flags;
    uint8_t unk04[28];
};

struct Holder
{
    Node first;
    Node second;
};

void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void* node);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void* node);

static inline void processNode(Node* node)
{
    uint32_t flags = node->flags;
    if ((int32_t)(flags & 0x1F) > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(node);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(node);
    }
}

void Scaleform_HashNode_dtor_AS3_Obj_Utils_All(Holder* holder)
{
    processNode(&holder->second);
    processNode(&holder->first);
}
}   // namespace ns_Scaleform_HashNode_dtor_AS3_Obj_Utils_All

// @f4 0x14229f760
namespace ns_Scaleform_HashSetBase_dtor_AS3_Obj_Utils_All {
struct Manager;

class MemoryManager {
public:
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
    virtual void unk60(void* block);
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Clear_AS3_Obj_Utils_All(void* entry);

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    uint8_t slots[1];
};

void Scaleform_HashSetBase_dtor_AS3_Obj_Utils_All(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            uint8_t* slot = (uint8_t*)(*self) + 0x10 + index * 0x50;
            if (*(int64_t*)slot != -2)
                Scaleform_HashsetCachedNodeEntry_Clear_AS3_Obj_Utils_All(slot);
        }
        (*reinterpret_cast<MemoryManager**>(&Scaleform_Memory_pGlobalHeap))->unk60(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_Obj_Utils_All

// @f4 0x14229f810
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_long_long_dtor {
// src: PC_PDB_2019 0x14229f810
// Scaleform AS3 UnboxArgV1<long, long>'s destructor: unless the VM is handling an exception, stores the returned long into
// the result value (kind set, the value union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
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
        kThisKind = 2,
        kKindMask = 0x1f
    };

    struct VU
    {
        long V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(long v)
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
UnboxArgV1<long, long>::~UnboxArgV1()
{
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_long_long_dtor

// @f4 0x14229f910
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_ByteArray_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_ByteArray_dtor

// @f4 0x14229f990
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_dtor {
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
    virtual void vf12(void*);
};

struct Object2
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instance_dtor(void*);

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_dtor(Object2* apArg1)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m50);
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_dtor

// @f4 0x14229f9c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Dictionary_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Dictionary_dtor

// @f4 0x14229fa30
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_dtor {
extern "C" void* Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_vftable;
extern "C" void Scaleform_GFx_AS3_Instance_dtor(void*);

namespace Scaleform
{
    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF {};
        struct NodeAltHashF {};
    };

    template <class T, int SID>
    struct AllocatorLH {};

    template <class T, class HashF>
    class HashsetCachedNodeEntry {};

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        void* pTable;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                struct HashFunctor {};
            };

            namespace Instances
            {
                namespace fl_utils
                {
                    class Dictionary
                    {
                    public:
                        void* vptr;
                        unsigned char m_pad0[64 - sizeof(void*)];
                        bool WeakKeys;
                        HashSetBase<
                            HashNode<Value, Value, Value::HashFunctor>,
                            HashNode<Value, Value, Value::HashFunctor>::NodeHashF,
                            HashNode<Value, Value, Value::HashFunctor>::NodeAltHashF,
                            AllocatorLH<Value, 2>,
                            HashsetCachedNodeEntry<
                                HashNode<Value, Value, Value::HashFunctor>,
                                HashNode<Value, Value, Value::HashFunctor>::NodeHashF
                            >
                        > ValueH;
                    };
                }
            }
        }
    }
}

extern "C" void Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_dtor(Scaleform::GFx::AS3::Instances::fl_utils::Dictionary* self)
{
    self->vptr = &Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_vftable;
    self->ValueH.~HashSetBase();
    Scaleform_GFx_AS3_Instance_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_dtor

// @f4 0x14229fa60
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Endian_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Endian_dtor

// @f4 0x14229fad0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataInput_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataInput_dtor

// @f4 0x14229fb30
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataOutput_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataOutput_dtor

// @f4 0x14229fb90
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IExternalizable_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IExternalizable_dtor

// @f4 0x14229fbf0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Proxy_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Proxy_dtor

// @f4 0x14229fc70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Timer_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Timer_dtor

// @f4 0x14229fce0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_dtor {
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
    void* unk68;
};

void Scaleform_RefCountImpl_Release(void* ptr);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(Object* self);

void Scaleform_GFx_AS3_Instances_fl_utils_Timer_dtor(Object* self)
{
    if (self->unk68)
        Scaleform_RefCountImpl_Release(self->unk68);
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_dtor

// @f4 0x14229fd20
namespace ns_Scaleform_HashNode_operator_assign_AS3_Obj_Utils_All {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(void*, void*);

void* Scaleform_HashNode_operator_assign_AS3_Obj_Utils_All(Object2* apArg1, Object* apArg2)
{
    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(apArg1, apArg2);
    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&apArg1->m20, &apArg2->m20);
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_Obj_Utils_All

// @f4 0x14229fd50
namespace ns_Scaleform_HashNode_operator_assign_AS3_Obj_Utils_All_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(void*, void*);

void Scaleform_HashNode_operator_assign_AS3_Obj_Utils_All_2(Object2* apArg1, Object* apArg2)
{
    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(apArg1, apArg2->m0);
    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&apArg1->m20, apArg2->m8);
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_Obj_Utils_All_2

// @f4 0x14229fd80
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_IntervalTimer_operator_assign_AS3_Obj_Utils_All {
// src: PC_PDB_2019 0x14229fd80
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class IntervalTimer;
		}
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::AS3::IntervalTimer>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_IntervalTimer_operator_assign_AS3_Obj_Utils_All

// @f4 0x14229fdc0
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_IntervalTimer_operator_assign_AS3_Obj_Utils_All_2 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_AS3_IntervalTimer_operator_assign(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_IntervalTimer_operator_assign_AS3_Obj_Utils_All_2

// @f4 0x14229fe00
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Utils_All {
// src: PC_PDB_2019 0x14229fe00
// Scaleform AS3 SPtr<ByteArray>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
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
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl_utils
{
class ByteArray : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl_utils::ByteArray>& SPtr<Instances::fl_utils::ByteArray>::operator=(Pickable<Instances::fl_utils::ByteArray> v)
{
    return Pick(v);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Utils_All

// @f4 0x14229ff60
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_AS3_Obj_Utils_All {
struct Object;

struct Object
{
    unsigned int m0; // +0x0
    uint8_t pad4[0x1c];
    unsigned int m20; // +0x20
};

void operator_delete_void(Object*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*);

Object* Scaleform_HashNode_scalar_deleting_dtor_AS3_Obj_Utils_All(Object* apArg1, unsigned int apArg2)
{
    if (((int)(apArg1->m20 & 0x1f)) > 9)
    {
        if ((((uint8_t)(apArg1->m20 >> 9) & 1)) != 0)
        {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&apArg1->m20);
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&apArg1->m20);
        }
    }
    if (((int)(apArg1->m0 & 0x1f)) > 9)
    {
        if ((((uint8_t)(apArg1->m0 >> 9) & 1)) != 0)
        {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(apArg1);
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(apArg1);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_AS3_Obj_Utils_All

// @f4 0x14229ffe0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_ByteArray_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_ByteArray_scalar_deleting_dtor

// @f4 0x1422a0050
namespace ns_Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_scalar_deleting_dtor

// @f4 0x1422a0090
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_ByteArray_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_InstanceTraits_fl_utils_ByteArray_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_ByteArray_scalar_deleting_dtor

// @f4 0x1422a00d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_scalar_deleting_dtor {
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
    virtual void vf12(void*);
};

struct Object2
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instance_dtor(void*);

void* Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_scalar_deleting_dtor(Object2* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m50);
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_scalar_deleting_dtor

// @f4 0x1422a0120
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Dictionary_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct DictionaryClassTraits;
struct Object2;
struct Object3;

struct DictionaryClassTraits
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

// src: PC_PDB_2019 0x1422a0120 (Scaleform::GFx::AS3::ClassTraits::fl_utils::Dictionary scalar deleting destructor)
void* DictionaryClassTraits_ScalarDeletingDestructor(DictionaryClassTraits* self, int flags)
{
    if (self->mc8 != 0)
    {
        if ((((unsigned __int64)self->mc8) & 1) != 0)
        {
            self->mc8 = (Object2*)((uint8_t*)self->mc8 - 1);
        }
        else
        {
            if ((self->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = self->mc8;
                self->mc8->m20 = self->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, flags);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if ((flags & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Dictionary_scalar_deleting_dtor

// @f4 0x1422a0190
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Dictionary_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_InstanceTraits_fl_utils_Dictionary_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Dictionary_scalar_deleting_dtor

// @f4 0x1422a01d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_scalar_deleting_dtor {
extern void* Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_vftable;
extern void* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor_AS3_Obj_Utils_All(void* object);
void Scaleform_GFx_AS3_Instance_dtor(void* object);

struct Object
{
    void* vtable;
    char unk08[0x40];
    void* unk48;
};

Object* Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_scalar_deleting_dtor(Object* self, int flags)
{
    self->vtable = &Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_vftable;
    Scaleform_HashSetBase_dtor_AS3_Obj_Utils_All(&self->unk48);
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
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_scalar_deleting_dtor

// @f4 0x1422a0220
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Endian_scalar_deleting_dtor {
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
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Traits_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_utils_Endian_scalar_deleting_dtor(Object* apArg1, int apArg2)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Endian_scalar_deleting_dtor

// @f4 0x1422a0290
namespace ns_Scaleform_GFx_AS3_Classes_fl_utils_Endian_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_utils_Endian_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_utils_Endian_scalar_deleting_dtor

// @f4 0x1422a02d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataInput_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataInput_scalar_deleting_dtor

// @f4 0x1422a03b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IExternalizable_scalar_deleting_dtor {
// Scaleform types (not in shared headers yet)

struct Scaleform__Memory__Heap {
    void *vtable;
};
extern "C" Scaleform__Memory__Heap *Scaleform_Memory_pGlobalHeap;

struct Scaleform__GFx__AS3__RefCountBaseGC {
    char pad0[0x20];
    unsigned int RefCount;  // offset 0x20
};

struct Scaleform__GFx__AS3__Traits {
    char pad0[0xC8];
    void *pObject;  // offset 0xC8
};

void Scaleform_GFx_AS3_Traits_dtor(Scaleform__GFx__AS3__Traits *thisptr);  // Traits::~Traits
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Scaleform__GFx__AS3__RefCountBaseGC *thisptr);  // ReleaseInternal

struct Scaleform__GFx__AS3__ClassTraits__fl_utils__IExternalizable : Scaleform__GFx__AS3__Traits {
};

void *Scaleform_GFx_AS3_ClassTraits_fl_utils_IExternalizable_scalar_deleting_dtor(Scaleform__GFx__AS3__ClassTraits__fl_utils__IExternalizable *thisptr, int flags) {
    void *pObject = thisptr->pObject;
    if (pObject != nullptr) {
        if (((unsigned char)pObject & 1) != 0) {
            thisptr->pObject = (void *)((char *)pObject - 1);
        } else {
            unsigned int refCount = ((Scaleform__GFx__AS3__RefCountBaseGC *)pObject)->RefCount;
            if ((refCount & 0x3FFFFF) != 0) {
                ((Scaleform__GFx__AS3__RefCountBaseGC *)pObject)->RefCount = refCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((Scaleform__GFx__AS3__RefCountBaseGC *)pObject);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(thisptr);
    if ((flags & 1) != 0) {
        void **vftable = *(void ***)Scaleform_Memory_pGlobalHeap;
        ((void (*)(void *, void *))vftable[0x60 / 8])(Scaleform_Memory_pGlobalHeap, thisptr);
    }
    return thisptr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IExternalizable_scalar_deleting_dtor

// @f4 0x1422a0420
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Proxy_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Proxy_scalar_deleting_dtor

// @f4 0x1422a0490
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_scalar_deleting_dtor

// @f4 0x1422a04d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Instances_fl_utils_Proxy_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_scalar_deleting_dtor

// @f4 0x1422a0510
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Timer_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Timer_scalar_deleting_dtor

// @f4 0x1422a0580
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Timer_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_InstanceTraits_fl_utils_Timer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Timer_scalar_deleting_dtor

// @f4 0x1422a05c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

struct Object2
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

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void*, int);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(void*);

void* Scaleform_GFx_AS3_Instances_fl_utils_Timer_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m68 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m68, apArg2);
    }
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_scalar_deleting_dtor

// @f4 0x1422a0610
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_AS3Constructor {
extern uint64_t Scaleform_GFx_AS3_Value_Convert2Boolean(uint64_t);

void Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_AS3Constructor(int64_t argument1,int argument2,uint64_t argument3)
{
  char value1;

  if ((argument2 != 0) && (value1 = (char)Scaleform_GFx_AS3_Value_Convert2Boolean((uint64_t)(argument3)), value1 != '\0')) {
    *(uint8_t *)(argument1 + 0x40) = 1;
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_AS3Constructor

// @f4 0x1422a0640
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_AS3Constructor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x28];
    unsigned char m58;
    uint8_t pad59[0x7];
    uint8_t m60;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

extern "C" void* Scaleform_GFx_AS3_VM_Error_ctor(void*, int, void*);
extern "C" void Scaleform_GFx_AS3_VM_ThrowArgumentError(void*, void*);
extern "C" void Scaleform_GFx_AS3_Value_Convert2Int32(void*, void*, void*);
extern "C" void Scaleform_GFx_AS3_Value_Convert2Number(void*, void*, void*);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_GFx_AS3_Instances_fl_utils_Timer_AS3Constructor(Object* __restrict apArg1, int apArg2, Object4* apArg3)
{
    StackObj20 tmp;
    int tmp2;
    if ((unsigned int)apArg2 < 0x1)
    {
        void* value = apArg1->m28->m80;
        void* error = Scaleform_GFx_AS3_VM_Error_ctor(&tmp, 0x427, value);
        Scaleform_GFx_AS3_VM_ThrowArgumentError(value, error);
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    Scaleform_GFx_AS3_Value_Convert2Number(apArg3, &tmp2, &apArg1->m60);
    if ((unsigned int)apArg2 >= 2)
    {
        Scaleform_GFx_AS3_Value_Convert2Int32(&apArg3->m20, &tmp2, &apArg1->m58);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_AS3Constructor

// @f4 0x1422a06e0
namespace ns_Scaleform_Hash_Add_Scaleform_GFx_AS3_Value_Scaleform_GFx_AS3_Value {
// src: PC_PDB_2019 0x1422a06e0
// Scaleform Hash<AS3::Value, AS3::Value>::Add: hashes the key value and adds the key/value pair to the table.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct HashFunctor
    {
        unsigned __int64 Scaleform_GFx_AS3_Value_HashFunctor_operator_call(const Value& v) const;   // the value hash (not bound to its name)
        unsigned __int64 operator()(const Value& v) const { return Scaleform_GFx_AS3_Value_HashFunctor_operator_call(v); }
    };

    uint8_t data[0x20];
};
}
}

// TYPES}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;

        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        unsigned __int64 GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }
    };

    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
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

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const unsigned __int64 hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;

    template <class CRef>
    void Add(const CRef& key)
    {
        BaseType::Add(this, key);
    }
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    void Add(const C& key, const U& value);

    Container mHash;
};

// TYPEDEFS{
typedef GFx::AS3::Value AddKey;
typedef GFx::AS3::Value AddValue;
typedef GFx::AS3::Value::HashFunctor AddHashF;
typedef AllocatorLH<AddKey, 2> AddAllocator;
// }TYPEDEFS
typedef HashNode<AddKey, AddValue, AddHashF> AddNode;
typedef HashsetCachedNodeEntry<AddNode, AddNode::NodeHashF> AddEntry;
typedef HashSet<AddNode, AddNode::NodeHashF, AddNode::NodeAltHashF, AddAllocator, AddEntry> AddSet;

template <>
void Hash<AddKey, AddValue, AddHashF, AddAllocator, AddNode, AddEntry, AddSet>::Add(const AddKey& key,
                                                                                   const AddValue& value)
{
    AddNode::NodeRef e(key, value);
    mHash.Add(e);
}
}
}   // namespace ns_Scaleform_Hash_Add_Scaleform_GFx_AS3_Value_Scaleform_GFx_AS3_Value

// @f4 0x1422a0a80
namespace ns_Scaleform_HashSetBase_CheckExpand_AS3_Obj_Utils_All {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_AS3_Obj_Utils_All(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_AS3_Obj_Utils_All(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_AS3_Obj_Utils_All(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_AS3_Obj_Utils_All(object, context, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_AS3_Obj_Utils_All

// @f4 0x1422a0ad0
namespace ns_Scaleform_HashSetBase_Clear_AS3_Obj_Utils_All {
struct Manager;

class MemoryManager {
public:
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
    virtual void unk60(void* block);
};

extern void* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Clear_AS3_Obj_Utils_All(void* entry);

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    uint8_t slots[1];
};

void Scaleform_HashSetBase_Clear_AS3_Obj_Utils_All(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            uint8_t* slot = (uint8_t*)(*self) + 0x10 + index * 0x50;
            if (*(int64_t*)slot != -2)
                Scaleform_HashsetCachedNodeEntry_Clear_AS3_Obj_Utils_All(slot);
        }
        (*reinterpret_cast<MemoryManager**>(reinterpret_cast<Manager**>(&Scaleform_Memory_pGlobalHeap)))->unk60(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_AS3_Obj_Utils_All

// @f4 0x1422a0b50
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_AS3_Obj_Utils_All {
// The AS3 value keeps its type in the low five bits of its flags word and a
// weak-reference marker in bit nine.  Releasing a value of a scalar type does
// nothing; the remaining types go through one of two release paths.
extern "C" {
void Scaleform_GFx_AS3_Value_ReleaseInternal(void* value);       // release an owned reference
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void* value);       // Value::ReleaseWeakRef
}

namespace Scaleform {

struct HashValue {
    uint32_t flags;             // +0: type (low 5 bits), weak-reference flag (bit 9)
    unsigned char rest[28];     // occupy the full 32-byte value slot
};

struct HashNode {
    HashValue key;   // +0x00
    HashValue val;   // +0x20
};

struct CachedNodeEntry {
    int64_t NextInChain;   // +0x00
    uint64_t HashValue;    // +0x08
    HashNode Value;        // +0x10
};

}   // namespace Scaleform

// src: PC_PDB_2019 0x1422a0b50
void Scaleform_HashsetCachedNodeEntry_Clear_AS3_Obj_Utils_All(Scaleform::CachedNodeEntry* entry)
{
    Scaleform::HashValue* const first = &entry->Value.val;
    Scaleform::HashValue* const second = &entry->Value.key;

    {
        const uint32_t flags = first->flags;
        const int type = static_cast<int>(flags & 0x1Fu);
        if (type > 9) {
            const uint8_t shifted = static_cast<uint8_t>(flags >> 9);
            if (shifted & 1u)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(first);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(first);
        }
    }
    {
        const uint32_t flags = second->flags;
        const int type = static_cast<int>(flags & 0x1Fu);
        if (type > 9) {
            const uint8_t shifted = static_cast<uint8_t>(flags >> 9);
            if (shifted & 1u)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(second);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(second);
        }
    }
    entry->NextInChain = -2;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_AS3_Obj_Utils_All

// @f4 0x1422a0cd0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_DeleteProperty {
struct Result
{
    uint8_t flag;
};

struct Element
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
};

struct List
{
    uint64_t unk00;
    int64_t count;
    uint64_t unk10;
    uint64_t unk18;
    Element unk20[1];
};

struct Holder
{
    List* list;
};

struct Found
{
    Holder* holder;
    int64_t index;
};

struct Source
{
    uint8_t unk00[0x1a8];
    void* checkValue;
};

struct Owner
{
    uint8_t unk00[0x80];
    Source* source;
};

struct Context
{
    uint8_t unk00[0x28];
    Owner* owner;
};

bool Scaleform_GFx_AS3_Multiname_ContainsNamespace(void* item, void* checkValue);
void Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_FindKey(Context* context, Found* found, void* item);
void Scaleform_HashSetBase_Iterator_RemoveAlt(Found* found, Element* element);

Result* Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_DeleteProperty(Context* context, Result* result, void* item)
{
    uint8_t status = 0;
    void* checkValue = context->owner->source->checkValue;
    if (Scaleform_GFx_AS3_Multiname_ContainsNamespace(item, checkValue))
    {
        Found found;
        Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_FindKey(context, &found, item);
        Holder* holder = found.holder;
        if (holder)
        {
            List* list = holder->list;
            if (list)
            {
                int64_t index = found.index;
                if (index <= list->count)
                {
                    Element* element = &list->unk20[index];
                    Scaleform_HashSetBase_Iterator_RemoveAlt(&found, element);
                    status = 1;
                }
            }
        }
    }
    result->flag = status;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_DeleteProperty

// @f4 0x1422a1020
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_EOFError {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class CheckResult
			{
			public:
				CheckResult(bool r) : Result(r) {}
				bool Result;
			};

			namespace Instances
			{
				namespace fl_utils
				{
					class ByteArray
					{
					public:
						CheckResult EOFError();

					protected:
						void ThrowEOFError();

					public:
						uint8_t unk00[0x44];
						uint32_t Position;  // 44
						uint8_t unk48[0x10];
						size_t Length;      // 58
					};

					// src: PC_PDB_2019 0x1422a1020
					CheckResult ByteArray::EOFError()
					{
						if (Position >= Length) {
							ThrowEOFError();
							return true;
						}
						return false;
					}
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_EOFError

// @f4 0x1422a1050
namespace ns_Scaleform_GFx_AS3_VM_Execute_AS3_Obj_Utils_All {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
class VM;

extern "C" void Scaleform_GFx_AS3_VM_ExecuteInternalUnsafe(VM* self, Value const& func, Value const& _this, Value& result, unsigned int argc, Value const* argv, bool flag);
extern "C" void Scaleform_GFx_AS3_Value_Swap(Value* self, Value& other);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* self);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* self);

class Value {
public:
    int Flags;
    unsigned char _pad0[4];
    unsigned long long Bonus;
    unsigned char value[16];

    Value() : Flags(0), Bonus(0) {}
};

class VM {
public:
    void Execute(Value const& func, Value const& _this, Value& result, unsigned int argc, Value const* argv);
};

// src: PC_PDB_2019 0x1422a1050
void VM::Execute(Value const& func, Value const& _this, Value& result, unsigned int argc, Value const* argv)
{
    Value _result;
    Scaleform_GFx_AS3_VM_ExecuteInternalUnsafe(this, func, _this, _result, argc, argv, false);
    Scaleform_GFx_AS3_Value_Swap(&_result, result);
    if ((_result.Flags & 0x1f) > 9)
    {
        if (((unsigned char)((unsigned int)_result.Flags >> 9) & 1))
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&_result);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&_result);
    }
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VM_Execute_AS3_Obj_Utils_All

// @f4 0x1422a14e0
namespace ns_Scaleform_Hash_Find_Scaleform_GFx_AS3_Value {
// src: PC_PDB_2019 0x1422a14e0

namespace Scaleform {

namespace GFx { namespace AS3 {
class Value {
public:
    struct HashFunctor {
        char pad;
        unsigned __int64 operator()(const Value& key) const;
    };
};
} }

template <class T, int SID = 2>
struct AllocatorLH {};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeHashF {};
    struct NodeAltHashF {};
};

template <class N, class HF>
class HashsetCachedNodeEntry {
public:
    __int64 NextInChain;
    unsigned __int64 Pad8;
    N Value;
};

template <
    class C,
    class U,
    class HashF,
    class Allocator,
    class Node,
    class Entry,
    class Container
>
class Hash;

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    typedef struct {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    } TableType;
    TableType* pTable;

    struct Iterator {
        HashSetBase* pContainer;
        __int64 Index;

        Iterator() : pContainer(0), Index(0) {}
        Iterator(HashSetBase* pcont, __int64 idx) : pContainer(pcont), Index(idx) {}
    };

    template <class, class, class, class, class, class, class>
    friend class Hash;

private:
    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {
};

template <
    class C,
    class U,
    class HashF,
    class Allocator,
    class Node,
    class Entry,
    class Container
>
class Hash {
public:
    typedef typename Container::Iterator Iterator;
    Container mHash;

    Iterator Find(const C& key);
};

} // namespace Scaleform

extern "C" unsigned __int64 Scaleform_GFx_AS3_Value_HashFunctor_operator_call(const void* hf, const Scaleform::GFx::AS3::Value& key);

inline unsigned __int64 Scaleform::GFx::AS3::Value::HashFunctor::operator()(const Scaleform::GFx::AS3::Value& key) const {
    return Scaleform_GFx_AS3_Value_HashFunctor_operator_call(this, key);
}

template <
    class C,
    class U,
    class HashF,
    class Allocator,
    class Node,
    class Entry,
    class Container
>
typename Scaleform::Hash<C, U, HashF, Allocator, Node, Entry, Container>::Iterator
Scaleform::Hash<C, U, HashF, Allocator, Node, Entry, Container>::Find(const C& key)
{
    if (mHash.pTable)
    {
        __int64 index = mHash.findIndexCore(key, mHash.pTable->SizeMask & HashF()(key));
        if (index >= 0)
            return Iterator(&mHash, index);
    }
    return Iterator();
}

typedef Scaleform::GFx::AS3::Value Value_t;
typedef Value_t::HashFunctor HashFunctor_t;
typedef Scaleform::AllocatorLH<Value_t, 2> Allocator_t;
typedef Scaleform::HashNode<Value_t, Value_t, HashFunctor_t> Node_t;
typedef Node_t::NodeHashF NodeHashF_t;
typedef Node_t::NodeAltHashF NodeAltHashF_t;
typedef Scaleform::HashsetCachedNodeEntry<Node_t, NodeHashF_t> Entry_t;
typedef Scaleform::HashSet<Node_t, NodeHashF_t, NodeAltHashF_t, Allocator_t, Entry_t> Container_t;
typedef Scaleform::Hash<Value_t, Value_t, HashFunctor_t, Allocator_t, Node_t, Entry_t, Container_t> Hash_t;

template Hash_t::Iterator Hash_t::Find(const Value_t& key);
}   // namespace ns_Scaleform_Hash_Find_Scaleform_GFx_AS3_Value

// @f4 0x1422a1550
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_FindDynamicSlot {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object;

namespace Instances {
namespace fl {
class Namespace;
}
}

class Multiname {
public:
    bool ContainsNamespace(const Instances::fl::Namespace& ns) const;
};

class Value {
public:
    uint32_t Flags;
    uint32_t Pad04;
    void* Bonus;
    uint64_t Data0;
    uint64_t Data1;

    Value() : Flags(0), Bonus(0) {}
    Value(Object* obj);
};

class PropRef {
public:
    union {
        const void* pSI;
        Value* pValue;
        Object* pObject;
    };
    uint64_t SlotIndex;
    Value This;

    PropRef() : pSI(0), SlotIndex(0), This() {}
    PropRef(Object* obj, Value* val)
        : pValue(reinterpret_cast<Value*>(reinterpret_cast<uintptr_t>(val) | 1))
        , This(obj)
    {
    }
};

struct DictionaryEntry {
    uint64_t NextCached;
    uint64_t CachedHash;
    Value First;
    Value Second;
};

struct DictionaryTable {
    uint64_t EntryCount;
    int64_t SizeMask;
    DictionaryEntry Entries[1];
};

struct DictionaryIterator {
    DictionaryTable** pHash;
    int64_t Index;
};

struct VM {
    uint64_t Pad00[53];
    Instances::fl::Namespace* PublicNamespace;

    const Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
};

struct Traits {
    uint64_t Pad00[16];
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

}
}
}

extern void Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_FindKey(const void* dict,
                          Scaleform::GFx::AS3::DictionaryIterator* outIt,
                          const Scaleform::GFx::AS3::Multiname& prop_name);
extern bool Scaleform_GFx_AS3_Value_IsValidWeakRef(const Scaleform::GFx::AS3::Value* value);
extern void Scaleform_HashSetBase_Iterator_RemoveAlt(Scaleform::GFx::AS3::DictionaryIterator* it,
                          Scaleform::GFx::AS3::Value* node);
extern void Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_AS3_Object(Scaleform::GFx::AS3::Value* outValue,
                          Scaleform::GFx::AS3::Object* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

inline Value::Value(Object* obj)
{
    Scaleform_GFx_AS3_Value_ctor_Scaleform_GFx_AS3_Object(this, obj);
}

namespace Instances {
namespace fl_utils {

class Dictionary {
public:
    uint64_t Pad08;
    uint64_t Pad10;
    uint64_t Pad18;
    uint64_t Pad20;
    Traits* pTraits;
    uint64_t Pad30;
    uint64_t Pad38;
    bool WeakKeys;

    const Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }

    virtual PropRef FindDynamicSlot(const Multiname& prop_name);
};

// src: PC_PDB_2019 0x1422a1550
PropRef Dictionary::FindDynamicSlot(const Multiname& prop_name)
{
    if (prop_name.ContainsNamespace(GetVM().GetPublicNamespace())) {
        DictionaryIterator it;
        Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_FindKey(this, &it, prop_name);

        DictionaryTable** pHash = it.pHash;
        if (pHash && *pHash) {
            int64_t index = it.Index;
            if (index <= (*pHash)->SizeMask) {
                if (!WeakKeys || Scaleform_GFx_AS3_Value_IsValidWeakRef(&(*pHash)->Entries[index].First)) {
                    return PropRef(reinterpret_cast<Object*>(this),
                                   &(*pHash)->Entries[index].Second);
                }
                Scaleform_HashSetBase_Iterator_RemoveAlt(&it, &(*pHash)->Entries[index].First);
            }
        }
    }

    return PropRef();
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_FindDynamicSlot

// @f4 0x1422a1650
namespace ns_Scaleform_GFx_AS3_Object_FindFixedSlot_Scaleform_GFx_AS3_Multiname_u_int64 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
class SlotInfo;
class Multiname;
class Object;

class Traits {
public:
    uint8_t pad00[0x80];
    VM* pVM;
};

const SlotInfo* FindFixedSlot(VM& vm, const Traits& tr, const Multiname& name, unsigned __int64& index, Object* obj);

class Object {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;

    const SlotInfo* FindFixedSlot(const Multiname& name, unsigned __int64& index);
};

// src: PC_PDB_2019 0x1422a1650
const SlotInfo* Object::FindFixedSlot(const Multiname& name, unsigned __int64& index) {
    Traits* tr = pTraits;
    return Scaleform::GFx::AS3::FindFixedSlot(*tr->pVM, *tr, name, index, this);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Object_FindFixedSlot_Scaleform_GFx_AS3_Multiname_u_int64

// @f4 0x1422a1ce0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_ForEachChild_GC {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    unsigned char m48; // +0x48
};

void Scaleform_GFx_AS3_Object_ForEachChild_GC(void*, void*, void*);
void Scaleform_GFx_AS3_ForEachChild_GC_AS3_Obj_Utils_All(void*, int, void*, void*);

void Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_ForEachChild_GC(Object* apArg1, void* apArg2, void* apArg3)
{
    Scaleform_GFx_AS3_Object_ForEachChild_GC(apArg1, apArg2, apArg3);
    Scaleform_GFx_AS3_ForEachChild_GC_AS3_Obj_Utils_All(apArg2, apArg1->m40, &apArg1->m48, apArg3);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_ForEachChild_GC

// @f4 0x1422a25a0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_28 {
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

namespace Instances { namespace fl_utils {
class Proxy : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::Proxy::*Scaleform_GFx_AS3_ThunkFunc1_Method_313)(Value& result, long a0);

// src: PC_PDB_2019 0x1422a25a0
template <>
void ThunkFunc1<Instances::fl_utils::Proxy, 8, Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::Proxy* obj = static_cast<Instances::fl_utils::Proxy*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_313)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Utils_All_28

// @f4 0x1422a2820
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Get_void_u_int64 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;
    typedef unsigned short UInt16;

    namespace Alg { namespace ByteUtil
    {
        inline UInt16 SwapOrder(UInt16 v)
        {
            return UInt16(v >> 8) | UInt16(v << 8);
        }
    } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(UInt8 v)
                {
                    const UInt32 newPos = Position + 1;
                    if (newPos >= Data.GetSize())
                        Resize(newPos);
                    else if (newPos >= Length)
                        Length = newPos;
                    Data[Position++] = v;
                }

                void Write(bool v);

                template<typename T>
                void AdjustByteOrder(T& v) const
                {
                    if (Endian != endianLittle)
                        v = Alg::ByteUtil::SwapOrder(v);
                }

                void ThrowEOFError();

                UInt16 ReadU16();

            public:
                void Get(void* dst, UPInt size);

            protected:
                bool Read(void* dst, UInt32 size)
                {
                    if (Position + size > Data.GetSize())
                    {
                        ThrowEOFError();
                        return false;
                    }
                    memcpy(dst, Data.GetDataPtr() + Position, size);
                    Position += size;
                    return true;
                }

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // Copies the first size bytes, independent of the read position.
            // src: PC_PDB_2019 0x1422a2820
            void ByteArray::Get(void* dst, UPInt size)
            {
                Position = 0;
                Read(dst, static_cast<UInt32>(size));
                Position = 0;
            }
        }
    } } }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Get_void_u_int64

// @f4 0x1422a2880
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Get_u_long {
struct FindResult;
struct RefObject;

struct RefCounted
{
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct StackObject
{
    void* unk00;
    RefCounted* obj;
};

struct Outer
{
    uint8_t unk00[0x80];
    void* unk80;
};

struct Container
{
    uint8_t unk00[0x28];
    Outer* outer;
    uint8_t unk30[0x18];
    uint32_t count;
    uint32_t unk4c;
    uint8_t* data;
};
void* Scaleform_GFx_AS3_VM_Error_ctor(FindResult*,uint32_t,void*);
void Scaleform_GFx_AS3_VM_ThrowArgumentError(void* obj, void* value);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject*);

uint8_t Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Get_u_long(Container* container, uint32_t index)
{
    if (index < container->count)
        return container->data[index];

    StackObject stack;
    Outer* outer = container->outer;
    void* obj = outer->unk80;
    void* value = Scaleform_GFx_AS3_VM_Error_ctor((FindResult*)&stack, 0x5e4, obj);
    Scaleform_GFx_AS3_VM_ThrowArgumentError(obj, value);
    RefCounted* ref = stack.obj;
    if (--ref->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefObject*)ref);
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Get_u_long

// @f4 0x1422a2bb0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_GetDynamicProperty {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    unsigned char pad[0x18];
    unsigned int RefCount;
};

namespace AS3 {

struct AbsoluteIndex
{
    __int64 Index;
};

struct Value
{
    union Extra
    {
        void* pWeakProxy;
    };

    struct VU
    {
        __int64 _0;
        __int64 _1;
    };

    unsigned int Flags;
    unsigned int pad04;
    Extra Bonus;
    VU value;
};

class VM
{
public:
    struct Error
    {
        int ID;
        unsigned int pad04;
        struct
        {
            ASStringNode* pNode;
        } Message;
    };
};

template <typename T>
struct SPtr
{
    T* pObject;
};

struct Traits
{
    unsigned char pad[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_utils {

struct ByteArrayData
{
    unsigned char* Data;
};

class ByteArray
{
public:
    unsigned char pad08[0x20];   // 0x08 (vptr at 0x00)
    SPtr<Traits> pTraits;        // 0x28
    unsigned char pad30[0x10];   // 0x30
    unsigned int EncodingEndian; // 0x40
    unsigned int Position;       // 0x44
    unsigned int Length;         // 0x48
    unsigned int pad4C;          // 0x4C
    ByteArrayData Data;          // 0x50

    // src: PC_PDB_2019 0x1422a2bb0
    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
};

}} // Instances::fl_utils

}}} // Scaleform::GFx::AS3

extern "C" Scaleform::GFx::AS3::VM::Error* Scaleform_GFx_AS3_VM_Error_ctor(Scaleform::GFx::AS3::VM::Error* error, int code, Scaleform::GFx::AS3::VM* vm);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* value);
extern "C" void Scaleform_GFx_AS3_VM_ThrowArgumentError(Scaleform::GFx::AS3::VM* vm, Scaleform::GFx::AS3::VM::Error* error);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform::GFx::ASStringNode* node);

// src: PC_PDB_2019 0x1422a2bb0
void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::GetDynamicProperty(Scaleform::GFx::AS3::AbsoluteIndex ind, Scaleform::GFx::AS3::Value& value)
{
    signed char v4;
    Scaleform::GFx::AS3::VM* pVM;
    Scaleform::GFx::AS3::VM::Error v9;

    if ((unsigned int)ind.Index < this->Length)
    {
        v4 = (signed char)this->Data.Data[(unsigned int)ind.Index];
    }
    else
    {
        pVM = this->pTraits.pObject->pVM;
        Scaleform_GFx_AS3_VM_ThrowArgumentError(pVM, Scaleform_GFx_AS3_VM_Error_ctor(&v9, 1508, pVM));
        Scaleform::GFx::ASStringNode* pNode = v9.Message.pNode;
        if (--pNode->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(pNode);
        v4 = 0;
    }

    if ((int)(value.Flags & 0x1Fu) > 9)
    {
        unsigned char weakFlags = (unsigned char)(value.Flags >> 9);
        if ((weakFlags & 1) != 0)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
    }

    value.Flags &= 0xFFFFFFE2u;
    value.Flags |= 2u;
    v9.ID = (signed char)v4;
    value.value = *(Scaleform::GFx::AS3::Value::VU*)&v9;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_GetDynamicProperty

// @f4 0x1422a2c60
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_GetDynamicProperty {
struct Tag {};

struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x48];
    unsigned char m48;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
    unsigned char m10;
};

struct Object4
{
    void* m0;
};

void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(void*, void*, void*, Object2*);

void Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_GetDynamicProperty(Object* apArg1, int apArg2, void* apArg3, Tag)
{
    Object2* sub;
    Object2* value7;
    void* value2;
    void* value3 = apArg3;
    __int64 cur;
    Object4* cur2;
    sub = (Object2*)&apArg1->m48;
    value7 = 0;
    if (sub->m0 != 0)
    {
        value2 = &sub->m0->m10;
        value3 = sub->m0->m8;
        cur = 0;
        cur2 = (Object4*)value2;
        do
        {
            if ((unsigned __int64)cur2->m0 != -2)
            {
                goto L_32;
            }
            cur = cur + 1;
            cur2 = (Object4*)((uint8_t*)cur2 + 0x50);
        } while (((unsigned __int64)(cur)) <= (unsigned __int64)value3);
        L_32: ;
        value7 = sub;
    }
    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(apArg3, (uint8_t*)value7->m0 + (((((unsigned __int64)(unsigned int)apArg2) * 5) << 4) + 0x40), value3, sub);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_GetDynamicProperty

// @f4 0x1422a2cd0
namespace ns_Scaleform_HashNode_GetHash_AS3_Obj_Utils_All {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The AS3 runtime value; only its size matters to the node's key slot.
class Value {
public:
    unsigned long Flags;        // +0x00
    unsigned __int64 Bonus;     // +0x08
    unsigned char m_value[16];  // +0x10
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The hash functor for an AS3 value; it carries no state.
struct HashFunctor {
    unsigned char m_state;   // +0x00
};

unsigned __int64 Scaleform_GFx_AS3_Value_HashFunctor_operator_call(const HashFunctor* pFunctor, const void* pData);

// One node of the value hash table: its key comes first.
class NodeRef {
public:
    unsigned __int64 Scaleform_HashNode_GetHash_AS3_Obj_Utils_All() const;

    Scaleform::GFx::AS3::Value m_value;   // +0x00
};

// src: PC_PDB_2019 0x1422a2cd0
unsigned __int64 NodeRef::Scaleform_HashNode_GetHash_AS3_Obj_Utils_All() const
{
    HashFunctor h = HashFunctor();
    return Scaleform_GFx_AS3_Value_HashFunctor_operator_call(&h, &m_value);
}
}   // namespace ns_Scaleform_HashNode_GetHash_AS3_Obj_Utils_All

// @f4 0x1422a2cf0
namespace ns_Scaleform_HashNode_NodeRef_GetHash_AS3_Obj_Utils_All {
struct NodeRef
{
    void* m_p;
};

unsigned __int64 Scaleform_GFx_AS3_Value_HashFunctor_operator_call(void* pThis, const void* pData);

unsigned __int64 Scaleform_HashNode_NodeRef_GetHash_AS3_Obj_Utils_All(const NodeRef* pThis)
{
    char temp[1] = {};
    return Scaleform_GFx_AS3_Value_HashFunctor_operator_call(&temp, pThis->m_p);
}
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_AS3_Obj_Utils_All

// @f4 0x1422a2e00
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_GetNextDynPropIndex {
// src: PC_PDB_2019 0x1422a2e00 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helper names)
namespace Scaleform
{
    template <class T, int Id> struct AllocatorLH;

    // src: PDB 1.10.155 (members)
    template <class T, class Mapped, class Hasher>
    struct HashNode
    {
        struct NodeHashF;
        struct NodeAltHashF;

        T First;
        Mapped Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty)
    template <class T, class Hasher>
    struct HashsetCachedNodeEntry
    {
        bool IsEmpty() const { return NextInChain == -2; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        T Value;
    };

    // src: PDB 1.10.155 (members, TableType, ConstIterator, Iterator, both Begin, E)
    template <class T, class Hasher, class AltHasher, class Allocation, class Element>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        class ConstIterator
        {
        public:
            ConstIterator(const HashSetBase* hash, __int64 index) : pHash(hash), Index(index) {}

            const T* operator->() const { return &pHash->E(Index).Value; }

            void operator++()
            {
                if (Index <= (__int64)pHash->pTable->SizeMask)
                {
                    ++Index;
                    while ((unsigned __int64)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        ++Index;
                    }
                }
            }

            bool IsEnd() const
            {
                return pHash == 0 || pHash->pTable == 0 || Index > (__int64)pHash->pTable->SizeMask;
            }

            const HashSetBase* GetContainer() const { return pHash; }
            __int64 GetIndex() const { return Index; }

        protected:
            const HashSetBase* pHash;
            __int64 Index;
        };

        class Iterator : public ConstIterator
        {
        public:
            Iterator(const HashSetBase* hash, __int64 index) : ConstIterator(hash, index) {}
        };

        Iterator Begin()
        {
            if (pTable == 0)
            {
                return Iterator(0, 0);
            }
            unsigned __int64 index = 0;
            while (index <= pTable->SizeMask && E(index).IsEmpty())
            {
                ++index;
            }
            return Iterator(this, index);
        }

        ConstIterator Begin() const { return const_cast<HashSetBase*>(this)->Begin(); }

        const Element& E(unsigned __int64 index) const { return reinterpret_cast<const Element*>(pTable + 1)[index]; }

        TableType* pTable;
    };

    template <class T, class Hasher, class AltHasher, class Allocation, class Element>
    class HashSet : public HashSetBase<T, Hasher, AltHasher, Allocation, Element>
    {
    };

    // src: PDB 1.10.155 (member, Begin)
    template <class T, class Mapped, class Hasher, class Allocation, class Node, class Element, class Storage>
    class Hash
    {
    public:
        typedef typename Storage::ConstIterator ConstIterator;

        ConstIterator Begin() const { return mHash.Begin(); }

        Storage mHash;
    };

    // src: PDB 1.10.155 (base)
    template <class T, class Mapped, class Hasher, int Id, class Node, class Element>
    class HashLH
        : public Hash<T, Mapped, Hasher, AllocatorLH<T, Id>, Node, Element,
                      HashSet<Node, typename Node::NodeHashF, typename Node::NodeAltHashF,
                              AllocatorLH<T, Id>, Element> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            class GlobalSlotIndex;

            // src: PDB 1.10.155 (member, constructors, Get)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 index) : Index(index) {}
                explicit AbsoluteIndex(GlobalSlotIndex index);

                unsigned long Get() const { return static_cast<unsigned long>(Index); }

                __int64 Index;
            };

            // src: PDB 1.10.155 (member, constructors, IsValid, Get)
            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long index) : Index(index) {}
                explicit GlobalSlotIndex(AbsoluteIndex index) : Index(index.Get() + 1) {}

                bool IsValid() const { return Index != 0; }
                unsigned long Get() const { return Index; }

                unsigned long Index;
            };

            inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex index) : Index(index.Get() - 1) {}

            // src: PDB 1.10.155 (size, IsValidWeakRef)
            class Value
            {
            public:
                struct HashFunctor;

                bool IsValidWeakRef() const;

                uint8_t unknown000[0x20];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (size; the AS3::Object virtual this class overrides)
                    class Object
                    {
                    public:
                        virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;

                        uint8_t unknown008[0x38];
                    };
                }

                namespace fl_utils
                {
                    // src: PDB 1.10.155 (base, members)
                    class Dictionary : public fl::Object
                    {
                    public:
                        virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;

                        bool WeakKeys;
                        HashLH<Value, Value, Value::HashFunctor, 2, HashNode<Value, Value, Value::HashFunctor>,
                               HashsetCachedNodeEntry<HashNode<Value, Value, Value::HashFunctor>,
                                                      HashNode<Value, Value, Value::HashFunctor>::NodeHashF> >
                            ValueH;
                    };

                    GlobalSlotIndex Dictionary::GetNextDynPropIndex(GlobalSlotIndex ind) const
                    {
                        HashLH<Value, Value, Value::HashFunctor, 2, HashNode<Value, Value, Value::HashFunctor>,
                               HashsetCachedNodeEntry<HashNode<Value, Value, Value::HashFunctor>,
                                                      HashNode<Value, Value, Value::HashFunctor>::NodeHashF> >::
                            ConstIterator first = ValueH.Begin();
                        HashLH<Value, Value, Value::HashFunctor, 2, HashNode<Value, Value, Value::HashFunctor>,
                               HashsetCachedNodeEntry<HashNode<Value, Value, Value::HashFunctor>,
                                                      HashNode<Value, Value, Value::HashFunctor>::NodeHashF> >::
                            ConstIterator it(first.GetContainer(),
                                             ind.IsValid() ? static_cast<__int64>(AbsoluteIndex(ind).Get()) : -1);

                        if (!it.IsEnd())
                        {
                            for (++it; !it.IsEnd(); ++it)
                            {
                                if (!WeakKeys || it->First.IsValidWeakRef())
                                {
                                    return GlobalSlotIndex(AbsoluteIndex(it.GetIndex()));
                                }
                            }
                        }

                        return GlobalSlotIndex(0);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_GetNextDynPropIndex

// @f4 0x1422a3180
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_GetNextPropertyName {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class GlobalSlotIndex
{
public:
    unsigned long Index;

    bool IsValid() const { return Index != 0; }
    unsigned long Get() const { return Index; }
};

class Value
{
public:
    void Assign(const Value& other);
    bool MakeStrongRef();

private:
    unsigned long Flags;
    unsigned long FlagsPad;
    uint64_t Bonus;
    uint64_t ValueLow;
    uint64_t ValueHigh;
};

struct HashNode
{
    Value First;
    Value Second;
};

struct HashsetCachedNodeEntry
{
    int64_t NextInChain;
    uint64_t HashValue;
    HashNode Value;

    bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType
{
    uint64_t EntryCount;
    uint64_t SizeMask;
};

struct HashLH
{
    TableType* pTable;

    HashsetCachedNodeEntry& E(uint64_t index) const
    {
        return ((HashsetCachedNodeEntry*)(pTable + 1))[index];
    }

    struct ConstIterator
    {
        const HashLH* pHash;
        uint64_t Index;

        ConstIterator(const HashLH* hash, uint64_t idx) : pHash(hash), Index(idx) {}

        const HashNode& operator*() const
        {
            return pHash->E(Index).Value;
        }

        const HashNode* operator->() const
        {
            return &pHash->E(Index).Value;
        }
    };

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);

        uint64_t idx = 0;
        while (idx <= pTable->SizeMask && E(idx).IsEmpty())
            ++idx;
        return ConstIterator(this, idx);
    }
};

namespace Instances
{
namespace fl
{
class Object
{
public:
    virtual ~Object();

private:
    uint64_t RefCount;
    uint64_t TraitsPtr;
    uint64_t DynAttrsPtr;
    uint64_t Unused0;
    uint64_t Unused1;
    uint64_t Unused2;
    uint64_t Unused3;
};
} // namespace fl

namespace fl_utils
{
class Dictionary : public fl::Object
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;

private:
    bool WeakKeys;
    HashLH ValueH;
};
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422a3180
void Scaleform::GFx::AS3::Instances::fl_utils::Dictionary::GetNextPropertyName(
    Scaleform::GFx::AS3::Value& name, Scaleform::GFx::AS3::GlobalSlotIndex ind) const
{
    if (!ind.IsValid())
        return;

    Scaleform::GFx::AS3::HashLH::ConstIterator it = ValueH.Begin();
    it.Index = ind.Get() - 1;
    name.Assign(it->First);
    if (WeakKeys)
        name.MakeStrongRef();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_GetNextPropertyName

// @f4 0x1422a3690
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_GetProperty {
struct Context;
struct Element;
struct Found;

struct Inner
{
    uint8_t unk00[0x1a8];
    void* unk1a8;
};

struct Holder
{
    uint8_t unk00[0x80];
    Inner* unk80;
};

struct Source
{
    uint8_t unk00[0x28];
    Holder* unk28;
    uint8_t unk30[0x10];
    bool flag40;
};

struct SubItem
{
    uint8_t unk00[0x30];
};

struct Item
{
    uint8_t unk00[0x20];
    SubItem sub20;
};

struct ItemArray
{
    uint8_t unk00[0x08];
    int64_t count;
    uint8_t unk10[0x10];
    Item items[1];
};

struct Wrapper
{
    ItemArray* array;
};

struct Bundle
{
    Wrapper* wrapper;
    int64_t index;
};

bool Scaleform_GFx_AS3_Multiname_ContainsNamespace(void* arg, void* value);
void Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_FindKey(Context*,Found*,void*);
bool Scaleform_GFx_AS3_Value_IsValidWeakRef(Item* item);
void Scaleform_HashSetBase_Iterator_RemoveAlt(Found*,Element*);
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(void* arg, SubItem* sub);

bool* Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_GetProperty(Source* source, bool* result, void* arg3, void* arg4)
{
    bool changed = false;
    Holder* holder = source->unk28;
    Inner* inner = holder->unk80;
    void* value = inner->unk1a8;
    if (Scaleform_GFx_AS3_Multiname_ContainsNamespace(arg3, value)) {
        Bundle bundle;
        Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_FindKey((Context*)source, (Found*)&bundle, arg3);
        Wrapper* wrapper = bundle.wrapper;
        if (wrapper != 0 && wrapper->array != 0) {
            int64_t index = bundle.index;
            if (index <= wrapper->array->count) {
                if (!source->flag40 || Scaleform_GFx_AS3_Value_IsValidWeakRef(&wrapper->array->items[index])) {
                    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(arg4, &wrapper->array->items[index].sub20);
                    changed = true;
                } else {
                    Scaleform_HashSetBase_Iterator_RemoveAlt((Found*)&bundle, (Element*)(&wrapper->array->items[index]));
                }
            }
        }
    }
    *result = changed;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_GetProperty

// @f4 0x1422a3a20
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_HasProperty {
// src: PC_PDB_2019 0x1422a3a20 (function name, class names)
// src: PDB 1.10.155 (member names, parameter and local names, layouts, base classes)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Multiname;

            class CheckResult
            {
            public:
                CheckResult(bool result);

                operator bool() const { return Result; }

                bool Result;
            };

            // src: PC_PDB_2019 0x1420a1d40
            CheckResult GetArrayInd(const Multiname& prop_name, unsigned long& ind);

            class Object
            {
            public:
                // src: PC_PDB_2019 0x1420b01a0
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);

                uint8_t unknown008[0x38];
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_utils
                {
                    class ByteArray : public fl::Object
                    {
                    public:
                        virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);

                        uint8_t unknown040[0x8];
                        unsigned long Length;
                    };

                    bool ByteArray::HasProperty(const Multiname& prop_name, bool check_prototype)
                    {
                        unsigned long ind;
                        if (GetArrayInd(prop_name, ind))
                        {
                            return ind < Length;
                        }
                        return AS3::Object::HasProperty(prop_name, check_prototype);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_HasProperty

// @f4 0x1422a3d30
namespace ns_Scaleform_DelegatedFile_LGetLength {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
};


void Scaleform_DelegatedFile_LGetLength(Object* apArg1)
{
    apArg1->m10->vf7();
}
}   // namespace ns_Scaleform_DelegatedFile_LGetLength

// @f4 0x1422a3de0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Dictionary_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_utils_Dictionary_MakeInstance(Object2* apArg1, void* apArg2)
{
    Object* result = Scaleform_GFx_AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(result, apArg2);
        result->m40 = 0;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_vftable;
        apArg1->m0 = result;
        result->m48 = 0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Dictionary_MakeInstance

// @f4 0x1422a3e60
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    char pad8[0x38];
    __int64 m40; // +0x40
    __int64 m48; // +0x48
    __int64 m50; // +0x50
    __int64 m58; // +0x58
    __int64 m60; // +0x60
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_utils_Proxy_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_MakeInstance(Object2* __restrict apArg1, void* apArg2)
{
    Object* result = Scaleform_GFx_AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(result, apArg2);
        result->m40 = -1;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_utils_Proxy_vftable;
        result->m48 = -1;
        result->m50 = -1;
        result->m58 = -1;
        result->m60 = -1;
        apArg1->m0 = result;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_MakeInstance

// @f4 0x1422a4090
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_ByteArray_MakeObject {
// src: PC_PDB_2019 0x1422a4090

namespace Scaleform { namespace GFx { namespace AS3 {
struct Value;
namespace InstanceTraits {
struct Traits;
namespace fl_utils { struct ByteArray { void MakeObject(Value*, Traits*); }; }
}
}}}

extern "C" {
    void* Scaleform_GFx_AS3_Traits_Alloc(void* t);
    void* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(void* t);
    void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* obj, void* t);
    void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* result, void* obj);
}
extern "C" const unsigned char Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_vftable[];

void Scaleform::GFx::AS3::InstanceTraits::fl_utils::ByteArray::MakeObject(Value* result, Traits* t) {
    void* obj = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (obj) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(obj, t);
        *(void**)obj = (void*)Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_vftable;
        void* ctor = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(t);
        uint32_t* p = (uint32_t*)((uint8_t*)obj + 0x40);
        uint32_t v = (*(uint32_t*)((uint8_t*)ctor + 0x50) & 7) | (*p & 0xffffffe0);
        *(uint64_t*)(p + 1) = 0;
        *p = v;
        *(uint64_t*)((uint8_t*)obj + 0x50) = 0;
        *(uint64_t*)((uint8_t*)obj + 0x58) = 0;
        *(uint64_t*)((uint8_t*)obj + 0x60) = 0;
    } else {
        obj = nullptr;
    }
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(result, obj);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_ByteArray_MakeObject

// @f4 0x1422a4120
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Dictionary_MakeObject {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*, Object*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object*, void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_utils_Dictionary_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value4;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(result, apArg3);
        result->m40 = 0;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_vftable;
        result->m48 = 0;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg2, value4);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Dictionary_MakeObject

// @f4 0x1422a4190
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_MakeObject {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    __int64 m40; // +0x40
    __int64 m48; // +0x48
    __int64 m50; // +0x50
    __int64 m58; // +0x58
    __int64 m60; // +0x60
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_utils_Proxy_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*, Object*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object*, void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value3;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(result, apArg3);
        result->m40 = -1;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_utils_Proxy_vftable;
        result->m48 = -1;
        result->m50 = -1;
        result->m58 = -1;
        result->m60 = -1;
        value3 = result;
    }
    else
    {
        value3 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg2, value3);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_MakeObject

// @f4 0x1422a4210
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Timer_MakeObject {
extern void* Scaleform_GFx_AS3_Instances_fl_utils_Timer_vftable;

void* Scaleform_GFx_AS3_Traits_Alloc(void* arg);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(void* object, void* arg);
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* target, void* object);

void Scaleform_GFx_AS3_InstanceTraits_fl_utils_Timer_MakeObject(void* target, void* arg, void* arg3)
{
    void* object = Scaleform_GFx_AS3_Traits_Alloc(arg3);
    if (object != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(object, arg3);
        *(void**)object = &Scaleform_GFx_AS3_Instances_fl_utils_Timer_vftable;
        *(void**)((char*)object + 0x58) = 0;
        *(void**)((char*)object + 0x60) = 0;
        *(void**)((char*)object + 0x68) = 0;
    }
    else
    {
        object = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(arg, object);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Timer_MakeObject

// @f4 0x1422a4280
namespace ns_Scaleform_GFx_AS3_SPtr_Pick_AS3_Obj_Utils_All {
// src: PC_PDB_2019 0x1422a4280
namespace Scaleform
{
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
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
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

			namespace Instances
			{
				namespace fl_utils
				{
					class ByteArray : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Pick_AS3_Obj_Utils_All

// @f4 0x1422a42e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Read {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct CheckResult
{
    bool Result;
};

namespace Instances {
namespace fl_utils {

class ByteArray
{
public:
    CheckResult Read(void* dest, unsigned long buff_size);

private:
    char pad00[0x44];
    uint32_t Position;
    uint32_t Length;
    char pad4C[4];
    uint8_t* Data;
    uint64_t DataSize;
};

}
}
}
}
}

extern "C" void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ThrowEOFError(void* self);
extern "C" void memcpy_2(void* dest, const void* src, size_t count);

// src: PC_PDB_2019 0x1422a42e0
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::Read(void* dest, unsigned long buff_size)
{
    CheckResult result;
    uint32_t position = Position;
    uint32_t end = position + buff_size;
    if (end > DataSize)
    {
        Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ThrowEOFError(this);
        result.Result = false;
        return result;
    }
    memcpy_2(dest, Data + position, buff_size);
    Position += buff_size;
    result.Result = true;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Read

// @f4 0x1422a4360
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ReadS16 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {
class ByteArray {
public:
    enum EndianType { endianBig = 0, endianLittle = 1 };
    static uint16_t SwapBytes(uint16_t v) { return static_cast<uint16_t>((v << 8) | (v >> 8)); }
protected:
    bool ReadBytes(void* dst, unsigned size) {
        const unsigned newPos = Position + size;
        if (newPos > Length) {
            ThrowEOFError();
            return false;
        }
        memcpy(dst, Data + Position, size);
        Position = newPos;
        return true;
    }
    int16_t ReadS16();
    void ThrowEOFError();
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    unsigned Encoding : 3;   // 40
    unsigned Endian : 2;
    unsigned Position;       // 44
    uint64_t unk48;
    const char* Data;        // 50
    size_t Length;           // 58
};
}}}}}

using namespace Scaleform::GFx::AS3::Instances::fl_utils;

// src: PC_PDB_2019 0x1422a4360
int16_t ByteArray::ReadS16() {
    uint16_t v;
    if (!ReadBytes(&v, sizeof(v)))
        return static_cast<int16_t>(v);
    if (Endian != endianLittle)
        v = SwapBytes(v);
    return static_cast<int16_t>(v);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ReadS16

// @f4 0x1422a43b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ReadU16 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;
    typedef unsigned short UInt16;

    namespace Alg { namespace ByteUtil
    {
        inline UInt16 SwapOrder(UInt16 v)
        {
            return UInt16(v >> 8) | UInt16(v << 8);
        }
    } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(UInt8 v)
                {
                    const UInt32 newPos = Position + 1;
                    if (newPos >= Data.GetSize())
                        Resize(newPos);
                    else if (newPos >= Length)
                        Length = newPos;
                    Data[Position++] = v;
                }

                void Write(bool v);

                template<typename T>
                void AdjustByteOrder(T& v) const
                {
                    if (Endian != endianLittle)
                        v = Alg::ByteUtil::SwapOrder(v);
                }

                void ThrowEOFError();

                UInt16 ReadU16();

            public:
                void Get(void* dst, UPInt size);

            protected:
                bool Read(void* dst, UInt32 size)
                {
                    if (Position + size > Data.GetSize())
                    {
                        ThrowEOFError();
                        return false;
                    }
                    memcpy(dst, Data.GetDataPtr() + Position, size);
                    Position += size;
                    return true;
                }

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // src: PC_PDB_2019 0x1422a43b0
            UInt16 ByteArray::ReadU16()
            {
                UInt16 v;
                if (Read(&v, sizeof(v)))
                    AdjustByteOrder(v);
                return v;
            }
        }
    } } }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ReadU16

// @f4 0x1422a4540
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Resize {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                void Resize(UInt32 size);
                void Write(SInt8 v);

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // Grows the buffer with zero bytes if needed; the position stays inside the new length.
            // src: PC_PDB_2019 0x1422a4540
            void ByteArray::Resize(UInt32 size)
            {
                const UPInt oldSize = Data.GetSize();
                if (size > oldSize)
                {
                    Data.Resize(size);
                    memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                }
                Length = size;
                if (Position > Length)
                    Position = Length;
            }
        }
    } } }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Resize

// @f4 0x1422a45b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Set_u_long_u_char {
struct ByteArray {
    uint8_t unk00[0x48];
    uint32_t capacity;
    uint32_t pad4c;
    uint8_t* data;
};

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Resize(ByteArray* array, uint32_t newCount);

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Set_u_long_u_char(ByteArray* array, uint32_t index, uint8_t value)
{
    if (index >= array->capacity)
        Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Resize(array, index + 1);

    array->data[index] = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Set_u_long_u_char

// @f4 0x1422a45f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Set_void_u_int64 {
struct Object;

struct Object
{
    uint8_t pad0[0x44];
    int m44; // +0x44
};

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Write(Object*);

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Set_void_u_int64(Object* apArg1)
{
    apArg1->m44 = 0;
    Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Write(apArg1);
    apArg1->m44 = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Set_void_u_int64

// @f4 0x1422a4650
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_SetProperty {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) throw() : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

class Multiname;
class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& result) const;
};

CheckResult GetArrayInd(const Multiname& prop_name, unsigned long& ind);

class Object
{
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
public:
    char pad08[0x38];
};
}
namespace fl_utils {

class ByteArray : public fl::Object
{
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);

protected:
    void Resize(unsigned long newSize);

public:
    uint32_t Encoding;          // 0x40
    uint32_t Position;          // 0x44
    uint32_t Length;            // 0x48
    char pad4c[4];
    unsigned char* Data;        // 0x50
};

// src: PC_PDB_2019 0x1422a4650
CheckResult ByteArray::SetProperty(const Multiname& prop_name, const Value& value)
{
    unsigned long ind;
    if (GetArrayInd(prop_name, ind))
    {
        unsigned long v;
        if (!value.Convert2UInt32(v))
            return false;
        unsigned char b = (unsigned char)v;
        unsigned long i = ind;
        if (i >= Length)
            Resize(i + 1);
        Data[i] = b;
        return true;
    }
    return Object::SetProperty(prop_name, value);
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_SetProperty

// @f4 0x1422a4700
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_SetProperty {
struct Object;
struct Object2;
struct Object3;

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
    virtual void vf14(void*, void*, int);
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    unsigned char m0; // +0x0
};


void* Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_SetProperty(Object* apArg1, Object3* apArg2, Object2* apArg3, void* apArg4)
{
    apArg1->vf14(&apArg3->m10, apArg4, 0);
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_SetProperty

// @f4 0x1422a4b10
namespace ns_Scaleform_Alg_ByteUtil_SwapOrder_u_int64 {
namespace Scaleform {
namespace Alg {
namespace ByteUtil {

// src: PC_PDB_2019 0x1422a4b10
unsigned __int64 SwapOrder(unsigned __int64 v)
{
    return ((v & 0x00000000000000FFull) << 56) |
           ((v & 0x000000000000FF00ull) << 40) |
           ((v & 0x0000000000FF0000ull) << 24) |
           ((v & 0x00000000FF000000ull) << 8) |
           ((v & 0x000000FF00000000ull) >> 8) |
           ((v & 0x0000FF0000000000ull) >> 24) |
           ((v & 0x00FF000000000000ull) >> 40) |
           ((v & 0xFF00000000000000ull) >> 56);
}

} // namespace ByteUtil
} // namespace Alg
} // namespace Scaleform
}   // namespace ns_Scaleform_Alg_ByteUtil_SwapOrder_u_int64

// @f4 0x1422a4ba0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ThrowEOFError {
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
    bool IsUndefined() const { return kind == 0; }
    bool IsNull() const { return (kind - 12 <= 3 || kind == 10) && pObject == 0; }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

    void Assign(const Value& other) throw();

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

class VMAppDomain;
namespace Instances { namespace fl_utils { class ByteArray; } }

// src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced to the members used here)
class VM
{
public:
    bool IsException() const { return HandleException; }
    VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }
    void Throw(const Value& v) { HandleException = true; ExceptionObj.Assign(v); }

private:
    friend class Instances::fl_utils::ByteArray;
    bool Construct(const char* gname, VMAppDomain& domain, Value& result, unsigned int argc, const Value* argv, bool extCall) throw();

public:

    char unk000[0xa8];
    bool HandleException;           // a8
    Value ExceptionObj;             // b0
    char unk0d0[0x1a0 - 0xd0];
    VMAppDomain* CurrentDomain;     // 1a0
};

// src: Scaleform SDK (Traits: the VM it belongs to)
class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char unk000[0x80];
    VM* pVM;                // 80
};

namespace Instances {

namespace fl {
// src: Scaleform SDK (Instances::fl::Object, reduced to its traits pointer)
class Object
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    char unk000[0x28];
    Traits* pTraits;        // 28
};
}

namespace fl_utils {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_utils::ByteArray)
class ByteArray : public fl::Object
{
protected:
    void ThrowEOFError();
};

// src: PC_PDB_2019 0x1422a4ba0
void ByteArray::ThrowEOFError()
{
    Value v;
    VM& vm = GetVM();

    vm.Construct("flash.errors.EOFError", vm.GetCurrentAppDomain(), v, 0, 0, true);
    if (!vm.IsException() && !v.IsNullOrUndefined())
        GetVM().Throw(v);
}

}}   // Instances::fl_utils

}}}   // Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ThrowEOFError

// @f4 0x1422a4c70
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ThrowMemoryError {
void Scaleform_GFx_AS3_Value_ReleaseInternal(void* value) throw();

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
    void Assign(const Value& other) throw();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    int GetKind() const { return Flags & 0x1f; }
    bool IsUndefined() const { return GetKind() == 0; }
    bool IsObjectKind() const { return (unsigned)(GetKind() - 12) <= 3 || GetKind() == 10; }
    bool IsNullObject() const { return IsObjectKind() && pObject == 0; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t Bonus;     // 0x08
    void* pObject;      // 0x10
    uint64_t pad18;

private:
    void ReleaseWeakRef() throw();
};

class VMAppDomain;

namespace Instances { namespace fl_utils { class ByteArray; } }

class VM
{
    friend class Instances::fl_utils::ByteArray;
    bool Construct(const char* className, VMAppDomain& appDomain, Value& result, unsigned argc, const Value* argv, bool extCall) throw();
public:

    char pad00[0xa8];
    bool HandleException;           // 0xa8
    Value ExceptionObj;             // 0xb0
    char pad_d0[0x1a0 - 0xd0];
    VMAppDomain* pCurrentAppDomain; // 0x1a0
};

class TracedObject
{
public:
    char pad00[0x28];
    struct Traits { char pad[0x80]; VM* pVM; }* pTraits;
};

namespace Instances { namespace fl_utils {

class ByteArray : public TracedObject
{
public:
    void ThrowMemoryError();
};

// src: PC_PDB_2019 0x1422a4c70
void ByteArray::ThrowMemoryError()
{
    Value v;
    VM& vm = *pTraits->pVM;
    vm.Construct("flash.errors.MemoryError", *vm.pCurrentAppDomain, v, 0, 0, true);
    if (!vm.HandleException && !v.IsUndefined() && !v.IsNullObject())
    {
        VM& vm2 = *pTraits->pVM;
        vm2.HandleException = true;
        vm2.ExceptionObj.Assign(v);
    }
}

}}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ThrowMemoryError

// @f4 0x1422a4d40
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Write_char {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                // Grows the buffer with zero bytes if needed; the position stays inside the new length.
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(SInt8 v);

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // src: PC_PDB_2019 0x1422a4d40
            void ByteArray::Write(SInt8 v)
            {
                const UInt32 newPos = Position + 1;
                if (newPos >= Data.GetSize())
                    Resize(newPos);
                else if (newPos >= Length)
                    Length = newPos;
                Data[Position++] = v;
            }
        }
    } } }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Write_char

// @f4 0x1422a4dd0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Write_u_char {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                // Grows the buffer with zero bytes if needed; the position stays inside the new length.
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(UInt8 v);

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // src: PC_PDB_2019 0x1422a4dd0
            void ByteArray::Write(UInt8 v)
            {
                const UInt32 newPos = Position + 1;
                if (newPos >= Data.GetSize())
                    Resize(newPos);
                else if (newPos >= Length)
                    Length = newPos;
                Data[Position++] = v;
            }
        }
    } } }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Write_u_char

// @f4 0x1422a4e60
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Write_u_short {
namespace Scaleform
{
    typedef uint16_t UInt16;
    typedef unsigned long UInt32;

    namespace Alg { namespace ByteUtil
    {
        inline UInt16 SwapOrder(UInt16 v)
        {
            return UInt16(v >> 8) | UInt16(v << 8);
        }
    } }

    template<class T>
    struct ArrayPODStandIn
    {
        T*     Data;
        size_t Size;
        size_t Capacity;
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType
                {
                    encDefault
                };

                enum EndianType
                {
                    endianBig = 0,
                    endianLittle = 1
                };

            protected:
                void Write(const void* src, UInt32 size);
                void Write(UInt16 v);

                EncodingType            Encoding : 3;
                EndianType              Endian : 2;
                UInt32                  Position;
                UInt32                  Length;
                ArrayPODStandIn<uint8_t> Data;
            };

            // src: PC_PDB_2019 0x1422a4e60
            void ByteArray::Write(UInt16 v)
            {
                if (Endian != endianLittle)
                    v = Alg::ByteUtil::SwapOrder(v);
                Write(&v, sizeof(v));
            }
        }
    } } }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Write_u_short

// @f4 0x1422a4e90
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Write_void_u_long {
namespace Scaleform {

typedef unsigned char UInt8;
typedef unsigned long UInt32;
typedef size_t        UPInt;

struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorLH_POD
{
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData
{
    typedef T ValueType;

    T*         Data;
    UPInt      Size;
    SizePolicy Policy;

    void Resize(UPInt newSize);
};

template <class ArrayDataType>
class ArrayBase
{
public:
    typedef typename ArrayDataType::ValueType ValueType;

    UPInt       GetSize() const          { return Data.Size; }
    void        Resize(UPInt newSize)    { Data.Resize(newSize); }
    ValueType*  GetDataPtr()             { return Data.Data; }
    ValueType&  operator[](UPInt index)  { return Data.Data[index]; }

    ArrayDataType Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};

namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
    class Object
    {
    protected:
        uint8_t ObjectData[0x40];
    };
}}
namespace Instances { namespace fl_utils {
    class ByteArray : public Instances::fl::Object
    {
    public:
        enum EncodingType { encAMF0 = 0, encAMF3 = 3 };
        enum EndianType { endianBig = 0, endianLittle = 1 };

    protected:
        void Resize(UInt32 size)
        {
            const UPInt cur_size = Data.GetSize();
            if (size > cur_size)
            {
                Data.Resize(size);
                memset(Data.GetDataPtr() + cur_size, 0, size - cur_size);
            }

            Length = size;
            if (Position > Length)
                Position = Length;
        }

        void Write(const void* src, UInt32 buff_size);

    private:
        EncodingType       Encoding : 3;
        EndianType         Endian : 2;
        UInt32             Position;
        UInt32             Length;
        ArrayLH_POD<UInt8> Data;
    };

// src: PC_PDB_2019 0x1422a4e90
void ByteArray::Write(const void* src, UInt32 buff_size)
{
    if (Position + buff_size >= Data.GetSize())
        Resize(Position + buff_size);
    else if (Position + buff_size >= Length)
        Length = Position + buff_size;

    memcpy(Data.GetDataPtr() + Position, src, buff_size);
    Position += buff_size;
}

}}
}}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Write_void_u_long

// @f4 0x1422a4f40
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Write_bool {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;
    typedef unsigned char UInt8;
    typedef char SInt8;
    typedef unsigned short UInt16;

    namespace Alg { namespace ByteUtil
    {
        inline UInt16 SwapOrder(UInt16 v)
        {
            return UInt16(v >> 8) | UInt16(v << 8);
        }
    } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class ArrayDataType>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    public:
        T* GetDataPtr() { return this->Data.Data; }
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    namespace GFx { namespace AS3 { namespace Instances
    {
        namespace fl
        {
            class Object
            {
            public:
                virtual ~Object();

                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };
        }

        namespace fl_utils
        {
            class ByteArray : public fl::Object
            {
            public:
                enum EncodingType { encDefault };
                enum EndianType { endianBig, endianLittle };

            protected:
                void Resize(UInt32 size)
                {
                    const UPInt oldSize = Data.GetSize();
                    if (size > oldSize)
                    {
                        Data.Resize(size);
                        memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                    }
                    Length = size;
                    if (Position > Length)
                        Position = Length;
                }

                void Write(UInt8 v)
                {
                    const UInt32 newPos = Position + 1;
                    if (newPos >= Data.GetSize())
                        Resize(newPos);
                    else if (newPos >= Length)
                        Length = newPos;
                    Data[Position++] = v;
                }

                void Write(bool v);

                template<typename T>
                void AdjustByteOrder(T& v) const
                {
                    if (Endian != endianLittle)
                        v = Alg::ByteUtil::SwapOrder(v);
                }

                void ThrowEOFError();

                UInt16 ReadU16();

            public:
                void Get(void* dst, UPInt size);

            protected:
                bool Read(void* dst, UInt32 size)
                {
                    if (Position + size > Data.GetSize())
                    {
                        ThrowEOFError();
                        return false;
                    }
                    memcpy(dst, Data.GetDataPtr() + Position, size);
                    Position += size;
                    return true;
                }

                EncodingType       Encoding : 3;
                EndianType         Endian : 2;
                UInt32             Position;
                UInt32             Length;
                ArrayLH_POD<UInt8> Data;
            };

            // src: PC_PDB_2019 0x1422a4f40
            void ByteArray::Write(bool v)
            {
                const UInt32 newPos = Position + 1;
                if (newPos >= Data.GetSize())
                    Resize(newPos);
                else if (newPos >= Length)
                    Length = newPos;
                Data[Position++] = v ? 1 : 0;
            }
        }
    } } }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Write_bool

// @f4 0x1422a4fe0
namespace ns_Scaleform_DelegatedFile_Write {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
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
};


void Scaleform_DelegatedFile_Write(Object* apArg1)
{
    apArg1->m10->vf9();
}
}   // namespace ns_Scaleform_DelegatedFile_Write

// @f4 0x1422a4ff0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_bytesAvailableGet {
// src: PC_PDB_2019 0x1422a4ff0

// The Scaleform AS3 byte array is not part of the shared headers, so the pieces this getter
// needs are declared here.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_utils
{

// The object every AS3 instance derives from: the virtual table and the instance state.
class Object
{
public:
    virtual void Unk_00();
    virtual void Unk_08();

    unsigned __int64 m_state[7];       // 0x08..0x40
};

// The byte buffer a byte array stores its data in: the element block, the live size and the
// capacity it was grown to.
class ByteArrayData
{
public:
    unsigned long GetSize() const
    {
        return m_size;
    }

    unsigned char* m_pData;            // 0x00
    unsigned long m_size;              // 0x08
    unsigned long m_capacity;          // 0x0c
};

// The AS3 ByteArray: the read position, the length that was written and the backing buffer,
// after the flags that say how the bytes are interpreted.
class ByteArray : public Object
{
public:
    void bytesAvailableGet(unsigned long& result);

    unsigned long m_encodingAndEndian; // 0x40, 3-bit encoding and 2-bit endian flag
    unsigned long Position;            // 0x44
    unsigned long Length;              // 0x48
    ByteArrayData Data;                // 0x50
};

// Reports how many bytes are still readable from the current position to the end of the buffer.
void ByteArray::bytesAvailableGet(unsigned long& result)
{
    result = Data.GetSize() - Position;
}

}  // namespace fl_utils
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_bytesAvailableGet

// @f4 0x1422a5000
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_clear {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace ValueDetail
{
struct Extra { uint64_t data[2]; };
struct VU { uint64_t data[2]; };
}
struct Value
{
    uint64_t Flags;
    ValueDetail::Extra Bonus;
    ValueDetail::VU value;
};
namespace Instances
{
namespace fl
{
struct Object { uint64_t vtable; };
}
namespace fl_utils
{
struct ByteArrayArrayData
{
    uint64_t field50;
    uint64_t Capacity;
    uint64_t Data;
};
struct ByteArray : fl::Object
{
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint32_t EncodingAndEndian;
    uint32_t Position;
    uint32_t Length;
    uint32_t field4c;
    ByteArrayArrayData Data;

    // src: PC_PDB_2019 0x1422a5000
    void clear(Value const& result);
};
}
}
}
}
}

extern "C" void Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(void* data, const void* source, size_t count);

void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::clear(Value const& result)
{
    ByteArray* obj = this;
    ByteArrayArrayData* data = &obj->Data;
    if (data->Capacity > 0 && (data->Data & 0xFFFFFFFFFFFFFFFEull) > 0)
        Scaleform_ArrayDataBase_Reserve_Render_ShapeMeshProvider(data, data, 0);
    data->Capacity = 0;
    obj->Position = 0;
    obj->Length = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_clear

// @f4 0x1422a5050
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_compress {
struct Object;

struct State {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t count;
    uint32_t unk4c;
    void* buffer;
};

struct Allocator {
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
    virtual void unk60(void* object);
    virtual void unk68();
    virtual void* unk70(void* owner, uint64_t size, uint32_t flags);
};

extern void* Scaleform_Memory_pGlobalHeap;

void compress2_2(void* destination, uint64_t* size, void* source, uint32_t count, int mode);
void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Write(Object*, double*, uint32_t);

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_compress(State* state)
{
    if (state->count == 0)
        return;

    uint64_t size = (uint32_t)(((state->count * 3) >> 1) + 0x20);
    void* result = (*reinterpret_cast<Allocator**>(&Scaleform_Memory_pGlobalHeap))->unk70(state, size, 0);

    compress2_2(result, &size, state->buffer, state->count, 9);

    state->count = 0;
    if (state->unk44 > 0)
        state->unk44 = 0;

    Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Write(reinterpret_cast<Object*>(state), reinterpret_cast<double*>(result), (uint32_t)size);
    (*reinterpret_cast<Allocator**>(&Scaleform_Memory_pGlobalHeap))->unk60(result);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_compress

// @f4 0x1422a50e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_currentCountGet {
struct Data { unsigned char unknown[0x50]; unsigned value; };
struct Binding { unsigned char unknown[0x5c]; unsigned fallback; unsigned char gap[8]; Data* data; };

void Scaleform_GFx_AS3_Instances_fl_utils_Timer_currentCountGet(const Binding* self, unsigned* result)
{
    *result = self->data ? self->data->value : self->fallback;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_currentCountGet

// @f4 0x1422a5100
namespace ns_Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_defaultObjectEncodingGet {
struct Record
{
    unsigned char unknown[0x50];
    unsigned value;
};

void Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_defaultObjectEncodingGet(const Record* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_defaultObjectEncodingGet

// @f4 0x1422a5110
namespace ns_Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_defaultObjectEncodingSet {
struct FindResult;
struct RefObject;

struct Inner {
    uint8_t unk00[0x80];
    void* item;
};

struct Context {
    uint8_t unk00[0x28];
    Inner* inner;
    uint8_t unk30[0x20];
    uint32_t mode;
};

struct RefCounted {
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct Local {
    uint8_t unk00[0x08];
    RefCounted* object;
};
void* Scaleform_GFx_AS3_VM_Error_ctor(FindResult*,uint32_t,void*);
void Scaleform_GFx_AS3_VM_ThrowRangeError(void* item, void* result);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject*);

void Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_defaultObjectEncodingSet(Context* context, void* unused, uint32_t value)
{
    if (value == 0 || value == 3) {
        context->mode = value;
        return;
    }

    Local local;
    void* item = context->inner->item;
    void* result = Scaleform_GFx_AS3_VM_Error_ctor((FindResult*)&local, 0x422, item);
    Scaleform_GFx_AS3_VM_ThrowRangeError(item, result);
    RefCounted* refObj = local.object;
    if (--refObj->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefObject*)refObj);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_defaultObjectEncodingSet

// @f4 0x1422a5170
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_deflate {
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

namespace Instances {
namespace fl_utils {

class ByteArray
{
public:
    void deflate(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::ByteArray::deflate() is not implemented"
void ByteArray::deflate(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::ByteArray::deflate() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_deflate

// @f4 0x1422a51a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_delayGet {
struct Record
{
    unsigned char unknown[0x60];
    unsigned __int64 value;
};

void Scaleform_GFx_AS3_Instances_fl_utils_Timer_delayGet(const Record* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_delayGet

// @f4 0x1422a51b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_delaySet {
struct Record
{
    unsigned char unknown[0x60];
    double value;
};

void Scaleform_GFx_AS3_Instances_fl_utils_Timer_delaySet(Record* self, void*, double value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_delaySet

// @f4 0x1422a51c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_endianGet {
struct ASStringNode
{
    char reserved[0x18];
    int RefCount;
};

struct ASString
{
    ASStringNode* Node;
};

struct EndianManagerHost
{
    char reserved[0x208];
    void* Manager;
    void* GetManager() const { return Manager; }
};

struct EndianVM
{
    char reserved[0x10];
    EndianManagerHost* Host;
};

struct EndianObject
{
    char reserved[0x80];
    EndianVM* VM;
};

struct EndianByteArray
{
    char reserved0[0x28];
    EndianObject* Object;
    char reserved1[0x10];
    unsigned char Flags;
    char reserved2[0x37];
};

extern "C" ASStringNode* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* manager, const char* text, unsigned __int64 length, unsigned __int64 hash);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_endianGet(EndianByteArray* self, ASString& result)
{
    ASStringNode* node;
    if (!(self->Flags & 0x18))
        node = Scaleform_GFx_ASStringManager_CreateConstStringNode(self->Object->VM->Host->GetManager(), "bigEndian", 9, 0);
    else
        node = Scaleform_GFx_ASStringManager_CreateConstStringNode(self->Object->VM->Host->GetManager(), "littleEndian", 12, 0);
    node->RefCount += 2;
    ASStringNode* previous = result.Node;
    if (--previous->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);
    result.Node = node;
    if (--node->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_endianGet

// @f4 0x1422a5240
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_endianSet {
struct FindResult;
struct RefObject;

struct StringEntry {
    const char* name;
};

struct EndianHolder {
    StringEntry* entry;
};

struct ErrorSource {
    uint8_t unk00[0x80];
    void* unk80;
};

struct FlagsObject {
    uint8_t unk00[0x28];
    ErrorSource* unk28;
    uint8_t unk30[0x10];
    uint32_t flags;
};

struct RefCounter {
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct LocalState {
    uint64_t unk00;
    RefCounter* unk08;
};

extern char string_2495[];
extern char string_2496[];

extern "C" int strcmp_2(const char* left, const char* right);
void* Scaleform_GFx_AS3_VM_Error_ctor(FindResult*, uint32_t, void*);
void Scaleform_GFx_AS3_VM_ThrowArgumentError(void*, void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject*);

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_endianSet(FlagsObject* object, void* context, EndianHolder* holder)
{
    const char* name = holder->entry->name;

    if (strcmp_2(name, string_2495) == 0)
    {
        object->flags &= ~0x18u;
        return;
    }

    if (strcmp_2(name, string_2496) == 0)
    {
        object->flags &= ~0x10u;
        object->flags |= 8u;
        return;
    }

    void* source = object->unk28->unk80;
    LocalState state;
    void* result = Scaleform_GFx_AS3_VM_Error_ctor(reinterpret_cast<FindResult*>(&state), 0x5e4, source);
    Scaleform_GFx_AS3_VM_ThrowArgumentError(source, result);

    RefCounter* counter = state.unk08;
    if (--counter->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefObject*>(counter));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_endianSet

// @f4 0x1422a52e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxycallProperty {
struct FindResult;
struct RefObject;

struct ObjectB;

struct ObjectA {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ObjectB* inner;
};

struct ObjectB {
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

struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Handle {
    uint64_t unk00;
    RefCounted* object;
};
void* Scaleform_GFx_AS3_VM_Error_ctor(FindResult*,uint32_t,void*);
void Scaleform_GFx_AS3_VM_ThrowError(void* target, void* result);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject*);

void Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxycallProperty(ObjectA* outer)
{
    void* target = outer->inner->target;
    Handle handle;
    void* result = Scaleform_GFx_AS3_VM_Error_ctor((FindResult*)&handle, 0x82a, target);
    Scaleform_GFx_AS3_VM_ThrowError(target, result);
    RefCounted* object = handle.object;
    if (--object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefObject*)object);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxycallProperty

// @f4 0x1422a5330
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxydeleteProperty {
struct FindResult;
struct RefObject;

struct Counted {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t refCount;
};

struct Local {
    void* unk00;
    Counted* refObject;
};

struct Inner {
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
    void* obj;
};

struct Outer {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Inner* inner;
};
void* Scaleform_GFx_AS3_VM_Error_ctor(FindResult*,uint32_t,void*);
void Scaleform_GFx_AS3_VM_ThrowError(void* obj, void* arg);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject*);

void Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxydeleteProperty(Outer* self)
{
    Inner* inner = self->inner;
    Local local;
    void* obj = inner->obj;
    void* result = Scaleform_GFx_AS3_VM_Error_ctor((FindResult*)&local, 0x82c, obj);
    Scaleform_GFx_AS3_VM_ThrowError(obj, result);
    Counted* counted = local.refObject;
    if (--counted->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefObject*)counted);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxydeleteProperty

// @f4 0x1422a5380
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxygetDescendants {
struct FindResult;
struct RefObject;

struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct Local {
    uint64_t unk00;
    RefCounted* object;
};

struct Mid {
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
    void* unk80;
};

struct Context {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Mid* unk28;
};
void* Scaleform_GFx_AS3_VM_Error_ctor(FindResult*,uint32_t,void*);
void Scaleform_GFx_AS3_VM_ThrowError(void* resource, void* value);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject*);

void Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxygetDescendants(Context* self)
{
    Local local;
    void* resource = self->unk28->unk80;
    void* value = Scaleform_GFx_AS3_VM_Error_ctor((FindResult*)&local, 0x82d, resource);
    Scaleform_GFx_AS3_VM_ThrowError(resource, value);
    RefCounted* object = local.object;
    if (--object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefObject*)object);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxygetDescendants

// @f4 0x1422a53d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxygetProperty {
struct FindResult;
struct RefObject;

struct RefObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Local {
    void* unk00;
    RefObj* target;
};

struct MidObj {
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
    void* unk80;
};

struct Context {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    MidObj* unk28;
};
void* Scaleform_GFx_AS3_VM_Error_ctor(FindResult*,uint32_t,void*);
void Scaleform_GFx_AS3_VM_ThrowError(void* node, void* result);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject*);

void Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxygetProperty(Context* context)
{
    void* node = context->unk28->unk80;
    Local local;
    void* result = Scaleform_GFx_AS3_VM_Error_ctor((FindResult*)&local, 0x828, node);
    Scaleform_GFx_AS3_VM_ThrowError(node, result);
    RefObj* target = local.target;
    if (--target->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefObject*)target);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxygetProperty

// @f4 0x1422a5420
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxyhasProperty {
struct FindResult;
struct RefObject;

struct TargetObject {
    uint64_t unk00;
};

struct MidObject {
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
    TargetObject* target;
};

struct OuterObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    MidObject* mid;
};

struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;
};

struct LocalStruct {
    uint64_t unk00;
    RefCounted* object;
};
void* Scaleform_GFx_AS3_VM_Error_ctor(FindResult*,uint32_t,void*);
void Scaleform_GFx_AS3_VM_ThrowError(void*,void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject*);

void Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxyhasProperty(OuterObject* self)
{
    MidObject* mid = self->mid;
    TargetObject* target = mid->target;
    LocalStruct local;
    void* value = Scaleform_GFx_AS3_VM_Error_ctor((FindResult*)&local, 0x82b, (void*)target);
    Scaleform_GFx_AS3_VM_ThrowError((void*)target, value);
    RefCounted* object = local.object;
    if (--object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefObject*)object);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxyhasProperty

// @f4 0x1422a5470
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxyisAttribute {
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

namespace Instances {
namespace fl_utils {

class Proxy
{
public:
    void isAttribute(bool& result, const Value&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Proxy::flash_proxyisAttribute() is not implemented"
void Proxy::isAttribute(bool&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Proxy::flash_proxyisAttribute() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxyisAttribute

// @f4 0x1422a54a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxynextName {
struct FindResult;
struct RefObject;

struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    RefCounted* unk80;
};

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Holder* unk28;
};

struct Local
{
    void* unk00;
    RefCounted* unk08;
};
void* Scaleform_GFx_AS3_VM_Error_ctor(FindResult*,uint32_t,void*);
void Scaleform_GFx_AS3_VM_ThrowError(void*,void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject*);

void Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxynextName(Source* self)
{
    Holder* holder = self->unk28;
    RefCounted* obj = holder->unk80;

    Local local;
    void* value = Scaleform_GFx_AS3_VM_Error_ctor((FindResult*)&local, 0x83a, (void*)obj);
    Scaleform_GFx_AS3_VM_ThrowError((void*)obj, value);

    RefCounted* released = local.unk08;
    if (--released->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefObject*)released);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxynextName

// @f4 0x1422a54f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxynextNameIndex {
struct FindResult;
struct RefObject;

struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Local {
    uint64_t unk00;
    RefCounted* refObj;
};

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
    void* unk80;
};

struct Outer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Inner* inner;
};
void* Scaleform_GFx_AS3_VM_Error_ctor(FindResult*,uint32_t,void*);
void Scaleform_GFx_AS3_VM_ThrowError(void* object, void* value);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject*);

void Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxynextNameIndex(Outer* self)
{
    Inner* inner = self->inner;
    Local local;
    void* object = inner->unk80;
    void* result = Scaleform_GFx_AS3_VM_Error_ctor((FindResult*)&local, 0x839, object);
    Scaleform_GFx_AS3_VM_ThrowError(object, result);
    RefCounted* refObj = local.refObj;
    if (--refObj->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefObject*)refObj);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxynextNameIndex

// @f4 0x1422a5540
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxynextValue {
struct FindResult;
struct RefObject;

struct RefObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct LocalResult {
    uint64_t unk00;
    RefObj* object;
};

struct Table {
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
    void* entry;
};

struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Table* table;
};
void* Scaleform_GFx_AS3_VM_Error_ctor(FindResult*,uint32_t,void*);
void Scaleform_GFx_AS3_VM_ThrowError(void* entry, void* result);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject*);

void Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxynextValue(Source* source)
{
    Table* table = source->table;
    void* entry = table->entry;

    LocalResult result;
    void* found = Scaleform_GFx_AS3_VM_Error_ctor((FindResult*)&result, 0x83b, entry);

    Scaleform_GFx_AS3_VM_ThrowError(entry, found);

    RefObj* object = result.object;
    if (--object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefObject*)object);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxynextValue

// @f4 0x1422a5590
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxysetProperty {
struct RefObject
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t refCount;
};

struct Inner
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
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    RefObject* target;
};

struct Outer
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Inner* inner;
};

struct FindResult
{
    void* first;
    RefObject* second;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(FindResult* out, uint32_t id, void* obj);
void Scaleform_GFx_AS3_VM_ThrowError(void* first, void* second);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject* obj);

void Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxysetProperty(Outer* self)
{
    RefObject* target = self->inner->target;
    FindResult result;
    void* found = Scaleform_GFx_AS3_VM_Error_ctor(&result, 0x829, target);
    Scaleform_GFx_AS3_VM_ThrowError(target, found);
    RefObject* obj = result.second;
    if (--obj->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(obj);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxysetProperty

// @f4 0x1422a55e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_inflate {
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

namespace Instances {
namespace fl_utils {

class ByteArray
{
public:
    void inflate(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::ByteArray::inflate() is not implemented"
void ByteArray::inflate(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::ByteArray::inflate() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_inflate

// @f4 0x1422a5610
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_lengthGet {
struct Record
{
    unsigned char unknown[0x48];
    unsigned value;
};

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_lengthGet(const Record* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_lengthGet

// @f4 0x1422a5620
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_lengthSet_Scaleform_GFx_AS3_Value_u_long {
void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Resize(void*, int, int);

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_lengthSet_Scaleform_GFx_AS3_Value_u_long(void* apArg1, void* apArg2, int apArg3)
{
    Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Resize(apArg1, apArg3, apArg3);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_lengthSet_Scaleform_GFx_AS3_Value_u_long

// @f4 0x1422a5630
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_objectEncodingGet {
struct FlagsHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t flags;
};

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_objectEncodingGet(FlagsHolder* holder, int* out)
{
    *out = (int)(holder->flags << 29) >> 29;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_objectEncodingGet

// @f4 0x1422a5640
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_objectEncodingSet {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x10];
    int m40;
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_objectEncodingSet(void* apArg2, int apArg3);
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

extern "C" void* Scaleform_GFx_AS3_VM_Error_ctor(void*, int, void*);
extern "C" void Scaleform_GFx_AS3_VM_ThrowRangeError(void*, void*);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Object::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_objectEncodingSet(void* apArg2, int apArg3)
{
    StackObj20 tmp;
    if (apArg3 != 0 && apArg3 != 3)
    {
        void* value = this->m28->m80;
        Scaleform_GFx_AS3_VM_ThrowRangeError(value, Scaleform_GFx_AS3_VM_Error_ctor(&tmp, 0x422, value));
        Object3* node = tmp.m8;
        if (--node->m18 != 0)
        {
            return;
        }
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
        return;
    }
    (&this->m40)[0] &= -8;
    (&this->m40)[0] |= 7 & apArg3;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_objectEncodingSet

// @f4 0x1422a56b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_positionGet {
struct Record
{
    unsigned char unknown[0x44];
    unsigned value;
};

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_positionGet(const Record* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_positionGet

// @f4 0x1422a56c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_positionSet {
struct Record
{
    unsigned char unknown[0x44];
    unsigned value;
};

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_positionSet(Record* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_positionSet

// @f4 0x1422a56d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readBoolean {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_utils {

class ByteArray
{
public:
protected:
    void ThrowEOFError();

public:

    void readBoolean(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unk40;
    UInt32 position;
    uint64_t unk48;
    uint8_t* pData;
    uint64_t length;
};

// src: STRING "readBoolean" (method of the ActionScript class flash.utils.ByteArray)
void ByteArray::readBoolean(bool& result)
{
    const uint64_t index = position;
    if (index >= length)
    {
        ThrowEOFError();
        return;
    }
    ++position;
    result = pData[index] != 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readBoolean

// @f4 0x1422a5700
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readByte {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_utils {

class ByteArray
{
public:
protected:
    void ThrowEOFError();

public:

    void readByte(SInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unk40;
    UInt32 position;
    uint64_t unk48;
    uint8_t* pData;
    uint64_t length;
};

// src: STRING "readByte" (method of the ActionScript class flash.utils.ByteArray)
void ByteArray::readByte(SInt32& result)
{
    const uint64_t index = position;
    if (index >= length)
    {
        ThrowEOFError();
        return;
    }
    ++position;
    result = static_cast<signed char>(pData[index]);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readByte

// @f4 0x1422a5730
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readBytes {
namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;
typedef unsigned long UInt32;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorLH_POD {};

template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class ArrayDataType>
class ArrayBase {
public:
    UPInt GetSize() const { return Data.Size; }
    void Resize(UPInt newSize) { Data.Resize(newSize); }

    ArrayDataType Data;
};

template <class T, int SID, class SizePolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> > {
public:
    T* GetDataPtr() { return this->Data.Data; }
};

namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Instances {
namespace fl {
class Object {
public:
    virtual ~Object();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
};
} // namespace fl

namespace fl_utils {
class ByteArray : public fl::Object {
public:
    void readBytes(const Value& result, ByteArray* bytes, UInt32 offset, UInt32 length);

protected:
    void ThrowEOFError();

public:
    UInt32 GetBytesAvailable() const { return static_cast<UInt32>(Data.GetSize()) - Position; }

    void Resize(UInt32 len) {
        const UPInt size = Data.GetSize();
        if (len > size) {
            Data.Resize(len);
            memset(Data.GetDataPtr() + size, 0, len - size);
        }
        Length = len;
        if (Position > Length) {
            Position = Length;
        }
    }

    unsigned int Encoding : 3;
    unsigned int Endian : 2;
    UInt32 Position;
    UInt32 Length;
    ArrayLH_POD<UByte, 2, ArrayDefaultPolicy> Data;
};

// src: PC_PDB_2019 0x1422a5730
void ByteArray::readBytes(const Value& result, ByteArray* bytes, UInt32 offset, UInt32 length) {
    const UInt32 available = GetBytesAvailable();
    if (length == 0) {
        length = available;
    } else if (length > available) {
        return ThrowEOFError();
    }

    const UInt32 newLength = offset + length;
    if (newLength >= bytes->Data.GetSize()) {
        bytes->Resize(newLength);
    }

    if (Position + length > Data.GetSize()) {
        return ThrowEOFError();
    }

    memcpy(bytes->Data.GetDataPtr() + offset, Data.GetDataPtr() + Position, length);
    Position += length;
}
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readBytes

// @f4 0x1422a5800
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readDouble {
namespace Scaleform {
namespace Alg {
namespace ByteUtil {
double SwapOrder(double value);
}
}

namespace GFx {
namespace AS3 {
class CheckResult {
    bool Result;

public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};

namespace Instances {
namespace fl_utils {
class ByteArray {
    enum { EndianMask = 0x18, LittleEndian = 0x08 };

    unsigned GetFlags() const
    {
        return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0x40);
    }

    unsigned& Position()
    {
        return *reinterpret_cast<unsigned*>(reinterpret_cast<char*>(this) + 0x44);
    }

    const unsigned char* GetData() const
    {
        return *reinterpret_cast<unsigned char* const*>(reinterpret_cast<const char*>(this) + 0x50);
    }

    size_t GetSize() const
    {
        return *reinterpret_cast<const size_t*>(reinterpret_cast<const char*>(this) + 0x58);
    }

    CheckResult ReadAtPosition(void* buffer, unsigned long width)
    {
        const unsigned position = Position();
        if (position + width > GetSize()) {
            ThrowEOFError();
            return false;
        }
        memcpy(buffer, GetData() + position, width);
        return true;
    }

protected:
    void ThrowEOFError();

public:
    void readDouble(double& result);
};

// src: PC_PDB_2019 0x1422a5800
void ByteArray::readDouble(double& result)
{
    if (ReadAtPosition(&result, sizeof(result))) {
        const unsigned flags = GetFlags();
        Position() += sizeof(result);
        if ((flags & EndianMask) != LittleEndian)
            result = Alg::ByteUtil::SwapOrder(result);
    }
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readDouble

// @f4 0x1422a5ad0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readFloat {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_utils {

inline UInt32 SwapBytes(UInt32 number)
{
    return (number >> 24) | ((number & 0x00FF0000) >> 8) | ((number & 0x0000FF00) << 8) | (number << 24);
}

inline float SwapBytes(float number)
{
    union
    {
        float asFloat;
        UInt32 asBits;
    };
    asFloat = number;
    asBits = SwapBytes(asBits);
    return asFloat;
}

class ByteArray
{
public:
    enum { Endian_Big, Endian_Little };

protected:
    void ThrowEOFError();

public:
    // Copies the next bytes of the data; false, with an ActionScript error, when there are not enough.
    bool ReadBytes(void* target, UInt32 size)
    {
        if (position + size > length)
        {
            ThrowEOFError();
            return false;
        }
        memcpy(target, pData + position, size);
        position += size;
        return true;
    }


    void readFloat(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unkBits : 3, endian : 2;
    UInt32 position;
    uint64_t unk48;
    uint8_t* pData;
    uint64_t length;
};

// src: STRING "readFloat" (method of the ActionScript class flash.utils.ByteArray)
void ByteArray::readFloat(double& result)
{
    float number;
    if (ReadBytes(&number, sizeof(number)))
    {
        if (endian != Endian_Little)
            number = SwapBytes(number);
        result = number;
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readFloat

// @f4 0x1422a5b50
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readInt {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_utils {

inline UInt32 SwapBytes(UInt32 number)
{
    return (number >> 24) | ((number & 0x00FF0000) >> 8) | ((number & 0x0000FF00) << 8) | (number << 24);
}

class ByteArray
{
public:
    enum { Endian_Big, Endian_Little };

protected:
    void ThrowEOFError();

public:
    // Copies the next bytes of the data; false, with an ActionScript error, when there are not enough.
    bool ReadBytes(void* target, UInt32 size)
    {
        if (position + size > length)
        {
            ThrowEOFError();
            return false;
        }
        memcpy(target, pData + position, size);
        position += size;
        return true;
    }


    void readInt(SInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unkBits : 3, endian : 2;
    UInt32 position;
    uint64_t unk48;
    uint8_t* pData;
    uint64_t length;
};

// src: STRING "readInt" (method of the ActionScript class flash.utils.ByteArray)
void ByteArray::readInt(SInt32& result)
{
    if (ReadBytes(&result, sizeof(result)) && endian != Endian_Little)
        result = SwapBytes(result);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readInt

// @f4 0x1422a5e80
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readObject {
extern "C" void* Scaleform_GFx_AS3_VM_Error_ctor(void*, int, void*);
extern "C" void Scaleform_GFx_AS3_VM_ThrowError(void*, void*);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

struct AS3VM
{
    uint8_t pad0[0x80];
    void* m80;
};

struct ASStringNode
{
    uint8_t pad0[0x18];
    int RefCount;
};

struct ASString
{
    ASStringNode* pNode;
};

struct ErrorObject
{
    uint8_t pad0[8];
    ASString First;
};

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Object
{
public:
    uint8_t pad0[0x28];
    void* m28;
};
}

namespace fl_utils {

class ByteArray : public fl::Object
{
public:
    void readObject(void* result);
};

}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_utils {

// src: PC_PDB_2019 0x1422a5e80
void ByteArray::readObject(void* result)
{
    AS3VM* vmHolder = (AS3VM*)m28;
    void* vm = vmHolder->m80;
    ErrorObject error;
    void* err = Scaleform_GFx_AS3_VM_Error_ctor(&error, 0x3e9, vm);
    Scaleform_GFx_AS3_VM_ThrowError(vm, err);
    ASStringNode* node = error.First.pNode;
    if (--node->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readObject

// @f4 0x1422a5ed0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readShort {
namespace Scaleform
{
template <class T>
struct ArrayDefaultPolicy;

template <class T, int SID, class Policy>
struct ArrayLH_POD
{
    T* Data;
    size_t Size;
    size_t Capacity;

    size_t GetSize() const { return Size; }
};

namespace GFx
{
namespace AS3
{
struct CheckResult
{
    bool Result;

    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};

namespace Instances
{
namespace fl
{
class Object
{
public:
    virtual ~Object();

private:
    unsigned char objectState[0x38];
};
} // namespace fl

namespace fl_utils
{
class ByteArray : public fl::Object
{
public:
    void readShort(long& result);

protected:
    void ThrowEOFError();

private:
    enum EndianType
    {
        endianBig = 0,
        endianLittle = 1
    };

    CheckResult Read(void* dest, unsigned long size)
    {
        if (Position + size > Data.GetSize())
        {
            ThrowEOFError();
            return false;
        }
        memcpy(dest, Data.Data + Position, size);
        Position += size;
        return true;
    }

    short ReadS16()
    {
        short value;
        if (Read(&value, sizeof(value)))
        {
            if (Endian != endianLittle)
            {
                unsigned short bits = static_cast<unsigned short>(value);
                value = static_cast<short>((bits << 8) | (bits >> 8));
            }
        }
        return value;
    }

    unsigned long Encoding : 3;
    unsigned long Endian : 2;
    unsigned long Position;
    unsigned long Length;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy<unsigned char> > Data;
};
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422a5ed0
void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readShort(long& result)
{
    result = ReadS16();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readShort

// @f4 0x1422a5f30
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUTF {
// src: PC_PDB_2019 0x1422a5f30

namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class CheckResult {
    bool ok;
public:
    CheckResult(bool b = false) : ok(b) {}
    operator bool() const { return ok; }
    void DoNotCheck() const {}
};

namespace Instances {
namespace fl {
class Object {
    char pad[0x40];
};
}

namespace fl_utils {

class ByteArray : public Instances::fl::Object {
public:
    enum EndianType {
        endianBig = 0,
        endianLittle = 1
    };

    unsigned int Encoding : 3;
    unsigned int Endian : 2;
    unsigned int Position;
    unsigned int Length;

    struct DataStorage {
        unsigned char* Data;
        size_t Size;
        size_t Policy;
        const unsigned char* GetDataPtr() const { return Data; }
        unsigned char* GetDataPtr() { return Data; }
        size_t GetSize() const { return Size; }
    } Data;

    EndianType GetEndian() const { return (EndianType)Endian; }
    static EndianType GetNativeEndian() { return endianLittle; }

    template <typename T>
    void AdjustByteOrder(T& v) const
    {
        if (GetEndian() != GetNativeEndian())
            v = (v >> 8) | (v << 8);
    }

protected:
    void ThrowEOFError();
    CheckResult ReadUTFBytes(Scaleform::GFx::ASString& result, unsigned long length);

    __forceinline CheckResult Read(void* dest, unsigned int buff_size)
    {
        if (Position + buff_size > Data.GetSize())
        {
            ThrowEOFError();
            return false;
        }

        memcpy(dest, Data.GetDataPtr() + Position, buff_size);
        Position += buff_size;

        return true;
    }

    __forceinline unsigned short ReadU16()
    {
        unsigned short v;

        if (!Read(&v, sizeof(v)))
            return v;

        AdjustByteOrder(v);
        return v;
    }

public:
    void readUTF(Scaleform::GFx::ASString& result);
};

void ByteArray::readUTF(Scaleform::GFx::ASString& result)
{
    ReadUTFBytes(result, ReadU16()).DoNotCheck();
}

} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUTF

// @f4 0x1422a5fa0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUTFBytes_AS3_Obj_Utils_All {
void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ReadUTFBytes_Scaleform_GFx_ASString_u_long(void*, void*, void*, int);

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUTFBytes_AS3_Obj_Utils_All(void* apArg1, void* apArg2, int apArg3)
{
    __int64 tmp;
    Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ReadUTFBytes_Scaleform_GFx_ASString_u_long(apArg1, &tmp, apArg2, apArg3);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUTFBytes_AS3_Obj_Utils_All

// @f4 0x1422a5fc0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUnsignedByte {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_utils {

class ByteArray
{
public:
protected:
    void ThrowEOFError();

public:

    void readUnsignedByte(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unk40;
    UInt32 position;
    uint64_t unk48;
    uint8_t* pData;
    uint64_t length;
};

// src: STRING "readUnsignedByte" (method of the ActionScript class flash.utils.ByteArray)
void ByteArray::readUnsignedByte(UInt32& result)
{
    const uint64_t index = position;
    if (index >= length)
    {
        ThrowEOFError();
        return;
    }
    ++position;
    result = pData[index];
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUnsignedByte

// @f4 0x1422a5ff0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUnsignedInt_u_long {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_utils {

class ByteArray {
public:
    void readUnsignedInt(unsigned long& result);

protected:
    void ThrowEOFError();

private:
    enum { EndianMask = 0x18, LittleEndian = 0x08 };

    unsigned char ObjectState[0x40];
    unsigned Flags;
    unsigned Position;
    void* BufferOwner;
    const unsigned char* Data;
    size_t Size;

    bool ReadAtPosition(void* buffer, unsigned width)
    {
        const unsigned position = Position;
        if (position + width > Size) {
            ThrowEOFError();
            return false;
        }
        memcpy(buffer, Data + position, width);
        return true;
    }
};

// src: PC_PDB_2019 0x1422a5ff0
void ByteArray::readUnsignedInt(unsigned long& result)
{
    const unsigned width = sizeof(result);
    if (!ReadAtPosition(&result, width)) {
        return;
    }
    const unsigned flags = Flags;
    Position += width;
    if ((flags & EndianMask) != LittleEndian) {
        const unsigned long data = result;
        result = (((data & 0x00ff0000) | (data >> 16)) >> 8) |
                 (((data & 0x0000ff00) | (data << 16)) << 8);
    }
}

} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUnsignedInt_u_long

// @f4 0x1422a6050
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUnsignedShort {
namespace Scaleform
{
template <typename T>
struct ArrayDefaultPolicy
{
};

template <typename T, int SID = 2, typename Alloc = ArrayDefaultPolicy<T> >
struct ArrayLH_POD
{
    T* Data;
    size_t Size;
    size_t Capacity;

    size_t GetSize() const
    {
        return Size;
    }
};

namespace GFx
{
namespace AS3
{
struct CheckResult
{
    bool Result;

    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};

namespace Instances
{
namespace fl
{
class Object
{
public:
    virtual ~Object() {}

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};
} // namespace fl

namespace fl_utils
{
class ByteArray : public fl::Object
{
public:
    enum EncodingType
    {
        encAMF0 = 0,
        encAMF3 = 3
    };

    enum EndianType
    {
        endianBig = 0,
        endianLittle = 1
    };

    void readUnsignedShort(unsigned long& result);

protected:
    void ThrowEOFError();

    CheckResult Read(void* dest, unsigned long buffSize)
    {
        if (Position + buffSize > Data.GetSize())
        {
            ThrowEOFError();
            return false;
        }
        memcpy(dest, Data.Data + Position, buffSize);
        Position += buffSize;
        return true;
    }

    unsigned short ReadU16()
    {
        unsigned short v;
        if (Read(&v, sizeof(v)))
        {
            if (Endian != endianLittle)
                v = static_cast<unsigned short>((v << 8) | (v >> 8));
        }
        return v;
    }

private:
    unsigned long Encoding : 3;
    unsigned long Endian : 2;
    unsigned long Position;
    unsigned long Length;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy<unsigned char> > Data;
};
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422a6050
void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readUnsignedShort(unsigned long& result)
{
    result = ReadU16();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUnsignedShort

// @f4 0x1422a60b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_repeatCountGet {
struct Record
{
    unsigned char unknown[0x58];
    unsigned value;
};

void Scaleform_GFx_AS3_Instances_fl_utils_Timer_repeatCountGet(const Record* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_repeatCountGet

// @f4 0x1422a60c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_repeatCountSet {
struct Record
{
    unsigned char unknown[0x58];
    unsigned value;
};

void Scaleform_GFx_AS3_Instances_fl_utils_Timer_repeatCountSet(Record* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_repeatCountSet

// @f4 0x1422a60d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_reset {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
    uint8_t pad30[0x2c];
    int m5c; // +0x5c
    uint8_t pad60[0x8];
    Object2* m68; // +0x68
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual int vf8();
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80; // +0x80
};

struct Object4
{
    uint8_t pad0[0x2d0];
    Object5* m2d0; // +0x2d0
};

struct Object5
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void Scaleform_GFx_MovieImpl_ClearIntervalTimer(void*, int);
void Scaleform_RefCountImpl_Release(void*);

int Scaleform_GFx_AS3_Instances_fl_utils_Timer_reset(Object* apArg1)
{
    if (apArg1->m68 != 0)
    {
        unsigned char result = apArg1->m68->vf3();
        if (result != 0)
        {
            void* value2 = apArg1->m28->m80->m2d0->m10;
            int result2 = apArg1->m68->vf8();
            Scaleform_GFx_MovieImpl_ClearIntervalTimer(value2, result2);
        }
    }
    if (apArg1->m68 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m68);
    }
    apArg1->m68 = 0;
    apArg1->m5c = 0;
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_reset

// @f4 0x1422a6140
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_runningGet {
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
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3(void*);
};

struct Object3
{
    unsigned char m0; // +0x0
};


void Scaleform_GFx_AS3_Instances_fl_utils_Timer_runningGet(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m68 != 0)
    {
        if (apArg1->m68->vf3(apArg2) != 0)
        {
            apArg2->m0 = 1;
            return;
        }
    }
    apArg2->m0 = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_runningGet

// @f4 0x1422a6320
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_start {
struct TypeE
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
    virtual void* unk50(uint32_t arg1, uint32_t arg2) = 0;
};

struct TypeC
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct TypeB
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    TypeE* unk30;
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
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2a0;
    void* unk2a8;
    void* unk2b0;
    void* unk2b8;
    void* unk2c0;
    void* unk2c8;
    TypeC* unk2d0;
};

struct TypeA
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
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    TypeB* unk80;
};

struct Child
{
    virtual void unk00() = 0;
    virtual void unk08(void* arg) = 0;
    virtual void unk10() = 0;
    virtual bool unk18() = 0;

    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    uint32_t unk50;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    TypeA* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    uint32_t unk58;
    uint32_t unk5c;
    double unk60;
    Child* unk68;
};

void Scaleform_RefCountImpl_Release(Child* child);
Child* Scaleform_GFx_AS3_IntervalTimer_ctor(void* allocated, Object* object, int64_t converted, uint32_t flags, uint32_t extra);
void Scaleform_GFx_MovieImpl_AddIntervalTimer(void* first, void* second);

void Scaleform_GFx_AS3_Instances_fl_utils_Timer_start(Object* object)
{
    void* captured = object->unk28->unk80->unk2d0->unk10;

    if (object->unk68 != 0) {
        if (object->unk68->unk18())
            return;
        object->unk5c = object->unk68->unk50;
        if (object->unk68 != 0)
            Scaleform_RefCountImpl_Release(object->unk68);
        object->unk68 = 0;
    }

    void* allocated = object->unk28->unk80->unk30->unk50(0x70, 0);

    Child* replacement = 0;
    if (allocated != 0) {
        uint32_t extra = object->unk58;
        int64_t converted = (int64_t)object->unk60;
        uint32_t flags = object->unk5c;
        replacement = Scaleform_GFx_AS3_IntervalTimer_ctor(allocated, object, converted, flags, extra);
    }

    if (object->unk68 != 0)
        Scaleform_RefCountImpl_Release(object->unk68);
    object->unk68 = replacement;
    Scaleform_GFx_MovieImpl_AddIntervalTimer(captured, replacement);
    object->unk68->unk08(captured);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_start

// @f4 0x1422a6400
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_stop {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {
class MovieImpl;

namespace AS3 {
class Value;

class IntervalTimer
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual int vf8();
};

struct Object4
{
    uint8_t pad0[0x2d0];
    struct Object5
    {
        uint8_t pad0[0x10];
        MovieImpl* m10;
    }* m2d0;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* pObject4;
};

namespace Instances {
namespace fl_utils {
class Timer
{
public:
    void stop(const Value& result);
    uint8_t pad0[0x28];
    Object3* m28;
    uint8_t pad30[0x38];
    IntervalTimer* pCoreTimer; // Ptr<IntervalTimer>
};
}
}
}
}
}

void Scaleform_GFx_MovieImpl_ClearIntervalTimer(Scaleform::GFx::MovieImpl*, int);
void Scaleform_RefCountImpl_Release(void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_utils {
// src: PC_PDB_2019 0x1422a6400
void Timer::stop(const Value& result)
{
    if (pCoreTimer != 0)
    {
        if (pCoreTimer->vf3() != 0)
        {
            MovieImpl* movie = m28->pObject4->m2d0->m10;
            Scaleform_GFx_MovieImpl_ClearIntervalTimer(movie, pCoreTimer->vf8());
        }
    }
    if (pCoreTimer != 0)
    {
        Scaleform_RefCountImpl_Release(pCoreTimer);
    }
    pCoreTimer = 0;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_stop

// @f4 0x1422a6540
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_uncompress {
struct internal_state;

// src: zlib stream interface
struct z_stream_s
{
    unsigned char* next_in;
    unsigned int avail_in;
    unsigned long total_in;
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned long total_out;
    char* msg;
    internal_state* state;
    void* (*zalloc)(void*, unsigned int, unsigned int);
    void (*zfree)(void*, void*);
    void* opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
};

extern "C" int inflateInit_2(z_stream_s* stream, const char* version, int streamSize);
extern "C" int inflate(z_stream_s* stream, int flush);
extern "C" int inflateEnd(z_stream_s* stream);

namespace Scaleform
{
struct AllocInfo;

// src: MemoryHeapPT and MemoryHeapMH symbols, with inferred virtual slots
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void AssignToCurrentThread();
    virtual void UnknownHeapOperation7();
    virtual void UnknownHeapOperation8();
    virtual void UnknownHeapOperation9();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void Free(void* memory);
    virtual void* Realloc(void* memory, size_t size);
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 container type and inferred array layout
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, int Stat, class Policy>
struct ArrayLH_POD
{
    T* pData;
    size_t Size;
    Policy SizePolicy;
};

namespace GFx
{
// src: ASStringNode::ReleaseNode symbol and inferred reference count layout
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;

    void ReleaseNode() throw();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

namespace AS3
{
class Value;

// src: VM::Error constructor symbol and inferred message ownership
class VM
{
public:
    enum ErrorID
    {
        kCompressedDataError = 1509
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() throw() { Message->Release(); }

    private:
        ErrorID Id;
        ASStringNode* Message;
    };

    void ThrowError(const Error& error) throw();
};

// src: Traits and Object symbols, with inferred offsets for VM and traits
class Traits
{
public:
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
    VM* pVM;
};

class Object
{
protected:
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    Traits* pTraits;
    uintptr_t unknown30;
    uintptr_t unknown38;
};

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
{
};
}

namespace fl_utils
{
// src: PC_PDB_2019 ByteArray layout and Write symbol
class ByteArray : public fl::Object
{
public:
    void uncompress(Value& result, unsigned int argc, const Value* const argv);

protected:
    void Write(const void* data, unsigned long size);

private:
    enum EncodingType { EncodingNone };
    enum EndianType { BigEndian, LittleEndian };

    EncodingType Encoding : 3;
    EndianType Endian : 2;
    unsigned long Position;
    unsigned long Length;
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Data;
};
}
}
}
}
}

// src: PC_PDB_2019 0x1422a6540
void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::uncompress(
    Value&, unsigned int, const Value* const)
{
    if (Length == 0)
        return;

    const size_t compressedSize = Length;
    unsigned char* compressed = static_cast<unsigned char*>(
        Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, compressedSize, 0));
    memcpy(compressed, Data.pData, compressedSize);

    Length = 0;
    if (Position > Length)
        Position = Length;

    z_stream_s zstream;
    memset(&zstream, 0, sizeof(zstream));
    inflateInit_2(&zstream, "1.2.7", sizeof(zstream));
    zstream.next_in = compressed;
    zstream.avail_in = static_cast<unsigned int>(compressedSize);

    const unsigned long bufferSize = 8192;
    unsigned char* buffer = static_cast<unsigned char*>(
        Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, bufferSize, 0));
    int status;
    do
    {
        zstream.next_out = buffer;
        zstream.avail_out = bufferSize;
        status = inflate(&zstream, 0);
        Write(buffer, bufferSize - zstream.avail_out);
    } while (status == 0);

    Scaleform_Memory_pGlobalHeap->Free(buffer);
    Scaleform_Memory_pGlobalHeap->Free(compressed);
    Position = 0;
    if (status != 1)
    {
        VM& vm = *pTraits->pVM;
        vm.ThrowError(VM::Error(VM::kCompressedDataError, vm));
    }
    inflateEnd(&zstream);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_uncompress

// @f4 0x1422a66c0
#pragma push_macro("F4_BYTE_ARRAY_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeBoolean {
#ifndef F4_BYTE_ARRAY_DECL
#define F4_BYTE_ARRAY_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {
class ByteArray
{
protected:
    void Write(bool);
    void Write(char);
public:
    void WriteValue(bool value) { Write(value); }
    void WriteValue(char value) { Write(value); }
};
}}}}}
#endif

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeBoolean(Scaleform::GFx::AS3::Instances::fl_utils::ByteArray* self, void*, bool value)
{
    self->WriteValue(value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeBoolean
#pragma pop_macro("F4_BYTE_ARRAY_DECL")

// @f4 0x1422a66d0
#pragma push_macro("F4_BYTE_ARRAY_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeByte {
#ifndef F4_BYTE_ARRAY_DECL
#define F4_BYTE_ARRAY_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_utils {
class ByteArray
{
protected:
    void Write(bool);
    void Write(char);
public:
    void WriteValue(bool value) { Write(value); }
    void WriteValue(char value) { Write(value); }
};
}}}}}
#endif

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeByte(Scaleform::GFx::AS3::Instances::fl_utils::ByteArray* self, void*, char value)
{
    self->WriteValue(value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeByte
#pragma pop_macro("F4_BYTE_ARRAY_DECL")

// @f4 0x1422a6770
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeDouble {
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
    uint32_t unk40;
};

double Scaleform_Alg_ByteUtil_SwapOrder_double(double value);
void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Write(Object* obj, double* value, uint32_t size);

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeDouble(Object* obj, int kind, double value)
{
    if ((obj->unk40 & 0x18) != 8)
        value = Scaleform_Alg_ByteUtil_SwapOrder_double(value);
    Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Write(obj, &value, 8);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeDouble

// @f4 0x1422a68f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeFloat {
// src: PC_PDB_2019 0x1422a68f0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    namespace Alg
    {
        namespace ByteUtil
        {
            // the four bytes of an unsigned 32-bit value reversed
            inline unsigned long SwapOrder(unsigned long v)
            {
                return (v >> 24) | ((v & 0x00FF0000) >> 8) | ((v & 0x0000FF00) << 8) | (v << 24);
            }

            // a float, reversed through its 32-bit pattern
            inline float SwapOrder(float p)
            {
                union
                {
                    float p;
                    unsigned long v;
                } u;
                u.p = p;
                u.v = SwapOrder(u.v);
                return u.p;
            }
        }
    }

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (struct template)
    template <class T, int Tag>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (struct template, members Data, Size and Policy)
    template <class T, class Alloc, class PolicyType>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    // src: PDB 1.10.155 (struct template, base, Resize)
    template <class T, class Alloc, class PolicyType>
    struct ArrayData : ArrayDataBase<T, Alloc, PolicyType>
    {
        void Resize(unsigned __int64 newSize);
    };

    // src: PDB 1.10.155 (class template, member Data, GetSize, Resize, the element access)
    template <class ArrayDataType>
    class ArrayBase
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        void Resize(unsigned __int64 newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class T, int Tag, class PolicyType>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Tag>, PolicyType> >
    {
    public:
        unsigned char* GetDataPtr() { return this->Data.Data; }
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            // src: PDB 1.10.155 (class, the object part of an instance; the members after the vtable are one gap)
            class Object
            {
            public:
                virtual ~Object();

                unsigned char unknown008[0x38];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_utils
                {
                    // src: PDB 1.10.155 (class, base, members Encoding, Endian, Position, Length and Data, the
                    // enumerations, Resize, Write, AdjustByteOrder helpers, writeFloat)
                    class ByteArray : public fl::Object
                    {
                    public:
                        enum EncodingType { encAMF0 = 0, encAMF3 = 3 };
                        enum EndianType { endianBig = 0, endianLittle = 1 };

                        void writeFloat(const Value& result, double value);

                    protected:
                        void Resize(unsigned long size);
                        void Write(const void* src, unsigned long buff_size);

                        static EndianType GetNativeEndian() { return endianLittle; }
                        EndianType GetEndian() const { return Endian; }

                        EncodingType Encoding : 3;
                        EndianType Endian : 2;
                        unsigned long Position;
                        unsigned long Length;
                        ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Data;
                    };

                    // Growing the data zero-fills the new bytes; the length follows and the position never passes it
                    inline void ByteArray::Resize(unsigned long size)
                    {
                        const unsigned __int64 oldSize = Data.GetSize();

                        if (size > oldSize)
                        {
                            Data.Resize(size);
                            memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                        }

                        Length = size;

                        if (Position > Length)
                            Position = Length;
                    }

                    inline void ByteArray::Write(const void* src, unsigned long buff_size)
                    {
                        const unsigned long size = Position + buff_size;
                        if (size >= Data.GetSize())
                            Resize(Position + buff_size);
                        else if (size >= Length)
                            Length = size;

                        memcpy(Data.GetDataPtr() + Position, src, buff_size);
                        Position += buff_size;
                    }

                    // src: PC_PDB_2019 0x1422a68f0 (function name, parameter names)
                    // written after the Scaleform GFx 4.3 source
                    void ByteArray::writeFloat(const Value& result, double value)
                    {
                        float v = static_cast<float>(value);
                        if (GetEndian() != GetNativeEndian())
                            v = Alg::ByteUtil::SwapOrder(v);
                        Write(&v, sizeof(v));
                    }
                }
            }
        }
    }

    // the array data's out-of-line Resize (its own kept copy is a separate function)
    template <>
    void ArrayData<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy>::Resize(unsigned __int64 newSize);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeFloat

// @f4 0x1422a69d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeInt {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

namespace Instances { namespace fl { class Object { public: virtual ~Object(); char pad[0x38]; }; } }

namespace Instances { namespace fl_utils {

class ByteArray : public fl::Object
{
public:
    void writeInt(const Value& result, long value);

protected:
    void Write(const void* data, unsigned long size);

public:
    unsigned Encoding : 3;
    unsigned Endian : 2;
    unsigned long Position;
    unsigned long Length;
};

// src: PC_PDB_2019 0x1422a69d0
void ByteArray::writeInt(const Value& result, long value)
{
    if (Endian != 1)
        value = (long)((((value & 0xFF0000) | ((unsigned long)value >> 16)) >> 8) | (((value & 0xFF00) | ((unsigned long)value << 16)) << 8));
    Write(&value, 4);
}

} }
} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeInt

// @f4 0x1422a6a30
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeMultiByte {
extern const char* const Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_UTF8_Names[];
extern const char* const Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_UTF16_Names[];

namespace Scaleform {
class WStringBuffer {
public:
    WStringBuffer() : pData(0), Size(0), BufferSize(0), Flags(0) {}
    ~WStringBuffer() throw();
    void SetString(const char* pstr, size_t length) throw();
    wchar_t* pData;
    size_t Size;
    size_t BufferSize;
    size_t Flags;
};

namespace GFx {

class ASStringNode {
public:
    const char* pData;
    char pad[0x10];
    unsigned long RefCount;
    char pad2[4];
    unsigned long Size;
    void ReleaseNode() throw();
    void Release() throw() { if (--RefCount == 0) ReleaseNode(); }
};

class ASConstString {
public:
    ASStringNode* pNode;
};
class ASString : public ASConstString {
};

namespace AS3 {

class Value {
public:
    unsigned long Flags;
    unsigned long pad;
    void* Bonus;
    void* pValue;
    void* pad2;
};

class VM {
public:
    enum ErrorID { eNotInitializedError = 0x5e4 };
    class Error {
    public:
        int ID;
        ASStringNode* Msg;
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { Msg->Release(); }
    };
    void ThrowUninitializedError(const Error& e) throw();
};

namespace Instances {
namespace fl {
class Object {
public:
    char pad[0x40];
};
}
namespace fl_utils {

class ByteArray : public fl::Object {
public:
    void writeMultiByte(const Value& result, const ASString& value, const ASString& charSet) throw();
protected:
    void Write(const void* pData, unsigned long size) throw();
public:
    char pad2[0x68 - 0x40];
};

}
}
}
}
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422a6a30
void Instances::fl_utils::ByteArray::writeMultiByte(const Value& result, const ASString& value, const ASString& charSet) throw()
{
    for (unsigned int i = 0; Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_UTF8_Names[i]; ++i) {
        if (strcmp(charSet.pNode->pData, Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_UTF8_Names[i]) == 0) {
            ASStringNode* n = value.pNode;
            Write(n->pData, n->Size);
            return;
        }
    }
    for (unsigned int i = 0; Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_UTF16_Names[i]; ++i) {
        if (strcmp(charSet.pNode->pData, Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_UTF16_Names[i]) == 0) {
            WStringBuffer wbuff;
            ASStringNode* n = value.pNode;
            wbuff.SetString(n->pData, n->Size);
            if (wbuff.Size <= 0xffffffffUL)
                Write(wbuff.pData, (unsigned long)wbuff.Size);
            return;
        }
    }
    VM* vm = *(VM**)(*(char**)((char*)this + 0x28) + 0x80);
    vm->ThrowUninitializedError(VM::Error(VM::eNotInitializedError, *vm));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeMultiByte

// @f4 0x1422a6c10
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeShort {
// src: PC_PDB_2019 0x1422a6c10 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    namespace Alg
    {
        namespace ByteUtil
        {
            // the two bytes of a signed 16-bit value exchanged
            inline short SwapOrder(short v)
            {
                return static_cast<short>((static_cast<unsigned short>(v) >> 8) | (v << 8));
            }
        }
    }

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (struct template)
    template <class T, int Tag>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (struct template, members Data, Size and Policy)
    template <class T, class Alloc, class PolicyType>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    // src: PDB 1.10.155 (struct template, base, Resize)
    template <class T, class Alloc, class PolicyType>
    struct ArrayData : ArrayDataBase<T, Alloc, PolicyType>
    {
        void Resize(unsigned __int64 newSize);
    };

    // src: PDB 1.10.155 (class template, member Data, GetSize, Resize, the element access)
    template <class ArrayDataType>
    class ArrayBase
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        void Resize(unsigned __int64 newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class T, int Tag, class PolicyType>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Tag>, PolicyType> >
    {
    public:
        unsigned char* GetDataPtr() { return this->Data.Data; }
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            // src: PDB 1.10.155 (class, the object part of an instance; the members after the vtable are one gap)
            class Object
            {
            public:
                virtual ~Object();

                unsigned char unknown008[0x38];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_utils
                {
                    // src: PDB 1.10.155 (class, base, members Encoding, Endian, Position, Length and Data, the
                    // enumerations, Resize, Write, AdjustByteOrder helpers, writeShort)
                    class ByteArray : public fl::Object
                    {
                    public:
                        enum EncodingType { encAMF0 = 0, encAMF3 = 3 };
                        enum EndianType { endianBig = 0, endianLittle = 1 };

                        void writeShort(const Value& result, long value);

                    protected:
                        void Resize(unsigned long size);
                        void Write(const void* src, unsigned long buff_size);

                        static EndianType GetNativeEndian() { return endianLittle; }
                        EndianType GetEndian() const { return Endian; }

                        EncodingType Encoding : 3;
                        EndianType Endian : 2;
                        unsigned long Position;
                        unsigned long Length;
                        ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Data;
                    };

                    // Growing the data zero-fills the new bytes; the length follows and the position never passes it
                    inline void ByteArray::Resize(unsigned long size)
                    {
                        const unsigned __int64 oldSize = Data.GetSize();

                        if (size > oldSize)
                        {
                            Data.Resize(size);
                            memset(Data.GetDataPtr() + oldSize, 0, size - oldSize);
                        }

                        Length = size;

                        if (Position > Length)
                            Position = Length;
                    }

                    inline void ByteArray::Write(const void* src, unsigned long buff_size)
                    {
                        const unsigned long size = Position + buff_size;
                        if (size >= Data.GetSize())
                            Resize(Position + buff_size);
                        else if (size >= Length)
                            Length = size;

                        memcpy(Data.GetDataPtr() + Position, src, buff_size);
                        Position += buff_size;
                    }

                    // src: PC_PDB_2019 0x1422a6c10 (function name, parameter names)
                    // written after the Scaleform GFx 4.3 source
                    void ByteArray::writeShort(const Value& result, long value)
                    {
                        short v = static_cast<short>(value);
                        if (GetEndian() != GetNativeEndian())
                            v = Alg::ByteUtil::SwapOrder(v);
                        Write(&v, sizeof(v));
                    }
                }
            }
        }
    }

    // the array data's out-of-line Resize (its own kept copy is a separate function)
    template <>
    void ArrayData<unsigned char, AllocatorLH_POD<unsigned char, 2>, ArrayDefaultPolicy>::Resize(unsigned __int64 newSize);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeShort

// @f4 0x1422a6cc0
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeUTF {
namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    const char* pData;       // 0x00
    char pad08[0x10];
    unsigned int RefCount;   // 0x18
    char pad1c[4];
    unsigned int Size;       // 0x20
};

class ASString
{
public:
    ASStringNode* pNode;
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eOutOfRangeError = 0x3e9 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        int ID;
        ASStringNode* Message;   // 0x08
    };

    void ThrowSecurityError(const Error& err) throw();
};

class Value
{
public:
    unsigned long Flags;
};

struct Traits
{
    char pad00[0x80];
    VM* pVM;                // 0x80
};

namespace Instances {

namespace fl_utils {

class ByteArray
{
public:
    void writeUTF(const Value& result, const ASString& value);
protected:
    void Write(const void* data, unsigned long size) throw();
public:

    void* vptr;
    char pad08[0x20];
    Traits* pTraits;                // 0x28
    char pad30[0x10];
    unsigned long Encoding : 3;     // 0x40
    unsigned long Endian : 2;
};

// src: PC_PDB_2019 0x1422a6cc0
void ByteArray::writeUTF(const Value& result, const ASString& value)
{
    if (value.pNode->Size > 0xffff)
    {
        VM& vm = *pTraits->pVM;
        vm.ThrowSecurityError(VM::Error(VM::eOutOfRangeError, vm));
        return;
    }
    unsigned short length = (unsigned short)value.pNode->Size;
    unsigned short swapped = length;
    if (Endian != 1)
        swapped = (unsigned short)((length << 8) | (length >> 8));
    Write(&swapped, 2);
    Write(value.pNode->pData, length);
}

}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeUTF

// @f4 0x1422a6e40
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeUnsignedInt_Scaleform_GFx_AS3_Value_u_long {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
namespace Instances { namespace fl_utils {
class ByteArray {
public:
    enum EncodingType { encodingDefault };
    enum EndianType { endianBig = 0, endianLittle = 1 };
    static uint32_t SwapOrder(uint32_t v) { return (v >> 24) | ((v & 0x00ff0000) >> 8) | ((v & 0x0000ff00) << 8) | (v << 24); }
    void writeUnsignedInt(const Value& result, unsigned long value);
protected:
    void Write(const void* src, unsigned long size);
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    unsigned Encoding : 3;   // 40
    unsigned Endian : 2;
};
}}
}}}

using namespace Scaleform::GFx::AS3::Instances::fl_utils;

// src: PC_PDB_2019 0x1422a6e40
void ByteArray::writeUnsignedInt(const Scaleform::GFx::AS3::Value&, unsigned long value) {
    if (Endian != endianLittle)
        value = SwapOrder(value);
    Write(&value, 4);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeUnsignedInt_Scaleform_GFx_AS3_Value_u_long

// @f4 0x142b21390
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_Utils_All {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_Utils_All()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_Utils_All

// @f4 0x142b213d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_defaultObjectEncodingGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_464)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_464 = &Handler::Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_defaultObjectEncodingGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All

// @f4 0x142b21400
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_2 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_endianGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_445)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_445 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_endianGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_2

// @f4 0x142b21430
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_3 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_lengthGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_446)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_446 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_lengthGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_3

// @f4 0x142b21460
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_4 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_objectEncodingGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_447)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_447 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_objectEncodingGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_4

// @f4 0x142b21490
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_5 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_positionGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_448)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_5()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_448 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_positionGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_5

// @f4 0x142b214c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_6 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_clear();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_449)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_6()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_449 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_clear;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_6

// @f4 0x142b214f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_7 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_bytesAvailableGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_444)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_7()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_444 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_bytesAvailableGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_7

// @f4 0x142b21520
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_8 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readDouble();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_454)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_8()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_454 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readDouble;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_8

// @f4 0x142b21550
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_9 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readFloat();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_455)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_9()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_455 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readFloat;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_9

// @f4 0x142b21580
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_10 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readInt();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_456)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_10()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_456 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readInt;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_10

// @f4 0x142b215b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_11 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readObject();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_457)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_11()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_457 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readObject;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_11

// @f4 0x142b215e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_12 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readShort();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_458)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_12()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_458 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readShort;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_12

// @f4 0x142b21610
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_13 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUnsignedByte();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_459)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_13()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_459 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUnsignedByte;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_13

// @f4 0x142b21640
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_14 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUnsignedInt_u_long();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_460)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_14()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_460 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUnsignedInt_u_long;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_14

// @f4 0x142b21670
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_15 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUnsignedShort();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_461)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_15()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_461 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUnsignedShort;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_15

// @f4 0x142b216a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_16 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUTF();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_462)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_16()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_462 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUTF;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_16

// @f4 0x142b216d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_17 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_toString();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_463)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_17()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_463 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_17

// @f4 0x142b21700
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_18 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_deflate();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_450)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_18()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_450 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_deflate;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_18

// @f4 0x142b21730
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_19 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_inflate();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_451)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_19()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_451 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_inflate;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_19

// @f4 0x142b21760
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_20 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readBoolean();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_452)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_20()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_452 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readBoolean;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_20

// @f4 0x142b21790
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_21 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readByte();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_453)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_21()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_453 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readByte;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_21

// @f4 0x142b217c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_22 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_Timer_delayGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_466)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_22()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_466 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_Timer_delayGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_22

// @f4 0x142b217f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_23 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_Timer_repeatCountGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_467)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_23()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_467 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_Timer_repeatCountGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_23

// @f4 0x142b21820
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_24 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_Timer_runningGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_468)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_24()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_468 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_Timer_runningGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_24

// @f4 0x142b21850
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_25 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_Timer_reset();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_469)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_25()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_469 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_Timer_reset;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_25

// @f4 0x142b21880
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_26 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_Timer_start();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_470)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_26()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_470 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_Timer_start;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_26

// @f4 0x142b218b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_27 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_Timer_stop();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_471)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_27()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_471 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_Timer_stop;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_27

// @f4 0x142b218e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_28 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_Timer_currentCountGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_465)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_28()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_465 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_Timer_currentCountGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Utils_All_28

// @f4 0x142b21910
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_readFile();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_305)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_305 = &Handler::Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_readFile;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All

// @f4 0x142b21940
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_2 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_defaultObjectEncodingSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_304)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_2()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_304 = &Handler::Scaleform_GFx_AS3_Classes_fl_utils_ByteArray_defaultObjectEncodingSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_2

// @f4 0x142b21970
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_3 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_endianSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_288)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_3()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_288 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_endianSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_3

// @f4 0x142b219a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_4 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_lengthSet_Scaleform_GFx_AS3_Value_u_long();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_289)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_4()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_289 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_lengthSet_Scaleform_GFx_AS3_Value_u_long;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_4

// @f4 0x142b219d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_5 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_objectEncodingSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_290)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_5()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_290 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_objectEncodingSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_5

// @f4 0x142b21a00
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_6 {
struct FirstBase {
};

struct SecondBase {
};

// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_positionSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_291)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_6()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_291 = &Handler::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_positionSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_6

// @f4 0x142b21a30
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_7 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUTFBytes_AS3_Obj_Utils_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_292)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_7()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_292 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUTFBytes_AS3_Obj_Utils_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_7

// @f4 0x142b21a60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_8 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeBoolean();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_293)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_8()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_293 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeBoolean;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_8

// @f4 0x142b21a90
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_9 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeByte();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_294)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_9()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_294 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeByte;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_9

// @f4 0x142b21ac0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_10 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeDouble();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_295)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_10()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_295 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeDouble;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_10

// @f4 0x142b21af0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_11 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeFloat();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_296)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_11()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_296 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeFloat;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_11

// @f4 0x142b21b20
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_12 {
struct MovieTextField;
struct MovieValue;

typedef void (*SetTextColor)(MovieTextField*, MovieValue*, uint32_t);

struct __declspec(align(8)) CallbackState
{
    uint32_t index;
};

struct TextColorBinding
{
    SetTextColor setter;
    CallbackState state;
};

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeInt(MovieTextField* field, MovieValue* receiver, uint32_t color);
extern TextColorBinding Scaleform_GFx_AS3_ThunkFunc1_Method_297;

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_12()
{
    TextColorBinding binding;
    binding.state.index = 0;
    binding.setter = Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeInt;
    Scaleform_GFx_AS3_ThunkFunc1_Method_297 = binding;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_12

// @f4 0x142b21b50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_13 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeObject();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_298)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_13()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_298 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeObject;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_13

// @f4 0x142b21b80
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_14 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeShort();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_299)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_14()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_299 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeShort;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_14

// @f4 0x142b21bb0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_15 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeUnsignedInt_Scaleform_GFx_AS3_Value_u_long();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_300)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_15()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_300 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeUnsignedInt_Scaleform_GFx_AS3_Value_u_long;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_15

// @f4 0x142b21be0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_16 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeUTF();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_301)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_16()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_301 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeUTF;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_16

// @f4 0x142b21c10
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_17 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeUTFBytes();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_302)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_17()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_302 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeUTFBytes;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_17

// @f4 0x142b21c40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_18 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeFile();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_303)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_18()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_303 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeFile;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_18

// @f4 0x142b21c70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_19 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxydeleteProperty();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_306)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_19()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_306 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxydeleteProperty;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_19

// @f4 0x142b21ca0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_20 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxygetDescendants();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_307)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_20()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_307 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxygetDescendants;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_20

// @f4 0x142b21cd0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_21 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxygetProperty();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_308)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_21()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_308 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxygetProperty;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_21

// @f4 0x142b21d00
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_22 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxyhasProperty();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_309)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_22()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_309 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxyhasProperty;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_22

// @f4 0x142b21d30
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_23 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxyisAttribute();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_310)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_23()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_310 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxyisAttribute;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_23

// @f4 0x142b21d60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_24 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxynextName();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_311)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_24()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_311 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxynextName;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_24

// @f4 0x142b21d90
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_25 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxynextNameIndex();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_312)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_25()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_312 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxynextNameIndex;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_25

// @f4 0x142b21dc0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_26 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxynextValue();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_313)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_26()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_313 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxynextValue;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_26

// @f4 0x142b21df0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_27 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_utils_Timer_delaySet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_314)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_27()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_314 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_utils_Timer_delaySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_27

// @f4 0x142b21e20
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_28 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_utils_Timer_repeatCountSet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_315)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_28()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_315 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_utils_Timer_repeatCountSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Utils_All_28

// @f4 0x142b21e50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Utils_All {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_compress();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_111)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Utils_All()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_111 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_compress;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Utils_All

// @f4 0x142b21e80
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Utils_All_2 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readMultiByte();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_112)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Utils_All_2()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_112 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readMultiByte;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Utils_All_2

// @f4 0x142b21eb0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Utils_All_3 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_uncompress();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_113)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Utils_All_3()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_113 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_uncompress;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Utils_All_3

// @f4 0x142b21ee0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Utils_All_4 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeMultiByte();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_114)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Utils_All_4()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_114 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeMultiByte;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Utils_All_4

// @f4 0x142b21f10
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Utils_All_5 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxysetProperty();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_116)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Utils_All_5()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_116 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxysetProperty;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Utils_All_5

// @f4 0x142b21f40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Utils_All_6 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxycallProperty();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_115)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Utils_All_6()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_115 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_Proxy_flash_proxycallProperty;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Utils_All_6

// @f4 0x142b21f70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Utils_All {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeBytes();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc3_Method_15)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Utils_All()
{
    Scaleform_GFx_AS3_ThunkFunc3_Method_15 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeBytes;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Utils_All

// @f4 0x142b21fa0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Utils_All_2 {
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
    void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readBytes();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc3_Method_14)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Utils_All_2()
{
    Scaleform_GFx_AS3_ThunkFunc3_Method_14 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readBytes;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Utils_All_2

// @f4 0x142b21fd0
namespace ns_init_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti {
extern void* Scaleform_GFx_AS3_NS_flash_proxy;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_0_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_1_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_2_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_3_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_4_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_5_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_6_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_7_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_8_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_9_NamespaceName;

void* init_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_0_NamespaceName = Scaleform_GFx_AS3_NS_flash_proxy;
    Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_1_NamespaceName = Scaleform_GFx_AS3_NS_flash_proxy;
    Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_2_NamespaceName = Scaleform_GFx_AS3_NS_flash_proxy;
    Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_3_NamespaceName = Scaleform_GFx_AS3_NS_flash_proxy;
    Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_4_NamespaceName = Scaleform_GFx_AS3_NS_flash_proxy;
    Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_5_NamespaceName = Scaleform_GFx_AS3_NS_flash_proxy;
    Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_6_NamespaceName = Scaleform_GFx_AS3_NS_flash_proxy;
    Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_7_NamespaceName = Scaleform_GFx_AS3_NS_flash_proxy;
    Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_8_NamespaceName = Scaleform_GFx_AS3_NS_flash_proxy;
    Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti_9_NamespaceName = Scaleform_GFx_AS3_NS_flash_proxy;
    return Scaleform_GFx_AS3_NS_flash_proxy;
}
}   // namespace ns_init_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Proxy_ti
