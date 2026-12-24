// Functions of Scaleform/gfx/as3/obj/errors/as3_obj_errors_eoferror in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x1422cfc30
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_IOError_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422cfc30)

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

struct LocalVM {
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

extern "C" void* Scaleform_GFx_AS3_fl_errors_IOErrorCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_errors_IOError_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(Traits* t, LocalVM* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(InstTraits* t, LocalVM* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_errors_IOError_MakeClassTraits(LocalVM& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_errors_IOErrorCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_errors_IOError_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_errors_IOErrorCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_IOError_MakeClassTraits

// @f4 0x1422cfd10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_EOFError_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422cfd10)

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

struct LocalVM {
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

extern "C" void* Scaleform_GFx_AS3_fl_errors_EOFErrorCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_errors_EOFError_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(Traits* t, LocalVM* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(InstTraits* t, LocalVM* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_errors_EOFError_MakeClassTraits(LocalVM& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_errors_EOFErrorCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_errors_EOFError_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_errors_EOFErrorCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_EOFError_MakeClassTraits

// @f4 0x1422cfdf0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_IllegalOperationError_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422cfdf0)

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

struct LocalVM {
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

extern "C" void* Scaleform_GFx_AS3_fl_errors_IllegalOperationErrorCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_errors_IllegalOperationError_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(Traits* t, LocalVM* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(InstTraits* t, LocalVM* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_errors_IllegalOperationError_MakeClassTraits(LocalVM& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_errors_IllegalOperationErrorCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_errors_IllegalOperationError_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_errors_IllegalOperationErrorCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_IllegalOperationError_MakeClassTraits

// @f4 0x1422cfed0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_MemoryError_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422cfed0)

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

struct LocalVM {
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

extern "C" void* Scaleform_GFx_AS3_fl_errors_MemoryErrorCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_errors_MemoryError_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(Traits* t, LocalVM* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(InstTraits* t, LocalVM* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_errors_MemoryError_MakeClassTraits(LocalVM& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_errors_MemoryErrorCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_errors_MemoryError_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_errors_MemoryErrorCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_MemoryError_MakeClassTraits

// @f4 0x1422cffb0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_ScriptTimeoutError_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422cffb0)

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

struct LocalVM {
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

extern "C" void* Scaleform_GFx_AS3_fl_errors_ScriptTimeoutErrorCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_errors_ScriptTimeoutError_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(Traits* t, LocalVM* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(InstTraits* t, LocalVM* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_errors_ScriptTimeoutError_MakeClassTraits(LocalVM& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_errors_ScriptTimeoutErrorCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_errors_ScriptTimeoutError_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_errors_ScriptTimeoutErrorCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_ScriptTimeoutError_MakeClassTraits

// @f4 0x1422d0090
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_StackOverflowError_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422d0090)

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

struct LocalVM {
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

extern "C" void* Scaleform_GFx_AS3_fl_errors_StackOverflowErrorCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_errors_StackOverflowError_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(Traits* t, LocalVM* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(InstTraits* t, LocalVM* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_errors_StackOverflowError_MakeClassTraits(LocalVM& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_errors_StackOverflowErrorCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_errors_StackOverflowError_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_errors_StackOverflowErrorCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_StackOverflowError_MakeClassTraits

// @f4 0x1422d0170
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_InvalidSWFError_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422d0170)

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

struct LocalVM {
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

extern "C" void* Scaleform_GFx_AS3_fl_errors_InvalidSWFErrorCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_errors_InvalidSWFError_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(Traits* t, LocalVM* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(InstTraits* t, LocalVM* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_errors_InvalidSWFError_MakeClassTraits(LocalVM& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_errors_InvalidSWFErrorCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_errors_InvalidSWFError_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_errors_InvalidSWFErrorCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_InvalidSWFError_MakeClassTraits

// @f4 0x1422d0250
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_EOFError_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(ConstructedObject* object);

extern const char Scaleform_GFx_AS3_ClassTraits_fl_errors_EOFError_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_GFx_AS3_ClassTraits_fl_errors_EOFError_ctor(ConstructedObject* object)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(object);
    object->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_errors_EOFError_vftable;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_EOFError_ctor

// @f4 0x1422d0280
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_IOError_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_errors_IOError_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_errors_IOError_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_errors_IOError_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_IOError_ctor

// @f4 0x1422d02b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_IllegalOperationError_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_errors_IllegalOperationError_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_errors_IllegalOperationError_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_errors_IllegalOperationError_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_IllegalOperationError_ctor

// @f4 0x1422d02e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_InvalidSWFError_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_errors_InvalidSWFError_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_errors_InvalidSWFError_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_errors_InvalidSWFError_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_InvalidSWFError_ctor

// @f4 0x1422d0310
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_MemoryError_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_errors_MemoryError_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_errors_MemoryError_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_errors_MemoryError_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_MemoryError_ctor

// @f4 0x1422d0340
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_ScriptTimeoutError_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_errors_ScriptTimeoutError_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_errors_ScriptTimeoutError_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_errors_ScriptTimeoutError_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_ScriptTimeoutError_ctor

// @f4 0x1422d0370
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_StackOverflowError_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_errors_StackOverflowError_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_errors_StackOverflowError_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_errors_StackOverflowError_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_StackOverflowError_ctor

// @f4 0x1422d03a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_EOFError_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_EOFError_dtor

// @f4 0x1422d0400
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_IOError_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_IOError_dtor

// @f4 0x1422d0460
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_IllegalOperationError_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_IllegalOperationError_dtor

// @f4 0x1422d04c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_InvalidSWFError_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_InvalidSWFError_dtor

// @f4 0x1422d0520
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_MemoryError_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_MemoryError_dtor

// @f4 0x1422d0580
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_ScriptTimeoutError_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_ScriptTimeoutError_dtor

// @f4 0x1422d05e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_StackOverflowError_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_StackOverflowError_dtor

// @f4 0x1422d0640
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_EOFError_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_EOFError_scalar_deleting_dtor

// @f4 0x1422d06b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_IOError_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_IOError_scalar_deleting_dtor

// @f4 0x1422d0720
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_IllegalOperationError_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_IllegalOperationError_scalar_deleting_dtor

// @f4 0x1422d0790
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_InvalidSWFError_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_InvalidSWFError_scalar_deleting_dtor

// @f4 0x1422d0800
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_MemoryError_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_MemoryError_scalar_deleting_dtor

// @f4 0x1422d0870
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_ScriptTimeoutError_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_ScriptTimeoutError_scalar_deleting_dtor

// @f4 0x1422d08e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_StackOverflowError_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_errors_StackOverflowError_scalar_deleting_dtor
