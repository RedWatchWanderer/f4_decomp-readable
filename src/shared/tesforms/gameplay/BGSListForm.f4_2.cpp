// Functions of shared/tesforms/gameplay/BGSListForm in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1404b09d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSListForm_RemoveAllScriptAddedForms {
// BGSListForm::RemoveAllScriptAddedForms
// src: PC_PDB_2019 0x1404b09d0
// src: New Vegas twin BGSListForm::RemoveAllScriptAddedForms (fnv_decomp fallout_shared/bgslistform.cpp), CC0
#define BSTARRAY_SPECIAL_MEMBERS

// MemoryManager's singleton storage and its init fence.
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	~BSTArray()
	{
		if (Allocator::data)
		{
			Allocator::Deallocate();
			size = 0;
		}
	}

	void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
	{
		uint32_t uiRemaining = size - auiIndex - auiCount;
		uint32_t uiMove = uiRemaining < auiCount ? uiRemaining : auiCount;
		MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
		size -= auiCount;
	}

	static void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
};

class TESForm;

class BGSListForm
{
public:
	void RemoveAllScriptAddedForms();

	uint8_t pad00[0x20];
	BSTArray<TESForm*> ArrayOfForms;            // 20
	BSTArray<uint32_t>* pScriptAddedTempFormA;   // 38
	uint32_t iScriptAddedFormCount;              // 40
};

void BGSListForm::RemoveAllScriptAddedForms()
{
	if (pScriptAddedTempFormA)
	{
		iScriptAddedFormCount -= pScriptAddedTempFormA->size;
		delete pScriptAddedTempFormA;
		pScriptAddedTempFormA = 0;
	}
	uint32_t uiIndex = ArrayOfForms.size - iScriptAddedFormCount;
	while (iScriptAddedFormCount)
	{
		ArrayOfForms.RemoveFast(uiIndex);
		--iScriptAddedFormCount;
	}
}
}   // namespace ns_BGSListForm_RemoveAllScriptAddedForms
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
