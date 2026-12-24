// Functions of Havok/physics/physics/classes/reflections/hknpPhysicsSceneDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>

// @f4 0x141e07000
namespace ns_hknpRefWorldCinfo_scalar_deleting_dtor {
void hknpWorldCinfo_dtor(void* self);

extern char hkBaseObject_vftable;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Object
{
    void* vtable;
    char unk08[0x2];
    uint16_t unk0a;
};

struct TlsHolder
{
    char pad00[0x58];
    void* unk58;
};

struct TlsVtable
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

Object* hknpRefWorldCinfo_scalar_deleting_dtor(Object* self, int flags)
{
    hknpWorldCinfo_dtor((char*)self + 0x10);
    self->vtable = &hkBaseObject_vftable;

    if (flags & 1)
    {
        uint32_t size = 0x110;
        uint16_t stored = self->unk0a;
        if (stored != 0xffff)
            size = stored;

        TlsHolder* holder = (TlsHolder*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        TlsVtable* vtbl = (TlsVtable*)holder->unk58;
        vtbl->unk10(self, size);
    }

    return self;
}
}   // namespace ns_hknpRefWorldCinfo_scalar_deleting_dtor
