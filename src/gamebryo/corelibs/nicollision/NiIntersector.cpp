// Functions of gamebryo/corelibs/nicollision/NiIntersector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141bfbc10
namespace ns_NiIntersector_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    float m8; // +0x8
    float mc; // +0xc
    float m10; // +0x10
    float m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
};

extern unsigned char NiIntersector_vftable[];

Object* NiIntersector_ctor(Object* apArg1, float apArg2, float apArg3, float apArg4, int apArg5)
{
    apArg1->m0 = NiIntersector_vftable;
    (&apArg1->m24)[0] = 0x7f7fffff;
    apArg1->m28 = 0x7f7fffff;
    apArg1->m2c = 0x7f7fffff;
    apArg1->m30 = 0x7f7fffff;
    apArg1->m34 = 0x7f7fffff;
    apArg1->m38 = 0x7f7fffff;
    (&apArg1->m18)[0] = apArg5;
    apArg1->m10 = 1.0f / apArg3;
    apArg1->m8 = apArg2;
    apArg1->mc = apArg3;
    apArg1->m1c = 0;
    apArg1->m20 = 0x7f7fffff;
    apArg1->m14 = apArg4;
    return apArg1;
}
}   // namespace ns_NiIntersector_ctor

// @f4 0x141bfbc90
namespace ns_NiIntersector_dtor {
// The destructor of NiIntersector: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class NiIntersector {
public:
    virtual ~NiIntersector();
};

NiIntersector::~NiIntersector()
{
}
}   // namespace ns_NiIntersector_dtor

// @f4 0x141bfbcb0
namespace ns_NiIntersector_Test {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void NiIntersector_Test(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s2();
    return;
}
}   // namespace ns_NiIntersector_Test

// @f4 0x141bfbf10
namespace ns_NiIntersector_GetIntersectionType {
struct Object
{
    uint8_t unk00[0x1C];
    uint32_t value; // 0x1C
};

// Returns the 32-bit field at offset 0x1C.
uint32_t NiIntersector_GetIntersectionType(const Object* object)
{
    return object->value;
}
}   // namespace ns_NiIntersector_GetIntersectionType

// @f4 0x141bfbf20
namespace ns_NiIntersector_GetContactTime {
struct Self {
    void* f000; void* f008; void* f010; void* f018;
    float value;
};

// src: reasoned - float accessor at offset 0x20
float NiIntersector_GetContactTime(Self* self)
{
    return self->value;
}
}   // namespace ns_NiIntersector_GetContactTime

// @f4 0x141bfbf30
namespace ns_NiIntersector_GetContactPoint {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

void* NiIntersector_GetContactPoint(UnkObject* self) {
    return &self->unk24;
}
}   // namespace ns_NiIntersector_GetContactPoint

// @f4 0x141bfbf40
namespace ns_NiIntersector_GetContactNormal {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* NiIntersector_GetContactNormal(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_NiIntersector_GetContactNormal

// @f4 0x141bfbf50
namespace ns_NiIntersector_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVNiIntersector@@)
class NiIntersector {
public:
    virtual ~NiIntersector() {}
};

// src: RTTI (slot 0 of NiIntersector's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiIntersector* object, unsigned int flags)
{
    object->NiIntersector::~NiIntersector();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiIntersector_scalar_deleting_dtor
