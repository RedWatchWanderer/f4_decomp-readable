// Functions of gamebryo/corelibs/nianimation/BSAnimNote in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141c47d90
namespace ns_BSAnimNote_IsEqual {
bool NiObject_IsEqual(void* self, void* other);

struct BSAnimNote
{
    char pad[0x10];
    int type;
    float time;

    bool BSAnimNote_IsEqual(BSAnimNote* other);
};

bool BSAnimNote::BSAnimNote_IsEqual(BSAnimNote* other)
{
    if (NiObject_IsEqual(this, other) && type == other->type && time == other->time)
        return true;
    return false;
}
}   // namespace ns_BSAnimNote_IsEqual
