// Functions of bsdevices/BSInputDevice in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRINGCS_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRINGCS_SPECIAL_MEMBERS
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
#include "BSTScatterTable.h"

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
		char buffer[1024];
		buffer[0] = 0;
		memset_2(&buffer[1], 0, 0x3ff);

		unsigned int uiFileLine = 1;
		BSInputDevice_ClearButtonMap(device);

		if (NiBinaryStream_GetLine(arStream, buffer, 0x400) != nullptr)
		{
			long long mask = 0x100002600i64;
			do
			{
				unsigned char first = (unsigned char)buffer[0];
				if (first != 0)
				{
					if (first == '/')
					{
						if (buffer[1] == '/')
							goto nextLine;
					}
					else if (first <= 0x20 && (mask & (1i64 << first)) != 0)
					{
						goto nextLine;
					}
					BSInputDevice_ParseFileLine(device, buffer, uiFileLine);
				}
			nextLine:
				++uiFileLine;
			} while (NiBinaryStream_GetLine(arStream, buffer, 0x400) != nullptr);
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
template bool BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableEntry*, unsigned int, const BSFixedStringCS&, unsigned int&) const;

// @f4 0x141b303b0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice { struct InputButton; }   // BSInputDevice::InputButton
template bool BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice::InputButton*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice::InputButton*>::TableEntry*, unsigned int, const unsigned int&, ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice::InputButton*&) const;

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
namespace ns_BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor { struct InputButton; }   // BSInputDevice::InputButton
template bool BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor::InputButton*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor::InputButton*>::TableEntry*, unsigned int, const unsigned int&, ns_BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor::InputButton* const&, BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor::InputButton*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141b30690  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableEntry*, unsigned int, const BSFixedStringCS&, const unsigned int&, BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141b30800  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSInputDevice_InputButton_BSTScatterTableKernel { struct InputButton; }   // BSInputDevice::InputButton
template bool BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableBase_SetAtImpl_uint_BSInputDevice_InputButton_BSTScatterTableKernel::InputButton*>::TableBase::SetAtImpl(const unsigned int&, ns_BSTScatterTableBase_SetAtImpl_uint_BSInputDevice_InputButton_BSTScatterTableKernel::InputButton* const&, BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableBase_SetAtImpl_uint_BSInputDevice_InputButton_BSTScatterTableKernel::InputButton*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141b30890  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableBase::SetAtImpl(const BSFixedStringCS&, const unsigned int&, BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141b30930  bscore/BSTScatterTable.h:1611
template BSTScatterTableDefaultKVStorage<BSFixedStringCS, unsigned int>::BSTScatterTableDefaultKVStorage(const BSFixedStringCS&, const unsigned int&);

// @f4 0x141b30980  bscore/BSTScatterTable.h:70
template BSTScatterTableEntry<BSFixedStringCS, unsigned int, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry*, const BSFixedStringCS&, const unsigned int&);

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
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSInputDevice { struct InputButton; }   // BSInputDevice::InputButton
template BSTScatterTableEntry<unsigned int, ns_BSTScatterTableHeapAllocator_Allocate_BSInputDevice::InputButton*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ns_BSTScatterTableHeapAllocator_Allocate_BSInputDevice::InputButton*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x141b30b10  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BSFixedStringCS, unsigned int, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x141b30bb0  bscore/BSTScatterTable.h:209
template void BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableKernel::ConstructEntry(BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableEntry*, BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableEntry*, const BSFixedStringCS&, const unsigned int&);

// @f4 0x141b30c10  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice_2 { struct InputButton; }   // BSInputDevice::InputButton
template const BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice_2::InputButton*>::TableEntry* BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice_2::InputButton*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSInputDevice_InputButton_BSInputDevice_2::InputButton*>::TableEntry*, unsigned int, const unsigned int&) const;

// @f4 0x141b30c70  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableEntry* BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableEntry*, unsigned int, const BSFixedStringCS&) const;

// @f4 0x141b30cd0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSInputDevice { struct InputButton; }   // BSInputDevice::InputButton
template bool BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableBase_GetAtImpl_BSInputDevice::InputButton*>::TableBase::GetAtImpl(const unsigned int&, ns_BSTScatterTableBase_GetAtImpl_BSInputDevice::InputButton*&) const;

// @f4 0x141b30d60  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableBase::GetAtImpl(const BSFixedStringCS&, unsigned int&) const;

// @f4 0x141b30e00  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSInputDevice { struct InputButton; }   // BSInputDevice::InputButton
template BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableKernel_GetNewEntry_BSInputDevice::InputButton*>::TableEntry* BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableKernel_GetNewEntry_BSInputDevice::InputButton*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableKernel_GetNewEntry_BSInputDevice::InputButton*>::TableEntry*);

// @f4 0x141b30e60  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableEntry* BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableEntry*);

// @f4 0x141b30fa0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSInputDevice { struct InputButton; }   // BSInputDevice::InputButton
template void BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableBase_Rehash_BSInputDevice::InputButton*>::TableBase::Rehash();

// @f4 0x141b310b0  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableBase::Rehash();

// @f4 0x141b311e0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_BSTScatterTableHeapAllocator { struct InputButton; }   // BSInputDevice::InputButton
template bool BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_BSTScatterTableHeapAllocator::InputButton*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_BSTScatterTableHeapAllocator::InputButton*>::TableEntry*, unsigned int, BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_BSTScatterTableHeapAllocator::InputButton*>::TableEntry*);

// @f4 0x141b31330  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableEntry*, unsigned int, BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableEntry*);

// @f4 0x141b31480  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSInputDevice_InputButton_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSInputDevice(HashMap* map);
namespace ns_BSTScatterTableBase_141b31480 { struct InputButton; }   // BSInputDevice::InputButton
template bool BSTDefaultScatterTable<unsigned int, ns_BSTScatterTableBase_141b31480::InputButton*>::TableBase::SetAtImpl(const unsigned int&, ns_BSTScatterTableBase_141b31480::InputButton* const&);

// @f4 0x141b31510  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::TableBase::SetAtImpl(const BSFixedStringCS&, const unsigned int&);
