// Functions of shared/tesforms/character/TESIdleManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include "ENUM_FORM_ID.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <ctype.h>
#include "BSSimpleList.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1405a9f10
namespace ns_TESIdleManager_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESIdleManager_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_TESIdleManager_lambda_3763db3e_ctor

// @f4 0x1405a9f30
namespace ns_TESIdleManager_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESIdleManager_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESIdleManager_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_TESIdleManager_lambda_3763db3e_operator_call

// @f4 0x1405a9f70
namespace ns_TESIdleManager_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESIdleManager_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_TESIdleManager_lambda_3917b636_ctor

// @f4 0x1405a9f80
namespace ns_TESIdleManager_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESIdleManager_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESIdleManager_lambda_3917b636_operator_call

// @f4 0x1405a9fd0
namespace ns_TESIdleManager_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESIdleManager_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESIdleManager_lambda_4b841932_operator_call

// @f4 0x1405aa0f0
namespace ns_EVENT_COLLECT_FILTER_ctor_TESIdleManager {
struct Object
{
	unsigned int u0;
	unsigned char u4;
};


Object* EVENT_COLLECT_FILTER_ctor_TESIdleManager(Object* apThis)
{
	apThis->u0 = 0xffffffff;
	apThis->u4 = 0;
	return apThis;
}
}   // namespace ns_EVENT_COLLECT_FILTER_ctor_TESIdleManager

// @f4 0x1405aa110
namespace ns_EVENT_COLLECT_FILTER_ctor_uint {
// A 32-bit value at +0x0 with a flag at +0x4 saying it is set.
struct OptionalInt
{
	int m_value;  // 00
	bool m_set;   // 04

	OptionalInt* EVENT_COLLECT_FILTER_ctor_uint(int a_value);
};

// Stores the value, marks it set and returns the object.
OptionalInt* OptionalInt::EVENT_COLLECT_FILTER_ctor_uint(int a_value)
{
	m_value = a_value;
	m_set = true;
	return this;
}
}   // namespace ns_EVENT_COLLECT_FILTER_ctor_uint

// @f4 0x1405aa220
namespace ns_TESIdleManager_AddLoadedIdle {
// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Appends a copy of the item; nothing happens when the array cannot grow.
    void Add(const T& aItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1) {
            new (&static_cast<T*>(this->data)[uiIndex]) T(aItem);
        }
    }
};

class BSFixedString {
public:
    const char* QString() const;

    const char* pData;
};

class TESFile;

class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint8_t GetFormType() const { return cFormType; }

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class BGSAction : public TESForm {};

class TESIdleForm : public TESForm {
public:
    void* pConditions;
    uint64_t uiData;
    void* pChildIdles;
    TESIdleForm* pParentIdle;
    TESIdleForm* pPrevIdle;
    BSFixedString BehaviorGraphName;
    BSFixedString AnimEventName;
    BSFixedString AnimFileName;
};

class IDLE_ANIM_ROOT;

class TESIdleManager {
public:
    void AddLoadedIdle(TESIdleForm* apIdle);
    IDLE_ANIM_ROOT* AddIdleAnimRoot(const char* apBehaviorGraphName);
    void AddIdleForAction(TESIdleForm* apIdle, const BGSAction* apAction, IDLE_ANIM_ROOT* apRoot);

    uint64_t uiSingletonData;
    uint64_t IdleArrayMap[5];
    BSTArray<TESIdleForm*> LoadedIdleArray;
};

enum {
    FORM_TYPE_ACTION = 6
};

// Records a loaded idle; an idle whose parent is an action is filed under that action.
// src: PC_PDB_2019 0x1405aa220
void TESIdleManager::AddLoadedIdle(TESIdleForm* apIdle) {
    if (apIdle) {
        LoadedIdleArray.Add(apIdle);
        uint32_t uiparent = (uint32_t)(uintptr_t)apIdle->pParentIdle;
        TESForm::AddCompileIndex(uiparent, apIdle->GetFile(-1));
        TESForm* pParent = TESForm::GetFormByNumericID(uiparent);
        if (pParent && pParent->GetFormType() == FORM_TYPE_ACTION) {
            AddIdleForAction(apIdle, static_cast<BGSAction*>(pParent),
                             AddIdleAnimRoot(apIdle->BehaviorGraphName.QString()));
            apIdle->pParentIdle = nullptr;
        }
    }
}
}   // namespace ns_TESIdleManager_AddLoadedIdle

// @f4 0x1405aa300
namespace ns_TESIdleManager_RemoveLoadedIdle {
struct Member {
    uint64_t value;
};
struct Owner {
    uint8_t pad00[0x30];
    Member member;   // 0x30
};
void RemoveFirstEqual_TESIdleForm_BSTArrayHeapAllocator_TESIdleForm(Member* member, void* const* item);

void TESIdleManager_RemoveLoadedIdle(Owner* owner, void* item)
{
    RemoveFirstEqual_TESIdleForm_BSTArrayHeapAllocator_TESIdleForm(&owner->member, &item);
}
}   // namespace ns_TESIdleManager_RemoveLoadedIdle

// @f4 0x1405aa330
namespace ns_TESIdleManager_AddIdleForAction {
struct TESIdleManager_AddIdleForAction_Source {
    char unknown0[0x28];
    uint32_t index;
};

struct TESIdleManager_AddIdleForAction_Table {
    char unknown0[8];
    void** slots;
    uint32_t unknown10;
    uint32_t size;
    uint32_t used;
};

void NiTLargeArray_TESForm_NiTMallocInterface_TESForm_SetSize(TESIdleManager_AddIdleForAction_Table* table, uint32_t size);

// Stores the value in the table slot named by the source's index, growing the table and counting newly used slots.
void TESIdleManager_AddIdleForAction(void* unused, void* value, TESIdleManager_AddIdleForAction_Source* source, TESIdleManager_AddIdleForAction_Table* table)
{
    if (value && source && table) {
        uint32_t index = source->index;
        if (index >= table->size) {
            NiTLargeArray_TESForm_NiTMallocInterface_TESForm_SetSize(table, index + 1);
        }
        if (index >= table->size) {
            table->size = index + 1;
            table->used++;
        } else if (!table->slots[index]) {
            table->used++;
        }
        table->slots[index] = value;
    }
}
}   // namespace ns_TESIdleManager_AddIdleForAction

// @f4 0x1405aa550
namespace ns_TESIdleManager_IsRootIdle {
class TESForm;
struct FormList {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t count;
};
TESForm* NiFormArray_GetFormAt(FormList* list, uint32_t index);

// True when form is one of the list's entries.
bool TESIdleManager_IsRootIdle(void* unused, TESForm* form, FormList* list) {
    bool found = false;
    if (form && list) {
        uint32_t count = list->count;
        for (uint32_t i = 0; i < count && !found; ++i) {
            if (NiFormArray_GetFormAt(list, i) == form) {
                found = true;
            }
        }
    }
    return found;
}
}   // namespace ns_TESIdleManager_IsRootIdle

// @f4 0x1405aa8a0
namespace ns_TESIdleManager_DestroyRootIdleArrayForms {
struct TESForm;
struct NiFormArray;
extern "C" TESForm* NiFormArray_GetFormAt(NiFormArray* array, unsigned index);

// A form stored in an idle animation array.
struct TESForm
{
	virtual void Release(int deleteForm) = 0;
};

// An array of forms owned by an idle animation root.
struct NiFormArray
{
	void* vptr;
	TESForm** m_pBase;
	unsigned m_uiReserved;
	unsigned m_uiSize;
	unsigned m_uiESize;

	void ResetCounts()
	{
		m_uiSize = 0;
		m_uiESize = 0;
	}
};

// A root idle entry holds the normal and alternate animation arrays.
struct IDLE_ANIM_ROOT
{
	NiFormArray ActionAnimA;
	NiFormArray ActionAnimB;
};

// A hash bucket entry in the case-insensitive idle array map.
struct NiTMapItem
{
	NiTMapItem* m_pkNext;
	const char* m_key;
	IDLE_ANIM_ROOT* m_val;
};

// The case-insensitive map from animation names to idle roots.
struct BSTCaseInsensitiveStringMap
{
	virtual void UnusedVirtual();
	virtual unsigned KeyToHashIndex(const char* key);

	unsigned m_uiHashSize;
	NiTMapItem** m_ppkHashTable;

	NiTMapItem* First()
	{
		for (unsigned i = 0; i < m_uiHashSize; ++i)
			if (m_ppkHashTable[i])
				return m_ppkHashTable[i];
		return 0;
	}

	IDLE_ANIM_ROOT* Next(NiTMapItem*& position)
	{
		NiTMapItem* node = position;
		IDLE_ANIM_ROOT* value = node->m_val;
		if (node->m_pkNext)
			position = node->m_pkNext;
		else
		{
			unsigned index = KeyToHashIndex(node->m_key) + 1;
			for (; index < m_uiHashSize; ++index)
			{
				position = m_ppkHashTable[index];
				if (position)
					return value;
			}
			position = 0;
		}
		return value;
	}
};

struct TESIdleManager
{
	void* m_unusedBase;
	BSTCaseInsensitiveStringMap IdleArrayMap;
	char m_padding[0x20];
	void DestroyRootIdleArrayForms(); // src: PC_PDB_2019 0x1405aa8a0
};

void TESIdleManager::DestroyRootIdleArrayForms()
{
	NiTMapItem* position = IdleArrayMap.First();
	while (position)
	{
		IDLE_ANIM_ROOT* value = IdleArrayMap.Next(position);
		if (value)
		{
			unsigned count = value->ActionAnimA.m_uiSize;
			for (unsigned i = 0; i < count; ++i)
			{
				TESForm* form = NiFormArray_GetFormAt(&value->ActionAnimA, i);
				if (form)
					form->Release(1);
			}
			for (unsigned j = 0; j < value->ActionAnimA.m_uiSize; ++j)
				value->ActionAnimA.m_pBase[j] = nullptr;
			value->ActionAnimA.ResetCounts();

			unsigned count2 = value->ActionAnimB.m_uiSize;
			for (unsigned k = 0; k < count2; ++k)
			{
				TESForm* form = NiFormArray_GetFormAt(&value->ActionAnimB, k);
				if (form)
					form->Release(1);
			}
			for (unsigned m = 0; m < value->ActionAnimB.m_uiSize; ++m)
				value->ActionAnimB.m_pBase[m] = nullptr;
			value->ActionAnimB.m_uiSize = 0;
			value->ActionAnimB.m_uiESize = 0;
		}
	}
}
}   // namespace ns_TESIdleManager_DestroyRootIdleArrayForms

// @f4 0x1405aaa20
namespace ns_TESIdleManager_AddIdleAnimRoot_char {
struct MemoryManager;
struct NamedEntry;
struct EntryIndex;

struct EntryCatalog
{
    void* vtable;
    EntryIndex* index;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

NamedEntry* TESIdleManager_GetIdleAnimRoot_char(EntryCatalog* catalog, const char* name);
NamedEntry* IDLE_ANIM_ROOT_ctor(void* storage, const char* name);
void NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_SetAt(EntryIndex** index, const char* name, NamedEntry* entry);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

inline void* AllocateNamedEntry()
{
    const size_t entrySize = 0x48;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, entrySize, 0, false);
}

NamedEntry* TESIdleManager_AddIdleAnimRoot_char(EntryCatalog* catalog, const char* name)
{
    struct LookupResult { NamedEntry* entry; } result = { 0 };
    if (name && *name)
    {
        if (NamedEntry* existing = TESIdleManager_GetIdleAnimRoot_char(catalog, name))
            return existing;
        if (void* storage = AllocateNamedEntry())
            result.entry = IDLE_ANIM_ROOT_ctor(storage, name);
        NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_SetAt(&catalog->index, name, result.entry);
    }
    return result.entry;
}
}   // namespace ns_TESIdleManager_AddIdleAnimRoot_char

// @f4 0x1405aaac0
namespace ns_TESIdleManager_AddIdleAnimRoot_TESIdleForm {
struct Arg1;

struct Member48_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x48];
	Member48_Arg1 k48;
};

unsigned __int64 BSFixedString_QString(void*);
unsigned int TESIdleManager_AddIdleAnimRoot_char(unsigned __int64, unsigned __int64);

unsigned int TESIdleManager_AddIdleAnimRoot_TESIdleForm(unsigned __int64 auiArg0, Arg1* apArg1)
{
	if (apArg1)
	{
	unsigned __int64 r0 = BSFixedString_QString(&apArg1->k48);
	unsigned __int64 v0 = r0;
	return TESIdleManager_AddIdleAnimRoot_char(auiArg0, r0);

	}
	return 0;
}
}   // namespace ns_TESIdleManager_AddIdleAnimRoot_TESIdleForm

// @f4 0x1405aab00
namespace ns_TESIdleManager_GetIdleAnimRoot_TESForm {
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& other) throw();
    const char* QString() const throw();
    const char* data;
};

class NiAVObject;
class IDLE_ANIM_ROOT;

class TESForm
{
public:
    char pad00[0x1a];
    unsigned char cFormType;      // 0x1a
};

class TESModel
{
public:
    static const char* GetModel(TESForm* apForm) throw();
};

class TESNPC : public TESForm
{
public:
    bool GetRootBehaviorGraphName(BSFixedString& arName) const throw();
};

class TESIdleManager
{
public:
    IDLE_ANIM_ROOT* GetIdleAnimRoot(TESForm* apForm) const throw();
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const char* apName) const throw();
private:
    static void GetBehaviorGraphNameFromModelAnd3D(const char* apModel, const NiAVObject* ap3D, BSFixedString& arName) throw();
};

