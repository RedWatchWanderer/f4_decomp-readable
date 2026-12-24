// Functions of Havok/behavior/behavior/classes/reflections/hkbStateMachineInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7600
namespace ns_finishLoadedObjecthkbStateMachineInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbStateMachineInternalState_vftable;

void finishLoadedObjecthkbStateMachineInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbStateMachineInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbStateMachineInternalState

// @f4 0x141de7620
namespace ns_cleanupLoadedObjecthkbStateMachineInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbStateMachineInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbStateMachineInternalState

// @f4 0x141de7630
namespace ns_getVtablehkbStateMachineInternalState {
extern unsigned char hkbStateMachineInternalState_vftable[];

void* getVtablehkbStateMachineInternalState()
{
    return hkbStateMachineInternalState_vftable;
}
}   // namespace ns_getVtablehkbStateMachineInternalState

// @f4 0x141de7640
namespace ns_hkArray_ctor_DelayedTransitionInfo {
struct Obj
{
    void* hkArray_ctor_DelayedTransitionInfo();
};

void* Obj::hkArray_ctor_DelayedTransitionInfo()
{
    return this;
}
}   // namespace ns_hkArray_ctor_DelayedTransitionInfo

// @f4 0x141de7650
namespace ns_hkArrayBase_hkbStateMachine_DelayedTransitionInfo_ctor {
struct Obj
{
    void* hkArrayBase_hkbStateMachine_DelayedTransitionInfo_ctor();
};

void* Obj::hkArrayBase_hkbStateMachine_DelayedTransitionInfo_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_DelayedTransitionInfo_ctor

// @f4 0x141de7660
namespace ns_hkbStateMachineInternalState_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbStateMachineInternalState_vftable[];

Object* hkbStateMachineInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = hkbStateMachineInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbStateMachineInternalState_ctor

// @f4 0x141de7670
namespace ns_hkbStateMachineInternalState_operator_new_hkbStateMachineInternalStateReflection {
// src: PC_PDB_2019 0x141de7670
class hkbStateMachineInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbStateMachineInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbStateMachineInternalState_operator_new_hkbStateMachineInternalStateReflection

// @f4 0x142affb50
namespace ns_init_hkbStateMachineInternalStateClass {
extern unsigned char hkbStateMachineInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbStateMachineInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbStateMachineInternalStateClass()
{
    hkClass_ctor(hkbStateMachineInternalStateClass, "hkbStateMachineInternalState", hkReferencedObjectClass_2, 104, 0, 0, 0, 0, hkbStateMachineInternalStateClass_Members, 12, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbStateMachineInternalStateClass

// @f4 0x142affbc0
namespace ns_init_hkbStateMachineInternalStateTypeInfo {
extern const void* hkbStateMachineInternalStateTypeInfo;
extern const void* hkbStateMachineInternalStateTypeInfo_m_scopedName;
extern void (*hkbStateMachineInternalStateTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbStateMachineInternalStateTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbStateMachineInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbStateMachineInternalStateTypeInfo_m_size;
extern char str_hkbStateMachineInternalState[];
extern char str_hkbStateMachineInternalState_2[];
void* getVtablehkbStateMachineInternalState();
void finishLoadedObjecthkbStateMachineInternalState();
void cleanupLoadedObjecthkbStateMachineInternalState();

void init_hkbStateMachineInternalStateTypeInfo()
{
	void* pResult = getVtablehkbStateMachineInternalState();
	hkbStateMachineInternalStateTypeInfo = str_hkbStateMachineInternalState;
	hkbStateMachineInternalStateTypeInfo_m_scopedName = str_hkbStateMachineInternalState_2;
	hkbStateMachineInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbStateMachineInternalState;
	hkbStateMachineInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbStateMachineInternalState;
	hkbStateMachineInternalStateTypeInfo_m_vtable = pResult;
	hkbStateMachineInternalStateTypeInfo_m_size = 0x68;
}
}   // namespace ns_init_hkbStateMachineInternalStateTypeInfo
