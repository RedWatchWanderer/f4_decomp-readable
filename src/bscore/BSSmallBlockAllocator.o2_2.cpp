// Functions of bscore/BSSmallBlockAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141b1c120
namespace ns_BSSmallBlockAllocator_dtor {
extern "C" void* BSSmallBlockAllocator_vftable;
extern "C" void* imp_VirtualFree;
extern "C" void* imp_DeleteCriticalSection;
extern "C" void IMemoryStore_dtor(void* self);

struct BSSmallBlockAllocator {
    void* vtable;
    uint8_t unk08[0x1200];
    uint8_t critSection[0x20];
    uint8_t unk1228[0x10];
    void* unk1238;
};

extern "C" void BSSmallBlockAllocator_dtor(BSSmallBlockAllocator* self)
{
    self->vtable = &BSSmallBlockAllocator_vftable;
    void* block = self->unk1238;
    if (block != nullptr) {
        reinterpret_cast<void(__stdcall*)(void*, uint32_t, uint32_t)>(imp_VirtualFree)(block, 0, 0x8000);
    }
    reinterpret_cast<void(__stdcall*)(void*)>(imp_DeleteCriticalSection)(&self->critSection);
    int32_t i = 0x3f;
    uint8_t* p = &self->unk1228[0];
    do {
        p -= 0x48;
        reinterpret_cast<void(__stdcall*)(void*)>(imp_DeleteCriticalSection)(p);
        --i;
    } while (i >= 0);
    IMemoryStore_dtor(self);
}
}   // namespace ns_BSSmallBlockAllocator_dtor