// src: PC_PDB_2019 0x1405aab00
IDLE_ANIM_ROOT* TESIdleManager::GetIdleAnimRoot(TESForm* apForm) const throw()
{
    if (apForm)
    {
        BSFixedString rootname;
        unsigned int type = apForm->cFormType;
        switch (type)
        {
        case 0x2d:
            static_cast<TESNPC*>(apForm)->GetRootBehaviorGraphName(rootname);
            break;
        case 0x51:
            rootname = *reinterpret_cast<BSFixedString*>(reinterpret_cast<char*>(apForm) + 0x48);
            break;
        default:
            GetBehaviorGraphNameFromModelAnd3D(TESModel::GetModel(apForm), 0, rootname);
            break;
        }
        return GetIdleAnimRoot(rootname.QString());
    }
    return 0;
}
}   // namespace ns_TESIdleManager_GetIdleAnimRoot_TESForm

// @f4 0x1405aabb0
namespace ns_TESIdleManager_GetIdleAnimRoot_TESObjectREFR {
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& other) throw();
    const char* QString() const throw();
    const char* data;
};

class NiAVObject;
class IDLE_ANIM_ROOT;

class TESForm
{
public:
    virtual ~TESForm() throw();
    char pad08[0x12];
    unsigned char cFormType;      // 0x1a
};

class TESModel
{
public:
    static const char* GetModel(TESForm* apForm) throw();
};

class TESNPC : public TESForm
{
public:
    bool GetRootBehaviorGraphName(BSFixedString& arName) const throw();
};

class BehaviorForm : public TESForm
{
public:
    char pad1b[0x40 - 0x1b];
    BSFixedString behaviorGraphName;   // 0x48
};

struct OBJ_REFR
{
    char pad00[0x20];
    TESForm* pBaseForm;           // 0x20
    char pad28[8];
};

class TESObjectREFR : public TESForm
{
public:
    virtual void vf1() throw();
    virtual void vf2() throw();
    virtual void vf3() throw();
    virtual void vf4() throw();
    virtual void vf5() throw();
    virtual void vf6() throw();
    virtual void vf7() throw();
    virtual void vf8() throw();
    virtual void vf9() throw();
    virtual void vf10() throw();
    virtual void vf11() throw();
    virtual void vf12() throw();
    virtual void vf13() throw();
    virtual void vf14() throw();
    virtual void vf15() throw();
    virtual void vf16() throw();
    virtual void vf17() throw();
    virtual void vf18() throw();
    virtual void vf19() throw();
    virtual void vf20() throw();
    virtual void vf21() throw();
    virtual void vf22() throw();
    virtual void vf23() throw();
    virtual void vf24() throw();
    virtual void vf25() throw();
    virtual void vf26() throw();
    virtual void vf27() throw();
    virtual void vf28() throw();
    virtual void vf29() throw();
    virtual void vf30() throw();
    virtual void vf31() throw();
    virtual void vf32() throw();
    virtual void vf33() throw();
    virtual void vf34() throw();
    virtual void vf35() throw();
    virtual void vf36() throw();
    virtual void vf37() throw();
    virtual void vf38() throw();
    virtual void vf39() throw();
    virtual void vf40() throw();
    virtual void vf41() throw();
    virtual void vf42() throw();
    virtual void vf43() throw();
    virtual void vf44() throw();
    virtual void vf45() throw();
    virtual void vf46() throw();
    virtual void vf47() throw();
    virtual void vf48() throw();
    virtual void vf49() throw();
    virtual void vf50() throw();
    virtual void vf51() throw();
    virtual void vf52() throw();
    virtual void vf53() throw();
    virtual void vf54() throw();
    virtual void vf55() throw();
    virtual void vf56() throw();
    virtual void vf57() throw();
    virtual void vf58() throw();
    virtual void vf59() throw();
    virtual void vf60() throw();
    virtual void vf61() throw();
    virtual void vf62() throw();
    virtual void vf63() throw();
    virtual void vf64() throw();
    virtual void vf65() throw();
    virtual void vf66() throw();
    virtual void vf67() throw();
    virtual void vf68() throw();
    virtual void vf69() throw();
    virtual void vf70() throw();
    virtual void vf71() throw();
    virtual void vf72() throw();
    virtual void vf73() throw();
    virtual void vf74() throw();
    virtual void vf75() throw();
    virtual void vf76() throw();
    virtual void vf77() throw();
    virtual void vf78() throw();
    virtual void vf79() throw();
    virtual void vf80() throw();
    virtual void vf81() throw();
    virtual void vf82() throw();
    virtual void vf83() throw();
    virtual void vf84() throw();
    virtual void vf85() throw();
    virtual void vf86() throw();
    virtual void vf87() throw();
    virtual void vf88() throw();
    virtual void vf89() throw();
    virtual void vf90() throw();
    virtual void vf91() throw();
    virtual void vf92() throw();
    virtual void vf93() throw();
    virtual void vf94() throw();
    virtual void vf95() throw();
    virtual void vf96() throw();
    virtual void vf97() throw();
    virtual void vf98() throw();
    virtual void vf99() throw();
    virtual void vf100() throw();
    virtual void vf101() throw();
    virtual void vf102() throw();
    virtual void vf103() throw();
    virtual void vf104() throw();
    virtual void vf105() throw();
    virtual void vf106() throw();
    virtual void vf107() throw();
    virtual void vf108() throw();
    virtual void vf109() throw();
    virtual void vf110() throw();
    virtual void vf111() throw();
    virtual void vf112() throw();
    virtual void vf113() throw();
    virtual void vf114() throw();
    virtual void vf115() throw();
    virtual void vf116() throw();
    virtual void vf117() throw();
    virtual void vf118() throw();
    virtual void vf119() throw();
    virtual void vf120() throw();
    virtual void vf121() throw();
    virtual void vf122() throw();
    virtual void vf123() throw();
    virtual void vf124() throw();
    virtual void vf125() throw();
    virtual void vf126() throw();
    virtual void vf127() throw();
    virtual void vf128() throw();
    virtual void vf129() throw();
    virtual void vf130() throw();
    virtual void vf131() throw();
    virtual void vf132() throw();
    virtual void vf133() throw();
    virtual void vf134() throw();
    virtual void vf135() throw();
    virtual void vf136() throw();
    virtual void vf137() throw();
    virtual void vf138() throw();
    virtual void vf139() throw();
    virtual NiAVObject* Get3D() const throw();   // 0x460
    virtual void vg141() throw();
    virtual void vg142() throw();
    virtual void vg143() throw();
    virtual void vg144() throw();
    virtual void vg145() throw();
    virtual void vg146() throw();
    virtual void vg147() throw();
    virtual void vg148() throw();
    virtual void vg149() throw();
    virtual void SetBehaviorGraphName(const BSFixedString& arName) throw();  // 0x4b0

    char pad_1b[0xc0 - 0x1b - 0x8 + 0x8 - 0x8 + 0x0];
    OBJ_REFR data;                // 0xc0
};

class TESIdleManager
{
public:
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const TESObjectREFR& arObjectToFindRoot) const throw();
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const char* apName) const throw();
private:
    static void GetBehaviorGraphNameFromModelAnd3D(const char* apModel, const NiAVObject* ap3D, BSFixedString& arName) throw();
};

// src: PC_PDB_2019 0x1405aabb0
IDLE_ANIM_ROOT* TESIdleManager::GetIdleAnimRoot(const TESObjectREFR& arObjectToFindRoot) const throw()
{
    BSFixedString rootname;
    TESObjectREFR& ref = const_cast<TESObjectREFR&>(arObjectToFindRoot);
    TESForm* pBase = ref.data.pBaseForm;
    NiAVObject* p3D = ref.Get3D();
    unsigned int type = pBase->cFormType;
    switch (type)
    {
    case 0x2d:
        static_cast<TESNPC*>(pBase)->GetRootBehaviorGraphName(rootname);
        break;
    case 0x51:
        rootname = static_cast<BehaviorForm*>(pBase)->behaviorGraphName;
        break;
    default:
        GetBehaviorGraphNameFromModelAnd3D(TESModel::GetModel(pBase), p3D, rootname);
        break;
    }
    ref.SetBehaviorGraphName(rootname);
    return GetIdleAnimRoot(rootname.QString());
}
}   // namespace ns_TESIdleManager_GetIdleAnimRoot_TESObjectREFR

// @f4 0x1405aac80
namespace ns_TESIdleManager_GetIdleAnimRoot_char {
class IDLE_ANIM_ROOT;

// src: Gamebryo (NiTMapItem)
template <class TKEY, class TVAL>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;
    TKEY m_key;
    TVAL m_val;
};

// src: Gamebryo (NiTMapBase: hashing and key comparison are virtual)
template <class TKEY, class TVAL>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashCode(TKEY key) const;
    virtual bool IsKeysEqual(TKEY key1, TKEY key2) const;

    bool GetAt(TKEY key, TVAL& val) const
    {
        const unsigned int uiIndex = KeyToHashCode(key);
        for (NiTMapItem<TKEY, TVAL>* pkItem = m_ppkHashTable[uiIndex]; pkItem; pkItem = pkItem->m_pkNext)
        {
            if (IsKeysEqual(key, pkItem->m_key))
            {
                val = pkItem->m_val;
                return true;
            }
        }
        return false;
    }

    unsigned int m_uiHashSize;
    NiTMapItem<TKEY, TVAL>** m_ppkHashTable;
    unsigned int m_uiCount;
};

// src: PC_PDB_2019 (BSTCaseInsensitiveStringMap<T>: a string-keyed NiTMap)
template <class T>
class BSTCaseInsensitiveStringMap : public NiTMapBase<const char*, T>
{
};

// src: PC_PDB_2019 (BSTSingletonSDM base; only its size is needed here)
struct BSTSingletonSDMBase
{
    char cSingletonData[8];
};

// src: PC_PDB_2019 (TESIdleManager, 72 bytes: IdleArrayMap at 0x8)
class TESIdleManager : public BSTSingletonSDMBase
{
public:
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const char* apBehaviorGraphName) const;

    BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT*> IdleArrayMap;   // 0x08
};

// The idle root of a behavior graph name, or null for an empty name or an unknown one.
// src: PC_PDB_2019 0x1405aac80
IDLE_ANIM_ROOT* TESIdleManager::GetIdleAnimRoot(const char* apBehaviorGraphName) const
{
    IDLE_ANIM_ROOT* pRoot = 0;
    if (apBehaviorGraphName && *apBehaviorGraphName)
        IdleArrayMap.GetAt(apBehaviorGraphName, pRoot);
    return pRoot;
}
}   // namespace ns_TESIdleManager_GetIdleAnimRoot_char

// @f4 0x1405aaee0
namespace ns_TESIdleManager_GetLooseIdleArray_char {
class TESForm;

// src: PC_PDB_2019 layout (size 0x20, base NiTLargePrimitiveArray<TESForm*>); contents not used here
class NiFormArray
{
public:
    char pad00[0x20];
};

struct IDLE_ANIM_ROOT
{
    char pad00[0x20];
    NiFormArray LooseIdleArray;         // 0x20
};

template <class TKEY, class TVAL>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;               // 0x00
    TKEY m_key;                         // 0x08
    TVAL m_val;                         // 0x10
};

template <class TKEY, class TVAL>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    bool GetAt(TKEY key, TVAL& val) const
    {
        uint32_t uiIndex = KeyToHashIndex(key);
        NiTMapItem<TKEY, TVAL>* pkItem = m_ppkHashTable[uiIndex];
        while (pkItem)
        {
            if (IsKeysEqual(key, pkItem->m_key))
            {
                val = pkItem->m_val;
                return true;
            }
            pkItem = pkItem->m_pkNext;
        }
        return false;
    }

protected:
    virtual uint32_t KeyToHashIndex(TKEY key) const;
    virtual bool IsKeysEqual(TKEY key1, TKEY key2) const;

    uint32_t m_uiHashSize;                      // 0x08
    NiTMapItem<TKEY, TVAL>** m_ppkHashTable;    // 0x10
    uint32_t m_uiCount;                         // 0x18
};

template <class T>
class BSTCaseInsensitiveStringMap : public NiTMapBase<const char*, T>
{
public:
    bool m_bCopy;                       // 0x20
};

class TESIdleManager
{
public:
    NiFormArray* GetLooseIdleArray(const char* apBehaviorGraphName) const;

    char pad00[0x08];
    BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT*> IdleArrayMap;     // 0x08
    char pad30[0x18];                                               // 0x30 LoadedIdleArray
};

// src: PC_PDB_2019 0x1405aaee0
NiFormArray* TESIdleManager::GetLooseIdleArray(const char* apBehaviorGraphName) const
{
    NiFormArray* pResult = 0;
    if (apBehaviorGraphName && *apBehaviorGraphName)
    {
        IDLE_ANIM_ROOT* pRoot = 0;
        if (IdleArrayMap.GetAt(apBehaviorGraphName, pRoot) && pRoot)
            pResult = &pRoot->LooseIdleArray;
    }
    return pResult;
}
}   // namespace ns_TESIdleManager_GetLooseIdleArray_char

// @f4 0x1405aaf80
namespace ns_TESIdleManager_GetLooseIdleArray_TESForm {
void* TESIdleManager_GetIdleAnimRoot_TESForm(void* self);

// Returns the entry sitting past the header of the object found for the
// given side, or null when there is none.
void* TESIdleManager_GetLooseIdleArray(void* self, void* other)
{
    void* result = NULL;

    if (other != NULL) {
        void* found = TESIdleManager_GetIdleAnimRoot_TESForm(self);
        if (found != NULL) {
            result = static_cast<char*>(found) + 0x20;
        }
    }

    return result;
}
}   // namespace ns_TESIdleManager_GetLooseIdleArray_TESForm

// @f4 0x1405aafb0
namespace ns_TESIdleManager_RemoveAsActionRoot {
class TESForm;

template <class T>
class NiTLargePrimitiveArray
{
public:
    virtual ~NiTLargePrimitiveArray();

    T NiFormArray_GetFormAt(uint32_t index) const;

