// Functions of game/interface/hud/XPChangeData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x140ae5770
namespace ns_XPChangeData_ctor {
struct Params
{
    uint32_t id;
    float a;
    float b;
    uint8_t flag;
};

Params* XPChangeData_ctor(Params* self, uint32_t id, float a, float b, uint8_t flag)
{
    self->id = id;
    self->a = a;
    self->b = b;
    self->flag = flag;
    return self;
}
}   // namespace ns_XPChangeData_ctor
