// Functions of game/interface/companionapp/commands/ClearIdleCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1409f7cb0
namespace ns_ClearIdleCommand_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x18];
	unsigned char uiValue;
};
extern void* ClearIdleCommand_vftable[];
void PipboyCommand_ctor(Object* apThis);

Object* ClearIdleCommand_ctor(Object* apThis)
{
	PipboyCommand_ctor(apThis);
	apThis->pVtable = ClearIdleCommand_vftable;
	apThis->uiValue = 1;
	return apThis;
}
}   // namespace ns_ClearIdleCommand_ctor

// @f4 0x1409f7ce0
namespace ns_ClearIdleCommand_DoExecute {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void BSIdleInputWatcher_ResetInputTime(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
void PipboyCommandResult_ctor(unsigned __int64, unsigned int, unsigned char, unsigned int);

void ClearIdleCommand_DoExecute(Object* apThis)
{
	unsigned __int64 v0 = BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
	if (v0)
	{
	BSIdleInputWatcher_ResetInputTime(v0);
	}
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r2 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
	if (r2)
	{
	PipboyCommandResult_ctor(r2, apThis->u8, 1, 0);
	return;
	}
}
}   // namespace ns_ClearIdleCommand_DoExecute

// @f4 0x1409f7d60
namespace ns_ClearIdleCommand_scalar_deleting_dtor {
struct PipboyCommand;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void PipboyCommand_dtor(PipboyCommand* command);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

PipboyCommand* ClearIdleCommand_scalar_deleting_dtor(PipboyCommand* command, uint32_t deleteFlags)
{
    PipboyCommand_dtor(command);
    if (deleteFlags & 1)
        ReleaseMemory(command);
    return command;
}
}   // namespace ns_ClearIdleCommand_scalar_deleting_dtor