    void SetAt(uint32_t index, T element)
    {
        if (index >= size)
        {
            size = index + 1;
            if (element != 0)
                ++usedCount;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++usedCount;
        }
        else if (base[index] != 0)
        {
            --usedCount;
        }
        base[index] = element;
    }

    T* base;
    uint32_t maxSize;
    uint32_t size;
    uint32_t usedCount;
    uint32_t growBy;
};

struct FormListMap
{
    NiTLargePrimitiveArray<TESForm*>* TESIdleManager_GetIdleAnimRoot_TESForm(TESForm* form);
    void TESIdleManager_RemoveAsActionRoot(TESForm* form);
};

void FormListMap::TESIdleManager_RemoveAsActionRoot(TESForm* form)
{
    if (form)
    {
        NiTLargePrimitiveArray<TESForm*>* list = TESIdleManager_GetIdleAnimRoot_TESForm(form);
        if (list)
        {
            uint32_t count = list->size;
            for (uint32_t i = 0; i < count; ++i)
            {
                if (list->NiFormArray_GetFormAt(i) == form)
                    list->SetAt(i, 0);
            }
        }
    }
}
}   // namespace ns_TESIdleManager_RemoveAsActionRoot

// @f4 0x1405ab170
namespace ns_TESIdleManager_GetIdleToPlay_TESObjectREFR {
// Scrap-heap allocator of a local array: heap pointer, entry pointer, capacity.
class BSScrapArrayAllocator
{
public:
    void* scrapHeap;
    void** entries;
    uint32_t capacity;
};

// A scrap-heap array of pointers: the allocator followed by the element count.
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

struct Form
{
    char unk00[0x1a];
    uint8_t formType;          // 0x1a
};

struct OwnerInfo
{
    char unk00[0x28];
    uint32_t unk28;            // 0x28
};

struct GlobalState
{
    char unk000[0x1c8];
    OwnerInfo* owner;          // 0x1c8
};

struct Entry
{
    char unk00[0x10];
    uint32_t flags;            // 0x10
};

struct Match
{
    char unk00[0x2a];
    uint8_t flags;             // 0x2a
};

struct QueryContext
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
    void* unk58;
    void* unk60;
    void* unk68;
};

GlobalState* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
void BSTArrayBase_ctor(uint32_t* count);
bool BSTArrayBase_InitialReserve(uint32_t* count, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>* reserve,
                   uint32_t capacity, uint32_t elementSize);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(uint32_t* count);
void TESIdleManager_GetIdleAnimRootOverrides(void* source, Form* form, ScrapPointerArray* list);
void* TESIdleManager_GetIdleAnimRoot_TESObjectREFR(void* source, Form* form);
void* Actor_GetReplayDelayArray(Form* reference);
Entry* NiFormArray_GetFormAt(void* item, uint32_t key);
QueryContext* ConditionCheckParams_ctor_TESForm(QueryContext* context, Form* form, void* target, void* extra);
Match* TESIdleForm_GetIdleToPlay(Entry* entry, QueryContext* context, void* referenceData);
bool TESIdleForm_CheckIdleEvent(Match* match);

Match* TESIdleManager_GetIdleToPlay_TESObjectREFR(void* source, Form* form, void* target, OwnerInfo* owner)
{
    Match* result = 0;
    if (owner == 0)
        owner = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->owner;
    if (form != 0 && owner != 0) {
        ScrapPointerArray list;
        list.scrapHeap = 0;
        list.entries = 0;
        list.capacity = 0;
        BSTArrayBase_ctor(&list.size);
        BSTArrayBase_InitialReserve(&list.size, &BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&list), 17, 8);

        TESIdleManager_GetIdleAnimRootOverrides(source, form, &list);
        void* extra = TESIdleManager_GetIdleAnimRoot_TESObjectREFR(source, form);
        if (extra) {
            int index = -1;
            for (int i = 0; (uint32_t)i < list.size && index == -1; ++i) {
                if (list.entries[i] == extra)
                    index = i;
            }
            if (index == -1) {
                uint32_t slot = list.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&list),
                                                      list.capacity, 8);
                if (slot != (uint32_t)-1) {
                    void** entry = &list.entries[slot];
                    if (entry)
                        *entry = extra;
                }
            }
        }

        Form* reference = form->formType == 0x41 ? form : 0;
        void* referenceData = 0;
        if (reference)
            referenceData = Actor_GetReplayDelayArray(reference);

        for (uint32_t i = 0; i < list.size && !result; ++i) {
            void* item = list.entries[i];
            if (item) {
                uint32_t key = owner->unk28;
                Entry* entry = NiFormArray_GetFormAt(item, key);
                if (entry && !((uint8_t)(entry->flags >> 5) & 1)) {
                    QueryContext context;
                    ConditionCheckParams_ctor_TESForm(&context, form, target, 0);
                    result = TESIdleForm_GetIdleToPlay(entry, &context, referenceData);
                    if (result && !(result->flags & 2)) {
                        if (!TESIdleForm_CheckIdleEvent(result))
                            result = 0;
                    }
                }
            }
        }

        if (list.entries) {
            BSScrapArrayAllocator_Deallocate(&list);
            list.size = 0;
        }
        BSTArrayBase_dtor(&list.size);
    }
    return result;
}
}   // namespace ns_TESIdleManager_GetIdleToPlay_TESObjectREFR

// @f4 0x1405ab4d0
namespace ns_TESIdleManager_CollectIdles_BGSActionData {
struct BGSActionData {
    void* vtable;
    void* spRef;
    void* spTargetRef;
    void* pAction;
};
struct IdleArray;
class TESIdleManager {
public:
    bool CollectIdles(BGSActionData& actionData, IdleArray& idleArray);
};
extern __declspec(thread) BGSActionData* TESIdleManager_pCurrentActionData;
bool TESIdleManager_CollectIdles(TESIdleManager* manager, void* actor, void* action, void* target, IdleArray& idleArray);

// src: PC_PDB_2019 0x1405ab4d0
bool TESIdleManager::CollectIdles(BGSActionData& actionData, IdleArray& idleArray)
{
    TESIdleManager_pCurrentActionData = &actionData;
    bool result = TESIdleManager_CollectIdles(this, actionData.spRef, actionData.spTargetRef, actionData.pAction, idleArray);
    TESIdleManager_pCurrentActionData = 0;
    return result;
}
}   // namespace ns_TESIdleManager_CollectIdles_BGSActionData

// @f4 0x1405ab7c0
namespace ns_TESIdleManager_CollectActionIdlesForRoot {
// src: PC_PDB_2019 0x1405ab7c0

class TESConditionItem;
class TESObjectREFR;
class TESIdleForm;
class BGSAction;

namespace BSContainer {
    enum ForEachResult {
        kContinue = 1
    };
}


class BGSAction : public TESForm {
public:
    BSFixedString kKeywordString;
    uint32_t uiIndex;
};

class NiFormArray {
public:
    virtual ~NiFormArray();
    TESForm* GetFormAt(uint32_t auiIndex) const;

    TESForm** m_pBase;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint32_t m_uiCount;
    bool GetAt(uint32_t auiIdx, TESForm*& arpOut) const { if (auiIdx >= m_uiCount) return false; arpOut = m_pBase[auiIdx]; return true; }
};

class IDLE_ANIM_ROOT {
public:
    NiFormArray ActionAnimA;
    NiFormArray LooseAnimA;
    BSFixedString BehaviorGraphName;
};

struct EVENT_COLLECT_FILTER {
    uint32_t AnimationFilter;
    bool bDefaultCheckConditions;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    TESForm* pDefaultObjects[0x150];
};

class TESCondition {
public:
    TESConditionItem* pHead;
};

struct ObjectEventFinder;
extern "C" BSContainer::ForEachResult ObjectEventFinder_operator_call(ObjectEventFinder* apThis, TESIdleForm* apIdle);
extern "C" void TESIdleForm_ForEachIdle_ObjectEventFinder(TESIdleForm* apThis, ObjectEventFinder& arFinder);

struct ObjectEventFinder {
    ObjectEventFinder(
        const TESObjectREFR* apActionRef,
        const TESObjectREFR* apActivatedRef,
        BSTArray<const TESIdleForm*, BSScrapArrayAllocator>& arOutArray,
        const EVENT_COLLECT_FILTER* apFilterData,
        bool abIgnoreConditions)
        : pActionRef(apActionRef),
          pActivatedRef(apActivatedRef),
          pOutArray(&arOutArray),
          pFilterData(apFilterData),
          bIgnoreConditions(abIgnoreConditions),
          bFound(false) {
        if (!pActionRef) pActionRef = apActivatedRef;
    }

    BSContainer::ForEachResult operator()(TESIdleForm* apIdle) {
        return ObjectEventFinder_operator_call(this, apIdle);
    }

    const TESObjectREFR* pActionRef;
    const TESObjectREFR* pActivatedRef;
    BSTArray<const TESIdleForm*, BSScrapArrayAllocator>* pOutArray;
    const EVENT_COLLECT_FILTER* pFilterData;
    bool bIgnoreConditions;
    bool bFound;
};

class TESIdleForm : public TESForm {
public:
    template <class T>
    void ForEachIdle(T& arFunctor) {
        if (arFunctor(this) == BSContainer::kContinue && pChildArray) {
            TESForm* pChildForm = nullptr;
            for (uint32_t i = 0; pChildArray->GetAt(i, pChildForm); ++i) {
                if (pChildForm) {
                    TESIdleForm_ForEachIdle_ObjectEventFinder(static_cast<TESIdleForm*>(pChildForm), arFunctor);
                }
            }
        }
    }

    TESCondition kConditions;
    uint8_t aIdleData[0x08];
    NiFormArray* pChildArray;
};

class TESIdleManager {
public:
    static bool CollectActionIdlesForRoot(
        unsigned int auiAction,
        const IDLE_ANIM_ROOT& arRoot,
        const TESObjectREFR* apActionRef,
        const TESObjectREFR* apActivatedRef,
        BSTArray<const TESIdleForm*, BSScrapArrayAllocator>& arOutArray,
        const EVENT_COLLECT_FILTER* apFilterData,
        bool abIgnoreConditionsC);
};

bool TESIdleManager::CollectActionIdlesForRoot(
    unsigned int auiAction,
    const IDLE_ANIM_ROOT& arRoot,
    const TESObjectREFR* apActionRef,
    const TESObjectREFR* apActivatedRef,
    BSTArray<const TESIdleForm*, BSScrapArrayAllocator>& arOutArray,
    const EVENT_COLLECT_FILTER* apFilterData,
    bool abIgnoreConditionsC)
{

    TESForm* pActionForm = BGSDefaultObjectManager::QInstance().pDefaultObjects[static_cast<int>(auiAction)];
    BGSAction* pAction = (pActionForm && pActionForm->cFormType == 6) ? static_cast<BGSAction*>(pActionForm) : nullptr;
    uint32_t uiIndex = pAction ? pAction->uiIndex : 0;
    TESIdleForm* pIdle = pAction ? static_cast<TESIdleForm*>(arRoot.ActionAnimA.GetFormAt(uiIndex)) : nullptr;

    bool bResult = false;
    if (pIdle) {
        ObjectEventFinder eventfinder(apActionRef, apActivatedRef, arOutArray, apFilterData, abIgnoreConditionsC);
        pIdle->ForEachIdle(eventfinder);
        bResult = eventfinder.bFound;
    }
    return bResult;
}
}   // namespace ns_TESIdleManager_CollectActionIdlesForRoot

// @f4 0x1405ab8c0
namespace ns_TESIdleManager_GetBehaviorGraphNameForForm {
void* TESModel_GetModel_TESForm(void* form);
void TESIdleManager_GetBehaviorGraphNameFromModelAnd3D(void* model, void* argA, void* argB);
void* BSFixedString_operator_assign(void* target, void* source);
bool TESNPC_GetRootBehaviorGraphName(void* npc, void* argA, void* argB);

// Dispatches a per-form request to the handler for the record's type tag.
void TESIdleManager_GetBehaviorGraphNameForForm(void* self, void* a2, void* a3)
{
    unsigned int formType = *((const unsigned char*)self + 0x1a);

    switch (formType) {
    case 0x2d:
        TESNPC_GetRootBehaviorGraphName(self, a2, a3);
        break;
    case 0x51:
        BSFixedString_operator_assign(a2, (char*)self + 0x48);
        break;
    default:
        TESIdleManager_GetBehaviorGraphNameFromModelAnd3D(TESModel_GetModel_TESForm(self), a3, a2);
        break;
    }
}
}   // namespace ns_TESIdleManager_GetBehaviorGraphNameForForm

// @f4 0x1405ab930
namespace ns_TESIdleManager_GetBehaviorGraphNameFromModelAnd3D {
extern unsigned char str_empty[];
extern unsigned char str_hkx[];
void BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(__int64, __int64);
unsigned char AnimationSystemUtils_GetRootBehaviorFilenameFromProject(__int64, __int64, __int64);
void AnimationSystemUtils_RetrieveBehaviorGraphDataFrom3D(__int64, __int64, __int64);
void BSFixedString_ctor(__int64);
__int64 BSFixedString_ctor_char(__int64, __int64);
__int64 BSFixedString_ctor_char(__int64, int);
void BSFixedString_dtor(__int64);
void BSFixedString_operator_assign_2(__int64, __int64);
__int64 BSFixedString_QString(__int64);
void FilePathUtilities_SplitPath(__int64, __int64, __int64);
void FilePathUtilities_SplitExt(__int64, __int64, __int64);
void FilePathUtilities_NormPath(__int64, __int64, unsigned char);

void TESIdleManager_GetBehaviorGraphNameFromModelAnd3D(__int64 obj, __int64 value, __int64 value2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
        __int64 ninth;
        __int64 tenth;
        __int64 eleventh;
        __int64 twelfth;
        __int64 item13;
        __int64 item14;
        __int64 item15;
        __int64 item16;
        __int64 item17;
        __int64 item18;
        __int64 item19;
        __int64 item20;
        __int64 item21;
        __int64 item22;
        __int64 item23;
        __int64 item24;
        __int64 item25;
        __int64 item26;
        __int64 item27;
        __int64 item28;
        __int64 item29;
        __int64 item30;
        __int64 item31;
        __int64 item32;
        __int64 item33;
        __int64 item34;
        int item35;
        int item36;
        __int64 item37;
        __int64 item38;
        __int64 item39;
        __int64 item40;
        __int64 item41;
        __int64 item42;
        __int64 item43;
        __int64 item44;
        __int64 item45;
        __int64 item46;
        __int64 item47;
        __int64 item48;
        __int64 item49;
        __int64 item50;
        __int64 item51;
        __int64 item52;
        __int64 item53;
        __int64 item54;
        __int64 item55;
        __int64 item56;
        __int64 item57;
        __int64 item58;
        __int64 item59;
        __int64 item60;
        __int64 item61;
        __int64 item62;
        __int64 item63;
        __int64 item64;
        __int64 item65;
        __int64 item66;
        __int64 item67;
        __int64 item68;
        __int64 item69;
        __int64 item70;
        __int64 item71;
        int item72;
        int item73;
        __int64 item74;
        __int64 item75;
        __int64 item76;
        __int64 item77;
        __int64 item78;
        __int64 item79;
        __int64 item80;
        __int64 item81;
        __int64 item82;
        __int64 item83;
        __int64 item84;
        __int64 item85;
        __int64 item86;
        __int64 item87;
        __int64 item88;
        __int64 item89;
        __int64 item90;
        __int64 item91;
        __int64 item92;
        __int64 item93;
        __int64 item94;
        __int64 item95;
        __int64 item96;
        __int64 item97;
        __int64 item98;
        __int64 item99;
        __int64 item100;
        __int64 item101;
        __int64 item102;
        __int64 item103;
        __int64 item104;
        __int64 item105;
        __int64 item106;
        __int64 item107;
        __int64 item108;
        int item109;
        int item110;
        __int64 item111;
        __int64 item112;
        __int64 item113;
        __int64 item114;
        __int64 item115;
        __int64 item116;
        __int64 item117;
        __int64 item118;
        __int64 item119;
        __int64 item120;
        __int64 item121;
        __int64 item122;
        __int64 item123;
        __int64 item124;
        __int64 item125;
        __int64 item126;
        __int64 item127;
        __int64 item128;
        __int64 item129;
        __int64 item130;
        __int64 item131;
        __int64 item132;
        __int64 item133;
        __int64 item134;
        __int64 item135;
        __int64 item136;
        __int64 item137;
        __int64 item138;
        __int64 item139;
        __int64 item140;
        __int64 item141;
        __int64 item142;
        __int64 item143;
        __int64 item144;
        __int64 item145;
        int item146;
        int item147;
    } locals;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 value9;
    __int64 value10;
    BSFixedString_operator_assign_2(value2, BSFixedString_ctor_char((__int64)&value3, 0));
    BSFixedString_dtor((__int64)&value3);
    if (obj != 0) {
        if (*(unsigned char*)obj != 0) {
            locals.item71 = 0;
            locals.item72 = (unsigned int)0;
            locals.item108 = 0;
            locals.item109 = (unsigned int)0;
            locals.item34 = 0;
            locals.item35 = (unsigned int)0;
            locals.item145 = 0;
            locals.item146 = (unsigned int)0;
            if (value != 0) {
                BSFixedString_ctor((__int64)&value3);
                AnimationSystemUtils_RetrieveBehaviorGraphDataFrom3D(value, obj, (__int64)&value3);
                FilePathUtilities_SplitPath(BSFixedString_QString((__int64)&value3), (__int64)&locals.item75, (__int64)&locals);
                BSFixedString_dtor((__int64)&value3);
            } else {
                FilePathUtilities_SplitPath(obj, (__int64)&locals.item75, (__int64)&locals);
                value4 = locals.item34;
                FilePathUtilities_SplitExt(value4 != 0 ? value4 : (__int64)str_empty, (__int64)&locals, (__int64)&locals.item112);
                BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign((__int64)&locals, (__int64)str_hkx);
            }
            value5 = locals.item34;
            value6 = (__int64)&locals.item38;
            value7 = value5 != 0 ? value5 : (__int64)str_empty;
            value8 = locals.item108;
            if (AnimationSystemUtils_GetRootBehaviorFilenameFromProject(value8 != 0 ? value8 : (__int64)str_empty, value7, value6) != 0) {
                value9 = locals.item71;
                FilePathUtilities_NormPath(value9 != 0 ? value9 : (__int64)str_empty, (__int64)&locals.item38, 1);
                value10 = locals.item71;
                BSFixedString_operator_assign_2(value2, BSFixedString_ctor_char((__int64)&value3, value10 != 0 ? value10 : (__int64)str_empty));
                BSFixedString_dtor((__int64)&value3);
            }
        }
    }
}
}   // namespace ns_TESIdleManager_GetBehaviorGraphNameFromModelAnd3D

// @f4 0x1405abb00
namespace ns_TESIdleManager_GetIdleForSequence {
class TESForm;
class TESObjectREFR;
struct IDLE_REPLAY_DELAY;
template <class T, int N> class BSTSmallArray;
struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR* apSubject, TESObjectREFR* apTarget, const TESForm* apForm);
    uint64_t data[14];
};
class TESIdleForm {
public:
    TESIdleForm* GetChildIdleToPlay(ConditionCheckParams& arParams, BSTSmallArray<IDLE_REPLAY_DELAY, 1>* apDelays);
    uint32_t GetChildCount() const;
    TESIdleForm* GetChildByIndex(uint32_t auiIndex);   // GetChildByIndex
};
class BGSActionData {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    TESIdleForm* pSequence;      // 40
    uint64_t unk48;
    uint32_t uiSequenceIndex;    // 50
};
class TESIdleManager {
    TESIdleForm* GetIdleForSequence(BGSActionData* apActionData, TESObjectREFR* apRef, TESObjectREFR* apTarget);
};

// src: PC_PDB_2019 0x1405abb00
TESIdleForm* TESIdleManager::GetIdleForSequence(BGSActionData* apActionData, TESObjectREFR* apRef, TESObjectREFR* apTarget) {
    TESIdleForm* pResult = 0;
    TESIdleForm* pSequence = apActionData->pSequence;
    if (pSequence) {
        const uint32_t uiIndex = apActionData->uiSequenceIndex;
        const uint32_t uiCount = pSequence->GetChildCount();
        if (uiIndex < uiCount) {
            TESIdleForm* pIdle = pSequence->GetChildByIndex(uiIndex);
            if (pIdle) {
                ConditionCheckParams kParams(apRef, apTarget, 0);
                TESIdleForm* pChild = pIdle->GetChildIdleToPlay(kParams, 0);
                if (pChild)
                    pIdle = pChild;
            }
            ++apActionData->uiSequenceIndex;
            pResult = pIdle;
            if (apActionData->uiSequenceIndex >= uiCount) {
                apActionData->pSequence = 0;
                apActionData->uiSequenceIndex = 0;
            }
        }
    }
    return pResult;
}
}   // namespace ns_TESIdleManager_GetIdleForSequence

// @f4 0x1405abbd0
namespace ns_TESIdleManager_lambda_88342bdd_operator_call {
uint64_t TESForm_InitItem(uint64_t);

uint32_t TESIdleManager_lambda_88342bdd_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
        if (!((static_cast<uint8_t>((value2 >> 3)) & 1) != 0)) {
            TESForm_InitItem(value1);
            return 1;
        }
        *reinterpret_cast<uint8_t*>(arg3) = 1;
        return 1;
    }
    *reinterpret_cast<uint8_t*>(arg3) = 1;
    return 1;
}
}   // namespace ns_TESIdleManager_lambda_88342bdd_operator_call

// @f4 0x1405abc10
namespace ns_TESIdleManager_lambda_88342bdd_helper_func_cdecl {
extern "C" void TESForm_InitItem(void* self);

struct TESIdleManager_lambda_88342bdd_helper_func_cdecl_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" int TESIdleManager_lambda_88342bdd_helper_func_cdecl(TESIdleManager_lambda_88342bdd_helper_func_cdecl_Struct** self, uint8_t* out)
{
    TESIdleManager_lambda_88342bdd_helper_func_cdecl_Struct* obj = *self;
    if (obj != nullptr) {
        uint32_t flags = obj->unk10;
        uint8_t bit = (uint8_t)((flags >> 3) & 1);
        if (bit == 0) {
            TESForm_InitItem(obj);
            return 1;
        }
    }
    *out = 1;
    return 1;
}
}   // namespace ns_TESIdleManager_lambda_88342bdd_helper_func_cdecl

// @f4 0x1405abc60
namespace ns_TESIdleManager_lambda_eb0f7f22_operator_call {
struct Object
{
};

bool TESIdleForm_InitParents(Object* object, void* arg) throw();

int TESIdleManager_lambda_eb0f7f22_operator_call(void* self, Object** object, bool* result)
{
    Object* o = *object;
    if (o && TESIdleForm_InitParents(o, 0))
    {
        *result = true;
        return 1;
    }
    *result = false;
    return 1;
}
}   // namespace ns_TESIdleManager_lambda_eb0f7f22_operator_call

// @f4 0x1405abca0
namespace ns_TESIdleManager_lambda_eb0f7f22_helper_func_cdecl {
extern "C" bool TESIdleForm_InitParents(void* self, uint32_t flags);

extern "C" int TESIdleManager_lambda_eb0f7f22_helper_func_cdecl(void** self, uint8_t* out)
{
    void* obj = *self;
    if (obj != nullptr && TESIdleForm_InitParents(obj, 0)) {
        *out = 1;
        return 1;
    }
    *out = 0;
    return 1;
}
}   // namespace ns_TESIdleManager_lambda_eb0f7f22_helper_func_cdecl

// @f4 0x1405abd10
namespace ns_TESIdleManager_lambda_75c70356_operator_call {
class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void** data;
    uint32_t capacity;
};
struct ItemArray { BSScrapArrayAllocator allocator; BSTArrayBase base; };
struct Filter {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
};
struct Input { void* field00; void* field08; void* field10; void* field18; void* value; };
struct Context { void* first; void** second; ItemArray* array; };
void ConditionCheckParams_ctor_TESForm(Filter*, void*, void*, int);
bool TESCondition_IsTrue_ConditionCheckParams(void*, Filter*);
bool TESIdleForm_CheckIdleEvent(Input*);
int TESIdleManager_lambda_75c70356_operator_call(Context* context, Input* item)
{
    Filter filter;
    ConditionCheckParams_ctor_TESForm(&filter, context->first, *context->second, 0);
    int result = TESCondition_IsTrue_ConditionCheckParams(&item->value, &filter) != 0;
    if (result == 1 && TESIdleForm_CheckIdleEvent(item)) {
        ItemArray* array = context->array;

        uint32_t index = array->base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&array->allocator), array->allocator.capacity, 8);
        if (index != 0xffffffff) {
            void** slot = &array->allocator.data[index];
            if (slot)
                *slot = item;
        }
    }
    return result;
}
}   // namespace ns_TESIdleManager_lambda_75c70356_operator_call

// @f4 0x1405abed0
namespace ns_TESIdleManager_lambda_f68f9d9b_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESIdleManager_lambda_f68f9d9b_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESIdleManager_lambda_f68f9d9b_operator_call

// @f4 0x1405abf50
namespace ns_TESIdleManager_lambda_64f8ce83_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESIdleManager_lambda_64f8ce83_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESIdleManager_lambda_64f8ce83_operator_call

// @f4 0x1405abfe0
namespace ns_TESIdleManager_lambda_db9e3c93_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESIdleManager_lambda_db9e3c93_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESIdleManager_lambda_db9e3c93_operator_call

// @f4 0x1405ac030
namespace ns_TESIdleManager_lambda_db9e3c93_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESIdleManager_lambda_db9e3c93_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESIdleManager_lambda_db9e3c93_helper_func_cdecl

// @f4 0x1405ac0b0
namespace ns_TESIdleManager_lambda_220dafee_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESIdleManager_lambda_220dafee_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESIdleManager_lambda_220dafee_operator_call

// @f4 0x1405ac0d0
namespace ns_TESIdleManager_lambda_220dafee_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESIdleManager_lambda_220dafee_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_TESIdleManager_lambda_220dafee_helper_func_cdecl

// @f4 0x1405ac100
namespace ns_AddUnique_IDLE_ANIM_ROOT_BSScrapArrayAllocator {
class ScrapHeap;

struct BSScrapArrayOfPointers {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers::AddUnique(void* const& item)
{
    uint32_t index = Find(item);
    if (index == 0xFFFFFFFF) {
        index = Push(item);
    }
    return index;
}
}   // namespace ns_AddUnique_IDLE_ANIM_ROOT_BSScrapArrayAllocator

// @f4 0x1405ac1b0
namespace ns_AllocateSufficient_BSFixedString_BSScrapArrayAllocator {
struct ScrapArray : public BSScrapArrayAllocator
{
    BSTArrayBase base;          // 0x18

    void AllocateSufficient_BSFixedString_BSScrapArrayAllocator(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);

void ScrapArray::AllocateSufficient_BSFixedString_BSScrapArrayAllocator(uint32_t count)
{
    uint32_t cap = capacity;
    uint32_t needed = base.size + count;
    if (needed > cap)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_SetAllocSize(&base, functor, cap, needed, 8);
    }
}
}   // namespace ns_AllocateSufficient_BSFixedString_BSScrapArrayAllocator

// @f4 0x1405ac1f0
namespace ns_ClearArray_TESIdleForm_BSTArrayHeapAllocator {
// ClearArray_TESIdleForm_BSTArrayHeapAllocator: deletes every item an array points to; then, when the array has a buffer, empties it and, when asked,
// also gives the buffer back. The items are a private polymorphic stand-in; the array uses the shared include/ types.

class Item
{
public:
    virtual ~Item();
};

struct ItemArray
{
    Item** begin() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    void ClearArray_TESIdleForm_BSTArrayHeapAllocator(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ItemArray::ClearArray_TESIdleForm_BSTArrayHeapAllocator(bool release)
{
    for (Item* item : *this)
        delete item;
    if (allocator.data)
    {
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_ClearArray_TESIdleForm_BSTArrayHeapAllocator

// @f4 0x1405ac3d0
namespace ns_BSTArray_ConditionalRemove_lambda_eb0f7f22 {
extern "C" bool TESIdleForm_InitParents(void* item, uint32_t flag);

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void** Data() const { return static_cast<void**>(data); }

    void** RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(void*));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void** RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(void*));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct EndIter {
    void** ptr;
    EndIter(const Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter() {}
};

// Iterates array elements and removes entries flagged by the predicate.
// src: PC_PDB_2019 0x1405ac3d0
void Array::ForEachRemovable(void* ctx, bool fastRemove) {
    (void)ctx;
    void** it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter(this).ptr && result == 1) {
        bool removeItem = (*it && TESIdleForm_InitParents(*it, 0));
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_eb0f7f22

// @f4 0x1405ac590
namespace ns_Find_IDLE_ANIM_ROOT {
int32_t Find_IDLE_ANIM_ROOT(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace ns_Find_IDLE_ANIM_ROOT

// @f4 0x1405ac5e0
namespace ns_Find_IDLE_ANIM_ROOT_BSScrapArrayAllocator_IDLE_ANIM_ROOT {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_IDLE_ANIM_ROOT_BSScrapArrayAllocator_IDLE_ANIM_ROOT(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_IDLE_ANIM_ROOT_BSScrapArrayAllocator_IDLE_ANIM_ROOT

// @f4 0x1405ac630
namespace ns_Find_TESIdleForm {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_TESIdleForm(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESIdleForm

// @f4 0x1405ac680
namespace ns_BSTArray_ForEach_TESIdleForm {
class Item
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_TESIdleForm();

    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_TESIdleForm()
{
    for (Item* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_TESIdleForm

// @f4 0x1405ac6e0
namespace ns_TESIdleForm_ForEachIdle_lambda_75c70356 {
struct Node;

struct Children
{
    char pad00[8];
    Node** data;  // 0x08
    char pad10[4];
    uint32_t size;          // 0x14
};

struct Node
{
    char pad00[0x30];
    Children* children;  // 0x30

    void TESIdleForm_ForEachIdle_lambda_75c70356(void* arg);
};

int TESIdleManager_lambda_75c70356_operator_call(void* arg, Node* node);

void Node::TESIdleForm_ForEachIdle_lambda_75c70356(void* arg)
{
    if (TESIdleManager_lambda_75c70356_operator_call(arg, this) == 1 && children)
    {
        uint32_t i = 0;
        bool done = false;
        while (!done)
        {
            if (i >= children->size)
                done = true;
            else
            {
                Node* child = children->data[i];
                if (child)
                    child->TESIdleForm_ForEachIdle_lambda_75c70356(arg);
                ++i;
            }
        }
    }
}
}   // namespace ns_TESIdleForm_ForEachIdle_lambda_75c70356

// @f4 0x1405ac750
namespace ns_TESIdleForm_ForEachIdle_ObjectEventFinder {
struct Node;

struct Children
{
    char pad00[8];
    Node** data;  // 0x08
    char pad10[4];
    uint32_t size;          // 0x14
};

struct Node
{
    char pad00[0x30];
    Children* children;  // 0x30

    void TESIdleForm_ForEachIdle_ObjectEventFinder(void* arg);
};

int ObjectEventFinder_operator_call(void* arg, Node* node);

void Node::TESIdleForm_ForEachIdle_ObjectEventFinder(void* arg)
{
    if (ObjectEventFinder_operator_call(arg, this) == 1 && children)
    {
        uint32_t i = 0;
        bool done = false;
        while (!done)
        {
            if (i >= children->size)
                done = true;
            else
            {
                Node* child = children->data[i];
                if (child)
                    child->TESIdleForm_ForEachIdle_ObjectEventFinder(arg);
                ++i;
            }
        }
    }
}
}   // namespace ns_TESIdleForm_ForEachIdle_ObjectEventFinder

// @f4 0x1405ac7c0
namespace ns_TESCondition_IsTrue_ConditionItemIsTrueForActivateObjectCheck {
// addr: 0x1405ac7c0
// src: public symbol name, PC_PDB_2019 0x1405ac7c0

struct TESConditionItem
{
    TESConditionItem* pNext;   // 0x00
    uint8_t pad08[0x28];                // 0x08
    uint8_t cFlags;                     // 0x30
};

struct ConditionCheckParams
{
    uint8_t pad00[0x64];                // 0x00
    bool bOutDispFailure;               // 0x64
};

bool ConditionItemIsTrueForActivateObjectCheck_operator_call(const void* apSelf, const TESConditionItem& arItem, ConditionCheckParams& arParams) throw();
void TESCondition_ScriptScopeData_ctor(void* apSelf, ConditionCheckParams& arParams) throw();
void TESCondition_ScriptScopeData_dtor(void* apSelf) throw();

struct ConditionItemIsTrueForActivateObjectCheck
{
    const void* pFilter;

    bool operator()(const TESConditionItem& arItem, ConditionCheckParams& arParams) const throw()
    {
        return ConditionItemIsTrueForActivateObjectCheck_operator_call(this, arItem, arParams);
    }
};

class TESCondition
{
public:
    TESConditionItem* pHead;

    struct ScriptScopeData
    {
        uint64_t m_data[3];

        ScriptScopeData(ConditionCheckParams& arParams) throw()
        {
            TESCondition_ScriptScopeData_ctor(this, arParams);
        }

        ~ScriptScopeData() throw()
        {
            TESCondition_ScriptScopeData_dtor(this);
        }
    };

    bool TESCondition_IsTrue_ConditionItemIsTrueForActivateObjectCheck(ConditionCheckParams& aParamData,
        const ConditionItemIsTrueForActivateObjectCheck& arIsTrueFunc) const;
};

bool TESCondition::TESCondition_IsTrue_ConditionItemIsTrueForActivateObjectCheck(ConditionCheckParams& aParamData,
    const ConditionItemIsTrueForActivateObjectCheck& arIsTrueFunc) const
{
    TESConditionItem* pItem = pHead;
    bool bResult = true;
    aParamData.bOutDispFailure = false;
    if (pItem)
    {
        ScriptScopeData scopeData(aParamData);
        bool bCurrent = false;
        bool bInOr = false;
        do
        {
            if (!bInOr)
            {
                bCurrent = arIsTrueFunc(*pItem, aParamData);
                if ((pItem->cFlags & 1) != 0)
                {
                    bInOr = true;
                }
                else
                {
                    bResult &= bCurrent;
                }
            }
            else
            {
                if (!bCurrent)
                {
                    bCurrent = arIsTrueFunc(*pItem, aParamData);
                }
                if ((pItem->cFlags & 1) == 0)
                {
                    bInOr = false;
                    bResult &= bCurrent;
                }
            }
        } while ((bInOr | bResult) && (pItem = pItem->pNext) != 0);
        if (bInOr)
        {
            bResult &= bCurrent;
        }
    }
    return bResult;
}
}   // namespace ns_TESCondition_IsTrue_ConditionItemIsTrueForActivateObjectCheck

// @f4 0x1405ac880
namespace ns_RemoveFirstEqual_TESIdleForm {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_TESIdleForm(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_TESIdleForm

// @f4 0x1405ac920
namespace ns_RemoveFirstEqual_TESIdleForm_BSTArrayHeapAllocator_TESIdleForm {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_TESIdleForm_BSTArrayHeapAllocator_TESIdleForm(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_TESIdleForm_BSTArrayHeapAllocator_TESIdleForm

// @f4 0x1405ac9d0
namespace ns_BSScrapArray_IDLE_ANIM_ROOT_ctor {
class IDLE_ANIM_ROOT;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<IDLE_ANIM_ROOT*>: a BSTArray<IDLE_ANIM_ROOT*, BSScrapArrayAllocator>.
class IDLE_ANIM_ROOTPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    IDLE_ANIM_ROOTPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IDLE_ANIM_ROOTPtrScrapArray* IDLE_ANIM_ROOTPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(IDLE_ANIM_ROOT*));
    return this;
}
}   // namespace ns_BSScrapArray_IDLE_ANIM_ROOT_ctor

// @f4 0x1405aca40
namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_ctor {
class IDLE_ANIM_ROOT;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<IDLE_ANIM_ROOT*, BSScrapArrayAllocator>
class IDLE_ANIM_ROOTPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    IDLE_ANIM_ROOTPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IDLE_ANIM_ROOTPtrScrapBSTArray* IDLE_ANIM_ROOTPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(IDLE_ANIM_ROOT*));
    return this;
}
}   // namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_ctor

// @f4 0x1405acab0
namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESIdleForm_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_ctor

// @f4 0x1405acb30
namespace ns_BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_ctor {
void* NiMalloc_uint64(uint32_t size);

// src: RTTI
class IDLE_ANIM_ROOT;

// src: RTTI
template <class K, class V>
class NiTMapItem {
};

// The default allocator of map items.  src: RTTI
template <class Item>
class DFALL {
};

// A hash map with a fixed bucket count.  src: RTTI; layout: modding community
template <class Allocator, class K, class V>
class NiTMapBase {
public:
    NiTMapBase(uint32_t hashSize) : m_hashSize(hashSize), m_count(0)
    {
        m_buckets = (void**)NiMalloc_uint64(sizeof(void*) * hashSize);
        memset(m_buckets, 0, sizeof(void*) * m_hashSize);
    }
    virtual ~NiTMapBase();

    uint32_t m_hashSize;
    void** m_buckets;
    uint32_t m_count;
    Allocator m_allocator;
};

// A string-keyed map that can copy its keys.  src: reasoned name
template <class Parent, class V>
class StringMapBase : public Parent {
public:
    StringMapBase(uint32_t hashSize, bool copy) : Parent(hashSize), m_copy(copy) {}
    virtual ~StringMapBase();

    bool m_copy;
};

// A string-keyed map that ignores case.  src: RTTI
template <class V>
class BSTCaseInsensitiveStringMap : public StringMapBase<NiTMapBase<DFALL<NiTMapItem<const char*, V> >, const char*, V>, V> {
public:
    BSTCaseInsensitiveStringMap(uint32_t hashSize, bool copy);
    virtual ~BSTCaseInsensitiveStringMap();
};

template <>
BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT*>::BSTCaseInsensitiveStringMap(uint32_t hashSize, bool copy)
    : StringMapBase<NiTMapBase<DFALL<NiTMapItem<const char*, IDLE_ANIM_ROOT*> >, const char*, IDLE_ANIM_ROOT*>, IDLE_ANIM_ROOT*>(hashSize, copy)
{
}
}   // namespace ns_BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_ctor

// @f4 0x1405acbd0
namespace ns_NiTMap_char_IDLE_ANIM_ROOT_ctor {
class IDLE_ANIM_ROOT;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc_uint64(unsigned int size);
void* memset_2(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc_uint64(hashSize * 8));
        memset_2(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K, V> >, K, V>
{
public:
    NiTMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTMap@PEBDPEAVIDLE_ANIM_ROOT@@@@6B@)
template <>
NiTMap<const char*, IDLE_ANIM_ROOT*>::NiTMap(unsigned int hashSize) : NiTMapBase<DFALL<NiTMapItem<const char*, IDLE_ANIM_ROOT*> >, const char*, IDLE_ANIM_ROOT*>(hashSize)
{
}
}   // namespace ns_NiTMap_char_IDLE_ANIM_ROOT_ctor

// @f4 0x1405acc30
namespace ns_NiTMapBase_DFALL_NiTMapItem_char_IDLE_ANIM_ROOT_char_IDLE_ANIM_ROOT_ctor {
extern "C" void *NiMalloc_uint64(unsigned int bytes);
extern "C" char NiTMapBase_vftable_IDLE_ANIM_ROOT;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_DFALL_NiTMapItem_char_IDLE_ANIM_ROOT_char_IDLE_ANIM_ROOT_ctor(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_DFALL_NiTMapItem_char_IDLE_ANIM_ROOT_char_IDLE_ANIM_ROOT_ctor(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &NiTMapBase_vftable_IDLE_ANIM_ROOT;
    this->size = 0;

    void *table = NiMalloc_uint64(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace ns_NiTMapBase_DFALL_NiTMapItem_char_IDLE_ANIM_ROOT_char_IDLE_ANIM_ROOT_ctor

// @f4 0x1405acc80
namespace ns_NiTStringMap_IDLE_ANIM_ROOT_ctor {
void* NiMalloc_uint64(uint32_t size);

// src: RTTI
class IDLE_ANIM_ROOT;

// The map's item allocator.  src: RTTI
template <class T0>
class DFALL {
};

// src: RTTI
template <class T0, class T1>
class NiTMapItem;

// A hash map with a fixed bucket count.  src: RTTI; layout: modding community
template <class Allocator, class K, class V>
class NiTMapBase {
public:
    NiTMapBase(uint32_t hashSize) : m_hashSize(hashSize), m_count(0)
    {
        m_buckets = (void**)NiMalloc_uint64(sizeof(void*) * hashSize);
        memset(m_buckets, 0, sizeof(void*) * m_hashSize);
    }
    virtual ~NiTMapBase();

    uint32_t m_hashSize;
    void** m_buckets;
    uint32_t m_count;
    Allocator m_allocator;
};

// A string-keyed map that can copy its keys.  src: reasoned name
template <class Parent, class V>
class StringMapBase : public Parent {
public:
    StringMapBase(uint32_t hashSize, bool copy) : Parent(hashSize), m_copy(copy) {}
    virtual ~StringMapBase();

    bool m_copy;
};

// src: RTTI
template <class V>
class NiTStringMap;

// src: RTTI
template <>
class NiTStringMap<IDLE_ANIM_ROOT* > : public StringMapBase<NiTMapBase<DFALL<NiTMapItem<const char*, IDLE_ANIM_ROOT* > >, const char*, IDLE_ANIM_ROOT* >, IDLE_ANIM_ROOT* > {
public:
    NiTStringMap(uint32_t hashSize, bool copy);
    virtual ~NiTStringMap();
};

NiTStringMap<IDLE_ANIM_ROOT* >::NiTStringMap(uint32_t hashSize, bool copy)
    : StringMapBase<NiTMapBase<DFALL<NiTMapItem<const char*, IDLE_ANIM_ROOT* > >, const char*, IDLE_ANIM_ROOT* >, IDLE_ANIM_ROOT* >(hashSize, copy)
{
}
}   // namespace ns_NiTStringMap_IDLE_ANIM_ROOT_ctor

// @f4 0x1405accf0
namespace ns_NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_ctor {
extern "C" void* NiTMapBase_vftable_IDLE_ANIM_ROOT;
extern "C" void* NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_vftable;
extern "C" void* NiMalloc_uint64(uint32_t size);
extern "C" void* memset_2(void* dest, int value, size_t count);

struct NiTStringTemplateMap {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;
};

extern "C" NiTStringTemplateMap* NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_ctor(NiTStringTemplateMap* self, uint32_t count, uint8_t flag)
{
    self->vtable = &NiTMapBase_vftable_IDLE_ANIM_ROOT;
    self->unk08 = count;
    self->unk18 = 0;
    void* mem = NiMalloc_uint64(count * 8);
    self->unk10 = mem;
    memset_2(mem, 0, static_cast<size_t>(self->unk08) * 8);
    self->vtable = &NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_vftable;
    self->unk20 = flag;
    return self;
}
}   // namespace ns_NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_ctor

// @f4 0x1405acda0
namespace ns_BSScrapArray_IDLE_ANIM_ROOT_dtor {
struct IDLE_ANIM_ROOT;  // IDLE_ANIM_ROOT
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<IDLE_ANIM_ROOT*, BSScrapArrayAllocator>
struct IDLE_ANIM_ROOTPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_IDLE_ANIM_ROOT_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void IDLE_ANIM_ROOTPtrArrayScrap::BSScrapArray_IDLE_ANIM_ROOT_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_IDLE_ANIM_ROOT_dtor

// @f4 0x1405acdd0
namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_dtor {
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

    void BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_dtor

// @f4 0x1405ace00
namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_dtor {
struct TESIdleForm;  // TESIdleForm
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESIdleForm*, BSTArrayHeapAllocator>
struct TESIdleFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESIdleForm_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESIdleFormPtrArray::BSTArray_TESIdleForm_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_dtor

// @f4 0x1405acec0
namespace ns_NiTMap_char_IDLE_ANIM_ROOT_dtor {
// NiTMap<const char*, IDLE_ANIM_ROOT*> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_char_IDLE_ANIM_ROOT {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTMap_char_IDLE_ANIM_ROOT_vftable[];
extern const void* const NiTMapBase_vftable_IDLE_ANIM_ROOT[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_IDLE_ANIM_ROOT(NiTMap_char_IDLE_ANIM_ROOT* map);
// NiFree
void NiFree_NiMemoryDefines(void* memory);

// src: RTTI: destructor of NiTMap<const char*, IDLE_ANIM_ROOT*> (NiTMapBase destructor inlined)
void DestroyNiTMap_char_IDLE_ANIM_ROOT(NiTMap_char_IDLE_ANIM_ROOT* map)
{
    map->vtable = NiTMap_char_IDLE_ANIM_ROOT_vftable;
    NiTMapBase_RemoveAll_IDLE_ANIM_ROOT(map);
    map->vtable = NiTMapBase_vftable_IDLE_ANIM_ROOT;
    NiTMapBase_RemoveAll_IDLE_ANIM_ROOT(map);
    NiFree_NiMemoryDefines(map->m_ppkHashTable);
}
}   // namespace ns_NiTMap_char_IDLE_ANIM_ROOT_dtor

// @f4 0x1405acf00
namespace ns_NiTMapBase_DFALL_NiTMapItem_char_IDLE_ANIM_ROOT_char_IDLE_ANIM_ROOT_dtor {
// Frees the map's nodes.  src: reasoned name
extern "C" void NiTMapBase_RemoveAll_IDLE_ANIM_ROOT(void* pMap);

// The engine allocator's free.  src: symbol (?NiFree@@YAXPEAX@Z)
extern "C" void NiFree_NiMemoryDefines(void* pBlock);

// The idle-animation map vtable.  src: RTTI (NiTMapBase instantiation)
extern "C" char NiTMapBase_vftable_IDLE_ANIM_ROOT[];

// The idle-animation map base.  src: reasoned name
struct IdleAnimMap
{
    void* m_pVtable;      // 0x00
    uint32_t m_uiCount;   // 0x08
    uint32_t m_uiPad0C;   // 0x0c
    void* m_pAt10;        // 0x10
};

// Destroys the map and frees its bucket block.  src: reasoned name
void NiTMapBase_DFALL_NiTMapItem_char_IDLE_ANIM_ROOT_char_IDLE_ANIM_ROOT_dtor(IdleAnimMap* pMap)
{
    pMap->m_pVtable = &NiTMapBase_vftable_IDLE_ANIM_ROOT;
    NiTMapBase_RemoveAll_IDLE_ANIM_ROOT(pMap);
    NiFree_NiMemoryDefines(pMap->m_pAt10);
}
}   // namespace ns_NiTMapBase_DFALL_NiTMapItem_char_IDLE_ANIM_ROOT_char_IDLE_ANIM_ROOT_dtor

// @f4 0x1405acf40
namespace ns_NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_dtor {
extern void* NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_vftable[];extern void* NiTMap_char_IDLE_ANIM_ROOT_vftable[];extern void* NiTMapBase_vftable_IDLE_ANIM_ROOT[];void NiFree_NiMemoryDefines(void*);
struct Item{Item* next;const char* key;void* value;};struct Map{void* vtable;unsigned hashSize,field0c;Item** buckets;void* field18;bool copy;void NiTMapBase_RemoveAll_IDLE_ANIM_ROOT();void NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_dtor();};void Map::NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_dtor(){vtable=NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_vftable;if(copy){for(unsigned i=0;i<hashSize;++i){Item* item=buckets[i];while(item){Item* old=item;item=item->next;NiFree_NiMemoryDefines((void*)old->key);}}}vtable=NiTMap_char_IDLE_ANIM_ROOT_vftable;NiTMapBase_RemoveAll_IDLE_ANIM_ROOT();vtable=NiTMapBase_vftable_IDLE_ANIM_ROOT;NiTMapBase_RemoveAll_IDLE_ANIM_ROOT();NiFree_NiMemoryDefines(buckets);}
}   // namespace ns_NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_dtor

// @f4 0x1405acfe0
namespace ns_IDLE_ANIM_ROOT_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void NiFree_NiMemoryDefines(void* self);
extern "C" void* NiTLargeArray_TESForm_NiTMallocInterface_TESForm_vftable;

struct NiTLargeArray {
    void* vtable;
    void* unk08;
    uint8_t unk10[0x10];
    void* vtable20;
    void* unk28;
    uint8_t unk30[0x10];
    uint8_t unk40[0x10];
};

extern "C" void IDLE_ANIM_ROOT_dtor(NiTLargeArray* self)
{
    BSFixedString_dtor(&self->unk40);
    void* p28 = self->unk28;
    self->vtable20 = &NiTLargeArray_TESForm_NiTMallocInterface_TESForm_vftable;
    NiFree_NiMemoryDefines(p28);
    void* p08 = self->unk08;
    self->vtable = &NiTLargeArray_TESForm_NiTMallocInterface_TESForm_vftable;
    NiFree_NiMemoryDefines(p08);
}
}   // namespace ns_IDLE_ANIM_ROOT_dtor

// @f4 0x1405ad0d0
namespace ns_BSContainer_ArrayElementDeleter_TESIdleForm_operator_call {
struct Interface
{
    virtual void unknown000(int value) = 0;
};

int BSContainer_ArrayElementDeleter_TESIdleForm_operator_call(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_TESIdleForm_operator_call

// @f4 0x1405ad120
namespace ns_ConditionItemIsTrueForActivateObjectCheck_operator_call {
enum class ConditionCommand : unsigned {
    GET_ACTOR_VALUE = 0x100e,
    GET_LINE_OF_SIGHT = 0x101b,
    GET_DEAD = 0x102e,
    GET_ITEM_COUNT = 0x102f,
    GET_SLEEPING = 0x1031,
    GET_IS_RACE = 0x1045,
    GET_IS_ID = 0x1048,
    IS_WEAPON_MAGIC_OUT = 0x1065,
    GET_CURRENT_AI_PROCEDURE = 0x108f,
    GET_SITTING = 0x109f,
    IS_SWIMMING = 0x10b9,
    GET_GHOST = 0x10ed,
    GET_IS_USED_ITEM = 0x10f6,
    GET_IS_USED_ITEM_TYPE = 0x10f7,
    IS_SNEAKING = 0x111e,
    IS_IN_COMBAT = 0x1121,
    IS_RIDING_MOUNT = 0x1147,
    IS_ESSENTIAL = 0x1162,
    IS_CHILD = 0x116d,
    IS_IN_LIST = 0x1174,
    IS_WEAPON_IN_LIST = 0x118e,
    GET_PLANTED_EXPLOSIVE = 0x11ab,
    GET_IS_OBJECT_TYPE = 0x11b0,
    IS_FURN_ENTRYTYPE = 0x11b7,
    GET_GRAPH_VARIABLE_FLOAT = 0x11bf,
    GET_PLAYER_TEAMMATE = 0x11c5,
    IS_CARRYABLE = 0x11e7,
    HAS_KEYWORD = 0x1230,
    IS_SPRINTING = 0x1238,
    GET_RELATIVE_ANGLE = 0x1248,
    PATHING_GET_OFFSET = 0x126b,
    PATHING_GET_ANGLE_OFFSET = 0x126c,
    PATHING_GET_SPEED = 0x126d,
    PATHING_GET_SPEED_ANGLE = 0x126e,
    GET_MOVEMENT_SPEED = 0x126f,
    IS_FURN_EXITTYPE = 0x127d,
    IS_ATTACKING = 0x12a0,
    GET_GRAPH_VARIABLE_INT = 0x12a3,
    GET_ACTIVATION_HEIGHT = 0x12a8,
    WORN_HAS_KEYWORD = 0x12aa,
    PATHING_GET_CURRENT_SPEED = 0x12ab,
    PATHING_GET_CURRENT_SPEED_ANGLE = 0x12ac,
    GET_KNOCKSTATE_ENUM = 0x12d5,
    GET_ACTOR_STANCE = 0x12d9,
    MOVEMENT_IDLE_MATCHES = 0x12e8,
    GET_ACTION_DATA_BYTE = 0x12eb,
    CURR_FURN_HAS_KEYWORD = 0x12fe,
    IS_MID_ACTION = 0x1316,
    IS_MELEE_ATTACKING = 0x131b,
    PATHING_REQUESTED_QUICK_TURN = 0x132c,
};
// The stored condition index is relative to the script command section.
struct TESConditionItem {
    TESConditionItem* next;
    union {
        void* global;
        float value;
    } comparison;
    unsigned runOnRef, dataID;
    unsigned short function;
    void* parameters[2];
    unsigned char flags, runOnObject;
};
struct AnimationGraphHolder {
    void* vtable;
};
struct ConditionReference {
    char formAndHandle[0x48];
    AnimationGraphHolder graph;
};
struct ConditionCheckParams {
    ConditionReference* subject;
    ConditionReference* target;
};
struct FurnitureConditionFilter {
    unsigned entryExitMask;
    bool evaluateOtherConditions;
};
struct ConditionFilterContext {
    const FurnitureConditionFilter* filter;
};
bool IAnimationGraphManagerHolder_HasAnimationGraphManager(AnimationGraphHolder*);
bool TESConditionItem_IsTrue_ConditionCheckParams(const TESConditionItem*, ConditionCheckParams&);

bool ConditionItemIsTrueForActivateObjectCheck_operator_call(const ConditionFilterContext* context, const TESConditionItem* item,
                   ConditionCheckParams& params) {
    bool result = true;
    const FurnitureConditionFilter* filter = context->filter;
    if (filter) {
        switch (static_cast<ConditionCommand>(item->function + 0x1000u)) {
        case ConditionCommand::GET_ITEM_COUNT:
        case ConditionCommand::GET_IS_RACE:
        case ConditionCommand::GET_IS_ID:
        case ConditionCommand::GET_GHOST:
        case ConditionCommand::GET_IS_USED_ITEM:
        case ConditionCommand::GET_IS_USED_ITEM_TYPE:
        case ConditionCommand::IS_IN_COMBAT:
        case ConditionCommand::IS_ESSENTIAL:
        case ConditionCommand::IS_CHILD:
        case ConditionCommand::IS_IN_LIST:
        case ConditionCommand::GET_IS_OBJECT_TYPE:
        case ConditionCommand::IS_CARRYABLE:
        case ConditionCommand::HAS_KEYWORD:
        case ConditionCommand::GET_ACTIVATION_HEIGHT:
        case ConditionCommand::GET_KNOCKSTATE_ENUM:
        case ConditionCommand::CURR_FURN_HAS_KEYWORD:
            if (item->runOnObject == 1 || params.subject != params.target)
                result = TESConditionItem_IsTrue_ConditionCheckParams(item, params);
            break;
        case ConditionCommand::GET_ACTOR_VALUE:
        case ConditionCommand::GET_LINE_OF_SIGHT:
        case ConditionCommand::GET_DEAD:
        case ConditionCommand::GET_SLEEPING:
        case ConditionCommand::IS_WEAPON_MAGIC_OUT:
        case ConditionCommand::GET_SITTING:
        case ConditionCommand::IS_SWIMMING:
        case ConditionCommand::IS_SNEAKING:
        case ConditionCommand::IS_RIDING_MOUNT:
        case ConditionCommand::IS_WEAPON_IN_LIST:
        case ConditionCommand::GET_PLAYER_TEAMMATE:
        case ConditionCommand::IS_SPRINTING:
        case ConditionCommand::GET_RELATIVE_ANGLE:
        case ConditionCommand::PATHING_GET_OFFSET:
        case ConditionCommand::PATHING_GET_ANGLE_OFFSET:
        case ConditionCommand::PATHING_GET_SPEED:
        case ConditionCommand::PATHING_GET_SPEED_ANGLE:
        case ConditionCommand::GET_MOVEMENT_SPEED:
        case ConditionCommand::IS_ATTACKING:
        case ConditionCommand::WORN_HAS_KEYWORD:
        case ConditionCommand::PATHING_GET_CURRENT_SPEED:
        case ConditionCommand::PATHING_GET_CURRENT_SPEED_ANGLE:
        case ConditionCommand::GET_ACTOR_STANCE:
        case ConditionCommand::MOVEMENT_IDLE_MATCHES:
        case ConditionCommand::GET_ACTION_DATA_BYTE:
        case ConditionCommand::IS_MID_ACTION:
        case ConditionCommand::IS_MELEE_ATTACKING:
        case ConditionCommand::PATHING_REQUESTED_QUICK_TURN:
            result = true;
            break;
        case ConditionCommand::GET_CURRENT_AI_PROCEDURE:
        case ConditionCommand::GET_PLANTED_EXPLOSIVE:
            result = false;
            break;
        case ConditionCommand::IS_FURN_ENTRYTYPE:
        case ConditionCommand::IS_FURN_EXITTYPE:
            result = (reinterpret_cast<uintptr_t>(item->parameters[0]) & filter->entryExitMask) > 0;
            break;
        case ConditionCommand::GET_GRAPH_VARIABLE_FLOAT:
        case ConditionCommand::GET_GRAPH_VARIABLE_INT:
            if ((item->runOnObject == 0 && params.subject && IAnimationGraphManagerHolder_HasAnimationGraphManager(&params.subject->graph)) ||
                (item->runOnObject == 0 && params.target && IAnimationGraphManagerHolder_HasAnimationGraphManager(&params.target->graph)))
                result = TESConditionItem_IsTrue_ConditionCheckParams(item, params);
            break;
        default:
            result = !filter->evaluateOtherConditions || TESConditionItem_IsTrue_ConditionCheckParams(item, params);
            break;
        }
    } else {
        result = TESConditionItem_IsTrue_ConditionCheckParams(item, params);
    }
    return result;
}
}   // namespace ns_ConditionItemIsTrueForActivateObjectCheck_operator_call

// @f4 0x1405ad5a0
namespace ns_ObjectEventFinder_operator_call {
// src: PC_PDB_2019 0x1405ad5a0 (declaration types; members are read and written at byte offsets)

bool TESCondition_IsTrue_ConditionItemIsTrueForActivateObjectCheck(uint8_t*, uint8_t*, uint8_t*);
uint32_t BSTArray_TESIdleForm_BSScrapArrayAllocator_Add_BGSInteractionUtils(uint8_t*, uint8_t*);
uint32_t BSFixedString_QLength(uint8_t*);
void ConditionCheckParams_ctor_TESForm(uint8_t*, uint8_t*, uint8_t*, uint8_t*);

uint32_t ObjectEventFinder_operator_call(uint8_t* a0, uint64_t a1)
{
    uint8_t* form = (uint8_t*)a1;
    uint32_t result = 0;
    if (form != 0 && ((uint8_t)(*(uint32_t*)(form + 0x10) >> 5) & 1) == 0) {
        uint64_t l78[14];
        ConditionCheckParams_ctor_TESForm((uint8_t*)l78, *(uint8_t**)(a0), *(uint8_t**)(a0 + 0x8), 0);
        uint64_t h18 = *(uint64_t*)(a0 + 0x18);
        if (*(uint8_t*)(a0 + 0x20) != 0 || TESCondition_IsTrue_ConditionItemIsTrueForActivateObjectCheck(form + 0x20, (uint8_t*)l78, (uint8_t*)&h18)) {
            if (BSFixedString_QLength(form + 0x50) != 0) {
                BSTArray_TESIdleForm_BSScrapArrayAllocator_Add_BGSInteractionUtils(*(uint8_t**)(a0 + 0x10), (uint8_t*)&a1);
                *(uint8_t*)(a0 + 0x21) = 1;
            }
            result = 1;
        }
    }
    return result;
}
}   // namespace ns_ObjectEventFinder_operator_call

// @f4 0x1405ad660
namespace ns_BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_scalar_deleting_dtor {
struct MemoryManager;
struct IdleAnimationMapDispatch;

struct IdleAnimationMap
{
    const IdleAnimationMapDispatch* dispatch;
};

extern const IdleAnimationMapDispatch BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_vftable;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_dtor(IdleAnimationMap* map);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

IdleAnimationMap* BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_scalar_deleting_dtor(IdleAnimationMap* map, uint32_t flags)
{
    map->dispatch = &BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_vftable;
    NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_dtor(map);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, map, false);
    }
    return map;
}
}   // namespace ns_BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_scalar_deleting_dtor

// @f4 0x1405ad6c0
namespace ns_NiTMap_char_IDLE_ANIM_ROOT_scalar_deleting_dtor {
void NiTMapBase_RemoveAll_IDLE_ANIM_ROOT(void* map);
void NiFree_NiMemoryDefines(void* storage);
extern const void* const NiTMap_char_IDLE_ANIM_ROOT_vftable[];
extern const void* const NiTMapBase_vftable_IDLE_ANIM_ROOT[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapCharConstIDLE_ANIM_ROOT; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapCharConstIDLE_ANIM_ROOT(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMap_char_IDLE_ANIM_ROOT_vftable;
    NiTMapBase_RemoveAll_IDLE_ANIM_ROOT(object);
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_IDLE_ANIM_ROOT;
    NiTMapBase_RemoveAll_IDLE_ANIM_ROOT(object);
    NiFree_NiMemoryDefines(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMap_char_IDLE_ANIM_ROOT_scalar_deleting_dtor

// @f4 0x1405ad740
namespace ns_NiTMapBase_scalar_deleting_dtor_IDLE_ANIM_ROOT {
void NiTMapBase_RemoveAll_IDLE_ANIM_ROOT(void* map);
void NiFree_NiMemoryDefines(void* storage);
extern const void* const NiTMapBase_vftable_IDLE_ANIM_ROOT[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBaseDFALLNiTMapItemCharConstIDLE_ANIM_ROOTCharConstIDLE_ANIM_ROOT; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBaseDFALLNiTMapItemCharConstIDLE_ANIM_ROOTCharConstIDLE_ANIM_ROOT(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_IDLE_ANIM_ROOT;
    NiTMapBase_RemoveAll_IDLE_ANIM_ROOT(object);
    NiFree_NiMemoryDefines(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_IDLE_ANIM_ROOT

// @f4 0x1405ad7b0
namespace ns_NiTStringMap_IDLE_ANIM_ROOT_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* NiTStringMap_IDLE_ANIM_ROOT_scalar_deleting_dtor(void* object, uint32_t flags)
{
    NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_NiTStringMap_IDLE_ANIM_ROOT_scalar_deleting_dtor

// @f4 0x1405ad810
namespace ns_NiTStringTemplateMap_scalar_deleting_dtor_NiTMap {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* NiTStringTemplateMap_scalar_deleting_dtor_NiTMap(void* object, uint32_t flags)
{
    NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_NiTStringTemplateMap_scalar_deleting_dtor_NiTMap

// @f4 0x1405ad870
namespace ns_IDLE_ANIM_ROOT_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x10];
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiTLargeArray_TESForm_NiTMallocInterface_TESForm_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_NiMemoryDefines(void*);
void* BSFixedString_dtor(void*, int);

void* IDLE_ANIM_ROOT_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m40, apArg2);
    void* value2 = apArg1->m28;
    apArg1->m20 = NiTLargeArray_TESForm_NiTMallocInterface_TESForm_vftable;
    NiFree_NiMemoryDefines(value2);
    void* value4 = apArg1->m8;
    apArg1->m0 = NiTLargeArray_TESForm_NiTMallocInterface_TESForm_vftable;
    NiFree_NiMemoryDefines(value4);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_IDLE_ANIM_ROOT_scalar_deleting_dtor

// @f4 0x1405ad900
namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_Add(ScrapArray* array, void** element)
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
}   // namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_Add

// @f4 0x1405ad960
namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_TESIdleForm_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_Add

// @f4 0x1405ad9c0
namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_AddUninitialized {
struct IDLE_ANIM_ROOT;  // IDLE_ANIM_ROOT
class ScrapHeap;

// BSTArray<IDLE_ANIM_ROOT*, BSScrapArrayAllocator>
struct IDLE_ANIM_ROOTPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IDLE_ANIM_ROOTPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IDLE_ANIM_ROOT*));
}
}   // namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1405ada00
namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_AddUninitialized {
struct TESIdleForm;  // TESIdleForm

// BSTArray<TESIdleForm*, BSTArrayHeapAllocator>
struct TESIdleFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESIdleFormPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESIdleForm*));
}
}   // namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1405ada40
namespace ns_DFALL_NiTMapItem_char_IDLE_ANIM_ROOT_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_NiTMapItem_char_IDLE_ANIM_ROOT_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_DFALL_NiTMapItem_char_IDLE_ANIM_ROOT_Allocate

// @f4 0x1405ada80
namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_Clear

// @f4 0x1405adab0
namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_Clear {
struct TESIdleForm;  // TESIdleForm

// BSTArray<TESIdleForm*, BSTArrayHeapAllocator>
struct TESIdleFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESIdleFormPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_Clear

// @f4 0x1405adae0
namespace ns_NiTMapBase_ClearValue_IDLE_ANIM_ROOT {
// Does nothing (an empty override or callback).
void NiTMapBase_ClearValue_IDLE_ANIM_ROOT()
{
}
}   // namespace ns_NiTMapBase_ClearValue_IDLE_ANIM_ROOT

// @f4 0x1405adaf0
namespace ns_NiTStringTemplateMap_ClearValue_NiTMap {
struct NiTStringTemplateMap_ClearValue_NiTMap_Target
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint8_t flag_20;
    uint32_t unk_field_5;
    uint16_t unk_field_6;
    uint8_t unk_field_7;
};

extern "C" void NiFree_NiMemoryDefines(void* ptr);

extern "C" void NiTStringTemplateMap_ClearValue_NiTMap(NiTStringTemplateMap_ClearValue_NiTMap_Target* rcx, void* rdx)
{
    if (rcx->flag_20 != 0)
    {
        struct NiTStringTemplateMap_ClearValue_NiTMap_RDX
        {
            void* unk00;
            void* unk08;
        };

        NiTStringTemplateMap_ClearValue_NiTMap_RDX* rdx_struct = (NiTStringTemplateMap_ClearValue_NiTMap_RDX*)rdx;
        NiFree_NiMemoryDefines(rdx_struct->unk08);
    }
}
}   // namespace ns_NiTStringTemplateMap_ClearValue_NiTMap

// @f4 0x1405adb10
namespace ns_DFALL_NiTMapItem_char_IDLE_ANIM_ROOT_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DFALL_NiTMapItem_char_IDLE_ANIM_ROOT_Deallocate(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_DFALL_NiTMapItem_char_IDLE_ANIM_ROOT_Deallocate

// @f4 0x1405adb50
namespace ns_NiTMap_char_IDLE_ANIM_ROOT_DeleteItem {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_DeleteItem_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void NiTMap_char_IDLE_ANIM_ROOT_DeleteItem(void* self, NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_DeleteItem_Struct* ptr)
{
    ptr->unk10 = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
}
}   // namespace ns_NiTMap_char_IDLE_ANIM_ROOT_DeleteItem

// @f4 0x1405adbc0
namespace ns_NiTMapBase_GetAt_IDLE_ANIM_ROOT {
struct Cls {
    void** vtable;
    uint8_t unk08[8];
    void** buckets;
};

extern "C" bool NiTMapBase_GetAt_char(Cls* self, void* key, void** out)
{
    uint32_t idx = reinterpret_cast<uint32_t(*)(Cls*)>(self->vtable[1])(self);
    void* node = self->buckets[idx];
    if (node != nullptr) {
        do {
            void* value = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8);
            if (reinterpret_cast<bool(*)(Cls*, void*, void*)>(self->vtable[2])(self, key, value)) {
                *out = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 0x10);
                return true;
            }
            node = *reinterpret_cast<void**>(node);
        } while (node != nullptr);
    }
    return false;
}
}   // namespace ns_NiTMapBase_GetAt_IDLE_ANIM_ROOT

// @f4 0x1405adc80
namespace ns_NiTMapBase_GetNext_IDLE_ANIM_ROOT {
// NiTMapBase<DFALL<NiTMapItem<const char*, IDLE_ANIM_ROOT*>>, const char*, IDLE_ANIM_ROOT*>::GetNext: returns the
// item at the iterator and advances it to the next item in the chain or the next non-empty bucket.
// src: claim signature (Gamebryo NiTMap iteration)

class IDLE_ANIM_ROOT;

template <class T>
class DFALL
{
};

template <class TKEY, class TVAL>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;
    TKEY m_key;
    TVAL m_val;
};

template <class TheAllocator, class TKEY, class TVAL>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(TKEY key) const;

    void GetNext(void*& pos, TKEY& key, TVAL& val) const;

    unsigned int m_uiHashSize;
    NiTMapItem<TKEY, TVAL>** m_ppkHashTable;
};

template <>
void NiTMapBase<DFALL<NiTMapItem<const char*, IDLE_ANIM_ROOT*> >, const char*, IDLE_ANIM_ROOT*>::GetNext(
    void*& pos, const char*& key, IDLE_ANIM_ROOT*& val) const
{
    NiTMapItem<const char*, IDLE_ANIM_ROOT*>* pkItem = (NiTMapItem<const char*, IDLE_ANIM_ROOT*>*)pos;
    key = pkItem->m_key;
    val = pkItem->m_val;
    if (pkItem->m_pkNext)
    {
        pos = pkItem->m_pkNext;
        return;
    }
    unsigned int i = KeyToHashIndex(pkItem->m_key);
    for (++i; i < m_uiHashSize; i++)
    {
        pkItem = m_ppkHashTable[i];
        if (pkItem)
        {
            pos = pkItem;
            return;
        }
    }
    pos = 0;
}
}   // namespace ns_NiTMapBase_GetNext_IDLE_ANIM_ROOT

// @f4 0x1405add40
namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_InitialReserve

// @f4 0x1405add80
namespace ns_BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_IsKeysEqual {
bool BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_IsKeysEqual(void*, const char* object, const char* object2)
{
    return _stricmp(object, object2) == 0;
}
}   // namespace ns_BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_IsKeysEqual

// @f4 0x1405adda0
namespace ns_NiTMapBase_IsKeysEqual_IDLE_ANIM_ROOT {
bool NiTMapBase_IsKeysEqual_IDLE_ANIM_ROOT(const void* context, const void* left, const void* right)
{
    return left == right;
}
}   // namespace ns_NiTMapBase_IsKeysEqual_IDLE_ANIM_ROOT

// @f4 0x1405addb0
namespace ns_NiTStringTemplateMap_IsKeysEqual_NiTMap {
bool NiTStringTemplateMap_IsKeysEqual_NiTMap(void*, const char* object, const char* object2)
{
    return _stricmp(object, object2) == 0;
}
}   // namespace ns_NiTStringTemplateMap_IsKeysEqual_NiTMap

// @f4 0x1405addd0
namespace ns_BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_KeyToHashIndex {
struct LookupTable
{
    uint8_t unknown000[8];
    uint32_t modulus;
};

uint32_t BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_KeyToHashIndex(LookupTable* object, const char* text)
{
    uint32_t hash = 0;
    for (const char* current = text; *current; ++current)
        hash = hash * 33 + (char)tolower(*current);
    return hash % object->modulus;
}
}   // namespace ns_BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_KeyToHashIndex

// @f4 0x1405ade30
namespace ns_NiTMapBase_KeyToHashIndex_IDLE_ANIM_ROOT {
unsigned int NiTMapBase_KeyToHashIndex_IDLE_ANIM_ROOT(char* apThis, unsigned __int64 auiKey)
{
	return static_cast<unsigned int>(auiKey % *reinterpret_cast<unsigned int*>(apThis + 8));
}
}   // namespace ns_NiTMapBase_KeyToHashIndex_IDLE_ANIM_ROOT

// @f4 0x1405ade40
namespace ns_NiTStringTemplateMap_KeyToHashIndex_NiTMap {
unsigned int NiTStringTemplateMap_KeyToHashIndex_NiTMap(unsigned int* divisor, const char* text)
{
    unsigned int hash = 0;
    while (*text != '\0')
    {
        hash = hash * 0x21 + (int)(signed char)*text;
        ++text;
    }

    return hash % divisor[2];
}
}   // namespace ns_NiTStringTemplateMap_KeyToHashIndex_NiTMap

// @f4 0x1405ade70
namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_TESIdleForm_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_MoveItems

// @f4 0x1405adea0
namespace ns_NiTMap_char_IDLE_ANIM_ROOT_NewItem {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

class IDLE_ANIM_ROOT;
template <class Key, class Value>
class NiTMap;

template <class Key, class Value>
class NiTMapItem {
public:
    NiTMapItem* next;
    Key first;
    Value second;
};

// src: RTTI and modding community, map item allocation.
NiTMapItem<const char*, IDLE_ANIM_ROOT*>* NiTMap_char_IDLE_ANIM_ROOT_NewItem(NiTMap<const char*, IDLE_ANIM_ROOT*>*)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return static_cast<NiTMapItem<const char*, IDLE_ANIM_ROOT*>*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiTMapItem<const char*, IDLE_ANIM_ROOT*>), 0, false));
}
}   // namespace ns_NiTMap_char_IDLE_ANIM_ROOT_NewItem

// @f4 0x1405adf50
namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_Remove {
void BSTArray_TESIdleForm_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_Remove

// @f4 0x1405adfb0
namespace ns_NiTMapBase_RemoveAll_IDLE_ANIM_ROOT {
// src: New Vegas Hash-map clear / remove all entries reference.
struct MapEntry
{
    MapEntry* next;
};
struct PointerMap
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10(MapEntry*);
    virtual void vf14();
    virtual void vf18(MapEntry*);

    unsigned int unk04;
    MapEntry** unk08;
    int unk0C;

    void __thiscall NiTMapBase_RemoveAll_IDLE_ANIM_ROOT();
};
void __thiscall PointerMap::NiTMapBase_RemoveAll_IDLE_ANIM_ROOT()
{
    unsigned int index;

    for (index = 0; index < this->unk04; ++index)
    {
        while (this->unk08[index] != 0)
        {
            MapEntry* item = this->unk08[index];
            this->unk08[index] = this->unk08[index]->next;
            this->vf10(item);
            this->vf18(item);
        }
    }

    this->unk0C = 0;
}
}   // namespace ns_NiTMapBase_RemoveAll_IDLE_ANIM_ROOT

// @f4 0x1405ae060
namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_TESIdleForm_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_TESIdleForm_BSTArrayHeapAllocator_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1405ae100
namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_TESIdleForm_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_TESIdleForm_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x1405ae190
namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_RemoveFast_uint {
void BSTArray_TESIdleForm_BSTArrayHeapAllocator_RemoveFast_uint(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x1405ae200
namespace ns_NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_SetAt {
extern int MemoryManager_Instance_uiinitFence;
struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator MemoryManager_Instance_cbuffer;
struct Node{Node* next;void* key;void* value;};
struct Map{virtual void slot0();virtual unsigned Hash(void*);virtual bool Equal(void*,void*);virtual void Set(Node*,void*,void*);unsigned bucketCount;Node** buckets;unsigned count;unsigned reserved;bool keepKey;void NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_SetAt(void*,void*);};
void Map::NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_SetAt(void* key,void* value){unsigned index=Hash(key);Node* item=buckets[index];while(item){if(Equal(key,item->key)){if(!keepKey)item->key=key;item->value=value;return;}item=item->next;}
 if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
 item=(Node*)MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(Node),0,false);Set(item,key,value);item->next=buckets[index];buckets[index]=item;++count;
}
}   // namespace ns_NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_SetAt

// @f4 0x1405ae310
namespace ns_NiTMapBase_SetValue_IDLE_ANIM_ROOT {
class TESFile;
class TESWorldSpace
{
public:
    struct OFFSET_DATA;
};

struct WorldOffsetMapItem
{
    WorldOffsetMapItem* next;
    TESFile* key;
    TESWorldSpace::OFFSET_DATA* value;
};

class WorldOffsetMap
{
public:
    void NiTMapBase_SetValue_IDLE_ANIM_ROOT(WorldOffsetMapItem* item, TESFile* file, TESWorldSpace::OFFSET_DATA* offsets);
};

void WorldOffsetMap::NiTMapBase_SetValue_IDLE_ANIM_ROOT(WorldOffsetMapItem* item, TESFile* file, TESWorldSpace::OFFSET_DATA* offsets)
{
    item->key = file;
    item->value = offsets;
}
}   // namespace ns_NiTMapBase_SetValue_IDLE_ANIM_ROOT

// @f4 0x1405ae320
namespace ns_NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_SetValue {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: RTTI (NiTStringTemplateMap<NiTPointerMap<const char*, NiObject*(*)()>, NiObject*(*)()>, slot 3);
// Gamebryo NiTStringTemplateMap::SetValue: copy the key when the map owns its strings.

void* NiMalloc_uint64(size_t size);  // NiAlloc-style allocator

typedef void* (*CreateFunction)();

struct NiTMapItem
{
    NiTMapItem* m_pkNext;      // 00
    const char* m_key;         // 08
    CreateFunction m_val;      // 10
};

class NiTStringTemplateMap
{
public:
    virtual ~NiTStringTemplateMap();
    virtual unsigned int KeyToHashIndex(const char* key) const;
    virtual bool IsKeysEqual(const char* key1, const char* key2) const;
    virtual void SetValue(NiTMapItem* pkItem, const char* pcKey, CreateFunction val);

    unsigned int m_uiHashSize;         // 08
    NiTMapItem** m_ppkHashTable;       // 10
    struct AntiBloatAllocator
    {
        unsigned int m_uiCount;
        unsigned int m_uiReserved;     // layout only: the allocator spans 8 bytes in this build
    } m_kAllocator;                    // 18
    bool m_bCopy;                      // 20
};

// src: reasoned name (Gamebryo NiTStringTemplateMap::SetValue)
void NiTStringTemplateMap::SetValue(NiTMapItem* pkItem, const char* pcKey, CreateFunction val)
{
    if (m_bCopy)
    {
        size_t stLen = strlen(pcKey) + 1;
        pkItem->m_key = (const char*)NiMalloc_uint64(stLen);
        strcpy_s((char*)pkItem->m_key, stLen, pcKey);
    }
    else
    {
        pkItem->m_key = pcKey;
    }
    pkItem->m_val = val;
}
}   // namespace ns_NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_SetValue

// @f4 0x1429d5ca0
namespace ns_init_DEG_15_TESIdleManager {
extern float DEG_1_TESIdleManager;
extern float real_41700000;
extern float DEG_15_TESIdleManager;

void init_DEG_15_TESIdleManager()
{
	DEG_15_TESIdleManager = real_41700000 * DEG_1_TESIdleManager;
}
}   // namespace ns_init_DEG_15_TESIdleManager

// @f4 0x1429d5cc0
namespace ns_init_DEG_1_TESIdleManager {
extern float DEG_TO_RAD_TESIdleManager;
extern float DEG_1_TESIdleManager;

void init_DEG_1_TESIdleManager()
{
    DEG_1_TESIdleManager = DEG_TO_RAD_TESIdleManager;
}
}   // namespace ns_init_DEG_1_TESIdleManager

// @f4 0x1429d5ce0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESIdleManager {
extern unsigned char EmptyIdentifierSC_TESIdleManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESIdleManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESIdleManager, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESIdleManager

// @f4 0x1429d5cf0
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESIdleManager {
extern float fHk2BSScaleSC_TESIdleManager;
extern float fBS2HkScaleSC_TESIdleManager;

float init_bhkConvert_fBS2HkScaleSC_TESIdleManager()
{
    fBS2HkScaleSC_TESIdleManager = 1.0f / fHk2BSScaleSC_TESIdleManager;
    return 1.0f / fHk2BSScaleSC_TESIdleManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESIdleManager

// @f4 0x1429d5d10
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESIdleManager {
extern float DEG_15_TESIdleManager;
extern float fMaxAngleToConsiderForwardC_TESIdleManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESIdleManager()
{
    fMaxAngleToConsiderForwardC_TESIdleManager = DEG_15_TESIdleManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESIdleManager

// @f4 0x1429d5d30
namespace ns_init_Movement_Constants_fSmallAngleS_TESIdleManager {
extern float DEG_1_TESIdleManager;
extern float fSmallAngleS_TESIdleManager;

void init_Movement_Constants_fSmallAngleS_TESIdleManager()
{
    fSmallAngleS_TESIdleManager = DEG_1_TESIdleManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESIdleManager

// @f4 0x1429d5d50
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESIdleManager {
extern float DEG_1_TESIdleManager;
extern float fSmallAngleSpeedS_TESIdleManager;

void init_Movement_Constants_fSmallAngleSpeedS_TESIdleManager()
{
    fSmallAngleSpeedS_TESIdleManager = DEG_1_TESIdleManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESIdleManager

// @f4 0x1429d5d70
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESIdleManager {
extern float fBS2HkScaleSC_TESIdleManager;
extern float vBS2HkScaleSC_TESIdleManager;
extern float vBS2HkScaleSC_m128_f32_1_TESIdleManager;
extern float vBS2HkScaleSC_m128_f32_2_TESIdleManager;

void init_bhkConvert_vBS2HkScaleSC_TESIdleManager()
{
    const float component = fBS2HkScaleSC_TESIdleManager;
    vBS2HkScaleSC_TESIdleManager = component;
    vBS2HkScaleSC_m128_f32_1_TESIdleManager = component;
    vBS2HkScaleSC_m128_f32_2_TESIdleManager = component;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESIdleManager

// @f4 0x1429d5da0
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESIdleManager {
struct Point {
    float x, y, z;
};

extern Point vHk2BSScaleSC_TESIdleManager;
extern const float fHk2BSScaleSC_TESIdleManager;

// Static initializer: set every component of the global point at vHk2BSScaleSC_TESIdleManager to fHk2BSScaleSC_TESIdleManager.
void init_bhkConvert_vHk2BSScaleSC_TESIdleManager()
{
    const float value = fHk2BSScaleSC_TESIdleManager;
    vHk2BSScaleSC_TESIdleManager.x = value;
    vHk2BSScaleSC_TESIdleManager.y = value;
    vHk2BSScaleSC_TESIdleManager.z = value;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESIdleManager

// @f4 0x142b6e3c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESIdleManager {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESIdleManager()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESIdleManager
