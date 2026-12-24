// Functions of shared/formcomponents/BGSOverridePackCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x140145a20
namespace ns_BGSOverridePackCollection_ctor {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
};
extern void* BGSOverridePackCollection_vftable[];

Object* BGSOverridePackCollection_ctor(Object* apThis)
{
	apThis->pVtable = BGSOverridePackCollection_vftable;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace ns_BGSOverridePackCollection_ctor

// @f4 0x140145a50
namespace ns_BGSOverridePackCollection_dtor {
// Object whose vtable is installed here (src: RTTI BaseFormComponent).
struct BaseFormComponent {
    const void* const* vtable;
};

// vtable of BaseFormComponent (src: RTTI .?AVBaseFormComponent@@)
extern const void* const BaseFormComponent_vftable[];

// src: RTTI (constructor of BaseFormComponent with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBaseFormComponent(BaseFormComponent* object)
{
    object->vtable = BaseFormComponent_vftable;
}
}   // namespace ns_BGSOverridePackCollection_dtor

// @f4 0x140145a70
namespace ns_BGSOverridePackCollection_InitializeDataComponent {
// Sets an override package collection component's data to its defaults: no override package lists.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 FormComponents.h.
class BGSListForm;

// src: RTTI (BGSOverridePackCollection)
class BGSOverridePackCollection
{
public:
    virtual ~BGSOverridePackCollection();

    void InitializeDataComponent();

    BGSListForm* spectatorOverRidePackList;
    BGSListForm* observeCorpseOverRidePackList;
    BGSListForm* guardWarnOverRidePackList;
    BGSListForm* enterCombatOverRidePackList;
    BGSListForm* followerCommandPackList;
    BGSListForm* elevatorOverRidePackList;
};

void BGSOverridePackCollection::InitializeDataComponent()
{
    spectatorOverRidePackList = 0;
    observeCorpseOverRidePackList = 0;
    guardWarnOverRidePackList = 0;
    enterCombatOverRidePackList = 0;
    followerCommandPackList = 0;
    elevatorOverRidePackList = 0;
}
}   // namespace ns_BGSOverridePackCollection_InitializeDataComponent

// @f4 0x140145aa0
namespace ns_BGSOverridePackCollection_ClearDataComponent {
// Does nothing (an empty override or callback).
void BGSOverridePackCollection_ClearDataComponent()
{
}
}   // namespace ns_BGSOverridePackCollection_ClearDataComponent

// @f4 0x140145ab0
namespace ns_BGSOverridePackCollection_CopyComponent {
// Copies the six override package lists of another override package collection.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

class TESForm;
class BGSListForm;

// src: CommonLibF4 FormComponents.h (BaseFormComponent slots 00-06)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent() = 0;                                    // 02
    virtual void ClearDataComponent() = 0;                                         // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: RTTI (BGSOverridePackCollection), members after CommonLibF4 FormComponents.h
class BGSOverridePackCollection : public BaseFormComponent
{
public:
    void InitializeDataComponent();
    void ClearDataComponent();
    void CopyComponent(BaseFormComponent* copy);   // src: CommonLibF4 FormComponents.h (BaseFormComponent slot 06; vtable from the f4decomp symbol map)

    BGSListForm* spectatorOverRidePackList;       // 08
    BGSListForm* observeCorpseOverRidePackList;   // 10
    BGSListForm* guardWarnOverRidePackList;       // 18
    BGSListForm* enterCombatOverRidePackList;     // 20
    BGSListForm* followerCommandPackList;         // 28
    BGSListForm* elevatorOverRidePackList;        // 30
};

void BGSOverridePackCollection::CopyComponent(BaseFormComponent* copy)
{
    BGSOverridePackCollection* other = dynamic_cast<BGSOverridePackCollection*>(copy);
    if (other)
    {
        spectatorOverRidePackList = other->spectatorOverRidePackList;
        observeCorpseOverRidePackList = other->observeCorpseOverRidePackList;
        guardWarnOverRidePackList = other->guardWarnOverRidePackList;
        enterCombatOverRidePackList = other->enterCombatOverRidePackList;
        followerCommandPackList = other->followerCommandPackList;
        elevatorOverRidePackList = other->elevatorOverRidePackList;
    }
}
}   // namespace ns_BGSOverridePackCollection_CopyComponent

// @f4 0x140145cb0
namespace ns_BGSOverridePackCollection_InitComponent {
class TESForm {
public:
  virtual ~TESForm();
};
class BGSListForm : public TESForm {
public:
  char formData[24];
  TESForm **items;
  unsigned capacity;
  unsigned allocatorState;
  unsigned size;
  bool empty() const { return size == 0; }
  TESForm **begin() const { return empty() ? 0 : items; }
  TESForm **end() const { return empty() ? 0 : items + size; }
};
struct TESFile;
extern TESFile *TESForm_GetFile(TESForm *, int);
extern void TESForm_AddCompileIndex(unsigned &, TESFile *);
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern bool BGSListForm_ContainsOnlyType(BGSListForm *, unsigned);
extern void TESPackage_QInterruptOverrideType(TESForm *);
struct FormIterator {
  TESForm **p;
  FormIterator(TESForm **start) : p(start) {}
  TESForm *operator*() const { return *p; }
  void operator++() { ++p; }
  bool operator!=(const FormIterator &other) const { return p != other.p; }
};
inline void linkList(BGSListForm *&list, TESForm *owner, unsigned &id) {
  id = static_cast<unsigned>(reinterpret_cast<uintptr_t>(list));
  if (id && owner) {
    TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
    list = dynamic_cast<BGSListForm *>(TESForm_GetFormByNumericID(id));
  }
}
inline void validateList(BGSListForm *&list) {
  if (list && !BGSListForm_ContainsOnlyType(list, 82))
    list = 0;
}
struct BGSOverridePackCollection {
  virtual ~BGSOverridePackCollection();
  BGSListForm *lists[6];
  void InitComponent(TESForm *owner);
};
// src: RTTI BGSOverridePackCollection and the component initialization slot.
void BGSOverridePackCollection::InitComponent(TESForm *owner) {
  unsigned id;
  linkList(lists[0], owner, id);
  linkList(lists[1], owner, id);
  linkList(lists[2], owner, id);
  linkList(lists[3], owner, id);
  linkList(lists[4], owner, id);
  linkList(lists[5], owner, id);
  validateList(lists[0]);
  validateList(lists[1]);
  validateList(lists[2]);
  validateList(lists[3]);
  if (BGSListForm *list = lists[3]) {
    FormIterator first(list->begin()), last(list->end());
    for (; first != last; ++first)
      TESPackage_QInterruptOverrideType(*first);
  }
  validateList(lists[4]);
  validateList(lists[5]);
}
}   // namespace ns_BGSOverridePackCollection_InitComponent

// @f4 0x140145fb0
namespace ns_BGSOverridePackCollection_ValidPackListForQuestFilter {
// src: PC_PDB_2019 0x140145fb0
// static bool BGSOverridePackCollection::ValidPackListForQuestFilter(TESForm* apForm, __int64 apQuest)
// (Shared/FormComponents/BGSOverridePackCollection.cpp): every entry of the form list must be a package
// whose owner quest, when it has one, is the given quest.

class TESFile;

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    enum { kInitialized = 1 << 3 };   // reasoned name: bit 3 of iFormFlags (references resolved)

    TESFile* GetFile(int aiIndex) const;
    bool GetInitialized() const { return (iFormFlags >> 3) & 1; }   // reasoned name
    static void AddCompileIndex(unsigned int& aiFormID, TESFile* apFile);

    void* vtable;                     // 00
    void* SourceFiles;                // 08
    unsigned int iFormFlags;          // 10
    unsigned int iFormID;             // 14
    unsigned short sInGameFormFlags;  // 18
    unsigned char cFormType;          // 1a
};

enum FORM_TYPE
{
    PACK_ID = 0x52,
    FLST_ID = 0x5e
};

// src: PC_PDB_2019 (BSTArray<TESForm*>, reduced)
template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T* begin() { T* p = 0; if (size) p = (T*)data; return p; }
    T* end() { T* p = 0; if (size) p = (T*)data + size; return p; }
};

