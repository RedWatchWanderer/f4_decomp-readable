// Functions of shared/tesforms/gameplay/TESGlobal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x1404def70
namespace ns_TESGlobal_ctor {
extern uint8_t TESGlobal_vftable[];
void TESForm_ctor();

uint64_t * TESGlobal_ctor(uint64_t *argument1)

{
  TESForm_ctor();
  *argument1 = (uint64_t)TESGlobal_vftable;
  argument1[4] = 0;
  *(uint32_t *)(argument1 + 5) = 0;
  *(uint32_t *)(argument1 + 6) = 0;
  *(uint8_t *)((int64_t)argument1 + 0x1a) = 0xb;
  return argument1;
}
}   // namespace ns_TESGlobal_ctor

// @f4 0x1404defb0
namespace ns_TESGlobal_dtor {
extern "C" void TESForm_ClearData(void* self);
extern "C" void TESForm_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* TESGlobal_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct TESGlobal {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void TESGlobal_dtor(TESGlobal* self)
{
    self->vtable = &TESGlobal_vftable;
    TESForm_ClearData(self);
    void* ptr = self->unk20;
    if (ptr != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
        self->unk20 = nullptr;
    }
    TESForm_dtor(self);
}
}   // namespace ns_TESGlobal_dtor
