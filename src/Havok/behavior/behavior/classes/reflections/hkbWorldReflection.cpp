// Functions of Havok/behavior/behavior/classes/reflections/hkbWorldReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea3f0
namespace ns_finishLoadedObjecthkbWorldEnums {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbWorldEnums() {
}
}   // namespace ns_finishLoadedObjecthkbWorldEnums

// @f4 0x141dea400
namespace ns_cleanupLoadedObjecthkbWorldEnums {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbWorldEnums() {
}
}   // namespace ns_cleanupLoadedObjecthkbWorldEnums

// @f4 0x141dea410
namespace ns_hkbWorldEnums_ctor {
struct Obj
{
    void* hkbWorldEnums_ctor();
};

void* Obj::hkbWorldEnums_ctor()
{
    return this;
}
}   // namespace ns_hkbWorldEnums_ctor

// @f4 0x141dea420
namespace ns_hkbWorldEnums_operator_new {
// src: PC_PDB_2019 0x141dea420
class hkbWorldEnums {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbWorldEnums::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbWorldEnums_operator_new

// @f4 0x142b02310
namespace ns_init_hkbWorldEnumsClass {
extern char hkbWorldEnumsEnums[];
extern char hkbWorldEnumsClass[];
void hkClass_ctor(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkbWorldEnums (hkClass_ctor).
void init_hkbWorldEnumsClass()
{
    hkClass_ctor(hkbWorldEnumsClass, "hkbWorldEnums", 0, 1, 0, 0, hkbWorldEnumsEnums, 2, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbWorldEnumsClass
