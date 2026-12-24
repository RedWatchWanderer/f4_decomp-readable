// Functions of shared/formcomponents/TESSpellList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "TESForm.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140166730
namespace ns_TESSpellList_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESSpellList_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESSpellList_lambda_3917b636_operator_call

// @f4 0x140166780
namespace ns_TESSpellList_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESSpellList_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESSpellList_lambda_4b841932_operator_call

// @f4 0x1401667d0
namespace ns_TESSpellList_ctor {
extern void* TESSpellList_vftable[];

void** TESSpellList_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = TESSpellList_vftable;
	return apThis;
}
}   // namespace ns_TESSpellList_ctor

// @f4 0x1401667f0
namespace ns_TESSpellList_dtor {
struct SpellListData;

struct TESSpellList
{
    const void* dispatch;
    SpellListData* data;
};

struct MemoryManager;

extern const char BaseFormComponent_vftable;
extern const char TESSpellList_vftable;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void TESSpellList_SpellData_dtor(SpellListData* data);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void TESSpellList_dtor(TESSpellList* list)
{
    list->dispatch = &TESSpellList_vftable;
    SpellListData* data = list->data;
    if (data)
    {
        TESSpellList_SpellData_dtor(data);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
        list->data = 0;
    }
    list->dispatch = &BaseFormComponent_vftable;
}
}   // namespace ns_TESSpellList_dtor

// @f4 0x140166880
namespace ns_TESSpellList_InitializeDataComponent {
// Does nothing (an empty override or callback).
void TESSpellList_InitializeDataComponent()
{
}
}   // namespace ns_TESSpellList_InitializeDataComponent

// @f4 0x140166890
namespace ns_TESSpellList_ClearDataComponent {
extern "C" void TESSpellList_SpellData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint64_t unk00;
    void* ptr08;
};

extern "C" void TESSpellList_ClearDataComponent(Cls* self)
{
    void* p = self->ptr08;
    if (p != nullptr) {
        TESSpellList_SpellData_dtor(p);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        self->ptr08 = nullptr;
    }
}
}   // namespace ns_TESSpellList_ClearDataComponent

// @f4 0x140167220
namespace ns_TESSpellList_FreeSpellList {
extern "C" void TESSpellList_SpellData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint64_t unk00;
    void* ptr08;
};

extern "C" void TESSpellList_FreeSpellList(Cls* self)
{
    void* p = self->ptr08;
    if (p != nullptr) {
        TESSpellList_SpellData_dtor(p);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        self->ptr08 = nullptr;
    }
}
}   // namespace ns_TESSpellList_FreeSpellList

// @f4 0x140167830
namespace ns_TESSpellList_AddSpell_TESForm {
// src: PC_PDB_2019 (form component hierarchy)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
};

class SpellItem : public TESForm
{
};

class TESLevSpell : public TESForm
{
};

class TESShout : public TESForm
{
};

class TESSpellList : public BaseFormComponent
{
public:
    bool AddSpell(TESForm* apSpellIn);
    bool AddSpell(SpellItem* apSpell);
    bool AddSpell(TESLevSpell* apLevSpell);
    bool AddSpell(TESShout* apShout);

private:
    struct SpellData;
    SpellData* pSpellData;
};

extern __declspec(thread) bool TESDataHandler_bSaveLoad;

// src: PC_PDB_2019 0x140167830
bool TESSpellList::AddSpell(TESForm* apSpellIn)
{
    bool added = true;
    if (TESDataHandler_bSaveLoad)
    {
        AddSpell(static_cast<SpellItem*>(apSpellIn));
    }
    else if (SpellItem* spell = dynamic_cast<SpellItem*>(apSpellIn))
    {
        added = AddSpell(spell);
    }
    else if (TESLevSpell* leveledSpell = dynamic_cast<TESLevSpell*>(apSpellIn))
    {
        added = AddSpell(leveledSpell);
    }
    else if (TESShout* shout = dynamic_cast<TESShout*>(apSpellIn))
    {
        added = AddSpell(shout);
    }
    return added;
}
}   // namespace ns_TESSpellList_AddSpell_TESForm

