// Functions of Havok/common/base/memory/system/hkMemorySystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141a7ea00
namespace ns_hkMemorySystem_FrameInfo_ctor {
unsigned int* hkMemorySystem_FrameInfo_ctor(unsigned int* destination, unsigned int value)
{
    *destination = value;
    return destination;
}
}   // namespace ns_hkMemorySystem_FrameInfo_ctor

// @f4 0x141a7ea10
namespace ns_hkMemorySystem_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkMemorySystem_vftable[];

void* hkMemorySystem_dtor(Object* apArg1)
{
    apArg1->m0 = hkMemorySystem_vftable;
    return hkMemorySystem_vftable;
}
}   // namespace ns_hkMemorySystem_dtor

// @f4 0x141a7ea30
namespace ns_hkMemorySystem_setHeapSoftLimit {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkMemorySystem_setHeapSoftLimit(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkMemorySystem_setHeapSoftLimit

// @f4 0x141a7ea40
namespace ns_hkMemorySystem_getHeapSoftLimit {
// src: PC_PDB_2019 0x141a7ea40  virtual int hkMemorySystem::getHeapSoftLimit() const
int hkMemorySystem_getHeapSoftLimit()
{
    return -1;
}
}   // namespace ns_hkMemorySystem_getHeapSoftLimit

// @f4 0x141a7ea50
namespace ns_hkMemorySystem_solverCanAllocSingleBlock {
bool hkMemorySystem_solverCanAllocSingleBlock()
{
    return true;
}
}   // namespace ns_hkMemorySystem_solverCanAllocSingleBlock

// @f4 0x141a7ea60
namespace ns_hkMemorySystem_heapCanAllocTotal {
struct Obj
{
    bool hkMemorySystem_heapCanAllocTotal();
};

bool Obj::hkMemorySystem_heapCanAllocTotal()
{
    return true;
}
}   // namespace ns_hkMemorySystem_heapCanAllocTotal

// @f4 0x141a7ea70
namespace ns_hkMemorySystem_garbageCollectThread {
// hkMemorySystem is the owning class (virtual function slot 12). Only the
// vtable pointer is needed here, so no fields are declared.
class hkMemorySystem {
public:
    virtual void garbageCollectShared();
};

// src: PC_PDB_2019 0x141a7ea70
void hkMemorySystem::garbageCollectShared()
{
}
}   // namespace ns_hkMemorySystem_garbageCollectThread

// @f4 0x141a7ea80
namespace ns_hkMemorySystem_garbageCollectShared {
struct Obj
{
    void hkMemorySystem_garbageCollectShared();
};

void Obj::hkMemorySystem_garbageCollectShared()
{
}
}   // namespace ns_hkMemorySystem_garbageCollectShared

// @f4 0x141a7ea90
namespace ns_hkMemorySystem_garbageCollect {
// addr: 0x141a7ea90
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct DispatchObject
{
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void vf07() = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf0a() = 0;
    virtual void vf0b() = 0;
    virtual void first(void* value) = 0;
    virtual void second() = 0;
};

void hkMemorySystem_garbageCollect(DispatchObject* self)
{
    void* value = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    self->first(value);
    self->second();
}
}   // namespace ns_hkMemorySystem_garbageCollect

// @f4 0x141a7ead0
namespace ns_hkMemorySystem_replaceInstance {
extern void* hkMemorySystem_s_instance;

void hkMemorySystem_replaceInstance(void* apArg1)
{
    hkMemorySystem_s_instance = apArg1;
}
}   // namespace ns_hkMemorySystem_replaceInstance

// @f4 0x141a7eae0
namespace ns_hkMemorySystem_getInstance {
extern void* hkMemorySystem_s_instance;

void* hkMemorySystem_getInstance()
{
    return hkMemorySystem_s_instance;
}
}   // namespace ns_hkMemorySystem_getInstance

// @f4 0x141a7eaf0
namespace ns_hkMemorySystem_getInstancePtr {
extern void* hkMemorySystem_s_instance;

void* hkMemorySystem_getInstancePtr()
{
    return hkMemorySystem_s_instance;
}
}   // namespace ns_hkMemorySystem_getInstancePtr

// @f4 0x141a7eb00
namespace ns_hkMemorySystem_operator_delete {
struct Obj
{
    void hkMemorySystem_operator_delete();
};

void Obj::hkMemorySystem_operator_delete()
{
}
}   // namespace ns_hkMemorySystem_operator_delete

// @f4 0x141a7eb10
namespace ns_hkMemorySystem_scalar_deleting_dtor {
void hkMemorySystem_dtor(void*);

void* hkMemorySystem_scalar_deleting_dtor(void* apArg1)
{
    hkMemorySystem_dtor(apArg1);
    return apArg1;
}
}   // namespace ns_hkMemorySystem_scalar_deleting_dtor

// @f4 0x141a7eb30
namespace ns_hkMemorySystem_advanceFrame {
void hkMemorySystem_advanceFrame()
{
}
}   // namespace ns_hkMemorySystem_advanceFrame

// @f4 0x141a7eb40
namespace ns_hkMemorySystem_getAllocationCallStack {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkMemorySystem_getAllocationCallStack(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkMemorySystem_getAllocationCallStack

// @f4 0x141a7eb50
namespace ns_hkMemorySystem_getDebugInterface {
// hkMemorySystem virtual function 16.
int hkMemorySystem_getDebugInterface()
{
    return 0;
}
}   // namespace ns_hkMemorySystem_getDebugInterface

// @f4 0x141a7eb60
namespace ns_hkMemorySystem_getMemorySnapshot {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkMemorySystem_getMemorySnapshot(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkMemorySystem_getMemorySnapshot

// @f4 0x141a7eb70
namespace ns_hkMemorySystem_isOk {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hkMemorySystem_isOk()
{
    return 1;
}
}   // namespace ns_hkMemorySystem_isOk

// @f4 0x141a7eb80
namespace ns_hkMemorySystem_setHeapScrubValues {
struct Obj
{
    void hkMemorySystem_setHeapScrubValues();
};

void Obj::hkMemorySystem_setHeapScrubValues()
{
}
}   // namespace ns_hkMemorySystem_setHeapScrubValues
