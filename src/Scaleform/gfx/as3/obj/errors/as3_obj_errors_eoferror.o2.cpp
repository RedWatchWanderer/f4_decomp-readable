// Functions of Scaleform/gfx/as3/obj/errors/as3_obj_errors_eoferror in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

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

struct VM_1422cfc30 {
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
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(Traits* t, VM_1422cfc30* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(InstTraits* t, VM_1422cfc30* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_errors_IOError_MakeClassTraits(VM_1422cfc30& vm) {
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

struct VM_1422cfd10 {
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
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(Traits* t, VM_1422cfd10* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(InstTraits* t, VM_1422cfd10* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_errors_EOFError_MakeClassTraits(VM_1422cfd10& vm) {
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

struct VM_1422cfdf0 {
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
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(Traits* t, VM_1422cfdf0* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(InstTraits* t, VM_1422cfdf0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_errors_IllegalOperationError_MakeClassTraits(VM_1422cfdf0& vm) {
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

struct VM_1422cfed0 {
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
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(Traits* t, VM_1422cfed0* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(InstTraits* t, VM_1422cfed0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_errors_MemoryError_MakeClassTraits(VM_1422cfed0& vm) {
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

struct VM_1422cffb0 {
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
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(Traits* t, VM_1422cffb0* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(InstTraits* t, VM_1422cffb0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_errors_ScriptTimeoutError_MakeClassTraits(VM_1422cffb0& vm) {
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
