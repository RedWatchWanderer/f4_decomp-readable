// Functions of game/magic/CommandEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"

// @f4 0x140c57f40
namespace ns_lambda_3917b636_operator_call_CommandEffect {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_CommandEffect(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_CommandEffect

// @f4 0x140c57f90
namespace ns_lambda_4b841932_operator_call_CommandEffect {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_CommandEffect(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_CommandEffect

// @f4 0x140c57fe0
namespace ns_CommandEffect_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x90];
	volatile unsigned int uiValue;
};
extern void* CommandEffect_vftable[];
void ActiveEffect_ctor(Object* apThis);

Object* CommandEffect_ctor(Object* apThis)
{
	ActiveEffect_ctor(apThis);
	apThis->pVtable = CommandEffect_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_CommandEffect_ctor
