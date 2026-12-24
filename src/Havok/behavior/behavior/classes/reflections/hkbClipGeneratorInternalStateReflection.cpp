// Functions of Havok/behavior/behavior/classes/reflections/hkbClipGeneratorInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de0c50
namespace ns_finishLoadedObjecthkbClipGeneratorInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbClipGeneratorInternalState_vftable;

void finishLoadedObjecthkbClipGeneratorInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbClipGeneratorInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbClipGeneratorInternalState

// @f4 0x141de0c70
namespace ns_cleanupLoadedObjecthkbClipGeneratorInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbClipGeneratorInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbClipGeneratorInternalState

// @f4 0x141de0c80
namespace ns_getVtablehkbClipGeneratorInternalState {
extern unsigned char hkbClipGeneratorInternalState_vftable[];

void* getVtablehkbClipGeneratorInternalState()
{
    return hkbClipGeneratorInternalState_vftable;
}
}   // namespace ns_getVtablehkbClipGeneratorInternalState

// @f4 0x141de0c90
namespace ns_hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x141de0c90
struct hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_ctor
{
    hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_ctor();
};

hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_ctor::hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_ctor()
{
}
}   // namespace ns_hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_ctor

// @f4 0x141de0ca0
namespace ns_hkArrayBase_hkbClipGenerator_Echo_ctor {
// src: PC_PDB_2019 0x141de0ca0  hkArray<hkbClipGenerator::Echo,hkContainerHeapAllocator>::hkArray<hkbClipGenerator::Echo,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkbClipGenerator_Echo_ctor
{
    hkArrayBase_hkbClipGenerator_Echo_ctor();
};

hkArrayBase_hkbClipGenerator_Echo_ctor::hkArrayBase_hkbClipGenerator_Echo_ctor()
{
}
}   // namespace ns_hkArrayBase_hkbClipGenerator_Echo_ctor

// @f4 0x141de0cb0
namespace ns_hkbClipGeneratorInternalState_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbClipGeneratorInternalState_vftable[];

Object* hkbClipGeneratorInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = hkbClipGeneratorInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbClipGeneratorInternalState_ctor

// @f4 0x141de0cc0
namespace ns_hkbClipGeneratorInternalState_operator_new_hkbClipGeneratorInternalStateReflection {
// src: PC_PDB_2019 0x141de0cc0  static void* hkbClipGeneratorInternalState::operator new(unsigned __int64, void* p)
void* hkbClipGeneratorInternalState_operator_new_hkbClipGeneratorInternalStateReflection(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbClipGeneratorInternalState_operator_new_hkbClipGeneratorInternalStateReflection

// @f4 0x142afa510
namespace ns_init_hkbClipGeneratorInternalStateClass {
extern unsigned char hkbClipGeneratorInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbClipGeneratorInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbClipGeneratorInternalStateClass()
{
    hkClass_ctor(hkbClipGeneratorInternalStateClass, "hkbClipGeneratorInternalState", hkReferencedObjectClass_2, 112, 0, 0, 0, 0, hkbClipGeneratorInternalStateClass_Members, 9, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbClipGeneratorInternalStateClass

// @f4 0x142afa580
namespace ns_init_hkbClipGeneratorInternalStateTypeInfo {
// Havok's per-class type information record.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    unsigned __int64 size;
};

extern hkTypeInfo hkbClipGeneratorInternalStateTypeInfo;
const void* getVtablehkbClipGeneratorInternalState();
void finishLoadedObjecthkbClipGeneratorInternalState(void* object, int finishing);
void cleanupLoadedObjecthkbClipGeneratorInternalState(void* object);

// src: string ("hkbClipGeneratorInternalState" type info registration)
void InitTypeInfo_hkbClipGeneratorInternalState()
{
    const void* vtable = getVtablehkbClipGeneratorInternalState();
    hkbClipGeneratorInternalStateTypeInfo.typeName = "hkbClipGeneratorInternalState";
    hkbClipGeneratorInternalStateTypeInfo.scopedName = "!hkbClipGeneratorInternalState";
    hkbClipGeneratorInternalStateTypeInfo.finishLoadedObject = finishLoadedObjecthkbClipGeneratorInternalState;
    hkbClipGeneratorInternalStateTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkbClipGeneratorInternalState;
    hkbClipGeneratorInternalStateTypeInfo.vtable = vtable;
    hkbClipGeneratorInternalStateTypeInfo.size = 0x70;
}
}   // namespace ns_init_hkbClipGeneratorInternalStateTypeInfo
