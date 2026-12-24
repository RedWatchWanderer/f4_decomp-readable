// Functions of game/magic/DualValueModifierEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140c5cc80
namespace ns_DualValueModifierEffect_Instantiate {
// DualValueModifierEffect_Instantiate: 173 bytes.
// Allocates a 0xb8-byte object through the memory manager, constructs it with
// the three given arguments, and returns it.  The allocation runs under the
// engine's 0x5c memory context.

extern __declspec(thread) int etMemContextS_2;

extern MemoryManager MemoryManager_Instance_cbuffer;      // MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;           // MemoryManager::FlagsMemoryManager
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* flags);
extern void* DualValueModifierEffect_ctor(void* object, void* owner, void* value, void* extra);

// Allocation context scope: stores the previous tag and restores it on exit.
struct AllocationTagScope
{
    int previous;

    AllocationTagScope(int tag)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = tag;
    }

    ~AllocationTagScope()
    {
        etMemContextS_2 = previous;
    }
};

void* DualValueModifierEffect_Instantiate(void* owner, void* value, void* extra)
{
    AllocationTagScope scope(0x5c);

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* memory = MemoryManager_Instance_cbuffer.Allocate(0xb8, 0, false);
    if (memory) {
        memory = DualValueModifierEffect_ctor(memory, owner, value, extra);
    }

    return memory;
}
}   // namespace ns_DualValueModifierEffect_Instantiate
