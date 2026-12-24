// Functions of Havok/behavior/behavior/classes/reflections/hkbBlenderGeneratorInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141de04d0
namespace ns_finishLoadedObjecthkbBlenderGeneratorInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbBlenderGeneratorInternalState_vftable;

void finishLoadedObjecthkbBlenderGeneratorInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbBlenderGeneratorInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbBlenderGeneratorInternalState

// @f4 0x141de04f0
namespace ns_cleanupLoadedObjecthkbBlenderGeneratorInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBlenderGeneratorInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBlenderGeneratorInternalState

// @f4 0x141de0500
namespace ns_getVtablehkbBlenderGeneratorInternalState {
extern unsigned char hkbBlenderGeneratorInternalState_vftable[];

void* getVtablehkbBlenderGeneratorInternalState()
{
    return hkbBlenderGeneratorInternalState_vftable;
}
}   // namespace ns_getVtablehkbBlenderGeneratorInternalState

// @f4 0x141de0510
namespace ns_hkArray_ctor_hkbBlenderGeneratorInternalStateReflecti {
// src: PC_PDB_2019 0x141de0510
struct hkArray_ctor_hkbBlenderGeneratorInternalStateReflecti
{
    hkArray_ctor_hkbBlenderGeneratorInternalStateReflecti();
};

hkArray_ctor_hkbBlenderGeneratorInternalStateReflecti::hkArray_ctor_hkbBlenderGeneratorInternalStateReflecti()
{
}
}   // namespace ns_hkArray_ctor_hkbBlenderGeneratorInternalStateReflecti

// @f4 0x141de0520
namespace ns_hkArrayBase_hkbBlenderGenerator_ChildInternalState_ctor {
// src: PC_PDB_2019 0x141de0520  hkArray<hkbBlenderGenerator::ChildInternalState,hkContainerHeapAllocator>::hkArray<hkbBlenderGenerator::ChildInternalState,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkbBlenderGenerator_ChildInternalState_ctor
{
    hkArrayBase_hkbBlenderGenerator_ChildInternalState_ctor();
};

hkArrayBase_hkbBlenderGenerator_ChildInternalState_ctor::hkArrayBase_hkbBlenderGenerator_ChildInternalState_ctor()
{
}
}   // namespace ns_hkArrayBase_hkbBlenderGenerator_ChildInternalState_ctor

// @f4 0x141de0530
namespace ns_hkbBlenderGeneratorInternalState_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbBlenderGeneratorInternalState_vftable[];

Object* hkbBlenderGeneratorInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = hkbBlenderGeneratorInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbBlenderGeneratorInternalState_ctor

// @f4 0x141de0540
namespace ns_hkbBlenderGeneratorInternalState_operator_new_u_int64_void {
// src: PC_PDB_2019 0x141de0540  static void* hkbBlenderGeneratorInternalState::operator new(unsigned __int64, void* p)
void* hkbBlenderGeneratorInternalState_operator_new_u_int64_void(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbBlenderGeneratorInternalState_operator_new_u_int64_void

// @f4 0x142af9d90
namespace ns_init_hkbBlenderGeneratorInternalStateClass {
extern unsigned char hkbBlenderGeneratorInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbBlenderGeneratorInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbBlenderGeneratorInternalStateClass()
{
    hkClass_ctor(hkbBlenderGeneratorInternalStateClass, "hkbBlenderGeneratorInternalState", hkReferencedObjectClass_2, 64, 0, 0, 0, 0, hkbBlenderGeneratorInternalStateClass_Members, 8, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbBlenderGeneratorInternalStateClass

// @f4 0x142af9e00
namespace ns_init_hkbBlenderGeneratorInternalStateTypeInfo {
extern const char* hkbBlenderGeneratorInternalStateTypeInfo;
extern const char* hkbBlenderGeneratorInternalStateTypeInfo_m_scopedName;
extern void* hkbBlenderGeneratorInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbBlenderGeneratorInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbBlenderGeneratorInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbBlenderGeneratorInternalStateTypeInfo_m_size;
void* getVtablehkbBlenderGeneratorInternalState();
void finishLoadedObjecthkbBlenderGeneratorInternalState(void* apObject);
void cleanupLoadedObjecthkbBlenderGeneratorInternalState(void* apObject);

void init_hkbBlenderGeneratorInternalStateTypeInfo()
{
	void* pType = getVtablehkbBlenderGeneratorInternalState();
	hkbBlenderGeneratorInternalStateTypeInfo = "hkbBlenderGeneratorInternalState";
	hkbBlenderGeneratorInternalStateTypeInfo_m_scopedName = "!hkbBlenderGeneratorInternalState";
	hkbBlenderGeneratorInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBlenderGeneratorInternalState;
	hkbBlenderGeneratorInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBlenderGeneratorInternalState;
	hkbBlenderGeneratorInternalStateTypeInfo_m_vtable = pType;
	hkbBlenderGeneratorInternalStateTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hkbBlenderGeneratorInternalStateTypeInfo
