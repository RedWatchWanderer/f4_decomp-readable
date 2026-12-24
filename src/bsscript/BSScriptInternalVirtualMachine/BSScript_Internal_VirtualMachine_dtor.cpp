#include "f4_common.h"
#include <intrin.h>
typedef uint64_t vfunc_t(...);

class MemoryManager;
class ScatterTable14275b6a0;
void DestroyAllocatedStringPairs(void *, void *);
void BSScript_Internal_VirtualMachine_dtor(uint8_t *self);
class MemoryManager {
    friend void ::BSScript_Internal_VirtualMachine_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class ScatterTable14275b6a0 {
public:
    void Clear();
};

extern uint8_t BSTFreeList_BSScript_Internal_FunctionMessage_vftable;
extern uint8_t BSTMessageQueue_BSScript_Internal_SuspendedStack_vftable;
extern uint8_t BSScript_Internal_VirtualMachine_vftable;
extern uint8_t BSScript_Internal_VirtualMachine_vftable_2;
extern uint8_t BSScript_Internal_VirtualMachine_vftable_3;
extern uint8_t BSScript_Internal_VirtualMachine_vftable_4;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void BSTScatterTableBase_dtor_VatsEffectControl(uint8_t *);
void BSTArray_Clear_BGSGameScriptBroadcastEventMgr(uint8_t *, bool);
void BSTObjectArena_dtor_BGSGameVM_2(uint8_t *);

void BSTArrayBase_dtor(uint8_t *);
void BSTArrayHeapAllocator_Deallocate(uint8_t *);
void BSTArrayHeapAllocator_dtor(uint8_t *);
void BSTScatterTableBase_dtor_BSSystemFileStreamer(uint8_t *);
uint8_t BSScript_IVMObjectBindInterface_dtor(uint8_t *);
uint8_t BSScript_IVMSaveLoadInterface_dtor(uint8_t *);
uint8_t BSScript_IVMDebugInterface_dtor(uint8_t *);
void BSScript_IVirtualMachine_dtor(uint8_t *);
void BSScript_Stack_dtor(uint8_t *);
void BSScript_Internal_ReadableTypeTable_dtor(uint8_t *);
void BSScript_Internal_WritableTypeTable_dtor(uint8_t *);
void BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine(uint8_t *, vfunc_t *, bool);
void BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_3(uint8_t *, vfunc_t *, bool);
void BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_5(uint8_t *, vfunc_t *, bool);
void BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_7(uint8_t *, vfunc_t *, bool);
void BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_8(uint8_t *, vfunc_t *, bool);
void BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_9(uint8_t *, vfunc_t *, bool);
void BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_10(uint8_t *, vfunc_t *, bool);
void BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_11(uint8_t *, vfunc_t *, bool);
void BSTArray_dtor_BSScriptInternalVirtualMachine_3(uint8_t *);
void BSTCommonLLMessageQueue_BSScript_Internal_FunctionMessage_dtor(uint8_t *);
void BSTEventSource_BSScript_StatsEvent_dtor(uint8_t *);

void BSScript_LinkerProcessor_dtor(uint8_t *);
void BSScript_Internal_WritableStringTable_dtor(uint8_t *);
void BSTArray_Clear_BSScriptInternalVirtualMachine(uint8_t *, bool);
void BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Clear(uint8_t *, bool);
void BSTArray_Clear_BSScriptInternalVirtualMachine_2(uint8_t *, bool);
void BSTArray_Clear_BSScriptInternalVirtualMachine_5(uint8_t *, bool);
void BSTArray_Clear_BSScriptInternalVirtualMachine_6(uint8_t *, bool);
void BSTArray_DestructItems_BSScriptInternalVirtualMachine(uint8_t *, uint32_t, uint32_t);
uint64_t BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_9(...);
void BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine(uint64_t *, uint8_t *);
void BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_3(uint64_t *, uint8_t *);
void BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_5(uint64_t *, uint8_t *);
void BSTScatterTableKernel_NoOpFunctor_u_int64_BSScript_Internal_VirtualMachine_LoadedArrayEntry(uint64_t *, uint8_t *);
void BSTScatterTableKernel_NoOpFunctor_u_int64_BSTSmallSharedArray_BSScript_Internal_AttachedScript(uint64_t *, uint8_t *);
void BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_7(uint64_t *, uint8_t *);
void BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_8(uint64_t *, uint8_t *);
extern void (*const BSScript_Internal_VirtualMachine_dtor_data)(uint8_t *);

struct HeapArray {
    uint8_t *data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    void Destroy()
    {
        if (data != 0) {
            BSTArray_DestructItems_BSScriptInternalVirtualMachine((uint8_t *)this, 0, size);
            BSTArrayHeapAllocator_Deallocate((uint8_t *)this);
            size = 0;
        }
        BSTArrayBase_dtor((uint8_t *)&size);
        BSTArrayHeapAllocator_dtor((uint8_t *)this);
    }
};
struct QueueTail {
    const void *vtable;
    uint8_t pad[0x1c80 - 8];
    uint64_t last;
    void Destroy()
    {
        last = 0;
        vtable = &BSTMessageQueue_BSScript_Internal_SuspendedStack_vftable;
    }
};

void BSScript_Internal_VirtualMachine_dtor(uint8_t *self)
{
    uint8_t *v1;
    uint8_t *this_01;
    uint8_t *this_02;

    *(uint8_t ***)self = (uint8_t **)(&BSScript_Internal_VirtualMachine_vftable);
    *(uint8_t ***)(self + 0x10) = (uint8_t **)(&BSScript_Internal_VirtualMachine_vftable_2);
    *(uint8_t ***)(self + 0x18) = (uint8_t **)(&BSScript_Internal_VirtualMachine_vftable_3);
    *(uint8_t ***)(self + 0x20) = (uint8_t **)(&BSScript_Internal_VirtualMachine_vftable_4);
    if (self[0x82bd] != (uint8_t)0x0) {
        BSScript_Internal_VirtualMachine_dtor_data(self + 0x18);
        *(uint64_t *)(*(int64_t *)(self + 0x98) + 8) = 0;
        *(uint64_t *)(*(int64_t *)(self + 0x98) + 0x10) = 0;
        *(uint64_t *)(self + 0xd0) = 0;
        self[0x82bd] = (uint8_t)0x0;
    }
    BSScript_Internal_ReadableTypeTable_dtor((uint8_t *)(self + 0xc038));
    BSScript_Internal_WritableTypeTable_dtor((uint8_t *)(self + 0xc028));
    v1 = *(uint8_t **)(self + 0xc018);
    if (v1 != (uint8_t *)0x0) {
        ::DestroyAllocatedStringPairs((void *)(self + 0xc018), (void *)(v1));
    }
    this_01 = *(uint8_t **)(self + 0xc010);
    if (this_01 != (uint8_t *)0x0) {
        BSTObjectArena_dtor_BGSGameVM_2 (this_01);
        if (MemoryManager_Instance_uiinitFence != 2) {
            ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        ((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(this_01), false);
    }
    BSScript_Internal_WritableStringTable_dtor((uint8_t *)(self + 0xbff8));
    BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_9 ((uint8_t *)(self + 0xbfc0),(vfunc_t *)BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_7,true);
    BSTArray_Clear_BSScriptInternalVirtualMachine((uint8_t *)(self + 0xbf98),true);
    BSTArrayBase_dtor((uint8_t *)(self + 0xbfa8));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0xbf98));
    BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_7 ((uint8_t *)(self + 49000),(vfunc_t *)BSTScatterTableKernel_NoOpFunctor_u_int64_BSScript_Internal_VirtualMachine_LoadedArrayEntry,true);
    BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_11 ((uint8_t *)(self + 0xbf38),BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_9,true);
    ((::ScatterTable14275b6a0 *)((uint8_t *)(self + 0xbf08)))->Clear();
    BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_10 ((uint8_t *)(self + 0xbed8),(vfunc_t *)BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_8,true);
    BSTArray_Clear_BGSGameScriptBroadcastEventMgr((uint8_t *)(self + 0xbeb0),true);
    BSTArrayBase_dtor((uint8_t *)(self + 0xbec0));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0xbeb0));
    BSTArray_Clear_BSScriptInternalVirtualMachine_2((uint8_t *)(self + 0xbe90),true);
    BSTArrayBase_dtor((uint8_t *)(self + 0xbea0));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0xbe90));
    BSTArray_Clear_BSScriptInternalVirtualMachine_5((uint8_t *)(self + 0xbe68),true);
    BSTArrayBase_dtor((uint8_t *)(self + 0xbe78));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0xbe68));
    BSTArray_Clear_BGSGameScriptBroadcastEventMgr((uint8_t *)(self + 0xbe40),true);
    BSTArrayBase_dtor((uint8_t *)(self + 0xbe50));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0xbe40));
    BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_8 ((uint8_t *)(self + 0xbe08),(vfunc_t *)BSTScatterTableKernel_NoOpFunctor_u_int64_BSTSmallSharedArray_BSScript_Internal_AttachedScript,true);
    this_02 = *(uint8_t **)(self + 0xbde8);
    if (this_02 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)this_02) == 0) {
            BSScript_Stack_dtor(this_02);
            if (MemoryManager_Instance_uiinitFence != 2) {
                ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(this_02), false);
        }
    }
    BSTArray_Clear_BSScriptInternalVirtualMachine_6((uint8_t *)(self + 0xbdd0),true);
    BSTArrayBase_dtor((uint8_t *)(self + 0xbde0));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0xbdd0));
    BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine ((uint8_t *)(self + 0xbd98),(vfunc_t *)BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine,true);
    BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine ((uint8_t *)(self + 0xbd68),(vfunc_t *)BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine,true);
    BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Clear((uint8_t *)(self + 0xbd18),true);
    BSTArrayBase_dtor((uint8_t *)(self + 0xbd28));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0xbd18));
    BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_Clear((uint8_t *)(self + 0xbd00),true);
    BSTArrayBase_dtor((uint8_t *)(self + 0xbd10));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0xbd00));
    ((QueueTail *)(self + 0xa000))->Destroy();
    ((QueueTail *)(self + 0x8300))->Destroy();
    if (*(int64_t *)(self + 0x82a0) != 0) {
        BSTArrayHeapAllocator_Deallocate((uint8_t *)(self + 0x82a0));
        *(uint32_t *)(self + 0x82b0) = 0;
    }
    BSTArrayBase_dtor((uint8_t *)(self + 0x82b0));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0x82a0));
    ((HeapArray *)(self + 0x8288))->Destroy();
    BSTCommonLLMessageQueue_BSScript_Internal_FunctionMessage_dtor ((uint8_t *)(self + 0x8260));
    *(uint8_t ***)(self + 0x248) = (uint8_t **)(&BSTFreeList_BSScript_Internal_FunctionMessage_vftable);
    BSTArray_dtor_BSScriptInternalVirtualMachine_3 ((uint8_t *)(self + 0x228));
    BSTScatterTableBase_dtor_BSSystemFileStreamer ((uint8_t *)(self + 0x200));
    BSTScatterTableBase_dtor_VatsEffectControl ((uint8_t *)(self + 0x1d0));
    BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_5 ((uint8_t *)(self + 0x1a0),(vfunc_t *)BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_5,true);
    BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_3 ((uint8_t *)(self + 0x170),(vfunc_t *)BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_3,true);
    BSScript_LinkerProcessor_dtor((uint8_t *)(self + 200));
    BSTEventSource_BSScript_StatsEvent_dtor((uint8_t *)(self + 0x28));
    BSScript_IVMDebugInterface_dtor(self + 0x20);
    BSScript_IVMSaveLoadInterface_dtor(self + 0x18);
    BSScript_IVMObjectBindInterface_dtor(self + 0x10);
    BSScript_IVirtualMachine_dtor((uint8_t *)self);
    return;
}
