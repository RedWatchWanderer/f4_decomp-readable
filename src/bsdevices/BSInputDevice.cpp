// Functions of bsdevices/BSInputDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include <windows.h>
#include <stdio.h>
#include "shared/FixedStr.h"
#include "shared/HashMap.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "shared/NoOpFunctor.h"
#include "shared/FixedString.h"
#include "types/BSFixedStringCS.h"
#include "types/BSInputEventQueue.h"
#include "shared/NiBinaryStream.h"
#include "layout/BSFixedStringCS.h"

// @f4 0x141b2f9b0  bsdevices/BSInputDevice.cpp:118
namespace ns_BSInputDevice_GetButtonNameFromID {
struct BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr
{
    uint32_t Key;                     // 0x00
    void* Value;                      // 0x08
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pNext;        // 0x10: null when the slot is empty
};

struct BSTDefaultScatterTable
{
    uint32_t pad00;
    uint32_t uiSize;                // 0x04: power of two
    uint32_t uiFree;                    // 0x08
    uint32_t pad0c;
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pTerminator;    // 0x10: end of a chain
    uint64_t pad18;
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pTable;     // 0x20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSFixedStringCS_operator_assign(void* out, void* value);

inline BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* Find(BSTDefaultScatterTable* table, BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* entries, uint32_t hash, uint32_t key)
{
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* result = 0;
    if (entries)
    {
        BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* entry = &entries[hash & (table->uiSize - 1)];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->Key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }
    return result;
}

struct BSInputDevice
{
    char pad00[0x18];
    BSTDefaultScatterTable table;        // 0x18

    bool BSInputDevice_GetButtonNameFromID(int id, void* out);
};

bool BSInputDevice::BSInputDevice_GetButtonNameFromID(int id, void* aOutName)
{
    uint32_t key = id;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* entry = Find(&table, table.pTable, hash, key);
    bool found = entry != 0;
    if (found)
        BSFixedStringCS_operator_assign(aOutName, entry->Value);
    return found;
}
}   // namespace ns_BSInputDevice_GetButtonNameFromID

// @f4 0x141b2fa50  bsdevices/BSInputDevice.cpp:132
namespace ns_BSInputDevice_GetButtonIDFromName {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aCRC, unsigned __int64 auiData, unsigned int auiSeed);
} // namespace BSCRC32

namespace BSStringPool {
struct Entry;
}


struct ButtonNameIDEntry {
    BSFixedStringCS key;
    unsigned int value;
    ButtonNameIDEntry* pNext;
};

class ButtonNameIDHashMap {
public:
    __forceinline ButtonNameIDEntry* Find(const BSFixedStringCS& aKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        if (!pTable) {
            return nullptr;
        }
        ButtonNameIDEntry* pEntry = &pTable[uiHash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->pNext) {
            return nullptr;
        }
        ButtonNameIDEntry* pFound = nullptr;
        do {
            if (pEntry->key.pData == aKey.pData) {
                pFound = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return pFound;
    }

    __forceinline bool GetAt(const BSFixedStringCS& aKey, unsigned int& arValue) const {
        const ButtonNameIDEntry* pEntry = Find(aKey);
        if (pEntry) {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    void* pUnknown00;
    unsigned int uiUnknown08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ButtonNameIDEntry* pSentinel;
    void* pUnknown20;
    ButtonNameIDEntry* pTable;
};

class BSInputDevice {
public:
    virtual ~BSInputDevice();

    unsigned int GetButtonIDFromName(const BSFixedStringCS& arButtonName) const;

    int eDeviceType;
    int _DeviceID;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* DeviceButtons_pTerminator;
    void* pUnknown30;
    void* DeviceButtons_pTable;
    ButtonNameIDHashMap ButtonNameIDMap;
};

// src: PC_PDB_2019 0x141b2fa50
unsigned int BSInputDevice::GetButtonIDFromName(const BSFixedStringCS& arButtonName) const {
    unsigned int uiID = 0xFFFFFFFF;
    ButtonNameIDMap.GetAt(arButtonName, uiID);
    return uiID;
}
}   // namespace ns_BSInputDevice_GetButtonIDFromName

// @f4 0x141b2fae0  bsdevices/BSInputDevice.cpp:143
namespace ns_BSInputDevice_GetKeyCodeFromID {
struct BSInputDevice;
struct Arg2;
struct InputButton;

void BSCRC32_GenerateCRC_2(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int Key;
	InputButton* value;
	HashEntry0* pNext;
};

struct BSTHashMap
{
	char pad00[0xc];
	unsigned int uiSize;
	char pad10[0x8];
	HashEntry0* pTerminator;
	char pad20[0x8];
	HashEntry0* pTable;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(BSTHashMap& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_2(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.pTable)
	{
		HashEntry0* entry = &aTable.pTable[hash & (aTable.uiSize - 1)];
		if (entry && entry->pNext)
		{
			do
			{
				if (entry->Key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->pNext;
			} while (entry && entry != aTable.pTerminator);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(BSTHashMap& aTable, unsigned int arKey, InputButton*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

#pragma pack(push, 1)
struct BSInputDevice
{
	char pad00[0x10];
	BSTHashMap DeviceButtons;
    unsigned char GetKeyCodeFromID(int auiArg1, Arg2* apArg2);
};
#pragma pack(pop)

struct Arg2
{
	unsigned int u0;
};

struct InputButton
{
	char pad00[0xc];
	unsigned int uc;
};

unsigned char BSInputDevice::GetKeyCodeFromID(int aiButtonID, Arg2* auiOutCode)
{
	InputButton* pbutton;
	bool r0 = Get(DeviceButtons, (unsigned int)aiButtonID, pbutton);
	if (r0)
	{
	auiOutCode->u0 = pbutton->uc;
	}
	return r0;
}
}   // namespace ns_BSInputDevice_GetKeyCodeFromID

// @f4 0x141b2fb80  bsdevices/BSInputDevice.cpp:23
extern "C" {
void memset_2(void* dst, int val, unsigned int count);
void BSInputDevice_ClearButtonMap(void* device);
void* NiBinaryStream_GetLine(void* stream, char* buffer, unsigned int size);
void BSInputDevice_ParseFileLine(void* device, char* line, int lineNumber);
}

// BSInputDevice::LoadButtonInfoFromStream  // src: PDB 1.10.155
char BSInputDevice_LoadButtonInfoFromStream(void* device, void* arStream)
{
	if (((NiBinaryStream *)arStream)->operator bool())
	{
		char pbufferA[1024];
		pbufferA[0] = 0;
		memset_2(&pbufferA[1], 0, 0x3ff);

		unsigned int uiFileLine = 1;
		BSInputDevice_ClearButtonMap(device);

		if (NiBinaryStream_GetLine(arStream, pbufferA, 0x400) != nullptr)
		{
			long long mask = 0x100002600i64;
			do
			{
				unsigned char first = (unsigned char)pbufferA[0];
				if (first != 0)
				{
					if (first == '/')
					{
						if (pbufferA[1] == '/')
							goto nextLine;
					}
					else if (first <= 0x20 && (mask & (1i64 << first)) != 0)
					{
						goto nextLine;
					}
					BSInputDevice_ParseFileLine(device, pbufferA, uiFileLine);
				}
			nextLine:
				++uiFileLine;
			} while (NiBinaryStream_GetLine(arStream, pbufferA, 0x400) != nullptr);
		}
		return 1;
	}
	return 0;
}

// @f4 0x141b2fc90  bsdevices/BSInputDevice.cpp:55
struct Localm38;

struct Localm38
{
	char pad00[0x30];
};

void BSResourceNiBinaryStream_ctor_char(void*, unsigned __int64, unsigned int, unsigned int, unsigned char);
unsigned char BSInputDevice_LoadButtonInfoFromStream_NiBinaryStream(unsigned __int64, void*);
void BSResourceNiBinaryStream_dtor(void*);

unsigned char BSInputDevice_LoadButtonInfoFromFile(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Localm38 kLocalm38;
	if (auiArg1)
	{
	BSResourceNiBinaryStream_ctor_char(&kLocalm38, auiArg1, 0, 0, 0);
	unsigned char bsuccess = BSInputDevice_LoadButtonInfoFromStream_NiBinaryStream(auiArg0, &kLocalm38);
	unsigned int v0 = (unsigned char)bsuccess;
	BSResourceNiBinaryStream_dtor(&kLocalm38);
	return (unsigned char)(unsigned char)v0;
	}
	return 0;
}

// @f4 0x141b2ffb0  bsdevices/BSInputDevice.cpp:155
namespace ns_BSInputDevice_ClearButtonMap {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

class BSFixedStringCS
{
public:
    ~BSFixedStringCS() throw();
    const char* data;
};

struct InputButton
{
    BSFixedStringCS name;
    char rest[0x38];
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_uint(void* entry, void* value) throw();

struct ButtonEntry
{
    uint32_t key;
    InputButton* value;       // 0x08
    void* next;                         // 0x10
};

struct NameEntry
{
    BSFixedStringCS key;                // 0x00
    uint32_t value;                     // 0x08
    void* next;                         // 0x10
};

template <class Entry>
struct ScatterTable
{
    char pad00[0xc];
    uint32_t capacity;      // 0x0c
    uint32_t free;          // 0x10
    uint32_t freeIndex;     // 0x14
    Entry* sentinel;        // 0x18
    char allocator[8];      // 0x20
    Entry* entries;         // 0x28
};

class BSInputDevice
{
public:
    void ClearButtonMap();

    char pad00[0x10];
    ScatterTable<ButtonEntry> DeviceButtons;    // 0x10
    ScatterTable<NameEntry> ButtonNameIDMap;    // 0x40
};

// src: PC_PDB_2019 0x141b2ffb0
void BSInputDevice::ClearButtonMap()
{
    ScatterTable<ButtonEntry>* buttons = &DeviceButtons;
    ButtonEntry* entry = buttons->entries;
    if (entry)
    {
        uint32_t remaining = buttons->capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                InputButton* button = entry->value;
                if (button)
                {
                    button->name.~BSFixedStringCS();
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Instance_cbuffer.Deallocate(button, false);
                }
                entry->next = 0;
            }
            ++entry;
        }
    }
    else
    {
        buttons->capacity = 0;
    }
    buttons->free = buttons->capacity;
    buttons->freeIndex = buttons->capacity;

    ScatterTable<NameEntry>* names = &ButtonNameIDMap;
    NameEntry* name = names->entries;
    if (name)
    {
        uint32_t remaining = names->capacity;
        while (remaining)
        {
            --remaining;
            if (name->next)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_uint(name, &name->value);
                name->next = 0;
                name->key.~BSFixedStringCS();
            }
            ++name;
        }
    }
    else
    {
        names->capacity = 0;
    }
    names->free = names->capacity;
    names->freeIndex = names->capacity;
}
}   // namespace ns_BSInputDevice_ClearButtonMap

// @f4 0x141b300c0  bsdevices/BSInputDevice.cpp:167
namespace ns_BSInputDevice_CreateButtonEvent_bool {
namespace BSCRC32 {
void GenerateCRC(unsigned& crc, unsigned value, unsigned seed);
}

enum INPUT_DEVICE : int;


extern BSInputEventQueue* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;


class BSInputDevice {
public:
    virtual ~BSInputDevice();

protected:
    void CreateButtonEvent(int buttonId, float deltaTime, bool wasPressed, bool isPressed);

private:
    struct InputButton {
        BSFixedStringCS name;
        float heldTime;
        float repeatDelay;
    };

    struct ButtonMap {
        struct Entry {
            unsigned id;
            InputButton* button;
            Entry* next;
        };

        bool GetAt(unsigned id, InputButton*& button) const
        {
            unsigned crc;
            BSCRC32::GenerateCRC(crc, id, 0);
            const Entry* match = nullptr;
            Entry* entry = entries ? entries + ((capacity - 1) & crc) : nullptr;
            if (entry && entry->next) {
                do {
                    if (entry->id == id) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
            const bool found = match != nullptr;
            if (found)
                button = match->button;
            return found;
        }

        unsigned reserved;
        unsigned capacity;
        unsigned freeCount;
        unsigned lastFree;
        Entry* sentinel;
        uintptr_t allocatorState;
        Entry* entries;
    };

    INPUT_DEVICE eDeviceType;
    int _DeviceID;
    uintptr_t buttonMapPolicy;
    ButtonMap buttons;
};

// src: PC_PDB_2019 0x141b300c0
void BSInputDevice::CreateButtonEvent(int aiButtonID, float afDelta, bool abPrevPressed, bool abCurrPressed)
{
    float heldTime = 0.0f;
    float fvalue;
    if (!abPrevPressed) {
        if (!abCurrPressed)
            return;
        fvalue = 1.0f;
    } else {
        fvalue = abCurrPressed ? 1.0f : 0.0f;
    }

    InputButton* pbutton;
    if (buttons.GetAt(aiButtonID, pbutton)) {
        if (abPrevPressed) {
            if (abCurrPressed) {
                heldTime = afDelta + pbutton->heldTime;
                pbutton->heldTime = heldTime;
            } else {
                heldTime = pbutton->heldTime;
                pbutton->heldTime = 0.0f;
            }
        }
    }
    BSTSingletonSDMBase_pinstanceS_BSInputEventQueue->AddButtonEvent(eDeviceType, _DeviceID, aiButtonID, fvalue, heldTime);
}
}   // namespace ns_BSInputDevice_CreateButtonEvent_bool

// @f4 0x141b30340  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSInputDevice {
struct BSTScatterTableEntry_BSFixedStringCS_unsigned_int {
    void* Key;
    uint32_t Value;
    BSTScatterTableEntry_BSFixedStringCS_unsigned_int* pNext;
};

struct BSTScatterTableKernel {
    uint32_t field_00;
    uint32_t uiSize;
    uint64_t field_08;
    BSTScatterTableEntry_BSFixedStringCS_unsigned_int* pTerminator;
};

// Looks up a key in a chained table and copies the found value out.
bool BSTScatterTableKernel_GetAt_BSInputDevice(BSTScatterTableKernel* table, BSTScatterTableEntry_BSFixedStringCS_unsigned_int* apTable, uint32_t auiHashValue, layout::BSFixedStringCS* aKey, uint32_t* aValue)
{
    BSTScatterTableEntry_BSFixedStringCS_unsigned_int* found = 0;
    if (apTable) {
        BSTScatterTableEntry_BSFixedStringCS_unsigned_int* node = &apTable[(table->uiSize - 1) & auiHashValue];
        if (node && node->pNext) {
            do {
                if (node->Key == reinterpret_cast<void*>(aKey->pData)) {
                    found = node;
                    break;
                }
                node = node->pNext;
            } while (node && node != table->pTerminator);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *aValue = found->Value;
    }
    return hit;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSInputDevice

// @f4 0x141b303b0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice {
struct BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr
{
	uint32_t Key;
	void* Value;
	BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pNext;
};

struct BSTScatterTableKernel
{
	uint32_t unk00;
	uint32_t uiSize;
	uint64_t unk08;
	BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pTerminator;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* found = NULL;
	if (apTable)
	{
		BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* entry = &apTable[auiHashValue & (table->uiSize - 1)];
		if (entry && entry->pNext)
		{
			do
			{
				if (entry->Key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->pNext;
			} while (entry && entry != table->pTerminator);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->Value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice

// @f4 0x141b30420  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_InputButtonClearFunctor {
struct InternedString;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSFixedStringCS_dtor(InternedString* text);

inline void FreeTableMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

struct BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr
{
    uint64_t key;
    InternedString* Value;
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pNext;

    void Clear()
    {
        if (pNext)
        {
            InternedString* storedText = Value;
            if (storedText)
            {
                BSFixedStringCS_dtor(storedText);
                FreeTableMemory(storedText);
            }
            pNext = 0;
        }
    }
};

struct StringTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* sentinel;
    void* allocator;
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* entries;
};

void BSTScatterTableBase_KillTable_InputButtonClearFunctor(StringTable* table, const void*, bool abFreeMemory)
{
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pentry = table->entries;
    if (pentry)
    {
        uint32_t uisize = table->capacity;
        if (uisize)
        {
            do
            {
                --uisize;
                pentry->Clear();
                ++pentry;
            } while (uisize);
        }
        if (abFreeMemory)
        {
            FreeTableMemory(table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->freeHint = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_InputButtonClearFunctor

// @f4 0x141b30520  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pTerminator;
};

extern BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* BSTScatterTableKernel_GetNewEntry_BSInputDevice(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* entry, BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* next, const uint32_t* key, const uintptr_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* start, const uint32_t* key)
{
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pentry = BSTScatterTableKernel_GetNewEntry_BSInputDevice(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(pentry, phead->pNext, aKey, aValue);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor

// @f4 0x141b30690  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSInputDevice {
extern "C" {
void BSFixedStringCS_ctor_2(FixedStr* dst, const FixedStr* src);
}

struct BSTScatterTableEntry_BSFixedStringCS_unsigned_int;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_uint(BSTScatterTableEntry_BSFixedStringCS_unsigned_int* dst, BSTScatterTableEntry_BSFixedStringCS_unsigned_int* next, const FixedStr* key, const uint32_t* value);

struct BSTScatterTableEntry_BSFixedStringCS_unsigned_int {
    FixedStr Key;
    uint32_t Value;
    BSTScatterTableEntry_BSFixedStringCS_unsigned_int* pNext;

    BSTScatterTableEntry_BSFixedStringCS_unsigned_int(BSTScatterTableEntry_BSFixedStringCS_unsigned_int* nextEntry, const FixedStr& newKey, const uint32_t& newValue) {
        BSFixedStringCS_ctor_2(&Key, &newKey);
        Value = newValue;
        pNext = nextEntry;
    }
};

struct ScatterTable;
extern BSTScatterTableEntry_BSFixedStringCS_unsigned_int* BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_uint(ScatterTable* table, BSTScatterTableEntry_BSFixedStringCS_unsigned_int* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry_BSFixedStringCS_unsigned_int* sentinel;
    bool SetAt(BSTScatterTableEntry_BSFixedStringCS_unsigned_int* entries, uint32_t hash, const FixedStr* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x141b30690
bool ScatterTable::SetAt(BSTScatterTableEntry_BSFixedStringCS_unsigned_int* entries, uint32_t auiHashValue, const FixedStr* aKey, const uint32_t* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry_BSFixedStringCS_unsigned_int* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->pNext) {
            new (entry) BSTScatterTableEntry_BSFixedStringCS_unsigned_int(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry_BSFixedStringCS_unsigned_int* cur = entry;
            do {
                if (cur->Key.pData == aKey->pData) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry_BSFixedStringCS_unsigned_int* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_uint(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->Key.pData, 0);
                    BSTScatterTableEntry_BSFixedStringCS_unsigned_int* pcoll = &entries[existingHash & (capacity - 1)];
                    if (entry == pcoll) {
                        BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_uint(freeEntry, entry->pNext, aKey, aValue);
                        entry->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != entry) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry_BSFixedStringCS_unsigned_int), entry, sizeof(BSTScatterTableEntry_BSFixedStringCS_unsigned_int));
                        pcoll->pNext = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_uint(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSInputDevice

// @f4 0x141b30800  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSInputDevice_InputButton_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSInputDevice(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BSInputDevice_InputButton_BSTScatterTableKernel(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSInputDevice(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSInputDevice_InputButton_BSTScatterTableKernel

// @f4 0x141b30890  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_uint_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSFixedStringCS_uint(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSInputDevice(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedStringCS_uint_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSInputDevice(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSFixedStringCS_uint(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_uint_BSTScatterTableKernel

// @f4 0x141b30930  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedStringCS_unsigned_int_ctor {
struct BSTScatterTableDefaultKVStorage_BSFixedStringCS_unsigned_int { char pad00[0x8]; unsigned int Value; };   // the members used here

void BSFixedStringCS_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedStringCS_unsigned_int_ctor(BSTScatterTableDefaultKVStorage_BSFixedStringCS_unsigned_int* apArg1, void* aKey, void* aValue)
{
    BSFixedStringCS_ctor_2(apArg1, aKey, aValue);
    int32_t value = *(int32_t*)(aValue);
    apArg1->Value = value;
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedStringCS_unsigned_int_ctor

// @f4 0x141b30980  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BSFixedStringCS_uint {
struct Arg3;
struct BSTScatterTableEntry_BSFixedStringCS_unsigned_int;

struct Arg3
{
	unsigned int u0;
};

struct BSTScatterTableEntry_BSFixedStringCS_unsigned_int
{
	char pad00[0x8];
	unsigned int Value;
	char pad0c[0x4];
	unsigned __int64 pNext;
};

void BSFixedStringCS_ctor_2(BSTScatterTableEntry_BSFixedStringCS_unsigned_int*, unsigned __int64);

BSTScatterTableEntry_BSFixedStringCS_unsigned_int* BSTScatterTableEntry_ctor_BSFixedStringCS_uint(BSTScatterTableEntry_BSFixedStringCS_unsigned_int* apThis, unsigned __int64 apNext, unsigned __int64 aKey, Arg3* aValue)
{
	BSFixedStringCS_ctor_2(apThis, aKey);
	apThis->Value = aValue->u0;
	apThis->pNext = apNext;
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSFixedStringCS_uint

// @f4 0x141b309c0  bsdevices/BSInputDevice.h:61
namespace ns_BSInputDevice_InputButton_ctor {
// Builds an interned string field in place.
void BSFixedStringCS_ctor(void* field);

// Input binding record: an interned name, a held-down time and a key code.
struct InputButton
{
    void*    strName_pData;   // 0x00
    uint32_t fHeldDownSecs;   // 0x08
    uint32_t uiKeyCode;   // 0x0c
};

// Initialises the record and clears its two value fields.
InputButton* BSInputDevice_InputButton_ctor(InputButton* self)
{
    BSFixedStringCS_ctor(self);
    self->fHeldDownSecs = 0;
    self->uiKeyCode = 0;
    return self;
}
}   // namespace ns_BSInputDevice_InputButton_ctor

// @f4 0x141b30a10  bsdevices/BSInputDevice.h:67
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*);

void BSInputDevice_InputButtonClearFunctor_operator_call(void*, void*, void* object)
{
    if (object != 0) {
        BSFixedStringCS_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
}

// @f4 0x141b30a60
namespace ns_BSInputDevice_InputButton_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSFixedStringCS_dtor(FixedString* string);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

FixedString* BSInputDevice_InputButton_scalar_deleting_dtor(FixedString* string, uint32_t deleteFlags)
{
    BSFixedStringCS_dtor(string);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, string, false);
    }
    return string;
}
}   // namespace ns_BSInputDevice_InputButton_scalar_deleting_dtor

// @f4 0x141b30ac0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSInputDevice {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSInputDevice(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSInputDevice

// @f4 0x141b30b10  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedStringCS_BSInputDevice {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSFixedStringCS_BSInputDevice(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedStringCS_BSInputDevice

// @f4 0x141b30bb0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_uint {
uint64_t BSFixedStringCS_ctor_2(uint64_t, uint64_t);

void BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_uint(uint64_t apEntry, uint64_t apNext, uint64_t aKey, uint64_t aValue)
{
    if (!(apEntry == 0)) {
        BSFixedStringCS_ctor_2(apEntry, aKey);
        const uint32_t value371 = *reinterpret_cast<const uint32_t*>(aValue);
        *reinterpret_cast<uint64_t*>(apEntry + 0x10) = apNext;
        *reinterpret_cast<uint32_t*>(apEntry + 0x8) = value371;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedStringCS_uint

// @f4 0x141b30c10  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice_2 {
struct BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pTerminator;

    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice_2(BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice_2(BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* presult = 0;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice_2

// @f4 0x141b30c70  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSInputDevice_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSInputDevice_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSInputDevice_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSInputDevice_2

// @f4 0x141b30cd0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSInputDevice {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr
{
    uint32_t Key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t Value;     // 0x08
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pNext;  // 0x10
};

struct BSTScatterTableBase
{
    uint32_t unk00;        // 0x00
    uint32_t uiSize;         // 0x04
    uint64_t m_next;        // 0x08
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pTerminator;      // 0x10
    uint64_t unk18;        // 0x18
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pTable;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_BSInputDevice(BSTScatterTableBase* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* found = nullptr;
    if (table->pTable != nullptr)
    {
        BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* bucket = &table->pTable[hash & (table->uiSize - 1)];
        if (bucket != nullptr && bucket->pNext != nullptr)
        {
            do
            {
                if (bucket->Key == *aKey)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->pNext;
            } while (bucket != nullptr && bucket != table->pTerminator);
        }
    }

    bool any = found != nullptr;
    if (any)
        *aValue = found->Value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSInputDevice

// @f4 0x141b30d60  bscore/BSTScatterTable.h:1133
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_BSFixedStringCS_uint(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}

// @f4 0x141b30e00  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSInputDevice {
// BSTScatterTableEntry<uint, BSInputDevice::InputButton*>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pNext;
};

// BSTScatterTableKernel for keys uint and values BSInputDevice::InputButton*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* GetNewEntry(BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* apTable)
{
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t uimask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & uimask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSInputDevice

// @f4 0x141b30e60  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_uint {
// BSTScatterTableEntry<BSFixedStringCS, uint>: one slot of the hash table.
struct BSTScatterTableEntry_BSFixedStringCS_unsigned_int {
    void* Key;
    uint32_t Value;
    BSTScatterTableEntry_BSFixedStringCS_unsigned_int* pNext;
};

// BSTScatterTableKernel for keys BSFixedStringCS and values uint: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_BSFixedStringCS_unsigned_int* GetNewEntry(BSTScatterTableEntry_BSFixedStringCS_unsigned_int* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_BSFixedStringCS_unsigned_int* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_BSFixedStringCS_unsigned_int* apTable)
{
    BSTScatterTableEntry_BSFixedStringCS_unsigned_int* presult = nullptr;
    if (uiFree) {
        uint32_t uimask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & uimask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_uint

// @f4 0x141b30fa0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSInputDevice {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pNext;
};

struct Table_BSTScatterTableBase_Rehash_BSInputDevice
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* entries;
};

void BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_BSInputDevice* table, BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* entries, unsigned int hash, BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* source);

void BSTScatterTableBase_Rehash_BSInputDevice(Table_BSTScatterTableBase_Rehash_BSInputDevice* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* entries = (BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry_unsigned_int_BSInputDevice_InputButton_ptr* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSInputDevice

// @f4 0x141b310b0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFixedStringCS_uint {
struct BSTScatterTableEntry_BSFixedStringCS_unsigned_int
{
	void* Key;
	void* value;
	BSTScatterTableEntry_BSFixedStringCS_unsigned_int* pNext;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	BSTScatterTableEntry_BSFixedStringCS_unsigned_int* pTerminator;
	void* unk18;
	BSTScatterTableEntry_BSFixedStringCS_unsigned_int* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSInputDevice_2(BSTScatterTableBase* table, BSTScatterTableEntry_BSFixedStringCS_unsigned_int* entries, uint32_t hash, BSTScatterTableEntry_BSFixedStringCS_unsigned_int* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSFixedStringCS_uint(BSTScatterTableBase* table)
{
	uint32_t oldCapacity = table->uiSize;
	BSTScatterTableEntry_BSFixedStringCS_unsigned_int* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	BSTScatterTableEntry_BSFixedStringCS_unsigned_int* entries = static_cast<BSTScatterTableEntry_BSFixedStringCS_unsigned_int*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(BSTScatterTableEntry_BSFixedStringCS_unsigned_int), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		BSTScatterTableEntry_BSFixedStringCS_unsigned_int* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	BSTScatterTableEntry_BSFixedStringCS_unsigned_int* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_BSInputDevice_2(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedStringCS_uint

// @f4 0x141b311e0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_BSTScatterTableHeapAllocator {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSInputDevice(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSInputDevice(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_BSTScatterTableHeapAllocator

// @f4 0x141b31330  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSInputDevice_2 {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_uint(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSInputDevice_2(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSFixedStringCS_uint(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSInputDevice_2

// @f4 0x141b31480  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSInputDevice(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BSInputDevice_InputButton_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BSInputDevice(map);
    }
}

// @f4 0x141b31510  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_uint_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSInputDevice(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedStringCS_uint(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedStringCS_uint_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSInputDevice(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSFixedStringCS_uint(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedStringCS_uint_BSTScatterTableHeapAllocator