// @f4 0x140167930
namespace ns_TESSpellList_RemoveSpell_SpellItem {
class SpellItem;
class TESLevSpell;
class TESShout;

class BaseFormComponent
{
public:
	const void* const* vtable;
};

class TESSpellList : public BaseFormComponent
{
public:
	struct SpellData
	{
		SpellItem** pSpells;
		TESLevSpell** pLevSpells;
		TESShout** pShouts;
		uint32_t iNumSpells;
		uint32_t iNumLevSpells;
		uint32_t iNumShouts;
	};

	void RemoveSpell(SpellItem* apSpell, bool abMaintainOrder);

	SpellData* pSpellData;
};

// src: PC_PDB_2019 0x140167930
void TESSpellList::RemoveSpell(SpellItem* apSpell, bool abMaintainOrder)
{
	if (pSpellData)
	{
		for (uint32_t i = 0; i < pSpellData->iNumSpells; ++i)
		{
			if (pSpellData->pSpells[i] == apSpell)
			{
				if (abMaintainOrder)
				{
					for (uint32_t j = i; j < pSpellData->iNumSpells - 1; ++j)
					{
						pSpellData->pSpells[j] = pSpellData->pSpells[j + 1];
					}
				}
				else
				{
					pSpellData->pSpells[i] = pSpellData->pSpells[pSpellData->iNumSpells - 1];
				}
				i = pSpellData->iNumSpells--;
			}
		}
	}
}
}   // namespace ns_TESSpellList_RemoveSpell_SpellItem

// @f4 0x1401679d0
namespace ns_TESSpellList_RemoveSpell_TESLevSpell {
// addr: 0x1401679d0
// src: reasoned from disassembly shape

class TESLevSpell;

struct SpellData
{
    void** pSpellItems;
    TESLevSpell** pLevSpells;
    void** pShouts;
    uint32_t uiSpellItemCount;
    uint32_t uiLevSpellCount;
    uint32_t uiShoutCount;
    uint32_t unk24;
};

class TESSpellList
{
public:
    void* vtbl;
    SpellData* pSpellData;
};

void TESSpellList_RemoveSpell_TESLevSpell(TESSpellList* self, TESLevSpell* apSpell, bool abMaintainOrder)
{
    if (!self->pSpellData)
        return;

    for (uint32_t i = 0; i < self->pSpellData->uiLevSpellCount; ++i)
    {
        if (self->pSpellData->pLevSpells[i] == apSpell)
        {
            TESLevSpell** pSlot = &self->pSpellData->pLevSpells[i];
            if (abMaintainOrder)
            {
                for (uint32_t j = i; j < self->pSpellData->uiLevSpellCount - 1; ++j)
                {
                    i = j + 1;
                    self->pSpellData->pLevSpells[j] = self->pSpellData->pLevSpells[i];
                }
            }
            else
            {
                *pSlot = self->pSpellData->pLevSpells[self->pSpellData->uiLevSpellCount - 1];
            }
            i = self->pSpellData->uiLevSpellCount--;
        }
    }
}
}   // namespace ns_TESSpellList_RemoveSpell_TESLevSpell

// @f4 0x140167a80
namespace ns_TESSpellList_RemoveSpell_TESShout {
// addr: 0x140167a80
// src: PC_PDB_2019 0x140167a80
// src: public symbol name, PC_PDB_2019 0x140167a80
// TESSpellList::RemoveSpell(TESShout*, bool)

class LocalTESShout;

// TESSpellList::SpellData
struct LocalSpellData
{
    void** pSpellItems;                  // 0x00
    void** pLevSpells;                   // 0x08
    LocalTESShout** pShouts;        // 0x10
    uint32_t uiSpellItemCount;           // 0x18
    uint32_t uiLevSpellCount;            // 0x1C
    uint32_t uiShoutCount;               // 0x20
    uint32_t unk24;                      // 0x24
};

// TESSpellList
struct LocalTESSpellList
{
    void* pVtable;                       // 0x00
    LocalSpellData* pSpellData;     // 0x08

    void TESSpellList_RemoveSpell_TESShout(LocalTESShout* apSpell, bool abMaintainOrder);
};

void LocalTESSpellList::TESSpellList_RemoveSpell_TESShout(LocalTESShout* apSpell, bool abMaintainOrder)
{
    if (!pSpellData)
        return;

    for (uint32_t i = 0; i < pSpellData->uiShoutCount; ++i)
    {
        if (pSpellData->pShouts[i] == apSpell)
        {
            if (abMaintainOrder)
            {
                for (uint32_t j = i; j < pSpellData->uiShoutCount - 1; ++j)
                    pSpellData->pShouts[j] = pSpellData->pShouts[j + 1];
            }
            else
            {
                pSpellData->pShouts[i] = pSpellData->pShouts[pSpellData->uiShoutCount - 1];
            }

            i = pSpellData->uiShoutCount--;
        }
    }
}
}   // namespace ns_TESSpellList_RemoveSpell_TESShout

// @f4 0x140167b30
namespace ns_TESSpellList_RemoveSpell_TESForm {
struct TESForm;

struct TESForm
{
    uint8_t pad0[0x1a];
    uint8_t m1a;
};

extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char SpellItem_RTTI_Type_Descriptor[];
extern unsigned char TESLevSpell_RTTI_Type_Descriptor[];
extern unsigned char TESShout_RTTI_Type_Descriptor[];
void TESSpellList_RemoveSpell_SpellItem(void*, void*, unsigned char);
void TESSpellList_RemoveSpell_TESLevSpell(void*, void*, unsigned char);
void TESSpellList_RemoveSpell_TESShout(void*, void*, unsigned char);
void* RTDynamicCast(void*, int, void*, void*, int);

void TESSpellList_RemoveSpell_TESForm(void* apThis, TESForm* apSpell, unsigned char abMaintainOrder)
{
    uint32_t type = apSpell->m1a;
    unsigned char maintain = abMaintainOrder;
    TESForm* form = apSpell;
    void* self = apThis;
    if (type != 0x19)
    {
        if (type != 0x55)
        {
            if (type != 0x7b)
            {
                return;
            }
            void* spell = RTDynamicCast(form, 0, TESForm_RTTI_Type_Descriptor, TESShout_RTTI_Type_Descriptor, 0);
            TESSpellList_RemoveSpell_TESShout(self, spell, maintain);
            return;
        }
        void* spell = RTDynamicCast(form, 0, TESForm_RTTI_Type_Descriptor, TESLevSpell_RTTI_Type_Descriptor, 0);
        TESSpellList_RemoveSpell_TESLevSpell(self, spell, maintain);
        return;
    }
    void* spell = RTDynamicCast(form, 0, TESForm_RTTI_Type_Descriptor, SpellItem_RTTI_Type_Descriptor, 0);
    TESSpellList_RemoveSpell_SpellItem(self, spell, maintain);
}
}   // namespace ns_TESSpellList_RemoveSpell_TESForm

// @f4 0x140167ce0
namespace ns_TESSpellList_SaveGame {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

class SpellItem : public TESForm
{
};

class TESLevSpell : public TESForm
{
};

class TESShout : public TESForm
{
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


#pragma pack(push, 1)
// src: PC_PDB_2019 (BGSSaveLoadFormHeader)
struct BGSSaveLoadFormHeader
{
    uint8_t cFormID[3];         // 00
    uint32_t uiChangeFlags;     // 03
    uint8_t pad07[0x10 - 0x07];
};
#pragma pack(pop)

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    // src: reasoned name (bit of the change flags saved with the form)
    bool GetChangeFlag(uint32_t bit) const { return (Header.uiChangeFlags >> bit) & 1; }

    BGSSaveLoadFormHeader Header;   // 18
    TESForm* pForm;                 // 28
};

// src: RTTI (BaseFormComponent)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 (TESSpellList)
class TESSpellList : public BaseFormComponent
{
public:
    // src: PC_PDB_2019 (TESSpellList::SpellData)
    struct SpellData
    {
        // src: reasoned name
        SpellItem** pSpells;        // 00
        // src: reasoned name
        TESLevSpell** pLevSpells;   // 08
        // src: reasoned name
        TESShout** pShouts;         // 10
        // src: reasoned name
        uint32_t iNumSpells;        // 18
        // src: reasoned name
        uint32_t iNumLevSpells;     // 1c
        // src: reasoned name
        uint32_t iNumShouts;        // 20
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    SpellData* pSpellData;          // 08
};

// src: PC_PDB_2019 0x140167ce0
void TESSpellList::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    if (!apSaveGameBuffer->GetChangeFlag(4))
        return;
    uint32_t count = pSpellData ? pSpellData->iNumSpells : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        apSaveGameBuffer->SaveFormID(pSpellData->pSpells[i], 0);
    count = pSpellData ? pSpellData->iNumLevSpells : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        apSaveGameBuffer->SaveFormID(pSpellData->pLevSpells[i], 0);
    count = pSpellData ? pSpellData->iNumShouts : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        apSaveGameBuffer->SaveFormID(pSpellData->pShouts[i], 0);
}
}   // namespace ns_TESSpellList_SaveGame

// @f4 0x140168230
namespace ns_TESSpellList_lambda_86f5d01f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESSpellList_lambda_86f5d01f_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESSpellList_lambda_86f5d01f_operator_call

// @f4 0x1401682b0
namespace ns_TESSpellList_lambda_4359255a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESSpellList_lambda_4359255a_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESSpellList_lambda_4359255a_operator_call

// @f4 0x140168330
namespace ns_TESSpellList_lambda_33749727_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESSpellList_lambda_33749727_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESSpellList_lambda_33749727_operator_call

// @f4 0x1401683c0
namespace ns_TESSpellList_lambda_9899621b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESSpellList_lambda_9899621b_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESSpellList_lambda_9899621b_operator_call

// @f4 0x1401683e0
namespace ns_TESSpellList_lambda_9899621b_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESSpellList_lambda_9899621b_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_TESSpellList_lambda_9899621b_helper_func_cdecl

// @f4 0x140168410
namespace ns_TESSpellList_lambda_8ee254ca_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESSpellList_lambda_8ee254ca_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESSpellList_lambda_8ee254ca_operator_call

// @f4 0x140168460
namespace ns_TESSpellList_lambda_8ee254ca_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESSpellList_lambda_8ee254ca_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESSpellList_lambda_8ee254ca_helper_func_cdecl

// @f4 0x1401684e0
namespace ns_TESSpellList_lambda_9b9f2dcd_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESSpellList_lambda_9b9f2dcd_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESSpellList_lambda_9b9f2dcd_operator_call

// @f4 0x140168530
namespace ns_TESSpellList_lambda_9b9f2dcd_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESSpellList_lambda_9b9f2dcd_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESSpellList_lambda_9b9f2dcd_helper_func_cdecl

