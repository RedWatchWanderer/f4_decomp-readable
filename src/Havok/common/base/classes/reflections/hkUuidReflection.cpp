// Functions of Havok/common/base/classes/reflections/hkUuidReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8f20
namespace ns_finishLoadedObjecthkUuid {
void hkUuid_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkUuid(void* object)
{
    if (object != 0)
        hkUuid_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkUuid

// @f4 0x141de8f40
namespace ns_cleanupLoadedObjecthkUuid {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkUuid() {
}
}   // namespace ns_cleanupLoadedObjecthkUuid

// @f4 0x141de8f50
namespace ns_hkUuid_operator_new {
class hkUuid {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkUuid::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkUuid_operator_new

// @f4 0x142b00e50
namespace ns_init_hkUuidClass {
extern unsigned char hkUuid_Members[];
extern unsigned char hkUuidClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkUuidClass()
{
    hkClass_ctor(hkUuidClass, "hkUuid", 0, 16, 0, 0, 0, 0, hkUuid_Members, 1, 0, 0, 0, 1);
}
}   // namespace ns_init_hkUuidClass
