// Functions of bssystemutilities/BSMsgDialogSystemUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d7e0
namespace ns_BSMsgDialogSystemUtility_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSMsgDialogSystemUtility_vftable[];
}

void BSMsgDialogSystemUtility_dtor(void* self)
{
    *(void**)self = BSMsgDialogSystemUtility_vftable;
}
}   // namespace ns_BSMsgDialogSystemUtility_dtor

// @f4 0x14292d800
namespace ns_BSMsgDialogSystemUtility_ctor {
struct Object
{
	void** pVtable;
	unsigned int u8;
	unsigned char uc;
	char pad0d[0x3];
	unsigned __int64 u10;
};
extern void* BSMsgDialogSystemUtility_vftable[];

Object* BSMsgDialogSystemUtility_ctor(Object* apThis)
{
	apThis->pVtable = BSMsgDialogSystemUtility_vftable;
	apThis->u8 = 0;
	apThis->uc = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace ns_BSMsgDialogSystemUtility_ctor

// @f4 0x14292d820
namespace ns_BSMsgDialogSystemUtility_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSMsgDialogSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSMsgDialogSystemUtility
{
public:
	virtual ~BSMsgDialogSystemUtility() {}

	void* BSMsgDialogSystemUtility_scalar_deleting_dtor(unsigned int flags);
};

void* BSMsgDialogSystemUtility::BSMsgDialogSystemUtility_scalar_deleting_dtor(unsigned int flags)
{
	this->BSMsgDialogSystemUtility::~BSMsgDialogSystemUtility();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSMsgDialogSystemUtility_scalar_deleting_dtor

// @f4 0x14292d870
namespace ns_BSMsgDialogSystemUtility_DisplayMessage {
class BSMsgDialogSystemUtility;

void BSMsgDialogSystemUtility_DisplayMessage(BSMsgDialogSystemUtility*)
{
}
}   // namespace ns_BSMsgDialogSystemUtility_DisplayMessage

// @f4 0x14292d880
namespace ns_BSMsgDialogSystemUtility_IncrementProgressBar {
class BSMsgDialogSystemUtility;

void BSMsgDialogSystemUtility_IncrementProgressBar(BSMsgDialogSystemUtility*)
{
}
}   // namespace ns_BSMsgDialogSystemUtility_IncrementProgressBar

// @f4 0x14292d890
namespace ns_BSMsgDialogSystemUtility_ResetProgressBar {
class BSMsgDialogSystemUtility;

void BSMsgDialogSystemUtility_ResetProgressBar(BSMsgDialogSystemUtility*)
{
}
}   // namespace ns_BSMsgDialogSystemUtility_ResetProgressBar

// @f4 0x14292d8a0
namespace ns_BSMsgDialogSystemUtility_RunDialog {
class BSMsgDialogSystemUtility;

int BSMsgDialogSystemUtility_RunDialog(const BSMsgDialogSystemUtility*)
{
    return 0;
}
}   // namespace ns_BSMsgDialogSystemUtility_RunDialog

// @f4 0x14292d8b0
namespace ns_BSMsgDialogSystemUtility_SetProgressBarText {
class BSMsgDialogSystemUtility;

void BSMsgDialogSystemUtility_SetProgressBarText(BSMsgDialogSystemUtility*)
{
}
}   // namespace ns_BSMsgDialogSystemUtility_SetProgressBarText
