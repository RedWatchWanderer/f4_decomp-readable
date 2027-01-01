// Functions of game/interface/menus/TerminalMenu in the original source (src: PDB 1.10.155).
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

// @f4 0x140bd3040  bscore/BSTObjectArena.h:105
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BSFixedStringCS(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->pCurrAddPos = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}

// @f4 0x140bd30d0  bscore/BSTObjectArena.h:72
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}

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
    return;
}

// @f4 0x140bd31f0  bscore/bsstring.h:717
struct StaticString {
    char pMemberString[0x15];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* src, size_t maxLen);
};


bool StaticString::Set(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > sMaxLen) {
        pString = pMemberString;
        sMaxLen = 0x15;
        if (maxLen > 0x15) {
            maxLen = 0x15;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (pString) {
        if (src) {
            if (sMaxLen >= 1) {
                size_t copyCap = (sMaxLen < slen) ? sMaxLen : slen;
                if (src + slen > pString && pString + copyCap > src) {
                    memmove_s(pString, copyCap, src, slen);
                } else {
                    memcpy_s(pString, copyCap, src, slen);
                }
                pString[slen] = '\0';
                sLen = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                sLen = 0;
            }
        } else if (maxLen) {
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
    void* result3 = BSFixedString_ctor_char(&menu, "TerminalMenuButtons");
    BSUIMessageData_SendUIStringMessage(result3, UIMT_USER_EVENT, result2);
    BSFixedString_dtor(&menu);
    BSFixedString_dtor(&text);
}

// @f4 0x140bd3360  bscore/BSTScatterTable.h:370
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t Key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TerminalMenu_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_TerminalMenu(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TerminalMenu_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* phead = &entries[hash & (capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(Entry), entry, sizeof(Entry));
            phead->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_TerminalMenu(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, phead->Key, 0);
            Entry* pcoll = &entries[existingHash & (capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = phead->next;
                phead->next = freeSlot;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), phead, sizeof(Entry));
                pcoll->next = freeSlot;
                memcpy_s(phead, sizeof(Entry), entry, sizeof(Entry));
                phead->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}

// @f4 0x140bd34b0  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TerminalMenu(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TerminalMenu(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TerminalMenu_2(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TerminalMenu(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_TerminalMenu(map);
}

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
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->pCurrAddPos;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->pCurrHeadPos : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->pCurrHeadPos == container->pCurrAddPos ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