// src: PC_PDB_2019 (BGSListForm, reduced)
class BGSListForm : public TESForm
{
public:
    BSTArray<TESForm*> arrayOfForms;   // 20
};

// src: PC_PDB_2019 (TESPackage, reduced)
class TESPackage : public TESForm
{
public:
    char m_unk20[0x70 - 0x20];
    union
    {
        TESForm* pOwnerQuest;           // 70, once the form is initialized
        unsigned int iOwnerQuestID;     // 70, while loading
    };
};

// src: PC_PDB_2019
class BGSOverridePackCollection
{
public:
    static bool ValidPackListForQuestFilter(TESForm* apForm, __int64 apQuest);
};

bool BGSOverridePackCollection::ValidPackListForQuestFilter(TESForm* apForm, __int64 apQuest)
{
    if (apForm) {
        if (apForm->cFormType == FLST_ID) {
            TESForm* pQuest = (TESForm*)apQuest;
            BGSListForm* pList = (BGSListForm*)apForm;
            bool bValid = true;
            for (TESForm** it = pList->arrayOfForms.begin(), **last = pList->arrayOfForms.end(); it != last; ++it) {
                TESForm* pForm = *it;
                if (!pForm || pForm->cFormType != PACK_ID) {
                    bValid = false;
                    break;
                }
                TESPackage* pPackage = (TESPackage*)pForm;
                if (pPackage->pOwnerQuest) {
                    if (pPackage->GetInitialized()) {
                        if (pPackage->pOwnerQuest->iFormID != pQuest->iFormID) {
                            bValid = false;
                            break;
                        }
                    } else {
                        unsigned int iQuestID = pPackage->iOwnerQuestID;
                        TESForm::AddCompileIndex(iQuestID, pPackage->GetFile(-1));
                        if (iQuestID != pQuest->iFormID) {
                            bValid = false;
                            break;
                        }
                    }
                }
            }
            return bValid;
        }
        return false;
    }
    return true;
}
}   // namespace ns_BGSOverridePackCollection_ValidPackListForQuestFilter

