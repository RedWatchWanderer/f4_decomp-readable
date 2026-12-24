// Functions of bsdevices/BSMouseDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141b32360
namespace ns_BSMouseDevice_ctor {
extern char BSTScatterTableKernel_deadbeef_BSInputDevice;
extern int8_t BSTScatterTableKernel_deadbeef_BSFixedStringCS_uint;
extern uint64_t MouseMapString;
extern void* __restrict BSMouseDevice_vftable;

struct Stream {
    uint8_t data[0x40];
    Stream(const Stream& rhs_) { memcpy(data, rhs_.data, sizeof(data)); }
    Stream() {}
};

void NiMemStream_ctor_uint64(Stream*, const void*, uint32_t) throw();
void BSInputDevice_LoadButtonInfoFromStream_NiBinaryStream(void*, Stream*);
void NiMemStream_dtor(Stream*) throw();
struct BSMouseDevice {
    void* vtbl;
    volatile int64_t f08;
    uint8_t pad10[0xc];
    uint32_t f1c;
    int32_t f1c_hi;
    uint32_t f24;
    void* volatile f28;
    uint8_t pad30[8];
    uint64_t f38;
    uint8_t pad40[12];
    int32_t f4c;
    int32_t f4c_hi;
    uint16_t f54;
    uint16_t f54_hi;
    void* f58;
    uint8_t pad60[8];
    int64_t f68;
    BSMouseDevice& operator=(const BSMouseDevice& rhs_) { vtbl = rhs_.vtbl; f08 = rhs_.f08; f1c = rhs_.f1c; f1c_hi = rhs_.f1c_hi; f24 = rhs_.f24; f28 = rhs_.f28; f38 = rhs_.f38; f4c = rhs_.f4c; f4c_hi = rhs_.f4c_hi; f54 = rhs_.f54; f54_hi = rhs_.f54_hi; f58 = rhs_.f58; f68 = rhs_.f68; memcpy(pad10, rhs_.pad10, sizeof(pad10)); memcpy(pad30, rhs_.pad30, sizeof(pad30)); memcpy(pad40, rhs_.pad40, sizeof(pad40)); memcpy(pad60, rhs_.pad60, sizeof(pad60)); return *this; }
};

BSMouseDevice* BSMouseDevice_ctor(BSMouseDevice* __restrict self)
{

    {
      Stream s;

      ((uint64_t*)&self->f1c)[0] = 0;
      (&self->f08)[0] = 0x1;
      (&self->f28)[0] = &BSTScatterTableKernel_deadbeef_BSInputDevice;
      (&self->f24)[0] = 0;
      (&self->f38)[0] = 0;
      (&self->f58)[0] = &BSTScatterTableKernel_deadbeef_BSFixedStringCS_uint;
      ((uint64_t*)&self->f4c)[0] = 0;
      ((uint32_t*)&self->f54)[0] = 0;
      (&self->f68)[0] = 0;


      auto t1 = (void**)self;
      (((((t1)))))[0] = &BSMouseDevice_vftable;

      NiMemStream_ctor_uint64(&s, &MouseMapString, 0x9cu);
      BSInputDevice_LoadButtonInfoFromStream_NiBinaryStream(self, &s);
      NiMemStream_dtor(&s);
    }
    return (BSMouseDevice*)(self);
}
}   // namespace ns_BSMouseDevice_ctor

// @f4 0x141b323e0
namespace ns_BSMouseDevice_scalar_deleting_dtor {
extern "C" {
    extern const void* BSInputDevice_vftable[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void BSInputDevice_ClearButtonMap(void* p);
    void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* p);
    void BSTScatterTableBase_dtor_BSInputDevice(void* p);
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

struct Obj {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

Obj* BSMouseDevice_scalar_deleting_dtor(Obj* self, uint32_t flags) {
    self->vptr = BSInputDevice_vftable;
    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor_BSFixedStringCS_uint(&self->m48);
    BSTScatterTableBase_dtor_BSInputDevice(&self->m18);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSMouseDevice_scalar_deleting_dtor
