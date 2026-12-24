// Functions of Havok/behavior/behavior/classes/reflections/hkbPoseMatchingGeneratorInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5c80
namespace ns_finishLoadedObjecthkbPoseMatchingGeneratorInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbPoseMatchingGeneratorInternalState_vftable;

void finishLoadedObjecthkbPoseMatchingGeneratorInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbPoseMatchingGeneratorInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbPoseMatchingGeneratorInternalState

// @f4 0x141de5ca0
namespace ns_cleanupLoadedObjecthkbPoseMatchingGeneratorInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbPoseMatchingGeneratorInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbPoseMatchingGeneratorInternalState

// @f4 0x141de5cb0
namespace ns_getVtablehkbPoseMatchingGeneratorInternalState {
extern unsigned char hkbPoseMatchingGeneratorInternalState_vftable[];

void* getVtablehkbPoseMatchingGeneratorInternalState()
{
    return hkbPoseMatchingGeneratorInternalState_vftable;
}
}   // namespace ns_getVtablehkbPoseMatchingGeneratorInternalState

// @f4 0x141de5cc0
namespace ns_hkbPoseMatchingGeneratorInternalState_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbPoseMatchingGeneratorInternalState_vftable[];

Object* hkbPoseMatchingGeneratorInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = hkbPoseMatchingGeneratorInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbPoseMatchingGeneratorInternalState_ctor

// @f4 0x141de5cd0
namespace ns_hkbPoseMatchingGeneratorInternalState_operator_new_hkbPoseMatchingGeneratorInternalStateRef {
class hkbPoseMatchingGeneratorInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbPoseMatchingGeneratorInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbPoseMatchingGeneratorInternalState_operator_new_hkbPoseMatchingGeneratorInternalStateRef

// @f4 0x142afe3e0
namespace ns_init_hkbPoseMatchingGeneratorInternalStateClass {
extern unsigned char hkbPoseMatchingGeneratorInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbPoseMatchingGeneratorInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbPoseMatchingGeneratorInternalStateClass()
{
    hkClass_ctor(hkbPoseMatchingGeneratorInternalStateClass, "hkbPoseMatchingGeneratorInternalState", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hkbPoseMatchingGeneratorInternalStateClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbPoseMatchingGeneratorInternalStateClass

// @f4 0x142afe450
namespace ns_init_hkbPoseMatchingGeneratorInternalStateTypeInfo {
extern uint64_t hkbPoseMatchingGeneratorInternalStateTypeInfo_m_size;
extern const char* hkbPoseMatchingGeneratorInternalStateTypeInfo;
extern void* hkbPoseMatchingGeneratorInternalStateTypeInfo_m_vtable;
extern const char* hkbPoseMatchingGeneratorInternalStateTypeInfo_m_scopedName;
extern void (*hkbPoseMatchingGeneratorInternalStateTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbPoseMatchingGeneratorInternalStateTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehkbPoseMatchingGeneratorInternalState();
void finishLoadedObjecthkbPoseMatchingGeneratorInternalState();
void cleanupLoadedObjecthkbPoseMatchingGeneratorInternalState();

// Fills a global class descriptor record.
void init_hkbPoseMatchingGeneratorInternalStateTypeInfo()
{
    void* parent = getVtablehkbPoseMatchingGeneratorInternalState();
    hkbPoseMatchingGeneratorInternalStateTypeInfo_m_size = 0x28;
    hkbPoseMatchingGeneratorInternalStateTypeInfo = "hkbPoseMatchingGeneratorInternalState";
    hkbPoseMatchingGeneratorInternalStateTypeInfo_m_scopedName = "!hkbPoseMatchingGeneratorInternalState";
    hkbPoseMatchingGeneratorInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbPoseMatchingGeneratorInternalState;
    hkbPoseMatchingGeneratorInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbPoseMatchingGeneratorInternalState;
    hkbPoseMatchingGeneratorInternalStateTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbPoseMatchingGeneratorInternalStateTypeInfo
