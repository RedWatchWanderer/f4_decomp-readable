// Functions of Havok/behavior/behavior/classes/reflections/hkbGeneratorTransitionEffectInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141de4140
namespace ns_finishLoadedObjecthkbGeneratorTransitionEffectInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbGeneratorTransitionEffectInternalState_vftable;

void finishLoadedObjecthkbGeneratorTransitionEffectInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbGeneratorTransitionEffectInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbGeneratorTransitionEffectInternalState

// @f4 0x141de4160
namespace ns_cleanupLoadedObjecthkbGeneratorTransitionEffectInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGeneratorTransitionEffectInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbGeneratorTransitionEffectInternalState

// @f4 0x141de4170
namespace ns_getVtablehkbGeneratorTransitionEffectInternalState {
extern unsigned char hkbGeneratorTransitionEffectInternalState_vftable[];

void* getVtablehkbGeneratorTransitionEffectInternalState()
{
    return hkbGeneratorTransitionEffectInternalState_vftable;
}
}   // namespace ns_getVtablehkbGeneratorTransitionEffectInternalState

// @f4 0x141de4180
namespace ns_hkbGeneratorTransitionEffectInternalState_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbGeneratorTransitionEffectInternalState_vftable[];

Object* hkbGeneratorTransitionEffectInternalState_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkbGeneratorTransitionEffectInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbGeneratorTransitionEffectInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de4190
namespace ns_hkbGeneratorTransitionEffectInternalState_operator_new_u_int64_void {
class hkbGeneratorTransitionEffectInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbGeneratorTransitionEffectInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbGeneratorTransitionEffectInternalState_operator_new_u_int64_void
