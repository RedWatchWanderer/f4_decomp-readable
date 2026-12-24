// Functions of bnet/Callback in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <utility>
#include <windows.h>
#include <winhttp.h>
#include <memory>

// @f4 0x142620fb0
namespace ns_bnet_Callback_SetData_bnet_UniquePtr_bnet_UgcPagedContentListResult {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner inner;         // 0x18
};

void bnet_Callback_SetData_bnet_UniquePtr_bnet_UgcPagedContentListResult(Outer* self, Inner* other)
{
    self->hasValue = true;

    Inner& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner* src = other;
    mine.destroy = otherDestroy;
    src->destroy = selfDestroy;

    void* selfObject = mine.object;
    void* otherObject = src->object;
    mine.object = otherObject;
    src->object = selfObject;

    if (src->destroy)
        src->destroy(src->object);
    src->object = 0;
}
}   // namespace ns_bnet_Callback_SetData_bnet_UniquePtr_bnet_UgcPagedContentListResult