// @f4 0x140146090
namespace ns_BGSOverridePackCollection_ValidateDataForQuest {
struct FilteredEntries
{
    void* owner;
    void* entries[6];
};

extern bool BGSOverridePackCollection_ValidPackListForQuestFilter(void* entry, void* filter);

void BGSOverridePackCollection_ValidateDataForQuest(FilteredEntries* list, void* filter)
{
    if (!filter)
        return;

    if (list->entries[0] && !BGSOverridePackCollection_ValidPackListForQuestFilter(list->entries[0], filter))
        list->entries[0] = nullptr;

    if (list->entries[1] && !BGSOverridePackCollection_ValidPackListForQuestFilter(list->entries[1], filter))
        list->entries[1] = nullptr;

    if (list->entries[2] && !BGSOverridePackCollection_ValidPackListForQuestFilter(list->entries[2], filter))
        list->entries[2] = nullptr;

    if (list->entries[3] && !BGSOverridePackCollection_ValidPackListForQuestFilter(list->entries[3], filter))
        list->entries[3] = nullptr;

    if (list->entries[4] && !BGSOverridePackCollection_ValidPackListForQuestFilter(list->entries[4], filter))
        list->entries[4] = nullptr;

    if (list->entries[5] && !BGSOverridePackCollection_ValidPackListForQuestFilter(list->entries[5], filter))
        list->entries[5] = nullptr;
}
}   // namespace ns_BGSOverridePackCollection_ValidateDataForQuest

// @f4 0x140146160
namespace ns_BGSOverridePackCollection_lambda_c4960f00_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSOverridePackCollection_lambda_c4960f00_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_BGSOverridePackCollection_lambda_c4960f00_operator_call

// @f4 0x140146190
namespace ns_BGSOverridePackCollection_lambda_c4960f00_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSOverridePackCollection_lambda_c4960f00_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_BGSOverridePackCollection_lambda_c4960f00_helper_func_cdecl

// @f4 0x1401461c0
namespace ns_BGSOverridePackCollection_lambda_c1e4796a_operator_call {
void TESPackage_QInterruptOverrideType(void*, void*);

int BGSOverridePackCollection_lambda_c1e4796a_operator_call(void* apArg1, void* apArg2)
{
    TESPackage_QInterruptOverrideType(apArg2, apArg2);
    return 1;
}
}   // namespace ns_BGSOverridePackCollection_lambda_c1e4796a_operator_call

// @f4 0x1401461e0
namespace ns_BGSOverridePackCollection_lambda_c1e4796a_helper_func_cdecl {
void TESPackage_QInterruptOverrideType();

int BGSOverridePackCollection_lambda_c1e4796a_helper_func_cdecl()
{
    TESPackage_QInterruptOverrideType();
    return 1;
}
}   // namespace ns_BGSOverridePackCollection_lambda_c1e4796a_helper_func_cdecl

