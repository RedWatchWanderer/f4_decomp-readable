// Functions of game/interface/menus/TerminalMenu in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRINGCS_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRINGCS_SPECIAL_MEMBERS
#include "f4_common.h"
#include <string.h>
#include "shared/BlockPool.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/HashMap.h"
#include "shared/NodeQueue.h"
#include "shared/PoolBlock.h"
#include "shared/QueueNode.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "BSTScatterTable.h"
#include "types/BSFixedStringCS.h"
#include "BSTObjectArena.h"

// @f4 0x140bd3040  bscore/BSTObjectArena.h:105
template void BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);

// @f4 0x140bd30d0  bscore/BSTObjectArena.h:72
template void* BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Reserve();

// @f4 0x140bd3170  game/interface/menus/TerminalMenu.cpp:145
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int uiMode;
	char pad14[0x4];
	unsigned __int64 uiTimeout;
};

extern char TerminalRunResultsCallback_RunCallbackCS[];
extern char TerminalRunResultsCallback_sCallbackTypeC[];
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
unsigned __int64 InterfaceStrings_QTerminalMenu();
void BSUIMessageData_SendUIStringUIntMessage(unsigned __int64, unsigned int, void*, unsigned int);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

void TerminalRunResultsCallback_Run(Object* apThis)
{
	EnterCriticalSection(TerminalRunResultsCallback_RunCallbackCS);
	if (apThis->uiTimeout)
	{
	unsigned int u102 = apThis->uiMode;
	if (u102 < 8)
	{
	unsigned __int64 terminalMenu = InterfaceStrings_QTerminalMenu();
	BSUIMessageData_SendUIStringUIntMessage(terminalMenu, UIMT_USER_EVENT, TerminalRunResultsCallback_sCallbackTypeC, u102);
	}
	}
	apThis->uiMode = 0xffffffff;
	apThis->uiTimeout = 0;
	LeaveCriticalSection(TerminalRunResultsCallback_RunCallbackCS);
}

// @f4 0x140bd31e0  game/interface/menus/TerminalMenu.cpp:142
void REFREventCallbacks_IEventCallback_Save();

void TerminalRunResultsCallback_Save(void)
{
    REFREventCallbacks_IEventCallback_Save();
}

// @f4 0x140bd31f0  bscore/bsstring.h:717
struct StaticString {
    char pMemberString[0x15];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* apString, size_t auiMaxLen);
};


bool StaticString::Set(const char* apString, size_t auiMaxLen) {
    size_t slen = apString ? strlen(apString) : 0;
    if (!auiMaxLen) {
        auiMaxLen = slen + 1;
    } else {
        ++auiMaxLen;
    }
    if (auiMaxLen > sMaxLen) {
        pString = pMemberString;
        sMaxLen = 0x15;
        if (auiMaxLen > 0x15) {
            auiMaxLen = 0x15;
        }
    }
    if (auiMaxLen <= slen) {
        slen = auiMaxLen - 1;
    }
    if (pString) {
        if (apString) {
            if (sMaxLen >= 1) {
                size_t copyCap = (sMaxLen < slen) ? sMaxLen : slen;
                if (apString + slen > pString && pString + copyCap > apString) {
                    memmove_s(pString, copyCap, apString, slen);
                } else {
                    memcpy_s(pString, copyCap, apString, slen);
                }
                pString[slen] = '\0';
                sLen = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                sLen = 0;
            }
        } else if (auiMaxLen) {
            *pString = '\0';
            sLen = 0;
        } else {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
    }
    return slen != 0;
}

// @f4 0x140bd32f0  game/interface/menus/TerminalMenu.cpp:90
void BGSTerminal_MenuItem_SetDisplayResult();
void* BSFixedString_ctor_char(void*, const char*);
void BSFixedString_dtor(void*);
void BSUIMessageData_SendUIStringMessage(void*, int, void*);

void HolotapeMenuItemHandler_SetActiveHolotape()
{
    __declspec(align(16)) __int64 text;
    __int64 menu;
    BGSTerminal_MenuItem_SetDisplayResult();
    void* result2 = BSFixedString_ctor_char(&text, "SetHolotapeButtonText");
    BSUIMessageData_SendUIStringMessage(BSFixedString_ctor_char(&menu, "TerminalMenuButtons"), UIMT_USER_EVENT, result2);
    BSFixedString_dtor(&menu);
    BSFixedString_dtor(&text);
}

// @f4 0x140bd3360  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<void*, unsigned int>::TableKernel::SetAt(BSTDefaultScatterTable<void*, unsigned int>::TableEntry*, unsigned int, BSTDefaultScatterTable<void*, unsigned int>::TableEntry*);

// @f4 0x140bd34b0  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
template bool BSTDefaultScatterTable<void*, unsigned int>::TableBase::SetAtImpl(void* const&, const unsigned int&);

// @f4 0x140bd35c0  shared/tesforms/world/TESObjectREFR_Events.h:115
// Replaces the item held at +0x58; when one was held, the new item is first told about it (virtual slot 4).
struct Item
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void SetNext(Item* a_previous);
};

struct ItemSlot
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	Item* pNext;

	void REFREventCallbacks_ConcreteEventCallbackFactory_SetNext_TerminalRunResultsCallback(Item* apFactory);
};

void ItemSlot::REFREventCallbacks_ConcreteEventCallbackFactory_SetNext_TerminalRunResultsCallback(Item* apFactory)
{
	if (pNext)
		apFactory->SetNext(pNext);
	pNext = apFactory;
}

// @f4 0x140bd3690  bscore/BSTArray.inl:1300
namespace ns_BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_Swap {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct BSTArray_HackingGame_WordMapping {
    Record16* pBuffer;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_Swap(BSTArray_HackingGame_WordMapping* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->pBuffer + aiIndex1, object->pBuffer + aiIndex2, &result, sizeof(Record16));
}
}   // namespace ns_BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_Swap

// @f4 0x140bd3710  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_HackingGame_WordMapping_16_Swap {
namespace HackingGame {
struct WordMapping;
}

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(HackingGame::WordMapping* a, HackingGame::WordMapping* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_HackingGame_WordMapping_16_Swap(HackingGame::WordMapping* apItem1, HackingGame::WordMapping* apItem2)
{
    Scratch tempBuffer;
    BSTArrayInternal_SwapElements(apItem1, apItem2, &tempBuffer, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_HackingGame_WordMapping_16_Swap

// @f4 0x140bd3760  bscore/BSTObjectArena.h:555
template BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32>::begin() const;
