// Functions of Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1423b8cf0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_5 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_5_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_5)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_5(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_5(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_5_at_8 + base, request.target, request.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_5

// @f4 0x1423b8d80
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_6 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_6;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_6)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_6

// @f4 0x1423b8df0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_7 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_7_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_7)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_7(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_7(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_7_at_8 + base, request.target, request.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_7

// @f4 0x1423b8e80
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_media_SoundMixerCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class SoundMixer
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundMixer(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_vftable;
    }
    static Pickable<SoundMixer> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class SoundMixer;
}}

namespace Classes { namespace fl_media {
class SoundMixer
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundMixer(ClassTraits::fl_media::SoundMixer& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_vftable;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f05a90 (TypeInfo "SoundMixer", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::SoundMixer> ClassTraits::fl_media::SoundMixer::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SoundMixer> ctr(new (mh) SoundMixer(vm, Scaleform_GFx_AS3_fl_media_SoundMixerCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_media::SoundMixer> itr(static_cast<InstanceTraits::fl_media::SoundMixer*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_media_SoundMixerCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_media::SoundMixer> cl(new (mh) Classes::fl_media::SoundMixer(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_MakeClassTraits

// @f4 0x1423b8f70
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_8 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_8;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_8)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_8

// @f4 0x1423b8fe0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_9 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_9_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_9)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_9(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_9(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_9_at_8 + base, request.target, request.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_9

// @f4 0x1423b9070
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_media_SoundTransformCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class SoundTransform
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundTransform(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_vftable;
    }
    static Pickable<SoundTransform> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class SoundTransform
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundTransform(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_vftable;
    }
};
}}

namespace Classes { namespace fl_media {
class SoundTransform;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f068f0 (TypeInfo "SoundTransform", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::SoundTransform> ClassTraits::fl_media::SoundTransform::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SoundTransform> ctr(new (mh) SoundTransform(vm, Scaleform_GFx_AS3_fl_media_SoundTransformCI));
    Pickable<InstanceTraits::fl_media::SoundTransform> itr(new (mh) InstanceTraits::fl_media::SoundTransform(vm, Scaleform_GFx_AS3_fl_media_SoundTransformCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_MakeClassTraits

// @f4 0x1423b9150
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_10 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_10;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_10)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_10

// @f4 0x1423b91c0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_11 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_11_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_11)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_11(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_11(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_11_at_8 + base, request.target, request.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_11

// @f4 0x1423b9250
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_ulong {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_ulong_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_ulong)(long long, unsigned int*);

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
void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_0(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_ulong(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_ulong_at_8) + source->offset, &lookup.code);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_ulong

// @f4 0x1423b92c0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_1 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_1_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_1)(long long, unsigned int*);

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
void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_1(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_1(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_1_at_8) + source->offset, &lookup.code);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_1

// @f4 0x1423b9330
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ID3Info {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_ID3Info;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_ID3Info_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_ID3Info(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_ID3Info(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_ID3Info_at_8, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ID3Info

// @f4 0x1423b93e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_media_SoundChannelCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class SoundChannel
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundChannel(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_vftable;
    }
    static Pickable<SoundChannel> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class SoundChannel
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SoundChannel(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_vftable;
    }
};
}}

namespace Classes { namespace fl_media {
class SoundChannel;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f05e30 (TypeInfo "SoundChannel", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::SoundChannel> ClassTraits::fl_media::SoundChannel::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SoundChannel> ctr(new (mh) SoundChannel(vm, Scaleform_GFx_AS3_fl_media_SoundChannelCI));
    Pickable<InstanceTraits::fl_media::SoundChannel> itr(new (mh) InstanceTraits::fl_media::SoundChannel(vm, Scaleform_GFx_AS3_fl_media_SoundChannelCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_MakeClassTraits

// @f4 0x1423b94c0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_3 {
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

extern void (NativeTarget::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_3)(bool& result);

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

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_3(void* self, CallState* state, CallArgs* args, ResultSlot* out)
{
    CallContext context = { state, out, false };
    (args->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_3)(context.result);
    if (!context.state->failed)
    {
        ResultSlot* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_3

// @f4 0x1423b9530
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_4 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_4;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_4)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_4

// @f4 0x1423b95a0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_5 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_5)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_5_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(void* target, void* slot);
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

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_5(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_5(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_5_at_8, &frame.ref);
    if (!frame.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_5

// @f4 0x1423b9610
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_6 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_6_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_6)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_6(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_6(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_6_at_8, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_Sound_6

// @f4 0x1423b9630
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_media {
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

void Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_media(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_fl_media_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_media)(uint8_t*, uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_ThunkFunc2_Func_fl_media(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_media(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    Scaleform_GFx_AS3_ThunkFunc2_Method_fl_media(data + Scaleform_GFx_AS3_ThunkFunc2_Method_fl_media_at_8, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_media

// @f4 0x1423b97f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_media_SoundCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class Sound
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Sound(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_vftable;
    }
    static Pickable<Sound> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class Sound
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Sound(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_vftable;
    }
};
}}

namespace Classes { namespace fl_media {
class Sound;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f05fb0 (TypeInfo "Sound", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::Sound> ClassTraits::fl_media::Sound::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Sound> ctr(new (mh) Sound(vm, Scaleform_GFx_AS3_fl_media_SoundCI));
    Pickable<InstanceTraits::fl_media::Sound> itr(new (mh) InstanceTraits::fl_media::Sound(vm, Scaleform_GFx_AS3_fl_media_SoundCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_MakeClassTraits

// @f4 0x1423b98d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_MakeClassTraits {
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
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_media_CameraCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_media_Camera_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class Camera
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Camera(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_vftable;
    }
    static Pickable<Camera> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class Camera;
}}

namespace Classes { namespace fl_media {
class Camera
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Camera(ClassTraits::fl_media::Camera& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_media_Camera_vftable;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f06708 (TypeInfo "Camera", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::Camera> ClassTraits::fl_media::Camera::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Camera> ctr(new (mh) Camera(vm, Scaleform_GFx_AS3_fl_media_CameraCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_media::Camera> itr(static_cast<InstanceTraits::fl_media::Camera*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_media_CameraCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_media::Camera> cl(new (mh) Classes::fl_media::Camera(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_MakeClassTraits

// @f4 0x1423b99c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_media_ID3InfoCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class ID3Info
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ID3Info(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_vftable;
    }
    static Pickable<ID3Info> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class ID3Info
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ID3Info(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_vftable;
    }
};
}}

namespace Classes { namespace fl_media {
class ID3Info;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f06600 (TypeInfo "ID3Info", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::ID3Info> ClassTraits::fl_media::ID3Info::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ID3Info> ctr(new (mh) ID3Info(vm, Scaleform_GFx_AS3_fl_media_ID3InfoCI));
    Pickable<InstanceTraits::fl_media::ID3Info> itr(new (mh) InstanceTraits::fl_media::ID3Info(vm, Scaleform_GFx_AS3_fl_media_ID3InfoCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_MakeClassTraits

// @f4 0x1423b9aa0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundChannel_0 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_0;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_0)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundChannel_0

// @f4 0x1423b9b10
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundChannel_1 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_1;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_1)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundChannel_1

// @f4 0x1423b9b80
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundChannel_2 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_2;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_2)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundChannel_2

// @f4 0x1423b9bf0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_SoundChannel_SoundTransform {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_SoundChannel_SoundTransform;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_SoundChannel_SoundTransform_at_8;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_SoundTransform(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_SoundChannel_SoundTransform(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_SoundChannel_SoundTransform_at_8, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_SoundChannel_SoundTransform

// @f4 0x1423b9ca0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_MakeClassTraits {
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

extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_vftable[];
extern const ObjectDefinition Scaleform_GFx_AS3_fl_media_SoundLoaderContextCI;

void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(MovieRoot*, MovieLoadContext*, const ObjectDefinition*);
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(MovieChild*, MovieLoadContext*, const ObjectDefinition*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(MovieRoot*, MovieChild*);
void Scaleform_GFx_AS3_Class_ctor(MovieWrapper*, MovieRoot*);

struct MovieInstance
{
    MovieRoot* root;

    MovieInstance* Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_MakeClassTraits(MovieLoadContext* context);
};

MovieInstance* MovieInstance::Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_MakeClassTraits(MovieLoadContext* context)
{
    MovieHeap* heap = context->heap;
    MovieRoot* newRoot = static_cast<MovieRoot*>(heap->Allocate(0xd0));
    if (newRoot)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(newRoot, context, &Scaleform_GFx_AS3_fl_media_SoundLoaderContextCI);
        newRoot->dispatch = Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_vftable;
    }
    else
        newRoot = nullptr;
    const HeapDispatch* dispatch = heap->dispatch;
    root = newRoot;
    MovieChild* child = static_cast<MovieChild*>(dispatch->allocate(heap, 0xf0, nullptr));
    if (child)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(child, context, &Scaleform_GFx_AS3_fl_media_SoundLoaderContextCI);
        child->dispatch = Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_vftable;
    }
    else
        child = nullptr;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(root, child);

    MovieWrapper* wrapper = static_cast<MovieWrapper*>(heap->Allocate(0x50));
    if (wrapper)
        Scaleform_GFx_AS3_Class_ctor(wrapper, root);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_MakeClassTraits

// @f4 0x1423b9e30
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundChannel_5 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_5_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_5)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundChannel(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_5(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_5_at_8, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundChannel_5

// @f4 0x1423b9e50
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_MakeClassTraits {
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
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_media_MicrophoneCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_media_Microphone_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_media {
class Microphone
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Microphone(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_vftable;
    }
    static Pickable<Microphone> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_media {
class Microphone;
}}

namespace Classes { namespace fl_media {
class Microphone
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Microphone(ClassTraits::fl_media::Microphone& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_media_Microphone_vftable;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f06890 (TypeInfo "Microphone", package "flash.media"; its factory slot is this function)
Pickable<ClassTraits::fl_media::Microphone> ClassTraits::fl_media::Microphone::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Microphone> ctr(new (mh) Microphone(vm, Scaleform_GFx_AS3_fl_media_MicrophoneCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_media::Microphone> itr(static_cast<InstanceTraits::fl_media::Microphone*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_media_MicrophoneCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_media::Microphone> cl(new (mh) Classes::fl_media::Microphone(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_MakeClassTraits

// @f4 0x1423b9f40
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_0 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_0;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_0)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_0

// @f4 0x1423b9fb0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_1 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_1_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_1)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_1(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_1(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_1_at_8 + base, request.target, request.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_1

// @f4 0x1423ba040
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_2 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_2;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_2)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_2

// @f4 0x1423ba0b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_3 {
// Unknown purpose: computes a value, passes it through an optional list of modifiers, then hands it to a
// handler stored as a global pointer to member unless the owner's flag at +0xa8 is set.
class __multiple_inheritance Target;
struct Owner;

struct Holder {
    void* unk00;
    void* unk08;
    Target* target;
};

typedef void (Target::*Handler)(void* arg, double value);

extern Handler Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_3;

double Scaleform_GFx_NumberUtil_NaN(void* context, Owner* owner, Holder* holder, void* arg);
void Scaleform_GFx_AS3_Value_Convert2Number(void* modifiers, uint32_t* count, double* value);

struct Params {
    Owner* owner;
    void* arg;
    double value;
};

void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_3(void* context, Owner* owner, Holder* holder, void* arg, uint32_t count, void* modifiers)
{
    Target* target = holder->target;
    Params params;
    params.value = Scaleform_GFx_NumberUtil_NaN(context, owner, holder, arg);
    params.owner = owner;
    params.arg = arg;
    if (count > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(modifiers, &count, &params.value);
    }
    bool disabled = *((bool*)owner + 0xa8);
    if (!disabled) {
        (target->*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_3)(params.arg, params.value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_media_SoundTransform_3

// @f4 0x1423ba140
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_4 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_4;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_4)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_media_SoundTransform_4

// @f4 0x1423ba1b0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_ID3Info {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_ID3Info(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_ID3Info

// @f4 0x1423ba1d0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Sound {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_Sound(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Sound

// @f4 0x1423ba1f0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_SoundChannel {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_SoundChannel(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_SoundChannel

// @f4 0x1423ba210
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_SoundLoaderContext {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_SoundLoaderContext(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_SoundLoaderContext

// @f4 0x1423ba230
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_SoundTransform {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_SoundTransform(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_SoundTransform

// @f4 0x1423ba260
namespace ns_Scaleform_GFx_AS3_Convert_SoundLoaderContext {
// Looks up a named member into a temporary value, copies its payload out and releases the temporary.

extern char Scaleform_GFx_AS3_fl_media_SoundLoaderContextTI[];

void Scaleform_GFx_AS3_Impl_CoerceInternal(void* a_owner, const char* a_name, void* a_value, void* a_extra);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void* a_value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void* a_value);

void Scaleform_GFx_AS3_Convert_fl_media(void* a_owner, unsigned __int64* a_out, void* a_extra)
{
    struct TempValue
    {
        unsigned int     type;
        unsigned __int64 objectInterface;
        unsigned __int64 data;
    };
    TempValue value;
    value.type = 0;
    value.objectInterface = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(a_owner, Scaleform_GFx_AS3_fl_media_SoundLoaderContextTI, &value, a_extra);
    *a_out = value.data;
    if (((int)value.type & 0x1F) > 9) {
        if ((unsigned char)(value.type >> 9) & 1) Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value); else Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Convert_SoundLoaderContext

// @f4 0x1423ba2c0
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_ID3Info {
// Releases a reference to an engine object.  src: reasoned name
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* object);

// Stores the object in a pending-reference record.  src: reasoned name
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* record, void* object);

// A reference-counted object: its count shares a word with flag bits at 0x20.
// src: reasoned name
struct RefObject {
    uint8_t pad00[0x20];
    uint32_t refCount;  // 0x20
};

// The slot holding the referenced object; the low bit may carry a tag.
// src: reasoned name
struct RefSlot {
    void* value;  // 0x00
};

// Bumps the object's count, hands it to the record and then drops the
// temporary reference again.  src: reasoned name
void RefSlot_Reset(void* record, RefSlot* slot)
{
    void* object = slot->value;
    if (object != NULL) {
        RefObject* ref = (RefObject*)object;
        ref->refCount = (ref->refCount + 1) & 0x8fbfffff;
    }

    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(record, object);

    if (object != NULL && ((uintptr_t)object & 1) == 0) {
        RefObject* ref = (RefObject*)object;
        uint32_t count = ref->refCount;
        if ((count & 0x3fffff) != 0) {
            ref->refCount = count - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_ID3Info

// @f4 0x1423ba3f0
namespace ns_Scaleform_GFx_AS3_Value_Pick_ID3Info {
// Scaleform_GFx_AS3_Value_Pick_ID3Info: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_ID3Info(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_ID3Info

// @f4 0x1423ba400
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_media_Sound {
// Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_media_Sound: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_media_Sound(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_media_Sound

// @f4 0x1423ba410
namespace ns_Scaleform_GFx_AS3_Value_Pick_SoundChannel {
// Scaleform_GFx_AS3_Value_Pick_SoundChannel: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_SoundChannel(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_SoundChannel

// @f4 0x1423ba420
namespace ns_Scaleform_GFx_AS3_Value_Pick_SoundLoaderContext {
struct ScriptValue;
struct ScriptObject;
struct ObjectPointer {
    ScriptObject* object;
    explicit ObjectPointer(ScriptObject* source) : object(source) {}
};

extern void Scaleform_GFx_AS3_Value_Pick_Object(ScriptValue* value, ScriptObject* object);

void Scaleform_GFx_AS3_Value_Pick_SoundLoaderContext(ScriptValue* value, ObjectPointer object) {
    Scaleform_GFx_AS3_Value_Pick_Object(value, object.object);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_SoundLoaderContext

// @f4 0x1423ba430
namespace ns_Scaleform_GFx_AS3_Value_Pick_SoundTransform {
// Scaleform_GFx_AS3_Value_Pick_SoundTransform: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_SoundTransform(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_SoundTransform

// @f4 0x1423ba440
namespace ns_Scaleform_GFx_AS3_ReadArg_SoundLoaderContext {
struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void Scaleform_GFx_AS3_Impl_CoerceInternal(void* a, void* descriptor, Result* out, uint64_t key);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* r);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* r);
extern char Scaleform_GFx_AS3_fl_media_SoundLoaderContextTI;

void Scaleform_GFx_AS3_ReadArg_fl_media(void* a, uint32_t b, void** c, uint32_t d, uint64_t e)
{
    if (d <= b)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(a, &Scaleform_GFx_AS3_fl_media_SoundLoaderContextTI, &result, e + ((uint64_t)b << 5));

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
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_SoundLoaderContext

// @f4 0x1423ba4b0
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_SoundLoaderContext {
struct Var
{
    uint32_t type;      // 0x00
    uint64_t value;     // 0x08
    uint64_t result;    // 0x10

    int8_t GetType() const { return (int8_t)(type & 0x1f); }
    bool IsHeap() const { return (type >> 9) & 1; }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(void* a, void* table, Var* out);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Var* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Var* v);
extern char Scaleform_GFx_AS3_fl_media_SoundLoaderContextTI;

void* Scaleform_GFx_AS3_Impl_Coerce_ctor_fl_media(void* self, void* a, uint64_t* dst)
{
    Var v;
    v.type = 0;
    v.value = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(a, &Scaleform_GFx_AS3_fl_media_SoundLoaderContextTI, &v);
    *dst = v.result;
    if ((int)(v.type & 0x1f) > 9)
    {
        if (v.IsHeap()) Scaleform_GFx_AS3_Value_ReleaseWeakRef(&v); else Scaleform_GFx_AS3_Value_ReleaseInternal(&v);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_SoundLoaderContext

// @f4 0x1423ba530
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_ID3Info {
struct Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_media_Entry {
    uint8_t base[0x20];
    uint32_t refCount;
};

struct Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_media_Handle {
    Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_media_Entry* entry;
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_media_Entry* entry);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_media_Entry* entry);

// Passes the handle's entry to the target and then drops the handle: tagged handles are untagged, pooled entries lose a reference.
void* Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_media(void* result, void* target, Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_media_Handle* handle)
{
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(target, handle->entry);
    Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_media_Entry* entry = handle->entry;
    if (entry) {
        if ((uintptr_t)entry & 1) {
            handle->entry = (Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_fl_media_Entry*)((uintptr_t)entry - 1);
        } else if (entry->refCount & 0x3fffff) {
            --entry->refCount;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(entry);
        }
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_ID3Info

// @f4 0x1423ba670
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_AS3_Value_double_ctor_AS3_Obj_Media_All {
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
    // Scaleform::GFx::AS3::Value::Convert2Number  // src: modding community (Buffout 4 PDB)
    CheckResult Scaleform_GFx_AS3_Value_Convert2Number(double& result) const;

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

// A double argument: Value::Convert2Number.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, double& out)
{
    value.Scaleform_GFx_AS3_Value_Convert2Number(out);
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
template UnboxArgV1<Value, double>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<double>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_AS3_Value_double_ctor_AS3_Obj_Media_All

// @f4 0x1423ba7d0
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_double_long_ctor {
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
    // Scaleform::GFx::AS3::Value::Convert2Number  // src: modding community (Buffout 4 PDB)
    CheckResult Scaleform_GFx_AS3_Value_Convert2Number(double& result) const;
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2Int32(long& result) const;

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

// A double argument: Value::Convert2Number.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, double& out)
{
    value.Scaleform_GFx_AS3_Value_Convert2Number(out);
}

// A long argument: Value::Convert2Int32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, long& out)
{
    value.Convert2Int32(out);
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
template UnboxArgV2<Value, double, long>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<double, long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_double_long_ctor

// @f4 0x1423ba860
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_fl_media {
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

Result* Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_double_long_ctor(Result* self, Context* context, void* arg3, uint32_t count, Frame* frame, Source* source);
void Scaleform_GFx_AS3_Impl_CoerceInternal(Context* context, const void* name, Variant* out, uint64_t* slot);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
extern char Scaleform_GFx_AS3_fl_media_SoundTransformTI;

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

Result* Scaleform_GFx_AS3_UnboxArgV3_ctor_fl_media(Result* self, Context* context, void* arg3, uint32_t count, Frame* frame, Source* source)
{
    Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_double_long_ctor(self, context, arg3, count, frame, source);
    self->unk20 = source->unk10;
    if (context->flag == 0 && count > 2) {
        Variant variant;
        variant.bits = 0;
        variant.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(context, &Scaleform_GFx_AS3_fl_media_SoundTransformTI, &variant, &frame->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_fl_media

// @f4 0x1423ba930
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(ConstructedObject* object);

extern const char Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_ctor(ConstructedObject* object)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(object);
    object->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_vftable;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_ctor

// @f4 0x1423ba960
namespace ns_Scaleform_GFx_AS3_Classes_fl_media_Camera_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_media_Camera_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_media_Camera_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_media_Camera_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_media_Camera_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_media_Camera_ctor

// @f4 0x1423ba990
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_ctor

// @f4 0x1423ba9c0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_ctor

// @f4 0x1423ba9f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_ID3Info_ctor {
extern "C" void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void* self);
extern "C" float Scaleform_GFx_AS3_Instances_fl_media_ID3Info_vftable;

struct Cls {
    void* vtable;
    uint8_t unk08[0x20];
    void* unk28;
    uint8_t unk30[0x10];
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
};

struct RefCounted {
    uint8_t unk00[0x18];
    volatile long refCount;
};

extern "C" Cls* Scaleform_GFx_AS3_Instances_fl_media_ID3Info_ctor(Cls* self)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(self);
    self->vtable = &Scaleform_GFx_AS3_Instances_fl_media_ID3Info_vftable;

    void* a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    void* b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    void* c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    void* p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk40 = p;
    ++reinterpret_cast<RefCounted*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk48 = p;
    ++reinterpret_cast<RefCounted*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk50 = p;
    ++reinterpret_cast<RefCounted*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk58 = p;
    ++reinterpret_cast<RefCounted*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk60 = p;
    ++reinterpret_cast<RefCounted*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk68 = p;
    ++reinterpret_cast<RefCounted*>(p)->refCount;

    a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 0x80);
    b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x10);
    c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x208);
    p = reinterpret_cast<uint8_t*>(c) + 0x40;
    self->unk70 = p;
    ++reinterpret_cast<RefCounted*>(p)->refCount;

    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_ID3Info_ctor

// @f4 0x1423bab00
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_ctor

// @f4 0x1423bab30
namespace ns_Scaleform_GFx_AS3_Classes_fl_media_Microphone_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_media_Microphone_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_media_Microphone_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_media_Microphone_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_media_Microphone_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_media_Microphone_ctor

// @f4 0x1423bab60
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_ctor

// @f4 0x1423bab90
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_ctor

// @f4 0x1423babc0
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Instances_fl_media_Sound_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Instances_fl_media_Sound_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Instances_fl_media_Sound_ctor()
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_Instances_fl_media_Sound_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_ctor

// @f4 0x1423babf0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_ctor

// @f4 0x1423bac20
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_ctor

// @f4 0x1423bac50
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_ctor()
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_ctor

// @f4 0x1423bac80
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_ctor

// @f4 0x1423bacb0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_ctor

// @f4 0x1423bace0
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned char u48;
};
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object* apThis);
extern void* Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_vftable[];

Object* Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_vftable;
	apThis->u48 = 0;
	apThis->u40 = 0x408f400000000000;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_ctor

// @f4 0x1423bad20
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_ctor

// @f4 0x1423bad50
namespace ns_Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_ctor

// @f4 0x1423bad80
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_ctor

// @f4 0x1423badb0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_ctor

// @f4 0x1423bade0
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_ctor()
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(this);
    vftable = Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_ctor

// @f4 0x1423bae40
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_ID3Info {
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

extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* target, Object* object);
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
void Scaleform_GFx_AS3_UnboxArgV0_dtor_fl_media(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(target, object);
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_ID3Info

// @f4 0x1423baf20
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_dtor

// @f4 0x1423baf90
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_dtor

// @f4 0x1423bb000
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_ID3Info_dtor {
struct CountedRep {
    void* field00;
    void* field08;
    void* field10;
    int32_t refCount;
};

struct HolderOfReps {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    CountedRep* rep40;
    CountedRep* rep48;
    CountedRep* rep50;
    CountedRep* rep58;
    CountedRep* rep60;
    CountedRep* rep68;
    CountedRep* rep70;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(CountedRep* rep);
void Scaleform_GFx_AS3_Instance_dtor(HolderOfReps* self);

void Scaleform_GFx_AS3_Instances_fl_media_ID3Info_dtor(HolderOfReps* self)
{
    {
        CountedRep* rep = self->rep70;
        if (--rep->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        CountedRep* rep = self->rep68;
        if (--rep->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        CountedRep* rep = self->rep60;
        if (--rep->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        CountedRep* rep = self->rep58;
        if (--rep->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        CountedRep* rep = self->rep50;
        if (--rep->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        CountedRep* rep = self->rep48;
        if (--rep->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    {
        CountedRep* rep = self->rep40;
        if (--rep->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(rep);
        }
    }
    Scaleform_GFx_AS3_Instance_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_ID3Info_dtor

// @f4 0x1423bb080
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_dtor

// @f4 0x1423bb0f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_dtor

// @f4 0x1423bb170
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_dtor

// @f4 0x1423bb1f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_dtor

// @f4 0x1423bb270
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_dtor

// @f4 0x1423bb2e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_dtor {
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            Scaleform_GFx_AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(o);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundTransform_dtor

// @f4 0x1423bb360
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_scalar_deleting_dtor {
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
Object* Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_scalar_deleting_dtor(Object* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Camera_scalar_deleting_dtor

// @f4 0x1423bb3d0
namespace ns_Scaleform_GFx_AS3_Classes_fl_media_Camera_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_media_Camera_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_media_Camera_scalar_deleting_dtor

// @f4 0x1423bb410
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_scalar_deleting_dtor {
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

    ScriptObject* Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_scalar_deleting_dtor(unsigned deleteFlags);
};

void Scaleform_GFx_AS3_Traits_dtor(ScriptObject* object);

ScriptObject* ScriptObject::Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_scalar_deleting_dtor(unsigned deleteFlags)
{
    retainedObject.Release();
    Scaleform_GFx_AS3_Traits_dtor(this);
    if (deleteFlags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_ID3Info_scalar_deleting_dtor

// @f4 0x1423bb480
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_scalar_deleting_dtor

// @f4 0x1423bb4c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_ID3Info_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_Instances_fl_media_ID3Info_dtor(void* apThis);

void* Scaleform_GFx_AS3_Instances_fl_media_ID3Info_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instances_fl_media_ID3Info_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_ID3Info_scalar_deleting_dtor

// @f4 0x1423bb500
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_scalar_deleting_dtor {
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
Object* Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_scalar_deleting_dtor(Object* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Microphone_scalar_deleting_dtor

// @f4 0x1423bb570
namespace ns_Scaleform_GFx_AS3_Classes_fl_media_Microphone_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_media_Microphone_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_media_Microphone_scalar_deleting_dtor

// @f4 0x1423bb5b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_scalar_deleting_dtor {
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
Object* Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_scalar_deleting_dtor(Object* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_Sound_scalar_deleting_dtor

// @f4 0x1423bb620
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_scalar_deleting_dtor

// @f4 0x1423bb660
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_scalar_deleting_dtor {
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(void *obj);

struct AllocatorStub
{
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
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Destroy(unsigned int flag);
};

void *ObjectStub::Destroy(unsigned int flag)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_scalar_deleting_dtor

// @f4 0x1423bb6a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_scalar_deleting_dtor {
struct Allocator
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

struct Resource
{
    uint8_t  unk00[0x20];
    uint32_t refCount; // 0x20, low 22 bits count references
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Resource* resource);

struct Object
{
    Object* Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_scalar_deleting_dtor(uint32_t flags);

    uint8_t unk00[0xC8];
    // 0xC8: a resource pointer, or a tagged value when the low bit is set
    Resource* resource;
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object); // base destructor

// Deleting destructor: releases the resource, runs the base destructor and frees the object when bit 0 is set.
Object* Object::Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_scalar_deleting_dtor(uint32_t flags)
{
    Resource* r = resource;
    if (r)
    {
        if (reinterpret_cast<uintptr_t>(r) & 1)
        {
            resource = reinterpret_cast<Resource*>(reinterpret_cast<uintptr_t>(r) - 1);
        }
        else
        {
            uint32_t count = r->refCount;
            if (count & 0x3FFFFF)
            {
                r->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(r);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(this);
    if (flags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundChannel_scalar_deleting_dtor

// @f4 0x1423bb710
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_scalar_deleting_dtor

// @f4 0x1423bb750
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_scalar_deleting_dtor {
struct Deletable;

// The allocator singleton: a virtual interface whose Free slot the deleting destructor uses.  src: reasoned name
class HeapManager {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual void unknown40();
    virtual void unknown48();
    virtual void unknown50();
    virtual void unknown58();
    virtual void Free(void* object);  // 0x60
};

extern "C" HeapManager* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(Deletable* self);

// Destroys the object and releases its storage through the allocator when the low flag asks for it.
// src: reasoned name
Deletable* Deletable_ScalarDeletingDtor(Deletable* self, unsigned int flags)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(self);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(self);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_scalar_deleting_dtor

// @f4 0x1423bb790
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_scalar_deleting_dtor {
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
Object* Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_scalar_deleting_dtor(Object* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundLoaderContext_scalar_deleting_dtor

// @f4 0x1423bb800
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_scalar_deleting_dtor

// @f4 0x1423bb840
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_scalar_deleting_dtor

// @f4 0x1423bb880
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_scalar_deleting_dtor {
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
Object* Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_scalar_deleting_dtor(Object* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_media_SoundMixer_scalar_deleting_dtor

// @f4 0x1423bb8f0
namespace ns_Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_media_SoundMixer_scalar_deleting_dtor

// @f4 0x1423bb9a0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_scalar_deleting_dtor

// @f4 0x1423bb9e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_scalar_deleting_dtor

// @f4 0x1423bbad0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_media_ID3Info_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_MakeInstance(void **slot, void *key)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(key);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_media_ID3Info_ctor(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_MakeInstance

// @f4 0x1423bbb20
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_MakeInstance {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_media_Sound_vftable[];

struct CreatedObject
{
    unsigned char* unknown000;
};

struct ObjectOutput
{
    CreatedObject* object;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(CreatedObject* object, void* source);

ObjectOutput* Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_MakeInstance(ObjectOutput* output, void* source)
{
    CreatedObject* object = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (object != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(object, source);
        output->object = object;
        object->unknown000 = Scaleform_GFx_AS3_Instances_fl_media_Sound_vftable;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_MakeInstance

// @f4 0x1423bbb90
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_MakeInstance {
extern void* Scaleform_GFx_AS3_Traits_Alloc(void*);
extern void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(void*, void*);
extern char Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_vftable;          // the games vtable

// Created object: manual vtable store at 0.
struct New151 {
    void* vtbl;                 // +0x00
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;                  // +0x00 holder slot

    Cls* Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_MakeInstance(void* p2);
};

Cls* Cls::Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_MakeInstance(void* p2)
{
    New151* o = (New151*)Scaleform_GFx_AS3_Traits_Alloc(p2);
    if (o) {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(o, p2);
        f00 = o;
        o->vtbl = &Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_vftable;
    } else {
        f00 = 0;
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_MakeInstance

// @f4 0x1423bbc00
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_MakeInstance {
uint64_t Scaleform_GFx_AS3_Traits_Alloc(uint64_t);
uint64_t Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(uint64_t, uint64_t);

extern unsigned char Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_vftable[];

uint64_t Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_MakeInstance(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = Scaleform_GFx_AS3_Traits_Alloc(arg2);
    if (!(callResult1 == 0)) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(callResult1, arg2);
        *reinterpret_cast<uint8_t*>(callResult1 + 0x48) = 0;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_vftable);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        *reinterpret_cast<uint64_t*>(callResult1 + 0x40) = 0x408f400000000000ULL;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_MakeInstance

// @f4 0x1423bbc80
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_MakeInstance {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_vftable[];

struct CreatedObject
{
    unsigned char* unknown000;
};

struct ObjectOutput
{
    CreatedObject* object;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(CreatedObject* object, void* source);

ObjectOutput* Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_MakeInstance(ObjectOutput* output, void* source)
{
    CreatedObject* object = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (object != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(object, source);
        output->object = object;
        object->unknown000 = Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_vftable;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_MakeInstance

// @f4 0x1423bbcf0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_media_ID3Info_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_MakeObject(void* object, void* destination, void* source)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_media_ID3Info_ctor(found, source);
    return Scaleform_GFx_AS3_Value_Pick_Object(destination, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_ID3Info_MakeObject

// @f4 0x1423bbd30
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_media_Sound_vftable[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(created, source);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_media_Sound_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(output, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_Sound_MakeObject

// @f4 0x1423bbd90
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_vftable[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(created, source);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(output, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundChannel_MakeObject

// @f4 0x1423bbdf0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_MakeObject {
extern "C" void* Scaleform_GFx_AS3_Traits_Alloc(void* t);
extern "C" void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void* obj, void* t);
extern "C" void Scaleform_GFx_AS3_Value_Pick_Object(void* result, void* obj);
extern const unsigned char Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_vftable[];

// Allocated GFx AS3 object layout (src: reasoned)
struct GfxAs3Object
{
    void* pStaticData;   // offset 0x00
    unsigned char pad8[0x38];
    void* pVTable;       // offset 0x40
    unsigned char unkFlag; // offset 0x48
};

// src: PDB 1.10.155
void Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_MakeObject(void* this_, void* result, void* t)
{
    GfxAs3Object* v5 = reinterpret_cast<GfxAs3Object*>(Scaleform_GFx_AS3_Traits_Alloc(t));
    GfxAs3Object* v6 = v5;
    if (v5 != nullptr) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(v5, t);
        v6->unkFlag = 0;
        v6->pStaticData = (void*)Scaleform_GFx_AS3_Instances_fl_media_SoundLoaderContext_vftable;
        v6->pVTable = reinterpret_cast<void*>(0x408F400000000000ULL);
    } else {
        v6 = nullptr;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(result, v6);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundLoaderContext_MakeObject

// @f4 0x1423bbe60
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_vftable[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(created, source);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(output, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_media_SoundTransform_MakeObject

// @f4 0x1423bbef0
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_bytesLoadedGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_Sound_bytesLoadedGet_is_not_i[];

void Scaleform_GFx_AS3_Instances_fl_media_Sound_bytesLoadedGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_Sound_bytesLoadedGet_is_not_i);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_bytesLoadedGet

// @f4 0x1423bbf20
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_bytesTotalGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_Sound_bytesTotalGet_is_not_im[];

void Scaleform_GFx_AS3_Instances_fl_media_Sound_bytesTotalGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_Sound_bytesTotalGet_is_not_im);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_bytesTotalGet

// @f4 0x1423bbf50
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_close {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_Sound_close_is_not_implemente[];

void Scaleform_GFx_AS3_Instances_fl_media_Sound_close(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_Sound_close_is_not_implemente);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_close

// @f4 0x1423bbfc0
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_id3Get_SPtr {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_Sound_id3Get_is_not_implement[];

void Scaleform_GFx_AS3_Instances_fl_media_Sound_id3Get_SPtr(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_Sound_id3Get_is_not_implement);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_id3Get_SPtr

// @f4 0x1423bbff0
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_isBufferingGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_Sound_isBufferingGet_is_not_i[];

void Scaleform_GFx_AS3_Instances_fl_media_Sound_isBufferingGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_Sound_isBufferingGet_is_not_i);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_isBufferingGet

// @f4 0x1423bc020
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_leftPeakGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_SoundChannel_leftPeakGet_is_n[];

void Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_leftPeakGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_SoundChannel_leftPeakGet_is_n);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_leftPeakGet

// @f4 0x1423bc050
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToLeftGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_SoundTransform_leftToLeftGet[];

void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToLeftGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_SoundTransform_leftToLeftGet);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToLeftGet

// @f4 0x1423bc080
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToLeftSet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_SoundTransform_leftToLeftSet[];

void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToLeftSet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_SoundTransform_leftToLeftSet);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToLeftSet

// @f4 0x1423bc0b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToRightGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_SoundTransform_leftToRightGet[];

void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToRightGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_SoundTransform_leftToRightGet);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToRightGet

// @f4 0x1423bc0e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToRightSet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_SoundTransform_leftToRightSet[];

void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToRightSet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_SoundTransform_leftToRightSet);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToRightSet

// @f4 0x1423bc110
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_lengthGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_Sound_lengthGet_is_not_implem[];

void Scaleform_GFx_AS3_Instances_fl_media_Sound_lengthGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_Sound_lengthGet_is_not_implem);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_lengthGet

// @f4 0x1423bc140
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_load {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_Sound_load_is_not_implemented[];

void Scaleform_GFx_AS3_Instances_fl_media_Sound_load(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_Sound_load_is_not_implemented);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_load

// @f4 0x1423bc170
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_panGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_SoundTransform_panGet_is_not[];

void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_panGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_SoundTransform_panGet_is_not);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_panGet

// @f4 0x1423bc1a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_panSet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_SoundTransform_panSet_is_not[];

void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_panSet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_SoundTransform_panSet_is_not);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_panSet

// @f4 0x1423bc1d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_play {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_Sound_play_is_not_implemented[];

void Scaleform_GFx_AS3_Instances_fl_media_Sound_play(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_Sound_play_is_not_implemented);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_play

// @f4 0x1423bc200
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_positionGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_SoundChannel_positionGet_is_n[];

void Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_positionGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_SoundChannel_positionGet_is_n);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_positionGet

// @f4 0x1423bc230
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_rightPeakGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_SoundChannel_rightPeakGet_is[];

void Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_rightPeakGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_SoundChannel_rightPeakGet_is);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_rightPeakGet

// @f4 0x1423bc260
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToLeftGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_SoundTransform_rightToLeftGet[];

void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToLeftGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_SoundTransform_rightToLeftGet);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToLeftGet

// @f4 0x1423bc290
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToLeftSet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_SoundTransform_rightToLeftSet[];

void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToLeftSet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_SoundTransform_rightToLeftSet);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToLeftSet

// @f4 0x1423bc2c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToRightGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_SoundTransform_rightToRightGe[];

void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToRightGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_SoundTransform_rightToRightGe);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToRightGet

// @f4 0x1423bc2f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToRightSet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_SoundTransform_rightToRightSe[];

void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToRightSet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_SoundTransform_rightToRightSe);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToRightSet

// @f4 0x1423bc320
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformGet_AS3_Obj_Media_All {
extern const char str_The_method_SoundChannel_soundTransformGe[];

// Receives messages at a severity level.
struct MessageSink
{
    virtual ~MessageSink();
    virtual void Post(int level, const char* message);
};

struct SinkOwner
{
    uint8_t pad00[0x20];
    MessageSink* sink;  // 0x20
};

struct SystemContext
{
    uint8_t pad00[0x80];
    SinkOwner* owner;  // 0x80
};

// An empty result handle.
struct ResultHandle
{
    ResultHandle() : object(0) {}

    void* object;
};

struct UnsupportedQuery
{
    uint8_t pad00[0x28];
    SystemContext* context;  // 0x28

    ResultHandle Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformGet_AS3_Obj_Media_All();
};

// Reports that the query is unsupported and returns an empty handle.
ResultHandle UnsupportedQuery::Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformGet_AS3_Obj_Media_All()
{
    ResultHandle result;
    context->owner->sink->Post(2, str_The_method_SoundChannel_soundTransformGe);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformGet_AS3_Obj_Media_All

// @f4 0x1423bc360
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformGet_SPtr {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_SoundChannel_soundTransformGe[];

void Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformGet_SPtr(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_SoundChannel_soundTransformGe);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformGet_SPtr

// @f4 0x1423bc390
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformSet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_SoundChannel_soundTransformSe[];

void Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformSet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_SoundChannel_soundTransformSe);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformSet

// @f4 0x1423bc3c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_stop {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_SoundChannel_stop_is_not_impl[];

void Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_stop(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_SoundChannel_stop_is_not_impl);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_stop

// @f4 0x1423bc3f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_urlGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_Sound_urlGet_is_not_implement[];

void Scaleform_GFx_AS3_Instances_fl_media_Sound_urlGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_Sound_urlGet_is_not_implement);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_Sound_urlGet

// @f4 0x1423bc420
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_volumeGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_SoundTransform_volumeGet_is_n[];

void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_volumeGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_SoundTransform_volumeGet_is_n);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_volumeGet

// @f4 0x1423bc450
namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_volumeSet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_SoundTransform_volumeSet_is_n[];

void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_volumeSet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_SoundTransform_volumeSet_is_n);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_volumeSet

// @f4 0x142b335b0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_Media_All {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_Media_All

// @f4 0x142b335f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_1 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_Sound_bytesTotalGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_1)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_1() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_1 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_Sound_bytesTotalGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_1

// @f4 0x142b33620
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ID3Info {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_Sound_id3Get_SPtr(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_ID3Info)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_ID3Info() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_ID3Info = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_Sound_id3Get_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ID3Info

// @f4 0x142b33650
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_3 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_Sound_isBufferingGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_3() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_3 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_Sound_isBufferingGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_3

// @f4 0x142b33680
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_4 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_Sound_lengthGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_4() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_4 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_Sound_lengthGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_4

// @f4 0x142b336b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_5 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_Sound_urlGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_5() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_5 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_Sound_urlGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_5

// @f4 0x142b336e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_6 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_Sound_close(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_6() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_6 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_Sound_close;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_6

// @f4 0x142b33710
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_ulong {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_Sound_bytesLoadedGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_ulong)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_ulong() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_ulong = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_Sound_bytesLoadedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_Sound_ulong

// @f4 0x142b33740
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_1 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_positionGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_1)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_1() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_1 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_positionGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_1

// @f4 0x142b33770
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_2 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_rightPeakGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_2() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_2 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_rightPeakGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_2

// @f4 0x142b337a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SoundChannel_SoundTransform {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformGet_SPtr(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_SoundChannel_SoundTransform)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_SoundChannel_SoundTransform() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_SoundChannel_SoundTransform = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SoundChannel_SoundTransform

// @f4 0x142b337d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_5 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_stop(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_5() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_5 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_stop;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_5

// @f4 0x142b33800
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_0 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_leftPeakGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_0() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_0 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_leftPeakGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundChannel_0

// @f4 0x142b33830
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_2 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToRightGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_2() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_2 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToRightGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_2

// @f4 0x142b33860
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_4 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_panGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_4() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_4 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_panGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_4

// @f4 0x142b33890
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_6 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToLeftGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_6() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_6 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToLeftGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_6

// @f4 0x142b338c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_8 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToRightGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_8() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_8 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToRightGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_8

// @f4 0x142b338f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_10 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_volumeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_10)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_10() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_10 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_volumeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_10

// @f4 0x142b33920
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_0 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToLeftGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_0() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_0 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToLeftGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_media_SoundTransform_0

// @f4 0x142b33950
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_SoundChannel {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_SoundChannel)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_SoundChannel() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_SoundChannel = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundChannel_soundTransformSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_SoundChannel

// @f4 0x142b33980
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_1 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToLeftSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_1)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_1() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_1 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToLeftSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_1

// @f4 0x142b339b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_3 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToRightSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_3() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_3 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_leftToRightSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_3

// @f4 0x142b339e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_5 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_panSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_5() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_5 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_panSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_5

// @f4 0x142b33a10
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_7 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToLeftSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_7() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_7 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToLeftSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_7

// @f4 0x142b33a40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_9 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToRightSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_9)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_9() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_9 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_rightToRightSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_9

// @f4 0x142b33a70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_11 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_volumeSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_11)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_11() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_11 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_SoundTransform_volumeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_media_SoundTransform_11

// @f4 0x142b33aa0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_media {
// Entry type of the global handler table.  The two int bases make it a
// multiple-inheritance class, so a pointer-to-member is the 16-byte
// {function, this-adjustment} pair and the global below holds one such pair.
class HandlerBaseA {
public:
    int field00;
};

class HandlerBaseB {
public:
    int field04;
};

class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_Sound_load();
};

// Handler-table entry initialized here: the callback and its zero adjustment.
// src: reasoned name (a handler-table entry whose callback is Scaleform_GFx_AS3_Instances_fl_media_Sound_load)
extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_media)();

void init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_media()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_fl_media = &Handler::Scaleform_GFx_AS3_Instances_fl_media_Sound_load;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_media

// @f4 0x142b33ad0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_fl_media {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_media_Sound_play(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc3_Method_fl_media)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc3_Method_fl_media() {
    Scaleform_GFx_AS3_ThunkFunc3_Method_fl_media = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_media_Sound_play;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_fl_media