// @f4 0x140146210
namespace ns_BGSListForm_ForEachInList_PackListFilterFunc {
struct ArrayElement;
struct Visitor;

int PackListFilterFunc_operator_call(Visitor* a_visitor, ArrayElement* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement** begin() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data); }
	ArrayElement** end() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data) + m_size; }
};

struct ArrayOwner
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray m_elements;   // 20

	void BGSListForm_ForEachInList_PackListFilterFunc(Visitor* a_visitor);
};

// Offers every element to the visitor (PackListFilterFunc_operator_call) in order, stopping at the first one it declines.
void ArrayOwner::BGSListForm_ForEachInList_PackListFilterFunc(Visitor* a_visitor)
{
	ArrayElement** it = m_elements.begin();
	ArrayElement** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!PackListFilterFunc_operator_call(a_visitor, *it))
			break;
	}
}
}   // namespace ns_BGSListForm_ForEachInList_PackListFilterFunc

// @f4 0x140146270
namespace ns_BGSListForm_ForEachInList_lambda_c1e4796a {
// addr: 0x1401f8300
// src: reasoned

void TESPackage_QInterruptOverrideType(void* item);

struct Array
{
    void**   data;     // 0x20
    uint32_t capacity; // 0x28
    uint32_t pad2C;
    uint32_t size;     // 0x30

    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct Object
{
    uint8_t unk00[0x20];
    Array items; // 0x20

    void BGSListForm_ForEachInList_lambda_c1e4796a();
};

void Object::BGSListForm_ForEachInList_lambda_c1e4796a()
{
    for (void* item : items)
    {
        TESPackage_QInterruptOverrideType(item);
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_c1e4796a

// @f4 0x1401462d0
namespace ns_PackListFilterFunc_operator_call {
namespace BSContainer { enum ForEachResult { FOR_EACH_STOP = 0, FOR_EACH_CONTINUE = 1 }; }
class TESFile { public: char unk00[0x14]; unsigned int uiparentQuestID; };
class TESForm
{
public:
    char unk00[0x10];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    char unk1b[0x70 - 0x1b];
    TESFile* pFile;
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& aruiID, TESFile* apFile);
};
class TESQuest { public: char unk00[0x14]; unsigned int uiparentQuestID; };
namespace {
class PackListFilterFunc
{
public:
    TESQuest* pQuest;
    bool bResult;
    BSContainer::ForEachResult operator()(TESForm* apForm);
};
// src: PC_PDB_2019 0x1401462d0
BSContainer::ForEachResult PackListFilterFunc::operator()(TESForm* apForm)
{
    if (apForm && apForm->cFormType == 0x52)
    {
        TESFile* pFile = apForm->pFile;
        if (pFile)
        {
            bool bFlag = ((apForm->iFormFlags >> 3) & 1) != 0;
            if (bFlag)
            {
                if (pFile->uiparentQuestID != pQuest->uiparentQuestID)
                    bResult = false;
            }
            else
            {
                unsigned int uiparentQuestID = (unsigned int)(unsigned long long)pFile;
                TESForm::AddCompileIndex(uiparentQuestID, apForm->GetFile(-1));
                if (uiparentQuestID != pQuest->uiparentQuestID)
                    bResult = false;
            }
        }
    }
    else
        bResult = false;
    return bResult ? BSContainer::FOR_EACH_CONTINUE : BSContainer::FOR_EACH_STOP;
}
}
}   // namespace ns_PackListFilterFunc_operator_call

// @f4 0x140146370
namespace ns_BGSOverridePackCollection_scalar_deleting_dtor {
struct MemoryManager;
struct FormComponentVTable;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern FormComponentVTable BaseFormComponent_vftable;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct BGSOverridePackCollection
{
    FormComponentVTable* vtable;

    BGSOverridePackCollection* BGSOverridePackCollection_scalar_deleting_dtor(uint32_t destructionFlags);
};

BGSOverridePackCollection* BGSOverridePackCollection::BGSOverridePackCollection_scalar_deleting_dtor(uint32_t destructionFlags)
{
    vtable = &BaseFormComponent_vftable;
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSOverridePackCollection_scalar_deleting_dtor
