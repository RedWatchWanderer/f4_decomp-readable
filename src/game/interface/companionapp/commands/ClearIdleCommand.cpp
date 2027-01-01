// Functions of game/interface/companionapp/commands/ClearIdleCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "types/ClearIdleCommand.h"

// @f4 0x1409f7cb0  game/interface/companionapp/commands/ClearIdleCommand.cpp:29
namespace ns_ClearIdleCommand_ctor {
struct ClearIdleCommand
{
	void** pVtable;
	char pad08[0x18];
	unsigned char IsReadOnly;
};
extern void* ClearIdleCommand_vftable[];
void PipboyCommand_ctor(ClearIdleCommand* apThis);

ClearIdleCommand* ClearIdleCommand_ctor(ClearIdleCommand* apThis)
{
	PipboyCommand_ctor(apThis);
	apThis->pVtable = ClearIdleCommand_vftable;
	apThis->IsReadOnly = 1;
	return apThis;
}
}   // namespace ns_ClearIdleCommand_ctor

// @f4 0x1409f7ce0  game/interface/companionapp/commands/ClearIdleCommand.cpp:35
namespace ns_ClearIdleCommand_DoExecute {


extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
void BSIdleInputWatcher_ResetInputTime(unsigned __int64);
void PipboyCommandResult_ctor(unsigned __int64, unsigned int, unsigned char, unsigned int);

void ClearIdleCommand_DoExecute(ClearIdleCommand* apThis)
{
	if (BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher)
	{
	BSIdleInputWatcher_ResetInputTime(BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher);
	}
	unsigned __int64 r2 = (unsigned __int64)MemoryManager::Instance().Allocate(0x10, 0, false);
	if (r2)
	{
	PipboyCommandResult_ctor(r2, apThis->uiId, 1, 0);
	return;
	}
}
}   // namespace ns_ClearIdleCommand_DoExecute

// @f4 0x1409f7d60
struct PipboyCommand;

void PipboyCommand_dtor(PipboyCommand* command);

inline void ReleaseMemory(void* memory)
{
    MemoryManager::Instance().Deallocate(memory, false);
}

PipboyCommand* ClearIdleCommand_scalar_deleting_dtor(PipboyCommand* command, uint32_t deleteFlags)
{
    PipboyCommand_dtor(command);
    if (deleteFlags & 1)
        ReleaseMemory(command);
    return command;
}
