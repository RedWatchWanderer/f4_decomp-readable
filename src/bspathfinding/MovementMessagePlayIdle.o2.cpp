// Functions of bspathfinding/MovementMessagePlayIdle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x142537ff0
namespace ns_MovementMessagePlayIdle_Write {
extern "C" void MovementCorrection_Write(void* self, void* arg);

struct Cls_142537ff0 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x90];
    uint32_t unkA0;
    uint32_t unkA4;
    uint32_t unkA8;
    uint8_t unkAC[0x4];
    uint32_t unkB0;
};

extern "C" void MovementMessagePlayIdle_Write(Cls_142537ff0* self, void* obj)
{
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn58)(void*, uint32_t);
    reinterpret_cast<Fn58>(vtable[0x58 / 8])(obj, self->unkB0);
    MovementCorrection_Write(self->unk10, obj);
    vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn70)(void*, uint32_t*);
    reinterpret_cast<Fn70>(vtable[0x70 / 8])(obj, &self->unkA8);
    vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn0)(void*, uint32_t*);
    reinterpret_cast<Fn0>(vtable[0])(obj, &self->unkA0);
}
}   // namespace ns_MovementMessagePlayIdle_Write