// @f4 0x140168620
namespace ns_BGSLoadGameBuffer_LoadFormID_SpellItem {
// src: RTTI
class SpellItem : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a SpellItem; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_SpellItem(Reader* reader, SpellItem** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<SpellItem*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_SpellItem

// @f4 0x140168680
namespace ns_BGSLoadGameBuffer_LoadFormID_TESLevSpell {
// src: RTTI
class TESLevSpell : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESLevSpell; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESLevSpell(Reader* reader, TESLevSpell** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESLevSpell*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESLevSpell

// @f4 0x1401686e0
namespace ns_BGSLoadGameBuffer_LoadFormID_TESShout {
struct TESShout; // src: PDB 1.10.155
struct TESForm; // src: PDB 1.10.155

// Load a uint32 form ID from the save buffer // src: PDB 1.10.155
int8_t __fastcall BGSLoadGameBuffer_LoadFormID(void *thisPtr, uint32_t *outFormID);

// Look up a TESForm pointer by numeric form ID // src: PDB 1.10.155
TESForm * __fastcall TESForm_GetFormByNumericID(uint32_t formID);

// Runtime dynamic cast helper // src: reasoned
TESShout * __fastcall RTDynamicCast(void *obj, void *unused1, void *srcType, void *dstType, uint32_t unused2);

// RTTI type descriptors
extern void * TESForm_RTTI_Type_Descriptor; // TESForm RTTI Type Descriptor
extern void * TESShout_RTTI_Type_Descriptor; // TESShout RTTI Type Descriptor

// Load a TESShout form ID from the save buffer and dynamic-cast the result // src: PDB 1.10.155
int8_t __fastcall BGSLoadGameBuffer_LoadFormID_TESShout(void *thisPtr, TESShout **arpForm) // src: PDB 1.10.155
{
    uint32_t iformID;
    iformID = 0;
    int8_t result = BGSLoadGameBuffer_LoadFormID(thisPtr, &iformID);
    TESForm *formByNumericID = TESForm_GetFormByNumericID(iformID);
    *arpForm = RTDynamicCast(formByNumericID, 0, (void *)&TESForm_RTTI_Type_Descriptor, (void *)&TESShout_RTTI_Type_Descriptor, 0);
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESShout

// @f4 0x140168740
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_SpellItem_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_SpellItem_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_SpellItem_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1401687b0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_TESLevSpell_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_TESLevSpell_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_TESLevSpell_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140168820
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_TESShout_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_TESShout_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_TESShout_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140168890
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_SpellItem_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_SpellItem_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace ns_BSTArray_SpellItem_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140168900
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_TESLevSpell_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_TESLevSpell_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace ns_BSTArray_TESLevSpell_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140168970
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_TESShout_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_TESShout_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace ns_BSTArray_TESShout_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140168a00
namespace ns_BSScrapArray_SpellItem_dtor {
struct SpellItem;  // SpellItem
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<SpellItem*, BSScrapArrayAllocator>
struct SpellItemPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_SpellItem_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void SpellItemPtrArrayScrap::BSScrapArray_SpellItem_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_SpellItem_dtor

// @f4 0x140168a30
namespace ns_BSScrapArray_TESLevSpell_dtor {
struct TESLevSpell;  // TESLevSpell
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESLevSpell*, BSScrapArrayAllocator>
struct TESLevSpellPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESLevSpell_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESLevSpellPtrArrayScrap::BSScrapArray_TESLevSpell_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESLevSpell_dtor

// @f4 0x140168a60
namespace ns_BSScrapArray_TESShout_dtor {
struct TESShout;  // TESShout
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESShout*, BSScrapArrayAllocator>
struct TESShoutPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESShout_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESShoutPtrArrayScrap::BSScrapArray_TESShout_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESShout_dtor

// @f4 0x140168a90
namespace ns_BSTArray_SpellItem_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_SpellItem_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_SpellItem_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_SpellItem_BSScrapArrayAllocator_dtor

// @f4 0x140168ac0
namespace ns_BSTArray_TESLevSpell_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESLevSpell_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESLevSpell_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESLevSpell_BSScrapArrayAllocator_dtor

// @f4 0x140168af0
namespace ns_BSTArray_TESShout_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESShout_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESShout_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESShout_BSScrapArrayAllocator_dtor

// @f4 0x140168b20
namespace ns_TESSpellList_SpellData_dtor {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* flag);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void TESSpellList_SpellData_dtor(Cls* self)
{
    void* p0 = self->unk00;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p0, false);

    void* p1 = self->unk08;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p1, false);

    void* p2 = self->unk10;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p2, false);
}
}   // namespace ns_TESSpellList_SpellData_dtor

// @f4 0x140168c00
namespace ns_TESSpellList_SpellData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESSpellList_SpellData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESSpellList_SpellData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESSpellList_SpellData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESSpellList_SpellData_scalar_deleting_dtor

// @f4 0x140168c60
namespace ns_TESSpellList_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESSpellList_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESSpellList_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESSpellList_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESSpellList_scalar_deleting_dtor

// @f4 0x140168cc0
namespace ns_BSTArray_SpellItem_BSScrapArrayAllocator_Add {
class ScrapHeap;

// src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* allocator; // 0x00
    void*      data;      // 0x08
    uint32_t   capacity;  // 0x10
};

// A scrap-heap array of pointers.
struct Array : BSScrapArrayAllocator, BSTArrayBase
{
    uint32_t BSTArray_SpellItem_BSScrapArrayAllocator_Add(void* const& item);
};

// Appends the item and returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t Array::BSTArray_SpellItem_BSScrapArrayAllocator_Add(void* const& item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xFFFFFFFF)
    {
        new (&static_cast<void**>(data)[index]) void*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_SpellItem_BSScrapArrayAllocator_Add

// @f4 0x140168d20
namespace ns_BSTArray_TESLevSpell_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_TESLevSpell_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace ns_BSTArray_TESLevSpell_BSScrapArrayAllocator_Add

// @f4 0x140168d80
namespace ns_BSTArray_TESShout_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_TESShout_BSScrapArrayAllocator_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_TESShout_BSScrapArrayAllocator_Add

// @f4 0x140168de0
namespace ns_BSTArray_SpellItem_BSScrapArrayAllocator_AddUninitialized {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_SpellItem_BSScrapArrayAllocator_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_SpellItem_BSScrapArrayAllocator_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_SpellItem_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140168e20
namespace ns_BSTArray_TESLevSpell_BSScrapArrayAllocator_AddUninitialized {
struct TESLevSpell;  // TESLevSpell
class ScrapHeap;

// BSTArray<TESLevSpell*, BSScrapArrayAllocator>
struct TESLevSpellPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESLevSpellPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESLevSpell*));
}
}   // namespace ns_BSTArray_TESLevSpell_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140168e60
namespace ns_BSTArray_TESShout_BSScrapArrayAllocator_AddUninitialized {
struct TESShout;  // TESShout
class ScrapHeap;

// BSTArray<TESShout*, BSScrapArrayAllocator>
struct TESShoutPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESShoutPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESShout*));
}
}   // namespace ns_BSTArray_TESShout_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140168ea0
namespace ns_BSTArray_SpellItem_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_SpellItem_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_SpellItem_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_SpellItem_BSScrapArrayAllocator_Clear

// @f4 0x140168ed0
namespace ns_BSTArray_TESLevSpell_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESLevSpell_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESLevSpell_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESLevSpell_BSScrapArrayAllocator_Clear

// @f4 0x140168f00
namespace ns_BSTArray_TESShout_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESShout_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESShout_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESShout_BSScrapArrayAllocator_Clear

// @f4 0x140168f60
namespace ns_BSTArray_SpellItem_BSScrapArrayAllocator_InitialReserve {
struct DispatchView { const void* dispatch; void* receiver; };
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_SpellItem_BSScrapArrayAllocator_InitialReserve(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace ns_BSTArray_SpellItem_BSScrapArrayAllocator_InitialReserve

// @f4 0x140168fa0
namespace ns_BSTArray_TESLevSpell_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_TESLevSpell_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_TESLevSpell_BSScrapArrayAllocator_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_TESLevSpell_BSScrapArrayAllocator_InitialReserve

// @f4 0x140168fe0
namespace ns_BSTArray_TESShout_BSScrapArrayAllocator_InitialReserve {
struct DispatchView { const void* dispatch; void* receiver; };
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_TESShout_BSScrapArrayAllocator_InitialReserve(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace ns_BSTArray_TESShout_BSScrapArrayAllocator_InitialReserve

// @f4 0x1429acd00
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESSpellList {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESSpellList();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESSpellList() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESSpellList);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESSpellList

// @f4 0x1429acd30
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESSpellList {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESSpellList(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESSpellList

// @f4 0x1429acd40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESSpellList {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESSpellList;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESSpellList(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESSpellList);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESSpellList

// @f4 0x1429acd50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESSpellList {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESSpellList;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESSpellList(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESSpellList);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESSpellList

// @f4 0x1429acd60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESSpellList {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESSpellList;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESSpellList(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESSpellList);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESSpellList

// @f4 0x1429acd70
namespace ns_init_DEG_15_TESSpellList {
extern float DEG_1_TESSpellList;
extern float DEG_15_TESSpellList;

// Derives one global setting from another at startup.
void init_DEG_15_TESSpellList()
{
    DEG_15_TESSpellList = DEG_1_TESSpellList * 15.0f;
}
}   // namespace ns_init_DEG_15_TESSpellList

// @f4 0x1429acd90
namespace ns_init_DEG_1_TESSpellList {
extern float DEG_TO_RAD_TESSpellList;
extern float DEG_1_TESSpellList;

void init_DEG_1_TESSpellList()
{
    DEG_1_TESSpellList = DEG_TO_RAD_TESSpellList;
}
}   // namespace ns_init_DEG_1_TESSpellList

// @f4 0x1429acdb0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESSpellList {
extern unsigned char EmptyIdentifierSC_TESSpellList[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESSpellList()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESSpellList, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESSpellList

// @f4 0x1429acdc0
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESSpellList {
extern float fHk2BSScaleSC_TESSpellList;
extern float fBS2HkScaleSC_TESSpellList;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_TESSpellList()
{
    fBS2HkScaleSC_TESSpellList = 1.0f / fHk2BSScaleSC_TESSpellList;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESSpellList

// @f4 0x1429acde0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESSpellList {
extern float DEG_15_TESSpellList;
extern float fMaxAngleToConsiderForwardC_TESSpellList;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESSpellList()
{
    fMaxAngleToConsiderForwardC_TESSpellList = DEG_15_TESSpellList;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESSpellList

// @f4 0x1429ace00
namespace ns_init_Movement_Constants_fSmallAngleS_TESSpellList {
extern float DEG_1_TESSpellList;
extern float fSmallAngleS_TESSpellList;

void init_Movement_Constants_fSmallAngleS_TESSpellList()
{
    fSmallAngleS_TESSpellList = DEG_1_TESSpellList;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESSpellList

// @f4 0x1429ace20
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESSpellList {
extern float DEG_1_TESSpellList;
extern float fSmallAngleSpeedS_TESSpellList;

void init_Movement_Constants_fSmallAngleSpeedS_TESSpellList()
{
    fSmallAngleSpeedS_TESSpellList = DEG_1_TESSpellList;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESSpellList

// @f4 0x1429ace40
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESSpellList {
extern "C" float fBS2HkScaleSC_TESSpellList;
extern "C" float vBS2HkScaleSC_TESSpellList;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESSpellList;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESSpellList;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESSpellList()
{
    float v = fBS2HkScaleSC_TESSpellList;
    vBS2HkScaleSC_TESSpellList = v;
    vBS2HkScaleSC_m128_f32_1_TESSpellList = v;
    vBS2HkScaleSC_m128_f32_2_TESSpellList = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESSpellList

// @f4 0x1429ace70
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESSpellList {
extern "C" float fHk2BSScaleSC_TESSpellList;
extern "C" float vHk2BSScaleSC_TESSpellList;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESSpellList;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESSpellList;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESSpellList()
{
    float v = fHk2BSScaleSC_TESSpellList;
    vHk2BSScaleSC_TESSpellList = v;
    vHk2BSScaleSC_m128_f32_1_TESSpellList = v;
    vHk2BSScaleSC_m128_f32_2_TESSpellList = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESSpellList

// @f4 0x142b58420
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESSpellList {
struct Resource
{
    virtual void Detach() = 0;
    virtual void DeleteThis() = 0;

    long referenceFlags;
};

struct ResourceSlot
{
    Resource* resource;
    uint64_t key;
};

extern ResourceSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESSpellList()
{
    int32_t remaining = 0x1fffff;
    ResourceSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    do
    {
        Resource* resource = (--slot)->resource;
        if (resource && ((_InterlockedExchangeAdd(&resource->referenceFlags, -1) - 1) & 0x3ff) == 0)
            resource->DeleteThis();
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESSpellList

// @f4 0x142b58480
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESSpellList {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESSpellList()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESSpellList

// @f4 0x142b58490
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESSpellList {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESSpellList()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESSpellList

// @f4 0x142b584a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESSpellList {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESSpellList()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESSpellList
