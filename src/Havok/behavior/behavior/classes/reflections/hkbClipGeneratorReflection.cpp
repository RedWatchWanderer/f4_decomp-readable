// Functions of Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x1418e1c60
namespace ns_finishLoadedObjecthkbClipGeneratorEcho {
void finishLoadedObjecthkbClipGeneratorEcho()
{
}
}   // namespace ns_finishLoadedObjecthkbClipGeneratorEcho

// @f4 0x1418e1c70
namespace ns_cleanupLoadedObjecthkbClipGeneratorEcho {
void cleanupLoadedObjecthkbClipGeneratorEcho()
{
}
}   // namespace ns_cleanupLoadedObjecthkbClipGeneratorEcho

// @f4 0x1418e1c80
namespace ns_finishLoadedObjecthkbClipGenerator {
void hkbClipGenerator_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbClipGenerator(void* object)
{
    if (object != 0)
        hkbClipGenerator_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbClipGenerator

// @f4 0x1418e1ca0
namespace ns_cleanupLoadedObjecthkbClipGenerator {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbClipGenerator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbClipGenerator

// @f4 0x1418e1cb0
namespace ns_getVtablehkbClipGenerator {
void hkbClipGenerator_ctor_hkFinishLoadedObjectFlag(void* pObject, int flag);

void* getVtablehkbClipGenerator()
{
    char object[0x160];
    hkbClipGenerator_ctor_hkFinishLoadedObjectFlag(object, 0);
    return *(void**)object;
}
}   // namespace ns_getVtablehkbClipGenerator

// @f4 0x1418e1ce0
namespace ns_finishLoadedObjecthkbClipTrigger {
void hkbClipTrigger_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbClipTrigger(void* object)
{
    if (object != 0)
        hkbClipTrigger_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbClipTrigger

// @f4 0x1418e1d00
namespace ns_cleanupLoadedObjecthkbClipTrigger {
// src: PC_PDB_2019 0x1418e1d00

struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger {
    uint8_t unk00[0x10];
    hkRefObj* m_pntr;
};

void target(hkbClipTrigger* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace ns_cleanupLoadedObjecthkbClipTrigger

// @f4 0x1418e1d70
namespace ns_finishLoadedObjecthkbClipTriggerArray {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbClipTriggerArray_vftable;

void finishLoadedObjecthkbClipTriggerArray(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbClipTriggerArray_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbClipTriggerArray

// @f4 0x1418e1d90
namespace ns_cleanupLoadedObjecthkbClipTriggerArray {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbClipTriggerArray(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbClipTriggerArray

// @f4 0x1418e1da0
namespace ns_getVtablehkbClipTriggerArray {
extern unsigned char hkbClipTriggerArray_vftable[];

void* getVtablehkbClipTriggerArray()
{
    return hkbClipTriggerArray_vftable;
}
}   // namespace ns_getVtablehkbClipTriggerArray

// @f4 0x1418e1db0
namespace ns_hkArray_hkbClipTrigger_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x1418e1db0  hkbClipGenerator::Echo::Echo(hkFinishLoadedObjectFlag flag)
struct hkArray_hkbClipTrigger_hkContainerHeapAllocator_ctor
{
    hkArray_hkbClipTrigger_hkContainerHeapAllocator_ctor();
};

hkArray_hkbClipTrigger_hkContainerHeapAllocator_ctor::hkArray_hkbClipTrigger_hkContainerHeapAllocator_ctor()
{
}
}   // namespace ns_hkArray_hkbClipTrigger_hkContainerHeapAllocator_ctor

// @f4 0x1418e1dc0
namespace ns_hkArrayBase_hkbClipTrigger_ctor {
// src: PC_PDB_2019 0x1418e1dc0  hkArrayBase<hkbClipTrigger>::hkArrayBase<hkbClipTrigger>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkbClipTrigger_ctor
{
    hkArrayBase_hkbClipTrigger_ctor();
};

hkArrayBase_hkbClipTrigger_ctor::hkArrayBase_hkbClipTrigger_ctor()
{
}
}   // namespace ns_hkArrayBase_hkbClipTrigger_ctor

// @f4 0x1418e1dd0
namespace ns_hkbClipGenerator_Echo_ctor {
// src: PC_PDB_2019 0x1418e1dd0
struct hkbClipGenerator_Echo_ctor
{
    hkbClipGenerator_Echo_ctor();
};

hkbClipGenerator_Echo_ctor::hkbClipGenerator_Echo_ctor()
{
}
}   // namespace ns_hkbClipGenerator_Echo_ctor

// @f4 0x1418e1de0
namespace ns_hkbClipTriggerArray_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbClipTriggerArray_vftable[];

Object* hkbClipTriggerArray_ctor(Object* apArg1)
{
    apArg1->m0 = hkbClipTriggerArray_vftable;
    return apArg1;
}
}   // namespace ns_hkbClipTriggerArray_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418e1df0
namespace ns_hkbClipGenerator_Echo_operator_new {
// src: PC_PDB_2019 0x1418e1df0  static void* hkbClipTrigger::operator new(unsigned __int64, void* p)
void* hkbClipGenerator_Echo_operator_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbClipGenerator_Echo_operator_new

// @f4 0x1418e1e00
namespace ns_hkbClipGenerator_operator_new_u_int64_void {
// src: PC_PDB_2019 0x1418e1e00  static void* hkbClipGenerator::operator new(unsigned __int64, void* p)
void* hkbClipGenerator_operator_new_u_int64_void(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbClipGenerator_operator_new_u_int64_void

// @f4 0x1418e1e10
namespace ns_hkbClipTrigger_operator_new {
// src: PC_PDB_2019 0x1418e1e10  static void* hkbClipTriggerArray::operator new(unsigned __int64, void* p)
void* hkbClipTrigger_operator_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbClipTrigger_operator_new

// @f4 0x1418e1e20
namespace ns_hkbClipTriggerArray_operator_new_u_int64_void {
// src: PC_PDB_2019 0x1418e1e20  static void* hkbClipTriggerArray::operator new(unsigned __int64, void* p)
void* hkbClipTriggerArray_operator_new_u_int64_void(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbClipTriggerArray_operator_new_u_int64_void
