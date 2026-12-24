// Functions of game/interface/InventoryUserUIInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <float.h>
#include "BSTArray_inst.h"
#include <cstdint>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <type_traits>

// @f4 0x140aec790
namespace ns_InventoryUserUIInterface_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool InventoryUserUIInterface_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_InventoryUserUIInterface_lambda_3917b636_operator_call

// @f4 0x140aec7e0
namespace ns_InventoryUserUIInterface_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool InventoryUserUIInterface_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_InventoryUserUIInterface_lambda_4b841932_operator_call

// @f4 0x140aec830
namespace ns_InventoryUserUIInterfaceEntry_GetEntryCount {
// addr: 0x140aec830

namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1,
};
}

class BGSInventoryItem {
public:
    class Stack {
    public:
        virtual ~Stack();

        uint32_t uiRefCount;
        Stack* pNextStack;
        void* pExtra;
        int32_t iCount;
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        Stack* pStack = pStackData;
        do {
            if (!pStack) {
                break;
            }
            eResult = arFunctor(pStack);
            pStack = pStack->pNextStack;
        } while (eResult == BSContainer::Continue);
        return eResult;
    }

    void* pObject;
    Stack* pStackData;
};

struct LocalBGSInventoryInterface;

// BGSInventoryInterface::RequestInventoryItem
const BGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(const LocalBGSInventoryInterface* apThis, const uint32_t& auiHandleID);

// The BGSInventoryInterface singleton instance.
extern LocalBGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

namespace InventoryInterface {
struct Handle {
    uint32_t id;
};
}

// The heap block of a BSTSmallArray, or its in-place buffer when the top bit of the capacity word is set.
template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator {
public:
    const void* GetData() const {
        if (uiCapacityFlags & 0x80000000) {
            return LocalBuffer;
        }
        return pHeapBuffer;
    }

    uint32_t uiCapacityFlags;
    union {
        void* pHeapBuffer;
        char LocalBuffer[SIZE];
    };
};

template <class T, uint32_t N>
class LocalBSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->GetData())[auiIndex]; }
};

template <class F>
struct EntryStackLambda;

class LocalInventoryUserUIInterfaceEntry {
public:
    unsigned int InventoryUserUIInterfaceEntry_GetEntryCount() const;

    // InventoryUserUIInterfaceEntry::ForEachStack: calls the functor for each stack of the item the entry lists
    template <class F>
    void ForEachStack(F& afunctor) const {
        const BGSInventoryItem* pItem = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, hInvHandle.id);
        if (pItem) {
            uint32_t uiourStackID = 0;
            uint32_t uiitemStackID = 0;
            EntryStackLambda<F> lambda = { *this, uiourStackID, uiitemStackID, afunctor };
            pItem->ForEachStack(lambda);
        }
    }

    InventoryInterface::Handle hInvHandle;
    LocalBSTSmallArray<unsigned short, 4> usStackIndexA;
};

// Captures of the stack walking lambda, all by reference.
template <class F>
struct EntryStackLambda {
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack* apStack) const {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (entry.usStackIndexA[uiourStackID] == uiitemStackID) {
            eResult = functor(apStack);
            ++uiourStackID;
            if (eResult == BSContainer::Continue && uiourStackID == entry.usStackIndexA.size) {
                eResult = BSContainer::Stop;
            }
        }
        ++uiitemStackID;
        return eResult;
    }

    const LocalInventoryUserUIInterfaceEntry& entry;
    uint32_t& uiourStackID;
    uint32_t& uiitemStackID;
    F& functor;
};

// Captures of the count lambda, by reference.
struct EntryCountLambda {
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack* apStack) const {
        uicount += apStack->iCount;
        return BSContainer::Continue;
    }

    unsigned int& uicount;
};

// src: public symbol name, PC_PDB_2019 0x140aec830 (InventoryUserUIInterfaceEntry::GetEntryCount)
unsigned int LocalInventoryUserUIInterfaceEntry::InventoryUserUIInterfaceEntry_GetEntryCount() const {
    unsigned int uicount = 0;
    EntryCountLambda functor = { uicount };
    ForEachStack(functor);
    return uicount;
}
}   // namespace ns_InventoryUserUIInterfaceEntry_GetEntryCount

// @f4 0x140aec8e0
namespace ns_InventoryUserUIInterfaceEntry_GetIsStolen {
struct LookupHost;
struct VisitTarget;

struct InnerCapture {
    void** source;
    bool* found;
    int* count;
};

struct OuterCapture {
    void* owner;
    int* first;
    int* second;
    InnerCapture* inner;
};

extern LookupHost* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
VisitTarget* BGSInventoryInterface_RequestInventoryItem(LookupHost* host, void* key);
void BGSInventoryItem_ForEachStack_lambda_8e1ca40c(VisitTarget* target, OuterCapture* capture);

bool InventoryUserUIInterfaceEntry_GetIsStolen(void* owner, void** source, int count)
{
    bool found = false;
    if (*source != 0) {
        InnerCapture inner = { source, &found, &count };
        VisitTarget* target = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, owner);
        if (target) {
            int first = 0;
            int second = 0;
            OuterCapture capture = { owner, &first, &second, &inner };
            BGSInventoryItem_ForEachStack_lambda_8e1ca40c(target, &capture);
        }
        return found;
    }
    return false;
}
}   // namespace ns_InventoryUserUIInterfaceEntry_GetIsStolen

// @f4 0x140aecaf0
namespace ns_InventoryUserUIInterfaceEntry_GetFilterFlag {
struct Item {
    uint64_t unk00;
    uint32_t flags;
    uint32_t unk0c;
    uint64_t data;
};

struct Object {
    uint16_t length;
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

void* BGSInventoryInterface_RequestInventoryItem(void* manager, void* item);
void* BGSInventoryItem_GetStackAt(void* table, uint16_t key);
void* PipboyInventoryUtils_GetFilterFlag(void* object, void* result);

void* InventoryUserUIInterfaceEntry_GetFilterFlag(Item* item)
{
    void* table = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, item);
    if (table)
    {
        Object* key = (Object*)((item->flags & 0x80000000) ? (char*)item + 0x10 : (char*)item->data);
        void* result = BGSInventoryItem_GetStackAt(table, key->length);
        if (result)
            return PipboyInventoryUtils_GetFilterFlag(table, result);
    }
    return 0;
}
}   // namespace ns_InventoryUserUIInterfaceEntry_GetFilterFlag

// @f4 0x140aecb60
namespace ns_InventoryUserUIInterfaceEntry_GetIsFavorite {
// The global handler object.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

// The handler.  src: traced callee
extern "C" bool BGSInventoryInterface_IsFavorite(void* a1, void* a2, uint16_t a3);

// The owner with a small-array flag and base.  src: reasoned name
struct SmallArrayOwner {
    uint8_t m_pad000[8];
    uint32_t m_uFlags8;    // +0x08
    uint8_t m_inline10[1]; // +0x10
};

// Invokes the handler on the first word.  src: reasoned name
bool InventoryUserUIInterfaceEntry_GetIsFavorite(SmallArrayOwner* self)
{
    bool result = false;

    void* p = (self->m_uFlags8 & 0x80000000)
                  ? (void*)((char*)self + 0x10)
                  : *(void**)((char*)self + 0x10);
    uint16_t v = *(uint16_t*)p;

    if (BGSInventoryInterface_IsFavorite(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, self, v))
        result = true;

    return result;
}
}   // namespace ns_InventoryUserUIInterfaceEntry_GetIsFavorite

// @f4 0x140aecbb0
namespace ns_InventoryUserUIInterfaceEntry_GetIsFeaturedItem {
// Finds the inventory item for the entry in the global inventory list (BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface), picks the stack named by the
// entry's first id, and hands it with FeaturedItem_DO_pForm to the item object's handler interface (slot 1). Real name
// unknown.

struct InventoryList;
struct Stack;
struct Owner;
extern InventoryList* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern Owner* FeaturedItem_DO_pForm;

struct ItemObject;

struct InventoryItem
{
    ItemObject* object;   // 00
};

class StackHandler
{
public:
    virtual void Unk00();
    virtual bool HandleStack(Owner* owner, Stack* stack);
};

struct HandlerHolder
{
    void* unk00;
    StackHandler handler;   // 08
};

struct Entry
{
    const uint16_t* GetIDs() const { return (flags & 0x80000000) ? (const uint16_t*)&inlineData : heapData; }

    void* unk00;               // 00
    uint32_t flags;            // 08
    union {
        uint16_t* heapData;    // 10
        char inlineData[8];    // 10
    };
};

InventoryItem* BGSInventoryInterface_RequestInventoryItem(InventoryList* list, Entry* entry);
Stack* BGSInventoryItem_GetInstanceData(InventoryItem* item, uint16_t stackID);
HandlerHolder* BGSKeywordForm_GetFormAsKeywordForm(ItemObject* object);

bool InventoryUserUIInterfaceEntry_GetIsFeaturedItem(Entry* entry)
{
    InventoryItem* item = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, entry);
    if (item) {
        Stack* stack = BGSInventoryItem_GetInstanceData(item, entry->GetIDs()[0]);
        HandlerHolder* holder = BGSKeywordForm_GetFormAsKeywordForm(item->object);
        if (holder)
            return holder->handler.HandleStack(FeaturedItem_DO_pForm, stack);
    }
    return false;
}
}   // namespace ns_InventoryUserUIInterfaceEntry_GetIsFeaturedItem

// @f4 0x140aecd80
namespace ns_InventoryUserUIInterfaceEntry_SetQuickkeyIndex {
struct Localm38;
struct Localm28;
struct Local8;
struct Local18;

struct Localm38
{
	unsigned __int64 u0;
	void* p8;
};

struct Localm28
{
	unsigned __int64 u0;
	void* p8;
	void* p10;
	void* p18;
};

struct Local8
{
	unsigned int u0;
};

struct Local18
{
	unsigned int u0;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
unsigned __int64 BGSInventoryInterface_RequestInventoryItem(unsigned __int64, unsigned __int64);
unsigned __int64 BGSInventoryItem_ForEachStack_lambda_5aacbcfe(unsigned __int64, void*);

void InventoryUserUIInterfaceEntry_SetQuickkeyIndex(unsigned __int64 auiArg0, unsigned char auiArg1)
{
	Localm38 kLocalm38;
	Localm28 kLocalm28;
	Local8 kLocal8;
	Local18 kLocal18;
	kLocalm38.u0 = auiArg0;
	unsigned __int64 v0 = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
	kLocalm38.p8 = &auiArg1;
	unsigned __int64 r0 = BGSInventoryInterface_RequestInventoryItem(v0, auiArg0);
	unsigned __int64 v1;
	v1 = r0;
	if (r0)
	{
	kLocalm28.u0 = auiArg0;
	kLocal8.u0 = 0;
	kLocal18.u0 = 0;
	kLocalm28.p8 = &kLocal8;
	kLocalm28.p10 = &kLocal18;
	kLocalm28.p18 = &kLocalm38;
	unsigned __int64 r1 = BGSInventoryItem_ForEachStack_lambda_5aacbcfe(r0, &kLocalm28);
	v1 = r1;
	}
}
}   // namespace ns_InventoryUserUIInterfaceEntry_SetQuickkeyIndex

// @f4 0x140aece00
namespace ns_InventoryItemDisplayData_ctor_InventoryUserUIInterface {
extern "C" {
    void BSFixedStringCS_ctor();
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

TargetObject* InventoryItemDisplayData_ctor_InventoryUserUIInterface(TargetObject* self) {
    BSFixedStringCS_ctor();

    self->unk_field_1 = 0;
    self->unk_field_2 = 0;

    return self;
}
}   // namespace ns_InventoryItemDisplayData_ctor_InventoryUserUIInterface

// @f4 0x140aece30
namespace ns_InventoryItemDisplayData_ctor_InventoryUserUIInterface_2 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

void BSFixedStringCS_ctor_2();

Object* InventoryItemDisplayData_ctor_InventoryUserUIInterface_2(Object* apThis, Arg1* apArg1)
{
	BSFixedStringCS_ctor_2();
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = (unsigned char)apArg1->u14;
	apThis->u15 = (unsigned char)apArg1->u15;
	apThis->u16 = (unsigned char)apArg1->u16;
	apThis->u17 = (unsigned char)apArg1->u17;
	return apThis;
}
}   // namespace ns_InventoryItemDisplayData_ctor_InventoryUserUIInterface_2

// @f4 0x140aece90
namespace ns_InventoryItemDisplayData_ctor_char {
extern "C" {
    void BSFixedStringCS_ctor_char();
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

TargetObject* InventoryItemDisplayData_ctor_char(TargetObject* self) {
    BSFixedStringCS_ctor_char();

    self->unk_field_1 = 0;
    self->unk_field_2 = 0;

    return self;
}
}   // namespace ns_InventoryItemDisplayData_ctor_char

// @f4 0x140aecec0
namespace ns_InventoryItemDisplayData_ctor_BSPointerHandle {
// The engine's case-sensitive shared string.  src: PC_PDB_2019 (class name)
// BSFixedStringCS::operator<< (src: PC_PDB_2019), under the name the shared symbol map binds.  src: modding
// community (Buffout 4 PDB)
void** AssignStringHandle(void** appHandle, const char* apString);
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedStringCS();
    BSFixedStringCS& operator=(const char* apString)
    {
        AssignStringHandle(&pHandle, apString);
        return *this;
    }
    void* pHandle;
};

// A handle to a reference.  src: PC_PDB_2019 (class names)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
    unsigned int iHandle;
};
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
};
class TESObjectREFR;

class TESForm;
class TESObject;
class TESBoundObject;
class BGSKeyword;
class ExtraDataList;
// The keywords of a form.  src: PC_PDB_2019 (class name)
class BGSKeywordForm {
public:
    // src: PC_PDB_2019 (bound name)
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};
// An item in an inventory.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
    class Stack {
    public:
        // src: PC_PDB_2019 (bound name)
        bool HasKeyword(const BGSKeyword* apKeyword, const BGSKeywordForm* apKeywordForm) const;
        uint8_t pad00[0x18];
        ExtraDataList* pExtra;        // +18
    };
    // src: PC_PDB_2019 (bound names)
    const Stack* GetStackAt(unsigned int auiIndex) const;
    const char* GetDisplayFullName(unsigned int auiStackIndex) const;

    TESBoundObject* pObject;          // +00
};
// The objects of a base form.  src: PC_PDB_2019 (class name)
class TESContainer {
public:
    // src: PC_PDB_2019 (bound name)
    static bool IsGold(const TESObject* apObject);
};
// How an item is equipped.  src: PC_PDB_2019 (enum name)
enum EQUIP_TYPE {
};
// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // src: PC_PDB_2019 (bound names)
    unsigned int GetEntryCount() const;
    EQUIP_TYPE GetEquipState(const BSPointerHandle<TESObjectREFR>& ahOwner, bool abCheckHands) const;
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }

    unsigned int handle;                     // +00
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t pad0C;
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10
    uint32_t stackCount;                     // +18
    uint32_t pad1C;
};
// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound names)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
    bool IsFavorite(const unsigned int& handle, unsigned int auiStackIndex);
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
// The favorites.  src: PC_PDB_2019 (class name)
class FavoritesManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool DoesItemProvideComponentForFavoritedItem(const TESBoundObject* apObject) const;
};
extern FavoritesManager* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
// The keyword of items the comparison skips.  src: reasoned
extern BGSKeyword* PlayerCannotEquipKeyword_pForm;
// The name shown for one cap.  src: reasoned
extern const char* sInventoryPlayerMoneySingularList_uValue_str;
// ExtraDataList::GetLegendaryMod (src: PC_PDB_2019), under the name the shared symbol map binds.  src: modding
// community (Buffout 4 PDB)
void* FindEntryInType35Collection(void* apExtra);
// The Pip-Boy's inventory helpers.  src: PC_PDB_2019 (namespace name)
namespace PipboyInventoryUtils {
    // src: PC_PDB_2019 (bound name)
    int GetFilterFlag(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack);
}
// The menus' inventory helpers.  src: PC_PDB_2019 (namespace name)
namespace InventoryUserUIUtils {
    // src: PC_PDB_2019 (bound name)
    bool GetIsBetterThanEquipped(const InventoryUserUIInterfaceEntry& arEntry);
}

// What a menu shows of an inventory entry.  src: PC_PDB_2019 (class, field names and types)
class InventoryItemDisplayData {
public:
    // src: PC_PDB_2019 (bound name)
    InventoryItemDisplayData(BSPointerHandle<TESObjectREFR> ahOwner, const InventoryUserUIInterfaceEntry& arEntry);

    BSFixedStringCS ItemName;              // +00
    unsigned int ItemCount;                // +08
    unsigned int EquipState;               // +0C
    unsigned int FilterFlag;               // +10
    bool IsLegendary;                      // +14
    bool IsFavorite;                       // +15
    bool IsTaggedForSearch;                // +16
    bool IsBetterThanEquippedItem;         // +17
};

// Fills in the name, count, equip state, filter flag and the four marks of an inventory entry.
// src: PC_PDB_2019 0x140aecec0
InventoryItemDisplayData::InventoryItemDisplayData(BSPointerHandle<TESObjectREFR> ahOwner,
    const InventoryUserUIInterfaceEntry& arEntry) : ItemCount(0), EquipState(0), FilterFlag(0),
    IsLegendary(false), IsFavorite(false), IsTaggedForSearch(false), IsBetterThanEquippedItem(false)
{
    const BGSInventoryItem* pItem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(arEntry.handle);
    if (pItem) {
        const BGSInventoryItem::Stack* pStack = pItem->GetStackAt(arEntry.GetFirstStack());
        ItemName = (TESContainer::IsGold(reinterpret_cast<const TESObject*>(pItem->pObject)) && arEntry.GetEntryCount() == 1)
            ? sInventoryPlayerMoneySingularList_uValue_str : pItem->GetDisplayFullName(arEntry.GetFirstStack());
        ItemCount = arEntry.GetEntryCount();
        EquipState = arEntry.GetEquipState(ahOwner, true);
        unsigned int uiFlag = 0;
        const BGSInventoryItem* pFilterItem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(arEntry.handle);
        if (pFilterItem) {
            const BGSInventoryItem::Stack* pFilterStack = pFilterItem->GetStackAt(arEntry.GetFirstStack());
            if (pFilterStack)
                uiFlag = PipboyInventoryUtils::GetFilterFlag(pFilterItem, pFilterStack);
        }
        FilterFlag = uiFlag;
        bool bFav = false;
        if (BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->IsFavorite(arEntry.handle, arEntry.GetFirstStack()))
            bFav = true;
        IsFavorite = bFav;
        IsLegendary = pStack && FindEntryInType35Collection(pStack->pExtra);
        IsTaggedForSearch = BSTSingletonSDMBase_pinstanceS_FavoritesManager->DoesItemProvideComponentForFavoritedItem(pItem->pObject);
        BGSKeywordForm* pKeywordForm = pItem->pObject ? BGSKeywordForm::GetFormAsKeywordForm(reinterpret_cast<TESForm*>(pItem->pObject)) : 0;
        IsBetterThanEquippedItem = pStack && !pStack->HasKeyword(PlayerCannotEquipKeyword_pForm, pKeywordForm)
            && InventoryUserUIUtils::GetIsBetterThanEquipped(arEntry);
    }
}
}   // namespace ns_InventoryItemDisplayData_ctor_BSPointerHandle

// @f4 0x140aed0b0
namespace ns_InventoryItemDisplayData_operator_eq {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

unsigned char InventoryItemDisplayData_operator_eq(Object* apThis, Arg1* apArg1)
{
	if (apThis->u0 == apArg1->u0)
	{
	if (apThis->u8 == apArg1->u8)
	{
	if (apThis->uc == apArg1->uc)
	{
	if (apThis->u10 == apArg1->u10)
	{
	if (apThis->u14 == (unsigned char)apArg1->u14)
	{
	if (apThis->u15 == (unsigned char)apArg1->u15)
	{
	if (apThis->u16 == (unsigned char)apArg1->u16)
	{
	unsigned char v0 = apArg1->u17;
	if (apThis->u17 == (unsigned char)v0)
	{
	return 1;
	}
	}
	}
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_InventoryItemDisplayData_operator_eq

// @f4 0x140aed100
namespace ns_InventoryItemDisplayData_PopulateFlashObject {
struct Localm48;
struct Object;

struct Member20_Localm48
{
	char data[0x8];
};

struct Localm48
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	char pad18[0x8];
	Member20_Localm48 k20;
	char pad28[0x18];
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

extern char str_text[];
extern char str_count[];
extern char str_equipState[];
extern char str_filterFlag[];
extern char str_favorite[];
extern char str_isLegendary[];
extern char str_taggedForSearch[];
extern char str_isBetterThanEquippedItem[];
void BSGFxObject_ctor_Scaleform_Value(void*);
unsigned __int64 BSFixedStringCS_QString(Object*);
void BSGFxObject_SetMemberString(void*, void*, unsigned __int64);
void BSGFxObject_SetMemberUInt(void*, void*, unsigned int);
void BSGFxObject_SetMemberInt(void*, void*, unsigned int);
void BSGFxObject_SetMemberBool(void*, void*, unsigned int);
void BSTArray_dtor_BSGFxFunctionBase(void*);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(unsigned __int64, void*, unsigned __int64);

void InventoryItemDisplayData_PopulateFlashObject(Object* apThis)
{
	Localm48 kLocalm48;
	BSGFxObject_ctor_Scaleform_Value(&kLocalm48);
	unsigned __int64 r1 = BSFixedStringCS_QString(apThis);
	BSGFxObject_SetMemberString(&kLocalm48, str_text, r1);
	BSGFxObject_SetMemberUInt(&kLocalm48, str_count, apThis->u8);
	BSGFxObject_SetMemberUInt(&kLocalm48, str_equipState, apThis->uc);
	BSGFxObject_SetMemberInt(&kLocalm48, str_filterFlag, apThis->u10);
	BSGFxObject_SetMemberBool(&kLocalm48, str_favorite, apThis->u15);
	BSGFxObject_SetMemberBool(&kLocalm48, str_isLegendary, apThis->u14);
	BSGFxObject_SetMemberBool(&kLocalm48, str_taggedForSearch, apThis->u16);
	BSGFxObject_SetMemberBool(&kLocalm48, str_isBetterThanEquippedItem, apThis->u17);
	BSTArray_dtor_BSGFxFunctionBase(&kLocalm48.k20);
	if (((unsigned char)(kLocalm48.u8 >> 6) & 1))
	{
	Scaleform_GFx_Value_ObjectInterface_ObjectRelease(kLocalm48.u0, &kLocalm48, kLocalm48.u10);
	}
}
}   // namespace ns_InventoryItemDisplayData_PopulateFlashObject

// @f4 0x140aed200
namespace ns_InventoryUserUIInterface_SetInventoryRef {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint8_t unk00[0x20];
    BSHandleRefObject handleRefObject;
};

struct RefPointer
{
    TESObjectREFR* object;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& handle, RefPointer& out);
void TESObjectREFR_MakeInventoryChanges(TESObjectREFR* ref);

struct HandleOwner
{
    uint8_t unk00[0x58];
    uint32_t handle;

    void InventoryUserUIInterface_SetInventoryRef(const uint32_t& newHandle);
};

void HandleOwner::InventoryUserUIInterface_SetInventoryRef(const uint32_t& newHandle)
{
    RefPointer ref = {0};
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(newHandle, ref);
    TESObjectREFR* object = ref.object;
    if (object)
    {
        handle = newHandle;
        TESObjectREFR_MakeInventoryChanges(object);
        object->handleRefObject.DecRefHandle();
    }
}
}   // namespace ns_InventoryUserUIInterface_SetInventoryRef

// @f4 0x140aed430
namespace ns_InventoryUserUIInterface_UpdateInventory_Partial {
struct QueryArray
{
    BSTArrayHeapAllocator allocator;
    uint32_t size;
    uint8_t unk14[0x84];
    uint8_t mode;
};

void InventoryUserUIUtils_ItemChangeComparator_ctor_InventoryUserUIInterface(QueryArray* array);
void InventoryUserUIInterface_UpdateInventory_Partial_InventoryUserUIUtils(void* context, void* source, uint8_t* result, QueryArray* array);
void BSTArrayBase_dtor(uint32_t* size);
void BSTArrayHeapAllocator_dtor(QueryArray* array);

void InventoryUserUIInterface_UpdateInventory_Partial(void* context, void* source)
{
    QueryArray array;
    InventoryUserUIUtils_ItemChangeComparator_ctor_InventoryUserUIInterface(&array);


    array.mode = 0;
    struct R { uint8_t v; }; R r = R(); uint8_t& result = r.v;
    InventoryUserUIInterface_UpdateInventory_Partial_InventoryUserUIUtils(context, source, &result, &array);

    if (array.allocator.data)
    {
        array.allocator.Deallocate();
        array.size = 0;
    }
    BSTArrayBase_dtor(&array.size);
    BSTArrayHeapAllocator_dtor(&array);
}
}   // namespace ns_InventoryUserUIInterface_UpdateInventory_Partial

// @f4 0x140aed4c0
namespace ns_InventoryUserUIInterface_ClearEntries {
// The part at +0x60 of the owner below; BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear is its member taking one flag.
struct OwnedPart
{
	void BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear(bool a_flag);
};

// An object with a part at +0x60 (its earlier fields are not known here).
struct PartOwner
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
	OwnedPart m_part;  // 60

	void InventoryUserUIInterface_ClearEntries();
};

// Forwards to the part at +0x60 with the flag set.
void PartOwner::InventoryUserUIInterface_ClearEntries()
{
	m_part.BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear(true);
}
}   // namespace ns_InventoryUserUIInterface_ClearEntries

// @f4 0x140aed4e0
namespace ns_InventoryUserUIInterface_Reset {
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x58];
    uint32_t value;  // 58
    char unk5c[0x4];
    void* part;  // 60
    char unk68[0x10];
    bool flag;  // 78
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;  // the default value

void BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear(void* part, bool flag);  // works on the part

// src: reasoned name. Resets the value, works on the part at +0x60 with true and sets the flag at +0x78.
void InventoryUserUIInterface_Reset(Record* record)
{
    record->value = BSUntypedPointerHandle_21_5_hNull;
    BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear(&record->part, true);
    record->flag = true;
}
}   // namespace ns_InventoryUserUIInterface_Reset

// @f4 0x140aed510
namespace ns_InventoryUserUIInterface_QueueListUpdate {
void SendUIMessage_SendInventoryUpdateMessage(void* a_member, int a_value);

// A 32-byte member object.
struct Member
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
};

// An object with a member object at +0x58 and a flag byte at +0x78.
struct Owner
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
	Member m_member;  // 58
	bool m_flag;                // 78

	void InventoryUserUIInterface_QueueListUpdate();
};

// Sets the flag, then passes the member object and 0 to SendUIMessage_SendInventoryUpdateMessage.
void Owner::InventoryUserUIInterface_QueueListUpdate()
{
	m_flag = true;
	SendUIMessage_SendInventoryUpdateMessage(&m_member, 0);
}
}   // namespace ns_InventoryUserUIInterface_QueueListUpdate

// @f4 0x140aed530
namespace ns_InventoryUserUIUtils_IsValidItem_uint {
class PairCheckValue;

// src: reasoned name. An object with two pointers that must both be set.
struct PairCheckObject {
    void* first;   // 00
    void* second;  // 08
};

PairCheckValue* BGSInventoryItem_GetStackAt(PairCheckObject* object);                 // the value for the object
bool InventoryUserUIUtils_IsValidItem_Stack(PairCheckObject* object, PairCheckValue* value);    // the test

// src: reasoned name (one instance of a test template). True when both pointers are set and the object passes
// 0x140aed570 with its value.
bool InventoryUserUIUtils_IsValidItem_uint(PairCheckObject* object)
{
    if (object->first && object->second && InventoryUserUIUtils_IsValidItem_Stack(object, BGSInventoryItem_GetStackAt(object))) {
        return true;
    }
    return false;
}
}   // namespace ns_InventoryUserUIUtils_IsValidItem_uint

// @f4 0x140aed570
namespace ns_InventoryUserUIUtils_IsValidItem_Stack {
class TESForm {
public:
	virtual ~TESForm();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	static TESForm* GetFormByNumericID(uint32_t aiID);
	uint8_t pad8[0x0C];
	uint32_t uiFormID;
	uint8_t pad18[2];
	uint8_t cFormType;
};

struct BlockFlags { uint32_t unk00 : 20; unsigned int bBlocked : 1; uint32_t unk21 : 11; };

class TBO_InstanceData {
public:
	uint8_t pad[0x110];
	BlockFlags flags;
};

class ExtraDataList {
public:
	bool HasQuestObjectAlias() const;
	TBO_InstanceData* GetInstanceData() const;
};

class TESObject : public TESForm {
};

class TESBoundObject : public TESObject {
public:
	virtual bool CanBeUsed(TBO_InstanceData* apInstance);
};

class TESFullName {
public:
	static uint32_t GetFullNameLength(TESForm* apForm);
};

class TESContainer {
public:
	static bool IsGold(const TESObject* apObject);
};

class BGSDefaultObjectManager {
public:
	uint8_t pad[0xA10];
	void* pObject;
};

template <class T> class BSTSingletonImplicit {
public:
	static T& QInstance();
};

class BGSKeywordHolder {
public:
	virtual ~BGSKeywordHolder();
	virtual bool Check(void* apKeyword, TBO_InstanceData* apInstance);
};

class TESObjectWEAP : public TESBoundObject {
public:
	uint8_t pad[0x2A8 - sizeof(TESBoundObject)];
	BlockFlags flags;
};

class TESObjectARMO : public TESBoundObject {
public:
	uint8_t pad[0x138 - sizeof(TESBoundObject)];
	BGSKeywordHolder Keywords;
	uint8_t pad2[0x16C - 0x140];
	uint8_t ucFlags;
};

class BGSInventoryItem {
public:
	class Stack {
	public:
		uint8_t pad[0x18];
		ExtraDataList* spExtra;
	};
	TESBoundObject* pObject;
	Stack* spStackData;
	static bool IsValidItem(const BGSInventoryItem& arItem, const Stack* apStack);
};

struct QuestHolder { uint8_t pad[0xA30]; uint32_t uiCount; };
extern QuestHolder* pPlayer_2;

class InventoryUserUIUtils {
public:
	static bool IsValidItem(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack);
};

// src: PC_PDB_2019 0x140aed570
bool InventoryUserUIUtils::IsValidItem(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack)
{
	if (!arItem.pObject)
		return false;

	TESForm* pForm = TESForm::GetFormByNumericID(arItem.pObject->uiFormID);
	bool bFound = pForm != 0;
	if (pForm) {
		if (apStack->spExtra->HasQuestObjectAlias() && pPlayer_2->uiCount > 0)
			return false;
		if (bFound) {
			TBO_InstanceData* pInstance = apStack->spExtra->GetInstanceData();
			TESBoundObject* pObject = arItem.pObject;
			TESObjectWEAP* pWeapon = pObject->cFormType == 0x2B ? (TESObjectWEAP*)pObject : 0;
			TESObjectARMO* pArmor = pObject->cFormType == 0x2C ? (TESObjectARMO*)pObject : 0;

			if (TESFullName::GetFullNameLength(pObject) == 0)
				return false;
			if (pWeapon) {
				bool bBlocked = pInstance ? pInstance->flags.bBlocked : pWeapon->flags.bBlocked;
				if (bBlocked)
					return false;
			}
			if (pArmor) {
				uint8_t ucMasked = (uint8_t)(pArmor->ucFlags >> 1);
				if (!((uint8_t)~ucMasked & 1))
					return false;
				BGSDefaultObjectManager& rManager = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
				if (pArmor->Keywords.Check(rManager.pObject, pInstance))
					return false;
			}
			if (pObject->CanBeUsed(pInstance)) {
				if (!TESContainer::IsGold(pObject)) {
					bFound = true;
					return bFound;
				}
			}
			return false;
		}
	}
	return bFound;
}
}   // namespace ns_InventoryUserUIUtils_IsValidItem_Stack

// @f4 0x140aed740
namespace ns_InventoryUserUIUtils_PopulateItemCardInfo {
extern __int64 BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
__int64 BGSInventoryInterface_RequestInventoryItem(__int64, __int64);
void InventoryUserUIUtils_PopulateItemCardInfo_Helper(__int64, __int64, int, __int64, unsigned char);
void GetComparisonItems(__int64, __int64);
void BSTArrayBase_ctor(__int64);
void BSTArrayBase_dtor(__int64);
void BSScrapArrayAllocator_Deallocate(__int64);
void Scaleform_GFx_Value_ObjectInterface_RemoveElements(__int64, __int64, int, int);

void InventoryUserUIUtils_PopulateItemCardInfo(__int64 obj, __int64 obj2, __int64 unused, int unused2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        int third;
        int unused1;
        int fourth;
        int unused2;
    } locals;
    __int64 value;
    __int64 ptr3;
    if ((*(int*)((char*)obj2 + 8) & 143) == 9) {
        Scaleform_GFx_Value_ObjectInterface_RemoveElements(*(__int64*)obj2, *(__int64*)((char*)obj2 + 0x10), 0, (unsigned int)-1);
    }
    __int64 ptr = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, obj);
    __int64 ptr2 = ptr;
    if (ptr != 0) {
        if (*(__int64*)ptr != 0) {
            value = (__int64)&locals.fourth;
            locals.first = 0;
            locals.second = 0;
            locals.third = (unsigned int)0;
            BSTArrayBase_ctor(value);
            GetComparisonItems(*(__int64*)ptr2, (__int64)&locals);
            if ((*(int*)((char*)obj + 8) & (-2147483647 - 1)) != 0) {
                ptr3 = obj + 16;
            } else {
                ptr3 = *(__int64*)((char*)obj + 0x10);
            }
            InventoryUserUIUtils_PopulateItemCardInfo_Helper(obj2, ptr2, (unsigned int)*(unsigned short*)ptr3, (__int64)&locals, 0);
            if (locals.second != 0) {
                BSScrapArrayAllocator_Deallocate((__int64)&locals);
                locals.fourth = (unsigned int)0;
            }
            BSTArrayBase_dtor((__int64)&locals.fourth);
        }
    }
}
}   // namespace ns_InventoryUserUIUtils_PopulateItemCardInfo

// @f4 0x140af0000
namespace ns_InventoryUserUIUtils_GetItemHPGain {
struct Form {
    uint8_t unk00[0x1a];
    uint8_t formType;     // 1a
    uint8_t unk1b[0x7d];
    uint64_t unk98;       // 98
};

struct FormRef {
    Form* form;
};

struct FormTable;

// A value handed to the movie.
struct MovieValue {
    void* objectInterface; // 00
    uint32_t type;         // 08
    union {
        double number;
        const char* string;
    } data;                // 10
};

struct MenuArgs {
    void* movie;           // 00
    uint32_t flags;        // 08
    uint32_t unk0c;
    void* root;            // 10
};

struct GainQuery {
    GainQuery(Form** form, float* gain) : form(form), gain(gain) {}
    Form** form;
    float* gain;
};

extern FormTable* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

FormRef* BGSInventoryInterface_RequestInventoryItem(FormTable* table, uint64_t formId);
void BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_32713eb1(uint64_t* data, const GainQuery& query);
void Scaleform_GFx_Value_ObjectInterface_SetMember(void* movie, void* root, const char* name, MovieValue* value, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objectInterface, MovieValue* value, const char* data);

// Sets a numeric property on the menu's root display object.
static inline void SetMovieNumber(MenuArgs* __restrict menu, const char* name, double number)
{
    int flags = menu->flags;
    MovieValue value;
    value.objectInterface = 0;
    value.type = 5u;
    value.data.number = number;
    void* root = menu->root;
    void* movie = menu->movie;
    Scaleform_GFx_Value_ObjectInterface_SetMember(movie, root, name, &value, (flags & 0x8F) == 0xA);
    if ((uint8_t)(value.type >> 6) & 1)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.data.string);
}

void InventoryUserUIUtils_GetItemHPGain(uint64_t formId, MenuArgs* menu)
{
    uint64_t id = formId;
    FormRef* ref = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, id);
    float gain = 0.0f;
    if (ref && ref->form->formType == 0x30) {
        Form* form;
        form = ref->form;
        BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_32713eb1(&form->unk98, GainQuery(&form, &gain));
    }

    SetMovieNumber(menu, "SelectedItemHPGain", gain);
}
}   // namespace ns_InventoryUserUIUtils_GetItemHPGain

// @f4 0x140af00d0
namespace ns_InventoryUserUIUtils_PopulatePaperDollInfo {
struct MovieValue {
    void* objectInterface;
    uint32_t type;
    union {
        bool boolean;
        const char* string;
    } data;
};

struct MenuState {
    void* movie;
    uint32_t flags;
    uint32_t unk0c;
    void* root;
};

struct Slot {
    uint8_t unk00[0x1a];
    uint8_t kind;
};

struct Result {
    Slot* slot;
};

class BGSInventoryInterface;
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

Result* BGSInventoryInterface_RequestInventoryItem(BGSInventoryInterface* manager, void* key);
void Scaleform_GFx_Value_ObjectInterface_RemoveElements(void* movie, void* root, uint32_t a, int b);
bool PipboyInventoryUtils_MatchesSlot(Slot* slot, uint32_t index);
void Scaleform_GFx_Value_ObjectInterface_PushBack(void* movie, void* root, MovieValue* value);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objectInterface, MovieValue* value, const char* data);

// src: PC_PDB_2019 0x140af00d0
void InventoryUserUIUtils_PopulatePaperDollInfo(void* key, MenuState* menu)
{
    Result* result = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, key);

    if ((menu->flags & 0x8F) == 9)
    {
        Scaleform_GFx_Value_ObjectInterface_RemoveElements(menu->movie, menu->root, 0, -1);

        if (result != 0 && result->slot != 0 && result->slot->kind == 0x1D)
        {
            for (uint32_t index = 0; index < 9; ++index)
            {
                bool value = PipboyInventoryUtils_MatchesSlot(result->slot, index);
                MovieValue movieValue;
                movieValue.objectInterface = 0;
                movieValue.type = 2;
                movieValue.data.boolean = value;
                Scaleform_GFx_Value_ObjectInterface_PushBack(menu->movie, menu->root, &movieValue);
                if ((uint8_t)(movieValue.type >> 6) & 1)
                    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(movieValue.objectInterface, &movieValue, movieValue.data.string);
            }
        }
    }
}
}   // namespace ns_InventoryUserUIUtils_PopulatePaperDollInfo

// @f4 0x140af01b0
namespace ns_InventoryUserUIUtils_ShouldPerformPartialUpdate {
struct Cls {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

struct List {
    void** data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" bool InventoryUserUIUtils_ShouldPerformPartialUpdate(Cls* self, List* list, bool flag8, bool flag9)
{
    uint32_t idx = 0xFFFFFFFF;
    if (self != nullptr) {
        if (flag8 && self->unk1a == 0x2b) {
            goto skip;
        }
        if (flag9 && self->unk1a == 0x1d) {
            goto skip;
        }
        {
            uint32_t n = list->count;
            idx = 0xFFFFFFFF;
            uint32_t i = 0;
            if (n != 0) {
                uint64_t off = 0;
                do {
                    if (idx != 0xFFFFFFFF) {
                        break;
                    }
                    void** data = list->data;
                    if (*(void**)((uint8_t*)data + off) == self) {
                        idx = i;
                    }
                    ++i;
                    off += 8;
                } while (i < n);
            }
        }
    }
skip:
    {
        uint32_t n = list->count;
        uint32_t idx2 = 0xFFFFFFFF;
        uint32_t i = 0;
        if (n != 0) {
            uint64_t off = 0;
            do {
                if (idx2 != 0xFFFFFFFF) {
                    break;
                }
                void** data = list->data;
                if (*(void**)((uint8_t*)data + off) == self) {
                    idx2 = i;
                }
                ++i;
                off += 8;
            } while (i < n);
        }
        return idx2 != 0xFFFFFFFF;
    }
}
}   // namespace ns_InventoryUserUIUtils_ShouldPerformPartialUpdate

// @f4 0x140af0250
namespace ns_InventoryUserUIUtils_FindDroppedItemReference_ExtraDataList {
struct HandleRefObject
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct TESObjectREFR
{
    char pad00[0x20];
    HandleRefObject handleRefObject;   // 0x20
    char pad30[0x100 - 0x30];
    void* parent;                     // 0x100
};

struct SmartPtr
{
    TESObjectREFR* ptr;
};

struct HandleNode
{
    uint32_t handle;                  // 0x00
    uint32_t pad04;
    HandleNode* next;       // 0x08
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& out);
HandleNode* ExtraDataList_GetDroppedItemList(void* list) throw();

struct Owner
{
    char pad00[0x100];
    void* list;                       // 0x100

    bool InventoryUserUIUtils_FindDroppedItemReference_ExtraDataList(void* parent, TESObjectREFR** out);
};

bool Owner::InventoryUserUIUtils_FindDroppedItemReference_ExtraDataList(void* parent, TESObjectREFR** out)
{
    HandleNode* node = ExtraDataList_GetDroppedItemList(list);
    while (node)
    {
        SmartPtr sp;
        sp.ptr = 0;
        ResolveHandle(&node->handle, sp);
        TESObjectREFR* refr = sp.ptr;
        if (refr && refr->parent == parent)
        {
            TESObjectREFR* old = *out;
            if (old != refr)
            {
                _InterlockedIncrement(&sp.ptr->handleRefObject.count);
                *out = sp.ptr;
                if (old)
                {
                    HandleRefObject* o = &old->handleRefObject;
                    if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                        o->DeleteThis();
                }
            }
            HandleRefObject* o = &sp.ptr->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
            break;
        }
        node = node->next;
        if (refr)
        {
            HandleRefObject* o = &refr->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
    return *out != 0;
}
}   // namespace ns_InventoryUserUIUtils_FindDroppedItemReference_ExtraDataList

// @f4 0x140af0350
namespace ns_InventoryUserUIUtils_FindDroppedItemReference_InventoryUserUIInterfaceEntry {
// addr: 0x140af0350
// src: public symbol name, PC_PDB_2019 0x140af0350
// InventoryUserUIUtils::FindDroppedItemReference(arContainer, arEntry, arspDroppedItem)
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern "C" const void* BGSInventoryInterface_RequestInventoryItem(void* apInterface, const unsigned int& arHandleID);

struct DroppedItemFunctor {
    void* pContainer;
    void** pspDroppedItem;
};
struct StackVisitor {
    const unsigned int* pEntry;
    unsigned int* pIndex;
    unsigned int* pCount;
    DroppedItemFunctor* pFunctor;
};
struct Entry {
    unsigned int handle;
    unsigned int pad;
    void* p;
    void* q;
};
extern "C" void BGSInventoryItem_ForEachStack_lambda_9f88af28(const void* apItem, StackVisitor* apVisitor);

bool InventoryUserUIUtils_FindDroppedItemReference_InventoryUserUIInterfaceEntry(void* arContainer, Entry aEntry, void** arspDroppedItem) {
    DroppedItemFunctor functor = { arContainer, arspDroppedItem };
    const void* pItem = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, aEntry.handle);
    if (pItem) {
        unsigned int index = 0;
        unsigned int count = 0;
        StackVisitor visitor = { &aEntry.handle, &index, &count, &functor };
        BGSInventoryItem_ForEachStack_lambda_9f88af28(pItem, &visitor);
    }
    return *arspDroppedItem != 0;
}
}   // namespace ns_InventoryUserUIUtils_FindDroppedItemReference_InventoryUserUIInterfaceEntry

// @f4 0x140af03e0
namespace ns_InventoryUserUIUtils_GetResistance {
// src: reasoned name. One 0x18-byte slot of a fixed table of nine.
struct TableSlot {
    char bytes[0x18];
};

extern TableSlot Resistances[9];  // the table

// src: reasoned name. Returns the slot for index, or null when the index is out of range.
TableSlot* InventoryUserUIUtils_GetResistance(uint32_t index)
{
    if (index < 9) {
        return &Resistances[index];
    }
    return 0;
}
}   // namespace ns_InventoryUserUIUtils_GetResistance

// @f4 0x140af0400
namespace ns_InventoryUserUIUtils_GetNumResistances {
uint32_t InventoryUserUIUtils_GetNumResistances()
{
    return 9;
}
}   // namespace ns_InventoryUserUIUtils_GetNumResistances

// @f4 0x140af0410
namespace ns_InventoryUserUIUtils_ItemChangeComparator_ctor_InventoryUserUIInterface {
// src: PC_PDB_2019 0x140af0410
// InventoryUserUIUtils::ItemChangeComparator::ItemChangeComparator(): snapshots the armor rating, armor form and
// inventory value of every equipped biped slot of the player.

class TESForm {
public:
    uint8_t unknown00[0x1a];
    uint8_t formType;  // 1a
};

class TESBoundObject : public TESForm {
};

class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : untypedHandle(other.untypedHandle) {}

    Handle untypedHandle;
};

enum BIPED_OBJECT {
    BIPED_OBJECT_COUNT = 32
};

enum ENUM_FORM_ID {
    kNONE = 0,
    kARMO = 0x1d
};

class TBO_InstanceData {
public:
    virtual void DeleteThis(uint32_t flags);  // slot 0: deleting destructor

    long refCount;  // 08

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis(1);
        }
    }
};

class BGSObjectInstance {
public:
    ~BGSObjectInstance() {
        if (instanceData) {
            instanceData->DecRef();
        }
    }

    TESBoundObject* object;          // 00
    TBO_InstanceData* instanceData;  // 08
};

class BGSInventoryItem {
public:
    int GetInventoryValue(uint32_t stack, bool scaled) const;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& handleID) const;
};

namespace InventoryInterface {
struct Handle {
    uint32_t id;
};
}

void InventoryInterface_Handle_ctor_TESBoundObject(InventoryInterface::Handle* handle, BSPointerHandle<TESObjectREFR> owner, TESBoundObject* object);
void InventoryInterface_Handle_dtor(InventoryInterface::Handle* handle);

struct BIPOBJECT {
    TESBoundObject* parent;  // 00
    uint8_t unknown08[0x50];
};

struct BipedAnim {
    uint8_t unknown00[0x10];
    BIPOBJECT object[BIPED_OBJECT_COUNT];  // 10
};

struct TESObjectREFRVtbl;

class TESObjectREFR {
public:
    BGSObjectInstance GetEquippedObject(BIPED_OBJECT slot, ENUM_FORM_ID type) const;

    TESObjectREFRVtbl* vtable;
};

class Actor : public TESObjectREFR {
public:
    float CalcArmorRating(const BGSInventoryItem& item, uint32_t stack) const;
};

class PlayerCharacter : public Actor {
};

struct TESObjectREFRVtbl {
    void* unknownSlots[161];
    BipedAnim** (*GetBiped)(TESObjectREFR* reference, bool firstPerson);  // 508
};

extern PlayerCharacter* pPlayer_2;
extern BSPointerHandle<TESObjectREFR> hPlayer_2;
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

typedef BSTTuple<float, TESForm*> ArmorRating;

struct ArmorRatingArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10

    ArmorRatingArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    void Resize(uint32_t count) {
        uint32_t size = base.size;
        bool ok = true;
        if (size != count && allocator.capacity < count) {
            if (allocator.capacity == 0) {
                ok = BSTArrayHeapAllocator_Allocate(&allocator, count, sizeof(ArmorRating));
            } else {
                ok = BSTArrayHeapAllocator_Reallocate(&allocator, count, size, 0, 0, sizeof(ArmorRating));
            }
        }
        if (ok) {
            base.size = count;
        }
    }

    ArmorRating& operator[](uint32_t index) { return static_cast<ArmorRating*>(allocator.data)[index]; }
};

inline float RoundRating(float value) {
    int whole = static_cast<int>(value);
    return static_cast<float>(whole + (value - static_cast<float>(whole) >= 0.5f ? 1 : 0));
}

namespace InventoryUserUIUtils {
struct ItemChangeComparator {
    ItemChangeComparator();

    ArmorRatingArray ArmorRatingsA;      // 00
    int ArmorValuesA[BIPED_OBJECT_COUNT];  // 18
};

ItemChangeComparator::ItemChangeComparator() {
    ArmorRatingsA.Resize(BIPED_OBJECT_COUNT);
    for (uint32_t slot = 0; slot < BIPED_OBJECT_COUNT; ++slot) {
        BIPOBJECT* object = &(*pPlayer_2->vtable->GetBiped(pPlayer_2, false))->object[slot];
        if (object && object->parent && object->parent->formType == kARMO) {
            TESBoundObject* equippedItem = pPlayer_2->GetEquippedObject(static_cast<BIPED_OBJECT>(slot), kNONE).object;
            InventoryInterface::Handle hequippedItem;
            InventoryInterface_Handle_ctor_TESBoundObject(&hequippedItem, hPlayer_2, equippedItem);
            const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(hequippedItem.id);
            ArmorRatingsA[slot].first = item ? RoundRating(pPlayer_2->CalcArmorRating(*item, 0xffffffff)) : 0.0f;
            ArmorRatingsA[slot].second = object->parent;
            ArmorValuesA[slot] = item ? item->GetInventoryValue(0, false) : 0;
            InventoryInterface_Handle_dtor(&hequippedItem);
        } else {
            ArmorRatingsA[slot].first = 0.0f;
            ArmorRatingsA[slot].second = 0;
            ArmorValuesA[slot] = 0;
        }
    }
}
}
}   // namespace ns_InventoryUserUIUtils_ItemChangeComparator_ctor_InventoryUserUIInterface

// @f4 0x140af0a00
namespace ns_InventoryUserUIUtils_ItemChangeComparator_SetItemInfoHelper {
extern "C" float nsInventoryUserUIInterface_GetInventoryDisplayDamageHelper(void* self);
extern "C" uint32_t BGSInventoryItem_GetInventoryValue_uint(void* self, uint32_t index, uint32_t zero);

extern "C" void InventoryUserUIUtils_ItemChangeComparator_SetItemInfoHelper(void* self, uint32_t index, float* outFloat, uint32_t* outInt)
{
    float value = nsInventoryUserUIInterface_GetInventoryDisplayDamageHelper(self);
    *outFloat = value;
    uint32_t result = BGSInventoryItem_GetInventoryValue_uint(self, index, 0);
    *outInt = result;
}
}   // namespace ns_InventoryUserUIUtils_ItemChangeComparator_SetItemInfoHelper

// @f4 0x140af0a60
namespace ns_InventoryUserUIUtils_ItemSorter_operator_call {
struct StringEntry
{
    uint32_t code;
    uint32_t unk04;
    uint32_t flags;
    uint32_t unk0c;
    union
    {
        const uint16_t* pointer;
        uint16_t inlineChar;
    } data;
};

struct Context
{
    uint8_t unk00[0x98];
    uint8_t flag98;
};

static inline uint32_t firstChar(const StringEntry* entry)
{
    const uint16_t* chars = (entry->flags & 0x80000000u) ? &entry->data.inlineChar : entry->data.pointer;
    return *chars;
}

void* InventoryUserUIUtils_ItemChangeComparator_ctor_InventoryUserUIInterface_2(void* output, Context* context);
void InventoryUserUIUtils_ItemSorter_Sort(uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint8_t fifth, void* sixth);

void InventoryUserUIUtils_ItemSorter_operator_call(Context* context, const StringEntry* second, const StringEntry* third)
{
    uint32_t thirdChar = firstChar(third);
    uint32_t secondChar = firstChar(second);
    uint8_t buffer[0xa0];
    void* resolved = InventoryUserUIUtils_ItemChangeComparator_ctor_InventoryUserUIInterface_2(buffer, context);
    uint32_t thirdCode = third->code;
    uint32_t secondCode = second->code;
    uint8_t flag = context->flag98;
    InventoryUserUIUtils_ItemSorter_Sort(secondCode, thirdCode, secondChar, thirdChar, flag, resolved);
}
}   // namespace ns_InventoryUserUIUtils_ItemSorter_operator_call

// @f4 0x140af0b00
namespace ns_InventoryUserUIUtils_ItemSorter_Sort {
struct TESForm
{
    uint8_t formHeader[0x14];
    uint32_t formID;
    uint8_t formFlags[2];
    uint8_t formType;
};

struct TESObjectWEAP : TESForm
{
    uint8_t weaponData[0x2b3];
    uint8_t animationType;
};

struct BGSKeyword;
struct ExtraDataList;

struct KeywordForm
{
    virtual void Function00();
    virtual bool HasKeyword(BGSKeyword* keyword, ExtraDataList* extra);
};

struct KeywordHolder
{
    uint64_t header;
    KeywordForm keywords;
};

struct InventoryEntry
{
    TESForm* object;
};

struct InventoryInterface;

void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Scratch entries handed to the comparison, which releases them before returning.
struct SortScratch
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Release()
    {
        if (allocator.data)
        {
            BSTArrayHeapAllocator_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

extern InventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern BGSKeyword* FeaturedItem_DO_pForm;
extern TESForm* StimpakObject_pForm;
extern TESForm* SuperStimpakObject_pForm;
extern TESForm* pLockpick;

InventoryEntry* BGSInventoryInterface_RequestInventoryItem(InventoryInterface* inventory, const uint32_t* handle);
bool BGSInventoryInterface_IsItemQuestObject(InventoryInterface* inventory, const uint32_t* handle, uint32_t stackIndex);
const char* BGSInventoryInterface_GetDisplayFullName(InventoryInterface* inventory, const uint32_t* handle, uint32_t stackIndex);
bool PipboyInventoryUtils_IsUnderwear(TESForm* form);
bool TESContainer_IsGold(TESForm* form);
KeywordHolder* BGSKeywordForm_GetFormAsKeywordForm(TESForm* form);
ExtraDataList* BGSInventoryItem_GetInstanceData(InventoryEntry* entry, uint32_t stackIndex);
void InventoryUserUIUtils_ItemChangeComparator_CompareItem(SortScratch* scratch, InventoryEntry* entry, uint32_t stackIndex, float* value, int32_t* count,
                   bool first, bool second);
int32_t BGSInventoryItem_GetInventoryValue_uint(InventoryEntry* entry, uint32_t stackIndex, bool equipped);

static inline bool IsMeleeWeapon(TESForm* form)
{
    return form->formType == 0x2b && static_cast<TESObjectWEAP*>(form)->animationType == 0xa;
}

static inline uint32_t FormID(TESForm* form)
{
    return form ? form->formID : 0;
}

int32_t InventoryUserUIUtils_ItemSorter_Sort(uint32_t firstHandle, uint32_t secondHandle, uint32_t firstStack, uint32_t secondStack,
                      bool detailed, SortScratch& scratch)
{
    InventoryEntry* firstEntry = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, &firstHandle);
    InventoryEntry* secondEntry = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, &secondHandle);
    TESForm* first = firstEntry ? firstEntry->object : 0;
    TESForm* second = secondEntry ? secondEntry->object : 0;

    int32_t result = 0;
    if (first)
    {
        if (!second)
            result = 1;
    }
    else if (second)
    {
        result = -1;
    }

    if (detailed && !result)
    {
        if (PipboyInventoryUtils_IsUnderwear(first) && !PipboyInventoryUtils_IsUnderwear(second))
            result = 1;
        else if (!PipboyInventoryUtils_IsUnderwear(first) && PipboyInventoryUtils_IsUnderwear(second))
            result = -1;

        if (!result)
        {
            const bool firstFlag = BGSInventoryInterface_IsItemQuestObject(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, &firstHandle, firstStack);
            const bool secondFlag = BGSInventoryInterface_IsItemQuestObject(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, &secondHandle, secondStack);
            if (firstFlag && !secondFlag)
                result = -1;
            else if (!firstFlag && secondFlag)
                result = 1;
        }

        if (!result)
        {
            BGSKeyword* keyword = FeaturedItem_DO_pForm;
            KeywordHolder* firstHolder = BGSKeywordForm_GetFormAsKeywordForm(first);
            KeywordHolder* secondHolder = BGSKeywordForm_GetFormAsKeywordForm(second);
            const bool firstKeyword = firstHolder && BGSKeywordForm_GetFormAsKeywordForm(first)->keywords.HasKeyword(keyword, BGSInventoryItem_GetInstanceData(firstEntry, firstStack));
            const bool secondKeyword = secondHolder && BGSKeywordForm_GetFormAsKeywordForm(second)->keywords.HasKeyword(keyword, BGSInventoryItem_GetInstanceData(secondEntry, secondStack));
            if (firstKeyword && !secondKeyword)
                result = -1;
            else if (!firstKeyword && secondKeyword)
                result = 1;
        }

        if (!result)
        {
            if (first->formType == 0x2f && second->formType != 0x2f)
                result = -1;
            else if (first->formType != 0x2f && second->formType == 0x2f)
                result = 1;
        }

        if (!result)
        {
            if (first->formType == 0x32 && second->formType != 0x32)
                result = -1;
            else if (first->formType != 0x32 && second->formType == 0x32)
                result = 1;
        }

        if (!result)
        {
            if (first->formType == 0x1e && second->formType != 0x1e)
                result = -1;
            else if (first->formType != 0x1e && second->formType == 0x1e)
                result = 1;
        }

        if (!result)
        {
            if (TESContainer_IsGold(first) && !TESContainer_IsGold(second))
                result = -1;
            else if (!TESContainer_IsGold(first) && TESContainer_IsGold(second))
                result = 1;
        }

        if (!result)
        {
            if (first->formType == 0x2c && second->formType != 0x2c)
                result = -1;
            else if (first->formType != 0x2c && second->formType == 0x2c)
                result = 1;
        }

        if (!result)
        {
            const bool firstMelee = IsMeleeWeapon(first);
            const bool secondMelee = IsMeleeWeapon(second);
            if (firstMelee && !secondMelee)
                result = -1;
            else if (!firstMelee && secondMelee)
                result = 1;
        }

        if (!result)
        {
            if ((first == StimpakObject_pForm || first == SuperStimpakObject_pForm) && second != StimpakObject_pForm && second != SuperStimpakObject_pForm)
                result = -1;
            if (first != StimpakObject_pForm && first != SuperStimpakObject_pForm && (second == StimpakObject_pForm || second == SuperStimpakObject_pForm))
                result = 1;
        }

        if (!result)
        {
            if (first == pLockpick && second != pLockpick)
                result = -1;
            else if (first != pLockpick && second == pLockpick)
                result = 1;
        }

        if (!result)
        {
            if (first->formType == 0x30 && second->formType != 0x30)
                result = -1;
            else if (first->formType != 0x30 && second->formType == 0x30)
                result = 1;
        }

        if (!result)
        {
            float firstValue = FLT_MIN;
            float secondValue = FLT_MIN;
            int32_t firstCount = 0;
            int32_t secondCount = 0;
            InventoryUserUIUtils_ItemChangeComparator_CompareItem(&scratch, firstEntry, firstStack, &firstValue, &firstCount, true, false);
            InventoryUserUIUtils_ItemChangeComparator_CompareItem(&scratch, secondEntry, secondStack, &secondValue, &secondCount, true, false);
            if (firstValue > secondValue)
                result = -1;
            // An unordered value sorts after the other one.
            else if (!(firstValue >= secondValue))
                result = 1;
            else if (firstCount > secondCount)
                result = -1;
            else if (firstCount < secondCount)
                result = 1;
            else if (BGSInventoryItem_GetInventoryValue_uint(firstEntry, firstStack, false) > BGSInventoryItem_GetInventoryValue_uint(secondEntry, secondStack, false))
                result = -1;
            else if (BGSInventoryItem_GetInventoryValue_uint(firstEntry, firstStack, false) < BGSInventoryItem_GetInventoryValue_uint(secondEntry, secondStack, false))
                result = 1;
        }
    }

    if (!result)
    {
        const char* firstName = BGSInventoryInterface_GetDisplayFullName(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, &firstHandle, firstStack);
        const char* secondName = BGSInventoryInterface_GetDisplayFullName(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, &secondHandle, secondStack);
        if (firstName && secondName)
            result = strcmp(firstName, secondName);
    }

    if (!result)
    {
        if (FormID(first) < FormID(second))
            result = -1;
        else if (FormID(first) > FormID(second))
            result = 1;
    }

    scratch.Release();
    return result;
}
}   // namespace ns_InventoryUserUIUtils_ItemSorter_Sort

// @f4 0x140af1120
namespace ns_InventoryUserUIUtils_TheBestFunctor_ctor {
extern "C" void InventoryUserUIUtils_ItemChangeComparator_ctor_InventoryUserUIInterface(void* self);
extern "C" void* memset_2(void* dest, int value, size_t count);

struct Cls {
    uint8_t unk00[0x98];
    uint64_t q98;
    uint64_t qa0;
    uint64_t qa8;
    uint8_t unkb0[0x100];
    uint64_t q1b0;
};

extern "C" Cls* InventoryUserUIUtils_TheBestFunctor_ctor(Cls* self)
{
    InventoryUserUIUtils_ItemChangeComparator_ctor_InventoryUserUIInterface(self);
    self->q98 = 0;
    self->qa0 = 0;
    self->qa8 = 0;
    self->q1b0 = 0;
    memset_2(&self->unkb0[0], 0, 0x100);
    return self;
}
}   // namespace ns_InventoryUserUIUtils_TheBestFunctor_ctor

// @f4 0x140af1170
namespace ns_InventoryUserUIUtils_TheBestFunctor_operator_call {
struct InventoryUserUIInterfaceEntry;

struct Object
{
    uint8_t pad0[0x1a];
    uint8_t formType;
    uint8_t pad1b[0x1c5];
    uint8_t bipedModel;
    uint8_t pad1e1[0xee];
    signed char weaponType;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual unsigned char vf7(int);
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
Object* BGSInventoryInterface_GetObjectA(void*, void*);
void* InventoryUserUIUtils_TheBestFunctor_StoreBest(void*, void*, void*);

class TheBestFunctor
{
public:
    uint8_t pad0[0x98];
    const InventoryUserUIInterfaceEntry* pBestOneHanded;
    const InventoryUserUIInterfaceEntry* pBestTwoHanded;
    const InventoryUserUIInterfaceEntry* pBestBow;
    const InventoryUserUIInterfaceEntry* pBestArmorItemDataA[32];
    const InventoryUserUIInterfaceEntry* pBestAmmo;

    int InventoryUserUIUtils_TheBestFunctor_operator_call(InventoryUserUIInterfaceEntry& arEntry);
};

int TheBestFunctor::InventoryUserUIUtils_TheBestFunctor_operator_call(InventoryUserUIInterfaceEntry& arEntry)
{
    Object* object = BGSInventoryInterface_GetObjectA(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, &arEntry);
    if (object != 0)
    {
        switch (object->formType)
        {
        case 0x2c:
            InventoryUserUIUtils_TheBestFunctor_StoreBest(this, &pBestAmmo, &arEntry);
            return 1;
        case 0x2b:
        {
            const int weaponType = object->weaponType;
            switch (weaponType)
            {
            case 9:
                InventoryUserUIUtils_TheBestFunctor_StoreBest(this, &pBestOneHanded, &arEntry);
                return 1;
            case 7:
                InventoryUserUIUtils_TheBestFunctor_StoreBest(this, &pBestBow, &arEntry);
                return 1;
            case 5:
            case 6:
                InventoryUserUIUtils_TheBestFunctor_StoreBest(this, &pBestTwoHanded, &arEntry);
                return 1;
            }
            break;
        }
        case 0x1d:
        {
            int slot = 0;
            do
            {
                Object3* bipedModel = reinterpret_cast<Object3*>(&object->bipedModel);
                if (bipedModel->vf7(slot) != 0)
                    goto foundSlot;
                ++slot;
            } while (slot < 0x20);
            goto doneArmor;

        foundSlot:
            InventoryUserUIUtils_TheBestFunctor_StoreBest(this, (uint8_t*)this + (static_cast<int64_t>(slot) + 0x16) * 8, &arEntry);
        doneArmor:
            break;
        }
        }
    }
    return 1;
}
}   // namespace ns_InventoryUserUIUtils_TheBestFunctor_operator_call

// @f4 0x140af12c0
namespace ns_InventoryUserUIUtils_TheBestFunctor_UpdateItems {
// addr: 0x140af12c0
// src: PC_PDB_2019 0x140af12c0
// src: public symbol name, PC_PDB_2019 0x140af12c0

extern "C" {
    // lambda body called for each entry
    int InventoryUserUIInterface_lambda_6a92c181_operator_call(void* ctx, const void* entry);
}

// InventoryUserUIInterfaceEntry, opaque 32 byte element
struct InvEntry { char data[32]; };

// array iterator
struct EntryIter {
    InvEntry* p;
    bool operator==(const EntryIter& o) const { return p == o.p; }
    bool operator!=(const EntryIter& o) const { return !(*this == o); }
    void operator++() { ++p; }
};

// InventoryUserUIInterface, partial layout
struct LocalInventoryUserUIInterface {
    char pad[0x60];
    InvEntry* StackEntries_data;   // +0x60
    char pad2[0x8];
    uint32_t entriesCount;                   // +0x70
    char pad3[0x4];
    bool bEntriesInvalid;                    // +0x78
};

// Scaleform::GFx::Value, partial layout
struct SFValue {
    void* pObjectInterface;
    uint32_t Type;                           // +0x08
};

// lambda closure
struct LambdaCtx {
    void* pThis;
    void* pList;
    uint32_t* pUiIndex;
};

// InventoryUserUIUtils::TheBestFunctor::UpdateItems
void InventoryUserUIUtils_TheBestFunctor_UpdateItems(void* self, LocalInventoryUserUIInterface& arInvInterface, SFValue& arListArray)
{
    if ((arListArray.Type & 0x8f) != 9)
        return;

    uint32_t uiindex = 0;
    LambdaCtx ctx;
    ctx.pThis = self;
    ctx.pList = &arListArray;
    ctx.pUiIndex = &uiindex;

    uint32_t count = arInvInterface.entriesCount;
    InvEntry* en = 0;
    InvEntry* b = 0;
    if (count) { b = arInvInterface.StackEntries_data; en = b + count; }
    EntryIter e = { en };
    EntryIter it = { b };
    for (; it != e; ++it)
    {
        if (arInvInterface.bEntriesInvalid)
            break;
        if (!InventoryUserUIInterface_lambda_6a92c181_operator_call(&ctx, it.p))
            break;
    }
}
}   // namespace ns_InventoryUserUIUtils_TheBestFunctor_UpdateItems

// @f4 0x140af15e0
namespace ns_InventoryUserUIUtils_GetDamageTypePosition_ActorValueInfo {
struct TableEntry {
    uint64_t key;
    uint64_t pad;
    int32_t value;
    int32_t pad2;
};

extern TableEntry Resistances[];

int InventoryUserUIUtils_GetDamageTypePosition_ActorValueInfo(uint64_t key)
{
    int result = -1;
    for (TableEntry* p = Resistances; p != Resistances + 9; ++p) {
        if (key == p->key) {
            result = p->value;
            break;
        }
    }
    return result;
}
}   // namespace ns_InventoryUserUIUtils_GetDamageTypePosition_ActorValueInfo

// @f4 0x140af1610
namespace ns_InventoryUserUIUtils_GetDamageTypePosition_BGSDamageType {
class ActorValueInfo;

class BGSDamageType {
private:
    char baseForm[0x20];

public:
    const ActorValueInfo* GetResistanceActorValue() const { return resistanceActorValue; }

private:
    const ActorValueInfo* resistanceActorValue;
};

namespace InventoryUserUIUtils {
struct ResistancePositionMap {
    const ActorValueInfo* actorValue;
    const void* displayData;
    unsigned int position;
};
} // namespace InventoryUserUIUtils

extern "C" const InventoryUserUIUtils::ResistancePositionMap Resistances[9];

namespace InventoryUserUIUtils {
// src: PC_PDB_2019 0x140af1610
unsigned int GetDamageTypePosition(const BGSDamageType* damageType) {
    const ActorValueInfo* resistance = damageType ? damageType->GetResistanceActorValue() : nullptr;
    if (resistance) {
        unsigned int position = static_cast<unsigned int>(-1);
        for (const ResistancePositionMap& entry : Resistances) {
            if (resistance == entry.actorValue) {
                position = entry.position;
                break;
            }
        }
        return position;
    }
    return static_cast<unsigned int>(-1);
}
} // namespace InventoryUserUIUtils
}   // namespace ns_InventoryUserUIUtils_GetDamageTypePosition_BGSDamageType

// @f4 0x140af1660
namespace ns_InventoryUserUIUtils_GetNumDamagePositions {
// Returns the fixed value 0x6; what the value means is not known yet.
int InventoryUserUIUtils_GetNumDamagePositions()
{
    return 0x6;
}
}   // namespace ns_InventoryUserUIUtils_GetNumDamagePositions

// @f4 0x140af1670
namespace ns_InventoryUserUIInterface_lambda_246f385a_ctor {
void* InventoryUserUIInterface_lambda_246f385a_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_InventoryUserUIInterface_lambda_246f385a_ctor

// @f4 0x140af1680
namespace ns_InventoryUserUIInterface_lambda_246f385a_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int InventoryUserUIInterface_lambda_246f385a_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_246f385a_operator_call

// @f4 0x140af16b0
namespace ns_InventoryUserUIInterface_lambda_b2c7cb96_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int InventoryUserUIInterface_lambda_b2c7cb96_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_b2c7cb96_operator_call

// @f4 0x140af1700
namespace ns_InitResistanceActorValuePointers {
extern uint64_t Resistances;
extern uint64_t Resistances_1_pResistance;
extern uint64_t Resistances_2_pResistance;
extern uint64_t Resistances_3_pResistance;
extern uint64_t Resistances_4_pResistance;
extern uint64_t Resistances_5_pResistance;
extern uint64_t Resistances_6_pResistance;
extern uint64_t Resistances_7_pResistance;
extern uint64_t Resistances_8_pResistance;
uint64_t BSTSingletonImplicit_ActorValue_QInstance();

void InitResistanceActorValuePointers(void)

{

  int64_t value1;

  value1 = BSTSingletonImplicit_ActorValue_QInstance();

  Resistances = *(uint64_t *)(value1 + 0xa8);

  value1 = BSTSingletonImplicit_ActorValue_QInstance();

  Resistances_1_pResistance = *(uint64_t *)(value1 + 0x2e8);

  value1 = BSTSingletonImplicit_ActorValue_QInstance();

  Resistances_2_pResistance = *(uint64_t *)(value1 + 0x2f8);

  value1 = BSTSingletonImplicit_ActorValue_QInstance();

  Resistances_3_pResistance = *(uint64_t *)(value1 + 0x318);

  value1 = BSTSingletonImplicit_ActorValue_QInstance();

  Resistances_4_pResistance = *(uint64_t *)(value1 + 0x300);

  value1 = BSTSingletonImplicit_ActorValue_QInstance();

  Resistances_5_pResistance = *(uint64_t *)(value1 + 0x308);

  value1 = BSTSingletonImplicit_ActorValue_QInstance();

  Resistances_6_pResistance = *(uint64_t *)(value1 + 0x2e0);

  value1 = BSTSingletonImplicit_ActorValue_QInstance();

  Resistances_7_pResistance = *(uint64_t *)(value1 + 0x2f0);

  value1 = BSTSingletonImplicit_ActorValue_QInstance();

  Resistances_8_pResistance = *(uint64_t *)(value1 + 0x188);

  return;

}
}   // namespace ns_InitResistanceActorValuePointers

// @f4 0x140af1aa0
namespace ns_InventoryUserUIInterface_lambda_e5254c7a_operator_call {
class TESForm {
public:
    uint8_t unk00[0x1a];
    uint8_t formType;
};

class TESObjectREFR;

struct ActivateContext {
    TESForm** form;
    bool* blocked;
    uint32_t* count;
};

struct ActivateEvent {
    uint8_t unk00[0x18];
    void* handle;
};

extern void* pPlayer_2;
TESForm* ExtraDataList_GetOwner(void* handle);
TESForm* TESObjectREFR_GetOwner(TESForm* form);
bool PlayerCharacter_IsFriendAnOwner(void* player, TESForm* target, uint32_t count);

// Resolves the activation target and records whether the player may activate it; returns 1 to keep notifying.
inline TESForm* AsReference(TESForm* form) {
    return form->formType == 0x41 ? form : 0;
}

uint32_t InventoryUserUIInterface_lambda_e5254c7a_operator_call(ActivateContext* context, ActivateEvent* event) {
    TESForm* target = ExtraDataList_GetOwner(event->handle);
    if (!target) {
        target = *context->form;
        if (!AsReference(target)) {
            target = TESObjectREFR_GetOwner(target);
        }
    }
    *context->blocked = !PlayerCharacter_IsFriendAnOwner(pPlayer_2, target, *context->count);
    return *context->blocked == false;
}
}   // namespace ns_InventoryUserUIInterface_lambda_e5254c7a_operator_call

// @f4 0x140af1b30
namespace ns_InventoryUserUIInterface_lambda_900fde0c_operator_call {
// The block of a BSTSmallArray: elements stored inline, else on the heap.
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;
    uint32_t reserved;
    union
    {
        void* heap;
        char local[N];
    };
};

struct IntArray : public BSTSmallArrayHeapAllocator<0x10>
{
    BSTArrayBase base;

    uint32_t* Buffer() { return (capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap; }
};

struct IntArrayOwner
{
    IntArray* array;

    int InventoryUserUIInterface_lambda_900fde0c_operator_call(uint32_t unused, uint32_t value);
};

int IntArrayOwner::InventoryUserUIInterface_lambda_900fde0c_operator_call(uint32_t unused, uint32_t value)
{
    IntArray* a = array;
    uint32_t capacity = a->GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(a);
    uint32_t index = a->base.AddUninitialized(functor, capacity, sizeof(uint32_t));
    if (index != 0xffffffff) {
        uint32_t* slot = &a->Buffer()[index];
        if (slot)
            *slot = value;
    }
    return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_900fde0c_operator_call

// @f4 0x140af1be0
namespace ns_InventoryUserUIInterface_lambda_b2a4f8bf_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;  // the target

void BGSInventoryInterface_SetQuickkeyIndex(void* target, void* first, void* second, uint8_t value);  // the call

// src: reasoned name. A functor holding the first argument and a pointer to the byte passed on.
struct CallFunctorBE0 {
    void* first;            // 00
    const uint8_t* value;   // 08
};

// src: reasoned name (one instance of a functor template). Calls 0x1401a3e50 on the global target with the stored
// first argument, the item and the byte; asks to continue.
uint32_t InventoryUserUIInterface_lambda_b2a4f8bf_operator_call(CallFunctorBE0* functor, void* unused, void* item)
{
    BGSInventoryInterface_SetQuickkeyIndex(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, functor->first, item, *functor->value);
    return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_b2a4f8bf_operator_call

// @f4 0x140af1c10
namespace ns_InventoryUserUIInterface_lambda_e104b686_operator_call {
class PairCheckValue;

// src: reasoned name. An object with two pointers that must both be set.
struct PairCheckObject {
    void* first;   // 00
    void* second;  // 08
};

PairCheckValue* BGSInventoryItem_GetStackAt(PairCheckObject* object, uint32_t which);  // the value for the object
bool InventoryUserUIUtils_IsValidItem_Stack(PairCheckObject* object, PairCheckValue* value);    // the test

// src: reasoned name (one instance of a test template; the first parameter is the unused owner). True when both
// pointers are set and the object passes 0x140aed570 with its value for the index.
bool InventoryUserUIInterface_lambda_e104b686_operator_call(void* owner, PairCheckObject* object, uint32_t which)
{
    if (object->first && object->second && InventoryUserUIUtils_IsValidItem_Stack(object, BGSInventoryItem_GetStackAt(object, which))) {
        return true;
    }
    return false;
}
}   // namespace ns_InventoryUserUIInterface_lambda_e104b686_operator_call

// @f4 0x140af1c60
namespace ns_InventoryUserUIInterface_lambda_e104b686_helper_func_cdecl {
class PairCheckValue;

// src: reasoned name. An object with two pointers that must both be set.
struct PairCheckObject {
    void* first;   // 00
    void* second;  // 08
};

PairCheckValue* BGSInventoryItem_GetStackAt(PairCheckObject* object);                 // the value for the object
bool InventoryUserUIUtils_IsValidItem_Stack(PairCheckObject* object, PairCheckValue* value);    // the test

// src: reasoned name (one instance of a test template). True when both pointers are set and the object passes
// 0x140aed570 with its value.
bool InventoryUserUIInterface_lambda_e104b686_helper_func_cdecl(PairCheckObject* object)
{
    if (object->first && object->second && InventoryUserUIUtils_IsValidItem_Stack(object, BGSInventoryItem_GetStackAt(object))) {
        return true;
    }
    return false;
}
}   // namespace ns_InventoryUserUIInterface_lambda_e104b686_helper_func_cdecl

// @f4 0x140af1cd0
namespace ns_InventoryUserUIInterface_lambda_1a0c8668_operator_call {
class FilterSet;
class FilterArg;

// src: reasoned name. An item whose key at +0x18 is tested.
struct FilteredItem {
    char unk00[0x18];
    void* key;  // 18
};

bool InventoryUserUIUtils_FindDroppedItemReference_ExtraDataList(FilterSet* set, void* key, FilterArg* arg);  // whether the set holds the key

// src: reasoned name. A visitor that goes on while its set does not hold the items' keys.
struct NotInSetVisitor {
    uint32_t InventoryUserUIInterface_lambda_1a0c8668_operator_call(const FilteredItem* item);

    FilterSet* set;  // 00
    FilterArg* arg;  // 08
};

// Asks for the next item while the set does not hold this item's key (1), stops otherwise (0).
uint32_t NotInSetVisitor::InventoryUserUIInterface_lambda_1a0c8668_operator_call(const FilteredItem* item)
{
    return !InventoryUserUIUtils_FindDroppedItemReference_ExtraDataList(set, item->key, arg);
}
}   // namespace ns_InventoryUserUIInterface_lambda_1a0c8668_operator_call

// @f4 0x140af1d00
namespace ns_InventoryUserUIInterface_lambda_05892305_operator_call {
class PairCheckValue;

// src: reasoned name. An object with two pointers that must both be set.
struct PairCheckObject {
    void* first;   // 00
    void* second;  // 08
};

PairCheckValue* BGSInventoryItem_GetStackAt(PairCheckObject* object, uint32_t which);  // the value for the object
bool InventoryUserUIUtils_IsValidItem_Stack(PairCheckObject* object, PairCheckValue* value);    // the test

// src: reasoned name (one instance of a test template; the first parameter is the unused owner). True when both
// pointers are set and the object passes 0x140aed570 with its value for the index.
bool InventoryUserUIInterface_lambda_05892305_operator_call(void* owner, PairCheckObject* object, uint32_t which)
{
    if (object->first && object->second && InventoryUserUIUtils_IsValidItem_Stack(object, BGSInventoryItem_GetStackAt(object, which))) {
        return true;
    }
    return false;
}
}   // namespace ns_InventoryUserUIInterface_lambda_05892305_operator_call

// @f4 0x140af1d50
namespace ns_InventoryUserUIInterface_lambda_05892305_helper_func_cdecl {
class CheckedValue;

CheckedValue* BGSInventoryItem_GetStackAt(void* pair);  // the value the pair stands for

// src: reasoned name. A pair of required pointers checked against a value.
class CheckedPair {
public:
    bool InventoryUserUIUtils_IsValidItem_Stack(CheckedValue* value);  // whether the pair accepts the value
    bool InventoryUserUIInterface_lambda_05892305_helper_func_cdecl();

    void* first;   // 00
    void* second;  // 08
};

// Whether both pointers are set and the pair accepts its own value.
bool CheckedPair::InventoryUserUIInterface_lambda_05892305_helper_func_cdecl()
{
    return first && second && InventoryUserUIUtils_IsValidItem_Stack(BGSInventoryItem_GetStackAt(this));
}
}   // namespace ns_InventoryUserUIInterface_lambda_05892305_helper_func_cdecl

// @f4 0x140af1da0
namespace ns_GetComparisonItems {
struct Form;
struct FormMatch;
struct InventoryEntries;
struct FormIndex;
struct MatchAllocator;

struct FormMatches
{
    void* heap;
    FormMatch* entries;
    uint32_t capacity;
    uint32_t growBy;
    uint32_t count;
};

struct FormMatchVisitor
{
    Form* const& form;
    FormMatches* matches;
};

struct IndexedFormVisitor
{
    MatchAllocator* allocator;
    FormMatchVisitor* visitor;
};

struct InventoryReadLock;
void BSReadWriteLock_LockForRead(InventoryReadLock* lock);
void BSReadWriteLock_UnlockRead(InventoryReadLock* lock);

struct InventoryReadScope
{
    InventoryReadLock* lock;

    void Enter(InventoryReadLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
        {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct LoadedInventory
{
    InventoryEntries* Entries()
    {
        const size_t entriesOffset = 0x58;
        return reinterpret_cast<InventoryEntries*>(reinterpret_cast<uint8_t*>(this) + entriesOffset);
    }

    InventoryReadLock* Lock()
    {
        const size_t lockOffset = 0x78;
        return reinterpret_cast<InventoryReadLock*>(reinterpret_cast<uint8_t*>(this) + lockOffset);
    }
};

struct InventoryState
{
    LoadedInventory* LoadedEntries() const
    {
        const size_t inventoryOffset = 0xf8;
        const uint8_t* fields = reinterpret_cast<const uint8_t*>(this);
        return *reinterpret_cast<LoadedInventory* const*>(fields + inventoryOffset);
    }
};

extern InventoryState* pPlayer_2;
void BSScrapArrayAllocator_Deallocate(FormMatches* matches);
FormIndex* TESObjectREFR_HasContainer(InventoryState* state);
MatchAllocator* BGSInventoryItem_GetScratchItem();
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0c8daead(InventoryEntries* entries, FormMatchVisitor* visitor);
void TESContainer_ForEachContainerObject_lambda_5ea149dd(FormIndex* index, IndexedFormVisitor* visitor);

void GetComparisonItems(Form* form, FormMatches& matches)
{
    if (!form)
    {
        return;
    }

    if (matches.entries)
    {
        BSScrapArrayAllocator_Deallocate(&matches);
        matches.count = 0;
    }

    FormMatchVisitor visitor = { form, &matches };
    InventoryState* state = pPlayer_2;
    LoadedInventory* inventory = state->LoadedEntries();
    if (inventory)
    {
        InventoryReadScope lock;
        lock.Enter(inventory->Lock());
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0c8daead(inventory->Entries(), &visitor);
        lock.Leave();
    }
    else
    {
        FormIndex* index = TESObjectREFR_HasContainer(state);
        if (index)
        {
            IndexedFormVisitor indexedVisitor = { BGSInventoryItem_GetScratchItem(), &visitor };
            TESContainer_ForEachContainerObject_lambda_5ea149dd(index, &indexedVisitor);
        }
    }
}
}   // namespace ns_GetComparisonItems

// @f4 0x140af1e90
namespace ns_InventoryUserUIInterface_lambda_0c8daead_operator_call {
uint64_t BGSInventoryItem_IsEquipped_uint(uint64_t, uint32_t, uint64_t, uint64_t);
uint64_t BGSInventoryItem_GetEquippedStackID(uint64_t);
uint64_t BSTArray_Add_BGSInventoryItem_uint(uint64_t, uint64_t, uint32_t);

uint32_t InventoryUserUIInterface_lambda_0c8daead_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value3 + 0x1a);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value2 + 0x1a);
    if (value5 != static_cast<uint8_t>(static_cast<uint32_t>(value4))) {
        return 1;
    }
    const uint64_t callResult1 = BGSInventoryItem_IsEquipped_uint(arg2, 0, value3, value2);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return 1;
    }
    const uint64_t callResult2 = BGSInventoryItem_GetEquippedStackID(arg2);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    BSTArray_Add_BGSInventoryItem_uint(value8, arg2, static_cast<uint32_t>(callResult2));
    return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_0c8daead_operator_call

// @f4 0x140af1ef0
namespace ns_InventoryUserUIInterface_lambda_e1ea9bd4_operator_call {
// InventoryUserUIInterface_lambda_e1ea9bd4_operator_call: evaluates a value for the actor and an object: the item's base object when
// one is given and resolves, otherwise the actor's default (slot 87). Returns the default
// constant when there is no actor.

struct ValueObject;

class ValueActor
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual ValueObject* GetDefaultObject();
};

struct ValueItem
{
    unsigned char pad00[0x18];
    void* base;
};

extern float real_3f800000;

ValueObject* ExtraDataList_GetInstanceData(void* a_base);
float CombatFormulas_GetWeaponDisplayRateOfFire(ValueActor* a_actor, ValueObject* a_object);

struct ValueEvaluator
{
    float InventoryUserUIInterface_lambda_e1ea9bd4_operator_call(ValueActor** a_actor, ValueItem* a_item);
};

float ValueEvaluator::InventoryUserUIInterface_lambda_e1ea9bd4_operator_call(ValueActor** a_actor, ValueItem* a_item)
{
    ValueActor* actor = *a_actor;
    if (actor) {
        ValueObject* object = 0;
        if (a_item) {
            object = ExtraDataList_GetInstanceData(a_item->base);
        }
        if (!object) {
            object = actor->GetDefaultObject();
        }
        return CombatFormulas_GetWeaponDisplayRateOfFire(actor, object);
    }
    return real_3f800000;
}
}   // namespace ns_InventoryUserUIInterface_lambda_e1ea9bd4_operator_call

// @f4 0x140af1f50
namespace ns_InventoryUserUIInterface_lambda_e1ea9bd4_helper_func_cdecl {
// The default value.  src: reasoned name
extern "C" float real_3f800000;

// The object's vtable, with the entry this function uses.  src: reasoned name
struct VTable
{
    char pad000[0x2b8];
    void* (*m_pVf2b8)(void* aObj);   // 0x2b8
};

// The object.  src: reasoned name
struct Obj
{
    VTable* m_pVtable;   // 0x00
};

// The optional source.  src: reasoned name
struct Some
{
    char pad000[0x18];
    void* m_p18;   // 0x18
};

// The owner.  src: reasoned name
struct Self
{
    Obj* m_p0;   // 0x00
};

// Resolves the source.  src: reasoned name
extern "C" void* ExtraDataList_GetInstanceData(void* a1);

// Applies the value.  src: reasoned name
extern "C" float CombatFormulas_GetWeaponDisplayRateOfFire(void* a1, void* a2);

// Resolves the value and applies it.
// src: reasoned name
float InventoryUserUIInterface_lambda_e1ea9bd4_helper_func_cdecl(Self* self, Some* a2)
{
    Obj* p = self->m_p0;
    if (p != NULL)
    {
        void* r = NULL;
        if (a2 != NULL)
            r = ExtraDataList_GetInstanceData(a2->m_p18);
        if (r == NULL)
            r = p->m_pVtable->m_pVf2b8(p);

        return CombatFormulas_GetWeaponDisplayRateOfFire(p, r);
    }
    return real_3f800000;
}
}   // namespace ns_InventoryUserUIInterface_lambda_e1ea9bd4_helper_func_cdecl

// @f4 0x140af1fe0
namespace ns_InventoryUserUIInterface_lambda_6e506556_operator_call {
struct RefObj
{
    virtual ~RefObj() throw();
    long refCount;      // 0x8
};

struct Holder
{
    void* first;                // 0x0
    RefObj* obj;      // 0x8
};

struct Target;

void* BGSInventoryItem_GetInstanceData(Target** src, int arg) throw();
Holder* BGSObjectInstance_ctor_TESForm(Holder* out, void* a, void* b) throw();

struct Lambda
{
    Target*** src;    // 0x0
    uint32_t* index;            // 0x8

    Holder* InventoryUserUIInterface_lambda_6e506556_operator_call(Holder* out);
};

Holder* Lambda::InventoryUserUIInterface_lambda_6e506556_operator_call(Holder* out)
{
    Holder tmp;
    Target* t = **src;
    Holder* h = BGSObjectInstance_ctor_TESForm(&tmp, t, BGSInventoryItem_GetInstanceData(*src, *index));
    BGSObjectInstance_ctor_TESForm(out, h->first, h->obj);
    RefObj* o = tmp.obj;
    if (o && _InterlockedDecrement(&o->refCount) == 0)
        delete o;
    return out;
}
}   // namespace ns_InventoryUserUIInterface_lambda_6e506556_operator_call

// @f4 0x140af2080
namespace ns_InventoryUserUIInterface_lambda_8372f29c_operator_call {
// Scaleform-style value: object interface, type tag, payload.
struct GValue;

struct GObjectInterface
{
	void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(GValue* a_value, void* a_data);
};

struct GValue
{
	GObjectInterface* m_objectInterface;
	unsigned int m_type;
	unsigned int m_pad0C;
	union
	{
		double m_number;
		void* m_data;
	};

	bool IsManaged() const { return (m_type >> 6) & 1; }
};

struct FixedString
{
	const char* m_data;

	FixedString* BSFixedStringCS_ctor_char(const char* a_text);
	void BSFixedStringCS_dtor();
};


struct GameForm
{
	void* m_vtable;
	unsigned long long m_unk08;
	unsigned int m_unk10;
	unsigned short m_unk14;
	unsigned short m_unk16;
	unsigned short m_unk18;
	unsigned char m_formType;
};

const char* ActorValueInfo_QAbbreviation(GameForm* a_form);
void IUUIIUtils_AddItemCardInfoEntry(void* a_root, void* a_movie, FixedString* a_name, GValue* a_value, float a_a, float a_b, float a_c);

struct NumberSetter
{
	GValue* m_value;
	void* m_root;
	void* m_movie;

	int InventoryUserUIInterface_lambda_8372f29c_operator_call(GameForm* a_form, int a_number);
};

int NumberSetter::InventoryUserUIInterface_lambda_8372f29c_operator_call(GameForm* a_form, int a_number)
{
	if (a_form && a_form->m_formType == 0x62)
	{
		const char* name = ActorValueInfo_QAbbreviation(a_form);
		if (name && *name)
		{
			GValue* value = m_value;
			if (value->IsManaged())
			{
				value->m_objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value, value->m_data);
				value->m_objectInterface = 0;
			}
			value->m_type = 5;
			value->m_number = a_number;
			FixedString str;
			IUUIIUtils_AddItemCardInfoEntry(m_root, m_movie, str.BSFixedStringCS_ctor_char(ActorValueInfo_QAbbreviation(a_form)), m_value, 0.0f, FLT_MAX, FLT_MAX);
			str.BSFixedStringCS_dtor();
		}
	}
	return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_8372f29c_operator_call

// @f4 0x140af2190
namespace ns_InventoryUserUIInterface_lambda_e5574e48_operator_call {
namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

class EffectItem;

template <class T, class A>
T* begin(BSTArray<T, A>& arArray)
{
    return arArray.size == 0 ? 0 : (T*)arArray.data;
}

template <class T, class A>
T* end(BSTArray<T, A>& arArray)
{
    return arArray.size == 0 ? 0 : (T*)arArray.data + arArray.size;
}

class EnchantmentItem
{
public:
    unsigned char unk00[0x98];
    BSTArray<EffectItem*, BSTArrayHeapAllocator> listOfEffects;  // 0x98
};

// The per-effect visitor; it carries the outer visitor's captures.
struct EffectVisitor
{
    BSContainer::ForEachResult InventoryUserUIInterface_lambda_f530f1fc_operator_call(EffectItem* apEffect) const;

    void* pCapture0;  // 0x00
    void* pCapture1;  // 0x08
    void* pCapture2;  // 0x10
};

// Visits every effect of an enchantment with EffectVisitor.
struct EnchantmentVisitor
{
    BSContainer::ForEachResult InventoryUserUIInterface_lambda_e5574e48_operator_call(EnchantmentItem* apEnch) const;

    void* pCapture0;  // 0x00
    void* pCapture1;  // 0x08
    void* pCapture2;  // 0x10
};

// src: PC_PDB_2019 0x140af2190
BSContainer::ForEachResult EnchantmentVisitor::InventoryUserUIInterface_lambda_e5574e48_operator_call(EnchantmentItem* apEnch) const
{
    if (apEnch)
    {
        const EffectVisitor visitor = { pCapture0, pCapture1, pCapture2 };
        for (EffectItem* pEffect : apEnch->listOfEffects)
        {
            if (visitor.InventoryUserUIInterface_lambda_f530f1fc_operator_call(pEffect) != BSContainer::FER_CONTINUE)
                break;
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_InventoryUserUIInterface_lambda_e5574e48_operator_call

// @f4 0x140af2240
namespace ns_InventoryUserUIInterface_lambda_ca715b8d_operator_call {
// src: PC_PDB_2019 0x140af2240

struct ObjectInterface;

union ValuePayload
{
    void* object;
    uint32_t number;
    bool flag;
    uint64_t reserved[2];
};

struct Value
{
    Value() {}
    Value(void* value) { payload.object = value; interface = 0; flags = 6; }
    Value(uint32_t value) { interface = 0; flags = 4; payload.number = value; }
    Value(bool value) { payload.flag = value; interface = 0; flags = 2; }

    ObjectInterface* interface;
    uint32_t flags;
    uint32_t unk0c;
    ValuePayload payload;
};

struct Wrapper
{
    ObjectInterface* interface;
    uint32_t unk08;
    uint32_t unk0c;
    void* object;
};

struct Context
{
    Wrapper* source;
    Wrapper* target;
};

struct SubObject
{
    virtual void unk00() {}
    virtual void unk08() {}
    virtual void unk10() {}
    virtual void unk18() {}
    virtual void unk20() {}
    virtual void unk28() {}
    virtual void unk30() {}
    virtual void unk38() {}
    virtual void* unk40() { return 0; }
};

struct BoundObject
{
    uint8_t unk00[0x1a];
    uint8_t kind;
    uint8_t unk1b[0x4d];
    SubObject sub;
};

struct FavoriteManager;

extern FavoriteManager* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

void Scaleform_GFx_Movie_CreateObject(ObjectInterface* iface, Value* out, uint32_t a3, uint32_t a4, uint32_t a5);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface* iface, void* object, const char* name, const Value& value, bool flag);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface* iface, Value* value, void* object);
bool FavoritesManager_IsComponentFavorite(FavoriteManager* manager, const BoundObject* object);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(ObjectInterface* iface, void* object, const Value& value);

static inline bool IsObjectType(const Value& value)
{
    return (value.flags & 0x8f) == 0xa;
}

static inline void ReleaseValue(Value& value)
{
    if ((uint8_t)(value.flags >> 6) & 1)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.interface, &value, value.payload.object);
}

int InventoryUserUIInterface_lambda_ca715b8d_operator_call(Context* context, BoundObject* bound, uint32_t count)
{
    BoundObject* object = (bound != 0 && bound->kind == 8) ? bound : 0;

    Value value;
    value.interface = 0;
    value.flags = 0;
    Scaleform_GFx_Movie_CreateObject(context->source->interface, &value, 0, 0, 0);

    {
        Value text(object->sub.unk40());
        Scaleform_GFx_Value_ObjectInterface_SetMember(value.interface, value.payload.object, "text", text, IsObjectType(value));
        ReleaseValue(text);
    }
    {
        Value number(count);
        Scaleform_GFx_Value_ObjectInterface_SetMember(value.interface, value.payload.object, "count", number, IsObjectType(value));
        ReleaseValue(number);
    }
    {
        Value tagged(FavoritesManager_IsComponentFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager, object));
        Scaleform_GFx_Value_ObjectInterface_SetMember(value.interface, value.payload.object, "taggedForSearch", tagged, IsObjectType(value));
        ReleaseValue(tagged);
    }

    Scaleform_GFx_Value_ObjectInterface_PushBack(context->target->interface, context->target->object, value);
    ReleaseValue(value);
    return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_ca715b8d_operator_call

// @f4 0x140af2430
namespace ns_InventoryUserUIInterface_lambda_594ce6ab_operator_call {
struct FixedString
{
    const char* data;
};

struct BStringT
{
    char* data;
    uint16_t length;
    uint16_t unk0a;
    uint32_t unk0c;
};

union PropertyData
{
    uint64_t integer;
    double floating;
    void* pointer;
    uint8_t byte;
    struct PropertyDataPair { uint64_t low; uint64_t high; } pair;
};

struct PropertyValue
{
    void* unk00;
    uint32_t type;
    uint32_t unk0c;
    PropertyData data;
};

struct Source
{
    void* unk00;
    uint32_t flags;
    uint32_t unk0c;
    void* unk10;
};

struct Context
{
    uint8_t* flag;
    Source* source08;
    Source* source10;
    void** item18;
    Source* source20;
};

struct TESCondition
{
    uint8_t unk00;
};

struct EffectSetting
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint32_t flags;
    uint64_t unk74;
    uint64_t unk7c;
    uint64_t unk84;
    uint64_t unk8c;
    uint64_t unk94;
    uint64_t unk9c;
    uint64_t unka4;
    uint64_t unkac;
    uint64_t unkb4;
    uint64_t unkbc;
    uint64_t unkc4;
    uint32_t unkD0;
    uint32_t unkD4;
    void* actorValue;
};

struct EffectItem
{
    void* unk00;
    void* unk08;
    EffectSetting* setting;
    void* unk18;
    TESCondition condition;
};

struct ActorValue
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    void* unkD0;
};

extern void* pPlayer_2;
extern char str_empty[];
extern uint32_t BSFixedStringCS_QEmptyString_local_static_guard;
extern FixedString BSFixedStringCS_QEmptyString_empty;
extern uint8_t atexit_BSFixedStringCS_QEmptyString_empty;
extern FixedString PipboyInventoryData_ScaleWithDurationKeySC;
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

bool TESCondition_IsTrue_TESObjectREFR(const TESCondition* condition, void* a, void* b);
bool EffectSetting_CheckConditions(EffectSetting* setting, void* a, void* b);
void Scaleform_GFx_Movie_CreateObject(void* obj, Source* source, int a, int b, int c);
void nsStatsMenuUtils_GetEffectDisplayInfo(void* item, EffectItem* effect, float& value, float& duration);
FixedString* BSFixedStringCS_ctor(FixedString* str);
void PipboyInventoryData_GetAbbrev(const EffectItem* effect, BStringT& out);
FixedString* BSFixedStringCS_ctor_char(FixedString* str, const char* text);
void BSFixedStringCS_operator_assign_2(FixedString* dest, const FixedString* src);
void BSFixedStringCS_dtor(FixedString* str);
ActorValue* BSTSingletonImplicit_ActorValue_QInstance();
void** BSFixedStringCS_QEmptyString();
void EffectItem_GetDescription(EffectItem* effect, BStringT& out, const char* a, const char* b, float value, float duration);
uint64_t BSFixedStringCS_QString(FixedString* str);
const char* BSFixedString_QString(const FixedString* str);
void Scaleform_GFx_Value_ObjectInterface_SetMember(void* obj, void* data, const char* key, PropertyValue* value, bool flag);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* ptr, PropertyValue* value, uint64_t data);
void atexit_atonexit(void* callback);
void Scaleform_GFx_Value_ObjectInterface_PushBack(void* obj, void* data, Source* source);
void MemoryManager_UpdateInitState(uint64_t* allocator, int* state);
void MemoryManager_Deallocate(uint64_t* allocator, void* ptr, int freeFlag);

static inline void ClearBString(BStringT& str)
{
    str.data = 0;
    str.length = 0;
    str.unk0a = 0;
}

static inline void ReplaceString(FixedString* dest, const char* text)
{
    FixedString storage;
    FixedString* temp = BSFixedStringCS_ctor_char(&storage, text);
    BSFixedStringCS_operator_assign_2(dest, temp);
    BSFixedStringCS_dtor(&storage);
}

static inline void EmitProperty(Source* source, PropertyValue* value, const char* key)
{
    Scaleform_GFx_Value_ObjectInterface_SetMember(source->unk00, source->unk10, key, value, (source->flags & 0x8f) == 0xa);
    const uint8_t propertyFlags = static_cast<uint8_t>(value->type >> 6);
    if ((propertyFlags & 1) != 0)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value->unk00, value, value->data.integer);
}

static inline void ReleaseBString(BStringT& str)
{
    char* data = str.data;
    if (data != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, 0);
        str.data = 0;
    }
}

int InventoryUserUIInterface_lambda_594ce6ab_operator_call(Context* context, EffectItem* effect)
{
    if ((static_cast<uint8_t>(effect->setting->flags >> 15) & 1) != 0)
        return true;

    if (*context->flag == 0)
    {
        if (!TESCondition_IsTrue_TESObjectREFR(&effect->condition, pPlayer_2, pPlayer_2))
            return true;
        if (!EffectSetting_CheckConditions(effect->setting, pPlayer_2, pPlayer_2))
            return true;
    }

    Scaleform_GFx_Movie_CreateObject(context->source08->unk00, context->source10, 0, 0, 0);

    float value = 0.0f;
    float duration = 0.0f;
    nsStatsMenuUtils_GetEffectDisplayInfo(*context->item18, effect, value, duration);

    FixedString name;
    BSFixedStringCS_ctor(&name);

    BStringT abbrev;
    ClearBString(abbrev);

    BStringT display;
    ClearBString(display);


    bool showAsPercent;
    bool isSpecial = true;
    bool percentFlag = false;

    if (effect->setting->unkD0 == 0 &&
        duration > 0.0f &&
        (static_cast<uint8_t>(effect->setting->flags >> 1) & 1) == 0)
        showAsPercent = isSpecial;
    else
        showAsPercent = false;

    PipboyInventoryData_GetAbbrev(effect, abbrev);
    const char* fallback = str_empty;
    if (abbrev.length != 0)
        ReplaceString(&name, abbrev.data != 0 ? abbrev.data : fallback);

    if (effect->setting->unkD0 == 0x1f)
    {
        isSpecial = false;
        percentFlag = true;
        showAsPercent = false;
    }
    else
    {
        void* actorValue = effect->setting->actorValue;
        ActorValue* instance = BSTSingletonImplicit_ActorValue_QInstance();
        if (instance->unkD0 == actorValue)
        {
            percentFlag = true;
        }
        else
        {
            void** holder = BSFixedStringCS_QEmptyString();
            if (name.data == *holder)
            {
                EffectItem_GetDescription(effect, display, fallback, fallback, value, duration);
                if (display.data != 0)
                {
                    const char first = display.data[0];
                    if ((unsigned char)first == '$' || first == '%')
                    {
                        percentFlag = first == '%';
                        ReplaceString(&name, display.data + 1);
                    }
                }
            }
        }
    }

    if ((BSFixedStringCS_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedStringCS_QEmptyString_local_static_guard |= 1;
        BSFixedStringCS_ctor_char(&BSFixedStringCS_QEmptyString_empty, fallback);
        atexit_atonexit(&atexit_BSFixedStringCS_QEmptyString_empty);
    }

    if (name.data != BSFixedStringCS_QEmptyString_empty.data)
    {
        PropertyValue prop;

        const uint64_t nameId = BSFixedStringCS_QString(&name);
        prop.unk00 = 0;
        prop.type = 6;
        prop.data.integer = nameId;
        EmitProperty(context->source10, &prop, "text");

        prop.unk00 = 0;
        prop.type = 5;
        prop.data.floating = (double)value;
        EmitProperty(context->source10, &prop, "value");

        if (isSpecial)
        {
            prop.unk00 = 0;
            prop.type = 5;
            prop.data.floating = (double)duration;
            EmitProperty(context->source10, &prop, "duration");

            prop.unk00 = 0;
            prop.type = 2;
            prop.data.byte = showAsPercent;
            const char* key = BSFixedString_QString(&PipboyInventoryData_ScaleWithDurationKeySC);
            EmitProperty(context->source10, &prop, key);
        }

        prop.unk00 = 0;
        prop.type = 2;
        prop.data.byte = percentFlag;
        EmitProperty(context->source10, &prop, "showAsPercent");

        Scaleform_GFx_Value_ObjectInterface_PushBack(context->source20->unk00, context->source20->unk10, context->source10);
    }
    else
    {
        uint32_t length;
        if (display.length == 0xffff)
        {
            length = (uint32_t)strlen(display.data);
        }
        else
            length = display.length;

        if (length != 0)
        {
            if (display.data != 0)
                fallback = display.data;

            PropertyValue prop;

            prop.unk00 = 0;
            prop.type = 6;
            prop.data.pointer = (void*)fallback;
            EmitProperty(context->source10, &prop, "text");

            prop.unk00 = 0;
            prop.type = 2;
            prop.data.byte = 1;
            EmitProperty(context->source10, &prop, "showAsDescription");

            Scaleform_GFx_Value_ObjectInterface_PushBack(context->source20->unk00, context->source20->unk10, context->source10);
        }
    }

    ReleaseBString(display);
    ReleaseBString(abbrev);
    BSFixedStringCS_dtor(&name);
    return true;
}
}   // namespace ns_InventoryUserUIInterface_lambda_594ce6ab_operator_call

// @f4 0x140af29e0
namespace ns_InventoryUserUIInterface_lambda_396d5779_operator_call {
struct Entry;

struct EntryArray {
    Entry** data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
};

struct EntryArrayRef {
    EntryArray* array;
};

uint32_t InventoryUserUIInterface_lambda_396d5779_operator_call(EntryArrayRef* ref, Entry* entry)
{
    EntryArray* array = ref->array;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(array));
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry*));
    if (index != 0xFFFFFFFF) {
        Entry** slot = &array->data[index];
        if (slot)
            *slot = entry;
    }
    return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_396d5779_operator_call

// @f4 0x140af2a80
namespace ns_InventoryUserUIInterface_lambda_f530f1fc_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
    uint8_t pad18[0x8];
    unsigned char m20;
};

struct Object2
{
    uint8_t pad0[0x70];
    unsigned int m70;
    uint8_t pad74[0x64];
    void* md8;
};

struct Object3
{
    unsigned char m0;
};

struct Object4
{
    Object5* m0;
    void* m8;
    void* m10;
};

struct Object5
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
};

extern "C" {
extern float real_7f7fffff;
extern void* pPlayer_2;
float EffectItem_GetMagnitude(Object*);
unsigned char EffectSetting_CheckConditions(void*, void*, void*);
Object3* ActorValueInfo_QAbbreviation(void*);
unsigned char TESCondition_IsTrue_TESObjectREFR(void*, void*, void*);
void* IUUIIUtils_AddItemCardInfoEntry(void*, void*, void*, void*, float, float, float);
void* BSFixedStringCS_ctor_char(void*, Object3*);
void* BSFixedStringCS_dtor(void*);
void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);
}

int InventoryUserUIInterface_lambda_f530f1fc_operator_call(Object4* apArg1, Object* apArg2)
{
    unsigned int tmp;
    void* value19 = apArg2;
    if (apArg2->m10 != 0)
    {
        void* value18 = apArg2;
        if ((((uint8_t)(apArg2->m10->m70 >> 15) & 1)) == 0)
        {
            unsigned char result = TESCondition_IsTrue_TESObjectREFR(&apArg2->m20, pPlayer_2, pPlayer_2);
            void* value17 = apArg2;
            if (result != 0)
            {
                unsigned char result2 = EffectSetting_CheckConditions(apArg2->m10, pPlayer_2, pPlayer_2);
                void* value16 = apArg2;
                if (result2 != 0)
                {
                    void* value3 = apArg2->m10;
                    if (apArg2->m10 != 0)
                    {
                        value3 = apArg2->m10->md8;
                    }
                    float magnitude = EffectItem_GetMagnitude(apArg2);
                    void* value15 = apArg2;
                    if (value3 != 0)
                    {
                        void* value14 = apArg2;
                        if (magnitude > 0.0f)
                        {
                            Object3* result4 = (Object3*)ActorValueInfo_QAbbreviation(value3);
                            void* value13 = apArg2;
                            if (result4 != 0 && result4->m0 != 0)
                            {
                                Object5* value8 = apArg1->m0;
                                if ((((uint8_t)(apArg1->m0->m8 >> 6) & 1)) != 0)
                                {
                                    Object5* value6 = apArg1->m0;
                                    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(apArg1->m0->m0, apArg1->m0, apArg1->m0->m10);
                                    value6->m0 = 0;
                                    value8 = value6;
                                }
                                value8->m8 = 5;
                                (*(double*)&value8->m10) = (double)magnitude;
                                Object3* result6 = (Object3*)ActorValueInfo_QAbbreviation(value3);
                                void* result7 = BSFixedStringCS_ctor_char(&tmp, result6);
                                IUUIIUtils_AddItemCardInfoEntry(apArg1->m8, apArg1->m10, result7, apArg1->m0, 0.0f, real_7f7fffff, real_7f7fffff);
                                BSFixedStringCS_dtor(&tmp);
                                value13 = value8;
                            }
                            value14 = value13;
                        }
                        value15 = value14;
                    }
                    value16 = value15;
                }
                value17 = value16;
            }
            value18 = value17;
        }
        value19 = value18;
    }
    return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_f530f1fc_operator_call

// @f4 0x140af2c00
namespace ns_InventoryUserUIInterface_lambda_232f0e82_operator_call {
struct Type
{
    uint8_t unk00[0x1A];
    uint8_t formType; // 0x1A
};

struct Item
{
    uint32_t BGSInventoryItem_GetEquippedStackID();
    void*    BGSInventoryItem_GetStackAt(uint32_t index);
    void     PipboyInventoryUtils_FillDamageTypeInfo(void* entry, void* context);

    Type* type; // 0x00
};

struct Visitor
{
    uint32_t InventoryUserUIInterface_lambda_232f0e82_operator_call(Item* item);

    void* context; // 0x00
};

// Handles items of form type 0x2B; always asks to continue.
uint32_t Visitor::InventoryUserUIInterface_lambda_232f0e82_operator_call(Item* item)
{
    if (item->type->formType == 0x2B)
    {
        item->PipboyInventoryUtils_FillDamageTypeInfo(item->BGSInventoryItem_GetStackAt(item->BGSInventoryItem_GetEquippedStackID()), context);
    }
    return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_232f0e82_operator_call

// @f4 0x140af2c70
namespace ns_InventoryUserUIInterface_lambda_18b00a79_operator_call {
extern float real_3f800000;

struct Header {
    uint8_t unk00[0x1a];
    uint8_t kind;
};

struct Object {
    Header* header;
};

struct Object2 {
    uint8_t unk00[0x20];
};

struct Source {
    void* unk00;
    Object2* entries;
};

void* PipboyInventoryUtils_FillResistTypeInfo(void* first, void* second, void* third, float scale);
bool PipboyInventoryUtils_MatchesSlot(void* header, uint32_t index);
uint32_t BGSInventoryItem_GetEquippedStackID(void* object);
void* BGSInventoryItem_GetStackAt(void* object, uint32_t value);

int InventoryUserUIInterface_lambda_18b00a79_operator_call(Source* source, Object* object)
{
    if (object->header->kind != 0x1d)
        return 1;

    uint32_t value = BGSInventoryItem_GetEquippedStackID(object);
    void* result = BGSInventoryItem_GetStackAt(object, value);

    float scale = real_3f800000;
    PipboyInventoryUtils_FillResistTypeInfo(object, result, source->unk00, scale);

    for (uint32_t i = 0; i < 9; ++i) {
        if (PipboyInventoryUtils_MatchesSlot(object->header, i)) {
            PipboyInventoryUtils_FillResistTypeInfo(object, result, &source->entries[i], scale);
        }
    }

    return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_18b00a79_operator_call

// @f4 0x140af2d50
namespace ns_InventoryUserUIInterface_lambda_32713eb1_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
};

struct Object2
{
    uint8_t pad0[0x70];
    unsigned int m70;
    uint8_t pad74[0x5c];
    int md0;
};

struct Object3
{
    Object4* m0;
    Object5* m8;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    float m0;
};
void nsStatsMenuUtils_GetEffectDisplayInfo(void*, Object*, float*, float*);

int InventoryUserUIInterface_lambda_32713eb1_operator_call(Object3* apArg1, Object* apArg2)
{
    float duration;
    float magnitude;
    if ((((uint8_t)(apArg2->m10->m70 >> 15) & 1)) == 0 && apArg2->m10->md0 == 0x1f)
    {
        Object4* value3 = apArg1->m0;
        duration = 0.0f;
        magnitude = 0.0f;
        nsStatsMenuUtils_GetEffectDisplayInfo(value3->m0, apArg2, &duration, &magnitude);
        apArg1->m8->m0 = (duration * 0.01f) + apArg1->m8->m0;
    }
    return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_32713eb1_operator_call

// @f4 0x140af2f80
namespace ns_InventoryUserUIInterface_lambda_6a92c181_operator_call {
// src: PC_PDB_2019 0x140af2f80 (declaration types; members are read and written at byte offsets)

extern uint8_t str_bestInClass[];
bool Scaleform_GFx_Value_ObjectInterface_GetElement(uint8_t*, uint8_t*, uint32_t, uint8_t*);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(uint8_t*, uint8_t*, uint8_t*, uint8_t*, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(uint8_t*, uint8_t*, uint8_t*);

uint32_t InventoryUserUIInterface_lambda_6a92c181_operator_call(uint8_t* a0, uint64_t a1)
{
    uint64_t l48[4];
    uint64_t l28[4];
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint32_t t5;
    bool r6;
    uint64_t t7;
    uint64_t t8;
    uint64_t t9;
    uint64_t t10;
    uint64_t t11;
    uint32_t t12;
    bool r13;
    uint64_t t14;
    uint64_t t15;
    uint64_t t16;
    uint64_t t17;
    uint64_t t18;
    uint32_t t19;
    bool r20;
    uint64_t t21;
    uint64_t t22;
    uint64_t t23;
    uint64_t t24;
    uint64_t t25;
    uint32_t t26;
    bool r27;
    uint64_t t28;
    uint64_t t29;
    uint64_t t30;
    uint64_t t31;
    uint64_t t32;
    uint32_t t33;
    bool r34;
    uint32_t t35;
    uint64_t t36;
    uint64_t t37;
    t0 = *(uint64_t*)(a0);
    *(uint64_t*)((uint8_t*)l48) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)l48 + 0x8) = 0;
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x98) == a1)) {
        t1 = *(uint64_t*)(a0 + 0x8);
        t2 = *(uint64_t*)(a0 + 0x10);
        t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x10);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t1);
        t5 = *(uint32_t*)((uint8_t*)(uint8_t*)t2);
        r6 = Scaleform_GFx_Value_ObjectInterface_GetElement((uint8_t*)t4, (uint8_t*)t3, t5, ((uint8_t*)l48));
        v0 = (uint64_t)r6;
    } else {
        v0 = t0;
    }
    t7 = *(uint64_t*)(a0);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t7 + 0xa0) == a1)) {
        t8 = *(uint64_t*)(a0 + 0x8);
        t9 = *(uint64_t*)(a0 + 0x10);
        t10 = *(uint64_t*)((uint8_t*)(uint8_t*)t8 + 0x10);
        t11 = *(uint64_t*)((uint8_t*)(uint8_t*)t8);
        t12 = *(uint32_t*)((uint8_t*)(uint8_t*)t9);
        r13 = Scaleform_GFx_Value_ObjectInterface_GetElement((uint8_t*)t11, (uint8_t*)t10, t12, ((uint8_t*)l48));
        v1 = (uint64_t)r13;
    } else {
        v1 = t7;
    }
    t14 = *(uint64_t*)(a0);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t14 + 0xa8) == a1)) {
        t15 = *(uint64_t*)(a0 + 0x8);
        t16 = *(uint64_t*)(a0 + 0x10);
        t17 = *(uint64_t*)((uint8_t*)(uint8_t*)t15 + 0x10);
        t18 = *(uint64_t*)((uint8_t*)(uint8_t*)t15);
        t19 = *(uint32_t*)((uint8_t*)(uint8_t*)t16);
        r20 = Scaleform_GFx_Value_ObjectInterface_GetElement((uint8_t*)t18, (uint8_t*)t17, t19, ((uint8_t*)l48));
        v2 = (uint64_t)r20;
    } else {
        v2 = t14;
    }
    t21 = *(uint64_t*)(a0);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t21 + 0x1b0) == a1)) {
        t22 = *(uint64_t*)(a0 + 0x8);
        t23 = *(uint64_t*)(a0 + 0x10);
        t24 = *(uint64_t*)((uint8_t*)(uint8_t*)t22 + 0x10);
        t25 = *(uint64_t*)((uint8_t*)(uint8_t*)t22);
        t26 = *(uint32_t*)((uint8_t*)(uint8_t*)t23);
        r27 = Scaleform_GFx_Value_ObjectInterface_GetElement((uint8_t*)t25, (uint8_t*)t24, t26, ((uint8_t*)l48));
        v3 = (uint64_t)r27;
    } else {
        v3 = t21;
    }
    v4 = (uint64_t)0xb0;
    do {
        t28 = *(uint64_t*)(a0);
        if ((*(uint64_t*)(((uint8_t*)(uint8_t*)v4 + t28)) == a1)) {
            t29 = *(uint64_t*)(a0 + 0x8);
            t30 = *(uint64_t*)(a0 + 0x10);
            t31 = *(uint64_t*)((uint8_t*)(uint8_t*)t29 + 0x10);
            t32 = *(uint64_t*)((uint8_t*)(uint8_t*)t29);
            t33 = *(uint32_t*)((uint8_t*)(uint8_t*)t30);
            r34 = Scaleform_GFx_Value_ObjectInterface_GetElement((uint8_t*)t32, (uint8_t*)t31, t33, ((uint8_t*)l48));
            v5 = (uint64_t)r34;
        } else {
            v5 = t28;
        }
        v4 = (v4 + (uint64_t)8);
    } while (((int64_t)v4 < (int64_t)0x1b0));
    t35 = *(uint32_t*)((uint8_t*)l48 + 0x8);
    if (((t35 & 0x8f) != 0)) {
        t36 = *(uint64_t*)((uint8_t*)l48 + 0x10);
        t37 = *(uint64_t*)((uint8_t*)l48);
        *(uint64_t*)((uint8_t*)l28) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l28 + 0x8) = 2;
        *(uint8_t*)((uint8_t*)l28 + 0x10) = (uint8_t)0x1;
        Scaleform_GFx_Value_ObjectInterface_SetMember((uint8_t*)t37, (uint8_t*)t36, str_bestInClass, ((uint8_t*)l28), (((t35 & 0x8f) == 0xa) != 0));
        if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)l28 + 0x8) >> (uint8_t)0x6) & (uint8_t)0x1) != (uint8_t)0x0)) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease((uint8_t*)*(uint64_t*)((uint8_t*)l28), ((uint8_t*)l28), (uint8_t*)*(uint64_t*)((uint8_t*)l28 + 0x10));
        }
    }
    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x10)) = (*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x10)) + 1);
    if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)l48 + 0x8) >> (uint8_t)0x6) & (uint8_t)0x1) != (uint8_t)0x0)) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease((uint8_t*)*(uint64_t*)((uint8_t*)l48), ((uint8_t*)l48), (uint8_t*)*(uint64_t*)((uint8_t*)l48 + 0x10));
    }
    return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_6a92c181_operator_call

// @f4 0x140af3140
namespace ns_InventoryUserUIInterface_lambda_f806de94_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool InventoryUserUIInterface_lambda_f806de94_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_InventoryUserUIInterface_lambda_f806de94_operator_call

// @f4 0x140af31c0
namespace ns_InventoryUserUIInterface_lambda_fed39df3_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool InventoryUserUIInterface_lambda_fed39df3_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_InventoryUserUIInterface_lambda_fed39df3_operator_call

// @f4 0x140af3240
namespace ns_InventoryUserUIInterface_lambda_c6fa199e_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool InventoryUserUIInterface_lambda_c6fa199e_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_InventoryUserUIInterface_lambda_c6fa199e_operator_call

// @f4 0x140af32d0
namespace ns_InventoryUserUIInterface_lambda_d8cdd564_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool InventoryUserUIInterface_lambda_d8cdd564_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_InventoryUserUIInterface_lambda_d8cdd564_operator_call

// @f4 0x140af32f0
namespace ns_InventoryUserUIInterface_lambda_d8cdd564_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool InventoryUserUIInterface_lambda_d8cdd564_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}
}   // namespace ns_InventoryUserUIInterface_lambda_d8cdd564_helper_func_cdecl

// @f4 0x140af3340
namespace ns_InventoryUserUIInterface_lambda_2a80f929_operator_call {
struct Resource
{
    const void* vtable;
    uint32_t referenceCount;
    volatile uint32_t flags;
};

struct ResourcePtr
{
    Resource* resource;
};

struct CacheTable;
struct ResourceCache
{
    CacheTable* RegistrationTable()
    {
        const size_t registrationOffset = 0x100;
        return reinterpret_cast<CacheTable*>(reinterpret_cast<char*>(this) + registrationOffset);
    }
};

extern ResourceCache* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(CacheTable* table, Resource* resource);

struct ResourceVisitor
{
    bool InventoryUserUIInterface_lambda_2a80f929_operator_call(const ResourcePtr& entry);
};

bool ResourceVisitor::InventoryUserUIInterface_lambda_2a80f929_operator_call(const ResourcePtr& entry)
{
    Resource* resource = entry.resource;
    ResourceCache* cache = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    const uint32_t resourceType = resource->flags & 0x70000000;
    switch (resourceType)
    {
    case 0x10000000:
    case 0x20000000:
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(cache->RegistrationTable(), resource);
        static_cast<void>(resource->flags);
        break;
    }
    return true;
}
}   // namespace ns_InventoryUserUIInterface_lambda_2a80f929_operator_call

// @f4 0x140af3390
namespace ns_InventoryUserUIInterface_lambda_2a80f929_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool InventoryUserUIInterface_lambda_2a80f929_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_InventoryUserUIInterface_lambda_2a80f929_helper_func_cdecl

// @f4 0x140af3410
namespace ns_InventoryUserUIInterface_lambda_c41e061a_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool InventoryUserUIInterface_lambda_c41e061a_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_InventoryUserUIInterface_lambda_c41e061a_operator_call

// @f4 0x140af3460
namespace ns_InventoryUserUIInterface_lambda_c41e061a_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool InventoryUserUIInterface_lambda_c41e061a_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_InventoryUserUIInterface_lambda_c41e061a_helper_func_cdecl

// @f4 0x140af34e0
namespace ns_InventoryUserUIInterface_lambda_e011d522_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int InventoryUserUIInterface_lambda_e011d522_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_e011d522_operator_call

// @f4 0x140af3520
namespace ns_InventoryUserUIInterface_lambda_c1309333_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int InventoryUserUIInterface_lambda_c1309333_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_c1309333_operator_call

// @f4 0x140af3640
namespace ns_InventoryUserUIInterface_lambda_8e1ca40c_operator_call {
class VisitContext;

// src: reasoned name. A list of 16-bit indices kept inline when the flag bit of its capacity word is set.
struct SmallIndexList {
    char unk00[8];
    uint32_t capacityFlags;  // 08
    char unk0C[4];
    union {
        uint16_t local[4];   // 10
        uint16_t* heap;      // 10
    };
    uint32_t size;           // 18

    const uint16_t* data() const
    {
        return (capacityFlags & 0x80000000) ? local : heap;
    }
};

// src: reasoned name. A functor that visits the items whose position is named by the next index of the list.
struct IndexListVisitor {
    SmallIndexList* list;   // 00
    uint32_t* next;         // 08
    uint32_t* position;     // 10
    VisitContext* context;  // 18
};

uint32_t InventoryUserUIInterface_lambda_e5254c7a_operator_call(VisitContext* context, void* item, uint32_t position);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item when its position is the next listed
// index, stopping (0) once the list is used up; counts the position either way and returns 1 to go on.
uint32_t InventoryUserUIInterface_lambda_8e1ca40c_operator_call(IndexListVisitor* visitor, void* item)
{
    uint32_t result = 1;
    if (visitor->list->data()[*visitor->next] == *visitor->position) {
        result = InventoryUserUIInterface_lambda_e5254c7a_operator_call(visitor->context, item, *visitor->position);
        ++*visitor->next;
        if (result == 1 && *visitor->next == visitor->list->size) {
            result = 0;
        }
    }
    ++*visitor->position;
    return result;
}
}   // namespace ns_InventoryUserUIInterface_lambda_8e1ca40c_operator_call

// @f4 0x140af36e0
namespace ns_InventoryUserUIInterface_lambda_fcae2324_operator_call {
struct IndexedItem;
struct ItemVisitor;

struct SelectedIndices
{
    size_t allocation;
    uint32_t storageFlags;
    union
    {
        uint16_t* heap;
        uint16_t local[4];
    } entries;
    uint32_t count;

    const uint16_t* Data() const
    {
        return storageFlags & 0x80000000 ? entries.local : entries.heap;
    }
};

struct SelectionVisitor
{
    const SelectedIndices* selected;
    uint32_t* cursor;
    uint32_t* itemIndex;
    ItemVisitor* visitor;
};

uint32_t InventoryUserUIInterface_lambda_900fde0c_operator_call(ItemVisitor* visitor, IndexedItem* item, uint32_t index);

uint32_t InventoryUserUIInterface_lambda_fcae2324_operator_call(SelectionVisitor* selection, IndexedItem* item)
{
    uint32_t status = 1;
    const uint16_t* indices = selection->selected->Data();
    const uint32_t index = *selection->itemIndex;
    if (indices[*selection->cursor] == index)
    {
        status = InventoryUserUIInterface_lambda_900fde0c_operator_call(selection->visitor, item, index);
        ++*selection->cursor;
        if (status == 1 && *selection->cursor == selection->selected->count)
            status = 0;
    }
    ++*selection->itemIndex;
    return status;
}
}   // namespace ns_InventoryUserUIInterface_lambda_fcae2324_operator_call

// @f4 0x140af3780
namespace ns_InventoryUserUIInterface_lambda_5aacbcfe_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern void BGSInventoryInterface_SetQuickkeyIndex(void* a1, void* a2, uint32_t a3, uint8_t a4);

struct Arr {
    uint8_t m_pad0[0x8];
    uint32_t m_o8;
    uint8_t m_padc[0x4];
    union {
        uint16_t* ptr;
        uint16_t inlineBuf[4];
    } m_o10;
    uint32_t m_o18;
};

struct Extra {
    void* m_o0;
    uint8_t* m_o8;
};

struct Obj {
    Arr* m_o0;
    uint32_t* m_o8;
    uint32_t* m_o10;
    Extra* m_o18;
};

uint32_t InventoryUserUIInterface_lambda_5aacbcfe_operator_call(Obj* self) {
    uint32_t ret = 1;
    Arr* arr = self->m_o0;
    uint16_t* data = (arr->m_o8 & 0x80000000) ? arr->m_o10.inlineBuf : arr->m_o10.ptr;
    uint32_t expected = *self->m_o10;
    if (data[*self->m_o8] == expected) {
        BGSInventoryInterface_SetQuickkeyIndex(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, self->m_o18->m_o0, expected, *self->m_o18->m_o8);
        (*self->m_o8)++;
        if (*self->m_o8 == self->m_o0->m_o18) {
            ret = 0;
        }
    }
    (*self->m_o10)++;
    return ret;
}
}   // namespace ns_InventoryUserUIInterface_lambda_5aacbcfe_operator_call

// @f4 0x140af3830
namespace ns_InventoryUserUIInterface_lambda_9f88af28_operator_call {
// addr: 0x140af3830
// src: reasoned from disassembly, lambda in InventoryUserUIInterface

class TESObjectREFR;
class ExtraDataList;
template <class T> class NiPointer;

namespace InventoryUserUIUtils
{
    bool FindDroppedItemReference(TESObjectREFR& arRef, const ExtraDataList& arExtra, NiPointer<TESObjectREFR>& arResult);
}

struct IndexArray
{
    uint32_t pad00[2];
    uint32_t capacity;
    uint32_t pad0C;
    union
    {
        uint16_t local[4];
        uint16_t* heap;
    } data;
    uint32_t size;

    const uint16_t* GetData() const
    {
        return (capacity & 0x80000000) ? data.local : data.heap;
    }
};

struct StackLike
{
    uint8_t pad00[0x18];
    ExtraDataList* extra;
};

struct DropTarget
{
    TESObjectREFR* ref;
    NiPointer<TESObjectREFR>* result;
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct InventoryUserUIInterface_lambda_9f88af28_operator_call
{
    IndexArray& indices;
    uint32_t& index;
    uint32_t& count;
    DropTarget& target;

    ForEachResult operator()(StackLike& arStack);
};

ForEachResult InventoryUserUIInterface_lambda_9f88af28_operator_call::operator()(StackLike& arStack)
{
    ForEachResult result = kContinue;
    if (indices.GetData()[index] == count)
    {
        result = InventoryUserUIUtils::FindDroppedItemReference(*target.ref, *arStack.extra, *target.result) ? kStop : kContinue;
        ++index;
        if (result == kContinue && index == indices.size)
            result = kStop;
    }
    ++count;
    return result;
}
}   // namespace ns_InventoryUserUIInterface_lambda_9f88af28_operator_call

// @f4 0x140af38c0
namespace ns_InventoryUserUIInterface_lambda_8db1d321_operator_call {
class QueriedSystem;
class QueryResult;

extern QueriedSystem* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;  // the system singleton

QueryResult* BGSInventoryInterface_GetObjectA(QueriedSystem* system);  // the system's current entry

// src: reasoned name. Whether the system has no current entry.
bool InventoryUserUIInterface_lambda_8db1d321_operator_call()
{
    return BGSInventoryInterface_GetObjectA(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface) == 0;
}
}   // namespace ns_InventoryUserUIInterface_lambda_8db1d321_operator_call

// @f4 0x140af38f0
namespace ns_InventoryUserUIInterface_lambda_8db1d321_helper_func_cdecl {
struct Registry;
struct RegistryEntry;

extern Registry* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

RegistryEntry* BGSInventoryInterface_GetObjectA(Registry* registry, const void* key);

// Returns true when the global registry has no entry for the key.
bool InventoryUserUIInterface_lambda_8db1d321_helper_func_cdecl(const void* key)
{
    return BGSInventoryInterface_GetObjectA(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, key) == 0;
}
}   // namespace ns_InventoryUserUIInterface_lambda_8db1d321_helper_func_cdecl

// @f4 0x140af3950
namespace ns_InventoryUserUIInterface_lambda_9f0262da_operator_call {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern "C" void* BGSInventoryInterface_GetObjectA(void* self);
extern "C" void InventoryUserUIUtils_ShouldPerformPartialUpdate(void* self, void* a, uint32_t b, uint32_t c);

extern "C" void InventoryUserUIInterface_lambda_9f0262da_operator_call(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* rbx = *reinterpret_cast<uint8_t**>(p + 0x10);
    uint8_t* rdi = *reinterpret_cast<uint8_t**>(p + 0x8);
    void* obj = BGSInventoryInterface_GetObjectA(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface);
    uint32_t r9 = *rbx;
    uint32_t r8 = *rdi;
    void* rdx = *reinterpret_cast<void**>(p);
    InventoryUserUIUtils_ShouldPerformPartialUpdate(obj, rdx, r8, r9);
}
}   // namespace ns_InventoryUserUIInterface_lambda_9f0262da_operator_call

// @f4 0x140af39c0
namespace ns_InventoryUserUIInterface_lambda_670a1832_operator_call {
class TESBoundObject : public TESForm {};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    class Stack;

    const Stack* GetStackAt(unsigned int auiIndex) const;

    TESBoundObject* pObject;   // 0x00
    Stack* pStackData;         // 0x08
};

namespace InventoryUserUIUtils
{
    // form types the two flags of the partial update refer to (ENUM_FORM_ID, ARMO and WEAP)
    const unsigned char FORM_TYPE_ARMOR = 0x1D;
    const unsigned char FORM_TYPE_WEAPON = 0x2B;

    bool IsValidItem(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack);

    inline unsigned int FindUpdatedObject(const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arObjects,
        const TESBoundObject* apObject)
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        for (unsigned int i = 0; i < arObjects.size && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (static_cast<const TESBoundObject* const*>(arObjects.data)[i] == apObject)
                uiIndex = i;
        }
        return uiIndex;
    }

    // Whether apObject is in the updated list. The game searches twice for an object the flags do not exclude and
    // only uses the second result. Defined here because it shares a unit with the filter below.
    bool ShouldPerformPartialUpdate(const TESBoundObject* apObject,
        const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arUpdatedObjects, bool abWeapons, bool abArmor)
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        if (apObject && !(abWeapons && apObject->cFormType == FORM_TYPE_WEAPON) &&
            !(abArmor && apObject->cFormType == FORM_TYPE_ARMOR))
            uiIndex = FindUpdatedObject(arUpdatedObjects, apObject);   // Q14: overwritten below, as in the game
        uiIndex = FindUpdatedObject(arUpdatedObjects, apObject);
        return uiIndex != 0xFFFFFFFF;
    }
}

// The item filter of a partial inventory list update.
struct PartialUpdateFilter
{
    const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& rUpdatedObjects;   // 0x00
    const bool& rbWeapons;                                                           // 0x08
    const bool& rbArmor;                                                             // 0x10

    bool operator()(const BGSInventoryItem& arItem, unsigned int auiStackID) const;
};

// src: PC_PDB_2019 0x140af39c0
bool PartialUpdateFilter::operator()(const BGSInventoryItem& arItem, unsigned int auiStackID) const
{
    return InventoryUserUIUtils::ShouldPerformPartialUpdate(arItem.pObject, rUpdatedObjects, rbWeapons, rbArmor) &&
        arItem.pObject && arItem.pStackData &&
        InventoryUserUIUtils::IsValidItem(arItem, arItem.GetStackAt(auiStackID));
}
}   // namespace ns_InventoryUserUIInterface_lambda_670a1832_operator_call

// @f4 0x140af3a60
namespace ns_InventoryUserUIInterface_lambda_5ea149dd_operator_call {
uint64_t BGSInventoryItem_IsEquipped_uint(uint64_t, uint32_t);
uint64_t BGSInventoryItem_GetEquippedStackID(uint64_t);
uint64_t BSTArray_Add_BGSInventoryItem_uint(uint64_t, uint64_t, uint32_t);

uint32_t InventoryUserUIInterface_lambda_5ea149dd_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint64_t*>(value151) = value181;
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value151 + 0x8);
        if (!(value281 == 0)) {
            *reinterpret_cast<uint32_t*>(value281 + 0x20) = (value221 < 1) ? 1 : value221;
        }
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value631);
        const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value671);
        const uint64_t value761 = *reinterpret_cast<const uint64_t*>(value701);
        const uint8_t value791 = *reinterpret_cast<const uint8_t*>(value761 + 0x1a);
        const uint8_t value831 = *reinterpret_cast<const uint8_t*>(value731 + 0x1a);
        if (!(value831 != static_cast<uint8_t>(static_cast<uint32_t>(value791)))) {
            const uint64_t callResult941 = BGSInventoryItem_IsEquipped_uint(value671, 0);
            if (!(static_cast<uint8_t>(callResult941) == 0)) {
                const uint64_t callResult1061 = BGSInventoryItem_GetEquippedStackID(value671);
                const uint64_t value1111 = *reinterpret_cast<const uint64_t*>(value631 + 0x8);
                BSTArray_Add_BGSInventoryItem_uint(value1111, value671, static_cast<uint32_t>(callResult1061));
            }
        }
    }
    return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_5ea149dd_operator_call

// @f4 0x140af3b20
namespace ns_InventoryUserUIInterface_lambda_3e9f394c_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void* self, int mode);
extern "C" int BGSInventoryItem_GetEquippedStackID(void* self);
extern "C" void* BGSInventoryItem_GetStackAt(void* self, int index);
extern "C" void PipboyInventoryUtils_FillDamageTypeInfo(void* self, void* a, void* b);

extern "C" int InventoryUserUIInterface_lambda_3e9f394c_operator_call(void* self, void* arg)
{
    if (BGSInventoryItem_IsEquipped_uint(arg, 0)) {
        void* p = *reinterpret_cast<void**>(arg);
        void** obj = *reinterpret_cast<void***>(self);
        if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(p) + 0x1a) == 0x2b) {
            int idx = BGSInventoryItem_GetEquippedStackID(arg);
            void* r = BGSInventoryItem_GetStackAt(arg, idx);
            void* r8 = *reinterpret_cast<void**>(obj);
            PipboyInventoryUtils_FillDamageTypeInfo(arg, r, r8);
        }
    }
    return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_3e9f394c_operator_call

// @f4 0x140af3b90
namespace ns_InventoryUserUIInterface_lambda_356d7052_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void*, int);
extern "C" int InventoryUserUIInterface_lambda_18b00a79_operator_call(void*, void*);
int InventoryUserUIInterface_lambda_356d7052_operator_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped_uint(arg2, 0)) {
        return InventoryUserUIInterface_lambda_18b00a79_operator_call(*self, arg2);
    }
    return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_356d7052_operator_call

// @f4 0x140af3c00
namespace ns_InventoryUserUIInterface_lambda_40107f52_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int InventoryUserUIInterface_lambda_40107f52_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_40107f52_operator_call

// @f4 0x140af3f70
namespace ns_InventoryUserUIInterface_lambda_991ba1a3_operator_call {
struct Registry;
struct Target;

// A pair handed to the target: a kind (1) and a running count.
struct CountEntry
{
	int m_kind;   // 00
	int m_count;  // 04

	CountEntry(int a_kind, int a_count) : m_kind(a_kind), m_count(a_count) {}
};

extern Registry* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
void* BGSInventoryInterface_GetObjectA(Registry* a_registry, void* a_item);
void BSTEventSource_InvInterfaceStateChangeEvent_Notify(Target* a_target, const CountEntry& a_entry);

// A visitor over items: a running count and the target that receives an entry for each item not yet registered.
struct CountingVisitor
{
	void* m_unk00;                // 00
	int* m_count;                 // 08
	Target* m_target;   // 10

	int InventoryUserUIInterface_lambda_991ba1a3_operator_call(void* a_item, bool* a_notRegistered);
};

// Looks a_item up in the registry BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface and reports whether it is missing; a missing item hands the target an
// entry of kind 1 with the current count, a registered one bumps the count. Always returns 1 (go on).
int CountingVisitor::InventoryUserUIInterface_lambda_991ba1a3_operator_call(void* a_item, bool* a_notRegistered)
{
	*a_notRegistered = BGSInventoryInterface_GetObjectA(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, a_item) == 0;
	int*& count = m_count;
	if (*a_notRegistered) {
		BSTEventSource_InvInterfaceStateChangeEvent_Notify(m_target, CountEntry(1, *count));
	} else {
		++*count;
	}
	return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_991ba1a3_operator_call

// @f4 0x140af4000
namespace ns_InventoryUserUIInterface_lambda_af13aa08_operator_call {
struct TESBoundObject;
struct BSTEventSink;
class BGSInventoryInterface;

// A heap allocated engine array: a block, its capacity and the element count.
template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// The predicate closure of a partial inventory update: the list of objects the
// update touches and the two flags its checks switch on.
struct UpdateInventoryPartialFunc
{
    const BSTArray<TESBoundObject const*>* arUpdateItemsA; // 0x00
    bool* shouldUpdateWeaponData;                          // 0x08
    bool* shouldUpdateArmorData;                           // 0x10
};

// State change event of the inventory user interface.
struct InvInterfaceStateChangeEvent
{
    enum EVENT_TYPE
    {
        ET_ENTRY_ADDED = 0x0,
        ET_ENTRY_REMOVED = 0x1,
    };
    EVENT_TYPE eType;         // 0x00
    unsigned int uiItemIndex; // 0x04
};

// Publisher of InvInterfaceStateChangeEvent, first base of the interface itself.
class BSTEventSource
{
public:
    BSSpinLock mLock;                             // 0x00
    BSTArray<BSTEventSink*> pSinksA;              // 0x08
    BSTArray<BSTEventSink*> pPendingRegistersA;   // 0x20
    BSTArray<BSTEventSink*> pPendingUnregistersA; // 0x38
    unsigned char cNotifying;                     // 0x50
};

// One walked entry of the removal pass.
struct InventoryUserUIInterfaceEntry
{
    const UpdateInventoryPartialFunc* arRemovalFunc; // 0x00
    unsigned int* puiRemovalIndex;                   // 0x08
    BSTEventSource* pEventSource;                    // 0x10
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

TESBoundObject* BGSInventoryInterface_GetObjectA(BGSInventoryInterface* apInterface, const unsigned int* puiHandle);
bool InventoryUserUIUtils_ShouldPerformPartialUpdate(const TESBoundObject* apObject,
                   const BSTArray<TESBoundObject const*>& arUpdateItems,
                   bool shouldUpdateWeaponData,
                   bool shouldUpdateArmorData);
void BSTEventSource_InvInterfaceStateChangeEvent_Notify(BSTEventSource* apSource, const InvInterfaceStateChangeEvent* apEvent);

// <lambda of InventoryUserUIInterface::RemoveEntries>::operator()
// src: PDB 1.10.155
// Drops one walked entry from the partial update: an object that keeps a partial
// update is only counted, one that is dropped publishes a removal event.
unsigned int InventoryUserUIInterface_lambda_af13aa08_operator_call(const InventoryUserUIInterfaceEntry* iter,
                           const unsigned int* puiHandle,
                           bool* abPartialUpdate)
{
    const UpdateInventoryPartialFunc* arRemovalFunc = iter->arRemovalFunc;
    bool* shouldUpdateArmorData = arRemovalFunc->shouldUpdateArmorData;
    bool* shouldUpdateWeaponData = arRemovalFunc->shouldUpdateWeaponData;
    const TESBoundObject* apObject = BGSInventoryInterface_GetObjectA(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, puiHandle);
    bool bPartialUpdate = InventoryUserUIUtils_ShouldPerformPartialUpdate(apObject, *arRemovalFunc->arUpdateItemsA,
                                        *shouldUpdateWeaponData, *shouldUpdateArmorData);
    *abPartialUpdate = bPartialUpdate;
    if (bPartialUpdate)
    {
        unsigned int uiItemIndex = *iter->puiRemovalIndex;
        InvInterfaceStateChangeEvent event;
        event.eType = InvInterfaceStateChangeEvent::ET_ENTRY_REMOVED;
        event.uiItemIndex = uiItemIndex;
        BSTEventSource_InvInterfaceStateChangeEvent_Notify(iter->pEventSource, &event);
    }
    else
    {
        ++*iter->puiRemovalIndex;
    }
    return 1;
}
}   // namespace ns_InventoryUserUIInterface_lambda_af13aa08_operator_call

// @f4 0x140af4960
namespace ns_BSTArray_Add_BGSInventoryItem_uint {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_BGSInventoryItem_uint(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray::BSTArray_Add_BGSInventoryItem_uint(void* a_first, uint32_t a_second)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(a_first, a_second);
    return index;
}
}   // namespace ns_BSTArray_Add_BGSInventoryItem_uint

// @f4 0x140af4ff0
namespace ns_BSTArray_ConstructItems_float_TESForm {
class TESForm;
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
};
typedef BSTTuple<float, TESForm*> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x140af4ff0
void BSTArray<Entry, BSTArrayHeapAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_float_TESForm

// @f4 0x140af50e0
namespace ns_Find_InventoryUserUIInterface {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_InventoryUserUIInterface(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_InventoryUserUIInterface

// @f4 0x140af5130
namespace ns_Find_TESBoundObject_BSTArrayHeapAllocator_TESBoundObject {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_TESBoundObject_BSTArrayHeapAllocator_TESBoundObject(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESBoundObject_BSTArrayHeapAllocator_TESBoundObject

// @f4 0x140af5180
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_32713eb1 {
// src: PC_PDB_2019 0x140af5180

struct MagicItem;

struct EffectSetting {
    uint8_t pad00[0x70];
    uint32_t uiFlags;
    uint8_t pad74[0x5c];
    uint32_t uiArchetype;

    bool IsHideInUI() const {
        return (static_cast<uint8_t>(uiFlags >> 15) & 1) != 0;
    }
};

struct EffectItem {
    uint8_t pad00[0x10];
    EffectSetting* pEffectSetting;
};

extern void nsStatsMenuUtils_GetEffectDisplayInfo(MagicItem* apMagicItem, EffectItem* apEffect, float& arMagnitude, float& arDuration);

struct EffectSumFunctor {
    MagicItem** ppMagicItem;
    float* pfTotal;
};

class EffectItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    EffectItem** GetData() const {
        return static_cast<EffectItem**>(data);
    }

    uint32_t BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_32713eb1(const EffectSumFunctor& functor) const;
};

uint32_t EffectItemArray::BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_32713eb1(const EffectSumFunctor& functor) const {
    EffectItem** endIt = nullptr;
    EffectItem** it = nullptr;
    if (size != 0) {
        it = GetData();
    }
    if (size != 0) {
        endIt = GetData() + size;
    }

    for (; it != endIt; ++it) {
        EffectItem* pEffect = *it;
        EffectSetting* pSetting = pEffect->pEffectSetting;
        if (!pSetting->IsHideInUI() && pSetting->uiArchetype == 0x1fu) {
            float fMagnitude = 0.0f;
            float fDuration = 0.0f;
            nsStatsMenuUtils_GetEffectDisplayInfo(*functor.ppMagicItem, pEffect, fMagnitude, fDuration);
            *functor.pfTotal += fMagnitude * 0.01f;
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_32713eb1

// @f4 0x140af5240
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_356d7052 {
class HeapItem10Visitor;

// src: reasoned name. A 0x10-byte item of the array.
struct HeapItem10 {
    char bytes[0x10];
};

// src: reasoned name. A heap array of 0x10-byte items (block at +0, count at +0x10).
struct HeapItem10Array {
    HeapItem10* data;     // 00
    uint32_t capacity;    // 08
    uint32_t pad0C;       // 0C
    uint32_t size;        // 10
};

bool BGSInventoryItem_IsEquipped_uint(HeapItem10* item, uint32_t unk);                // whether the item takes part
uint32_t InventoryUserUIInterface_lambda_18b00a79_operator_call(HeapItem10Visitor* visitor, HeapItem10* item);  // visits one item; 1 continues the walk

// Visits the item when it takes part; an item that does not counts as 1.
inline uint32_t VisitIfActive(HeapItem10Visitor** visitor, HeapItem10* item)
{
    if (BGSInventoryItem_IsEquipped_uint(item, 0)) {
        return InventoryUserUIInterface_lambda_18b00a79_operator_call(*visitor, item);
    }
    return 1;
}

// src: reasoned name (one instance of a filtered walk template). Visits the taking-part items while the visitor
// answers 1 and returns the last answer (1 when nothing stopped it).
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_356d7052(HeapItem10Array* array, HeapItem10Visitor** visitor)
{
    HeapItem10* it = array->size == 0 ? 0 : array->data;
    HeapItem10* end = array->size == 0 ? 0 : array->data + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = VisitIfActive(visitor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_356d7052

// @f4 0x140af52d0
namespace ns_BGSInventoryList_ForEach_lambda_356d7052 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void LockForRead();  // LockForRead
    void UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_356d7052(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList_ForEach_lambda_356d7052(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_356d7052(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_356d7052

// @f4 0x140af5320
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_396d5779 {
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable;

class PtrArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct OutHolder {
    PtrArray* arr;
};

int BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_396d5779(PtrArray* src, OutHolder* dstHolder)
{
    for (void* item : *src) {
        PtrArray* dst = dstHolder->arr;
        uint32_t cap = dst->capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(dst);
        uint32_t index = dst->AddUninitialized(functor, cap, 8);
        *(void**)&functor = &BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            void** slot = (void**)dst->data + index;
            if (slot) {
                *slot = item;
            }
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_396d5779

// @f4 0x140af53e0
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3e9f394c {
bool HasIndexedStackActivity(const void* item, unsigned int index);

struct ElementPair
{
    void* object;
    uint64_t unk08;
};

struct PairArray
{
    ElementPair* data;
    uint8_t unk08[8];
    uint32_t count;
};

struct ObjectVtable
{
    uint8_t unk00[0x1a];
    uint8_t kind;
};

struct Object
{
    ObjectVtable* vtable;
};

int BGSInventoryItem_GetEquippedStackID(void* object);
void* BGSInventoryItem_GetStackAt(void* object, int value);
void PipboyInventoryUtils_FillDamageTypeInfo(void* object, void* arg1, void* arg2);

int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3e9f394c(PairArray* array, void** context)
{
    ElementPair* end = 0;
    ElementPair* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }
    for (ElementPair* pair = begin; pair != end; ++pair)
    {
        if (HasIndexedStackActivity(pair, 0))
        {
            ObjectVtable* vtable = *(ObjectVtable**)pair;
            void* ctx = *context;
            if (vtable->kind == 0x2b)
            {
                int value = BGSInventoryItem_GetEquippedStackID(pair);
                void* result = BGSInventoryItem_GetStackAt(pair, value);
                void* arg2 = *(void**)ctx;
                PipboyInventoryUtils_FillDamageTypeInfo(pair, result, arg2);
            }
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3e9f394c

// @f4 0x140af5480
namespace ns_BGSInventoryList_ForEach_lambda_3e9f394c {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void LockForRead();  // LockForRead
    void UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3e9f394c(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList_ForEach_lambda_3e9f394c(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3e9f394c(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_3e9f394c

// @f4 0x140af54d0
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_446b67ed {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t InventoryUserUIInterface_lambda_446b67ed_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_446b67ed(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = InventoryUserUIInterface_lambda_446b67ed_operator_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_446b67ed

// @f4 0x140af5540
namespace ns_BGSInventoryList_ForEach_lambda_446b67ed {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void LockForRead();  // LockForRead
    void UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_446b67ed(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList_ForEach_lambda_446b67ed(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_446b67ed(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_446b67ed

// @f4 0x140af5680
namespace ns_BGSInventoryList_ForEach_lambda_0c8daead {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void LockForRead();  // LockForRead
    void UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0c8daead(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList_ForEach_lambda_0c8daead(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0c8daead(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_0c8daead

// @f4 0x140af56d0
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_594ce6ab {
class WalkedElement;

// src: reasoned name. The visitor each element is handed to; it returns 1 to go on.
class ElementWalker {
public:
    uint32_t InventoryUserUIInterface_lambda_594ce6ab_operator_call(WalkedElement* element);
};

// A BSTArray of element pointers.
struct WalkedElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (one instance of a BSTArray walk template). Hands each element to the walker until it asks to
// stop, and returns its last answer (1 when the walk reached the end).
uint32_t BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_594ce6ab(WalkedElementArray* array, ElementWalker* walker)
{
    WalkedElement** it = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data);
    WalkedElement** end = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data) + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = walker->InventoryUserUIInterface_lambda_594ce6ab_operator_call(*it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_594ce6ab

// @f4 0x140af5740
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_a669295d {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_a62d061d_lambda_dcd76be2(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_a669295d(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_a62d061d_lambda_dcd76be2(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_a669295d

// @f4 0x140af57c0
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aca54ab5 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t InventoryUserUIInterface_lambda_aca54ab5_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aca54ab5(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = InventoryUserUIInterface_lambda_aca54ab5_operator_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aca54ab5

// @f4 0x140af5830
namespace ns_BGSInventoryList_ForEach_lambda_aca54ab5 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void LockForRead();  // LockForRead
    void UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aca54ab5(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList_ForEach_lambda_aca54ab5(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aca54ab5(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_aca54ab5

// @f4 0x140af5880
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_e5574e48 {
// addr: 0x140af5880
// src: public symbol name, PC_PDB_2019 0x140af5880
// BSTArray<EnchantmentItem*,BSTArrayHeapAllocator>::ForEach with the InventoryUserUIInterface lambda
// that visits every effect of every enchantment in the array.

enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};

class EffectItem;

// Element array: the heap allocator (data, capacity) followed by the element count.
template <class T>
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator {
        T* p;
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
    };
    iterator begin() const { return iterator(size == 0 ? nullptr : static_cast<T*>(data)); }
    iterator end() const { return iterator(size == 0 ? nullptr : static_cast<T*>(data) + size); }

    template <class Functor>
    ForEachResult ForEach(const Functor& functor) const {
        iterator it = begin();
        const iterator last = end();
        for (; it != last; ++it) {
            if (functor(*it) != kContinue) {
                return kStop;
            }
        }
        return kContinue;
    }
};

// Captures of the per-effect lambda: three pointers held by value.
struct VisitEffect {
    void* pCapture00;
    void* pCapture08;
    void* pCapture10;
};

// per-effect lambda call operator
ForEachResult InventoryUserUIInterface_lambda_f530f1fc_operator_call(const VisitEffect* apThis, EffectItem* apEffect);

// MagicItem fields before the effect list (0x00-0x97); this function reads none of them.
class LocalEnchantmentItem {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    ItemArray<EffectItem*> listOfEffects;   // 0x98
};

struct VisitEffectFunctor {
    ForEachResult operator()(EffectItem* apEffect) const { return InventoryUserUIInterface_lambda_f530f1fc_operator_call(&Lambda, apEffect); }

    VisitEffect Lambda;
};

// Captures of the outer lambda, copied into the per-effect lambda for each enchantment.
struct ForEachEnchantmentEffect {
    ForEachResult operator()(LocalEnchantmentItem* apEnchantment) const {
        if (apEnchantment) {
            VisitEffectFunctor visitor = {{pCapture00, pCapture08, pCapture10}};
            apEnchantment->listOfEffects.ForEach(visitor);
        }
        return kContinue;
    }

    void* pCapture00;
    void* pCapture08;
    void* pCapture10;
};

struct EnchantmentArray : ItemArray<LocalEnchantmentItem*> {
    ForEachResult BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_e5574e48(const ForEachEnchantmentEffect& functor) const;
};

ForEachResult EnchantmentArray::BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_e5574e48(const ForEachEnchantmentEffect& functor) const {
    for (iterator it = begin(), last = end(); it != last; ++it) {
        if (functor(*it) != kContinue) {
            return kStop;
        }
    }
    return kContinue;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_e5574e48

// @f4 0x140af5970
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_f530f1fc {
class WalkedElement;

// src: reasoned name. The visitor each element is handed to; it returns 1 to go on.
class ElementWalker {
public:
    uint32_t InventoryUserUIInterface_lambda_f530f1fc_operator_call(WalkedElement* element);
};

// A BSTArray of element pointers.
struct WalkedElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (one instance of a BSTArray walk template). Hands each element to the walker until it asks to
// stop, and returns its last answer (1 when the walk reached the end).
uint32_t BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_f530f1fc(WalkedElementArray* array, ElementWalker* walker)
{
    WalkedElement** it = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data);
    WalkedElement** end = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data) + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = walker->InventoryUserUIInterface_lambda_f530f1fc_operator_call(*it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_f530f1fc

// @f4 0x140af59f0
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_a62d061d_lambda_dcd76be2 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_a62d061d_lambda_dcd76be2(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_a62d061d_lambda_dcd76be2(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_a62d061d_lambda_dcd76be2

// @f4 0x140af5ac0
namespace ns_TESContainer_ForEachContainerObject_lambda_5ea149dd {
struct Typed
{
    char pad00[0x1a];
    uint8_t kind;                   // 0x1a
};

struct Item
{
    uint32_t id;                    // 0x00
    uint32_t pad04;
    Typed* typed;         // 0x08
};

struct Limit
{
    char pad00[0x20];
    uint32_t value;                 // 0x20
};

struct Cursor
{
    Typed* typed;         // 0x00
    Limit* limit;         // 0x08
};

struct Sink;

struct Context
{
    Cursor* cursor;       // 0x00
    struct Ref
    {
        Typed** typed;    // 0x00
        Sink* sink;       // 0x08
    }* ref;                         // 0x08
};

bool HasIndexedStackActivity(const void* stack, uint32_t index);
int BGSInventoryItem_GetEquippedStackID(Cursor* cursor);
void BSTArray_Add_BGSInventoryItem_uint(Sink* sink, Cursor* cursor, int value);

struct Array
{
    char pad00[8];
    Item** data;          // 0x08
    uint32_t size;                  // 0x10

    int TESContainer_ForEachContainerObject_lambda_5ea149dd(Context* ctx);
};

int Array::TESContainer_ForEachContainerObject_lambda_5ea149dd(Context* ctx)
{
    for (uint32_t i = 0; i < size; ++i)
    {
        Item* item = data[i];
        if (!item)
            continue;
        uint32_t id = item->id;
        Cursor* cursor = ctx->cursor;
        cursor->typed = item->typed;
        if (cursor->limit)
            cursor->limit->value = id < 1 ? 1 : id;
        Context::Ref* ref = ctx->ref;
        Cursor* c = ctx->cursor;
        if (c->typed->kind == (*ref->typed)->kind && HasIndexedStackActivity(c, 0))
            BSTArray_Add_BGSInventoryItem_uint(ref->sink, c, BGSInventoryItem_GetEquippedStackID(c));
    }
    return 1;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_5ea149dd

// @f4 0x140af5b90
namespace ns_TESContainer_ForEachContainerObject_lambda_7438e4e3 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t InventoryUserUIInterface_lambda_446b67ed_operator_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = InventoryUserUIInterface_lambda_446b67ed_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_7438e4e3(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_7438e4e3

// @f4 0x140af5c20
namespace ns_TESContainer_ForEachContainerObject_lambda_8a561355 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t InventoryUserUIInterface_lambda_aca54ab5_operator_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = InventoryUserUIInterface_lambda_aca54ab5_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_8a561355(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_8a561355

// @f4 0x140af5cf0
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_e5574e48 {
class TESEnchantableForm {public:
    virtual ~TESEnchantableForm();
    void* field_08;
};

struct Node {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetTarget();
};

struct Owner {};
struct Output {};

Node* ExtraDataList_GetInstanceData(Owner* owner);
void* ExtraDataList_GetEnchantment(Owner* owner);
void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_e5574e48(void* target, Output* output);
void InventoryUserUIInterface_lambda_e5574e48_operator_call(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void TESEnchantableForm_ForEachEnchantingOnForm_lambda_e5574e48(TESForm* form, Owner* owner, Node* node, Output* output)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (enchantable) {
        if (!node && owner) {
            node = ExtraDataList_GetInstanceData(owner);
        }
        if (node) {
            void* target = node->GetTarget();
            if (target) {
                BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_e5574e48(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = ExtraDataList_GetEnchantment(owner);
        }
        InventoryUserUIInterface_lambda_e5574e48_operator_call(output, value);
    }
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_e5574e48

// @f4 0x140af5da0
namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_6a92c181 {
extern "C" int32_t InventoryUserUIInterface_lambda_6a92c181_operator_call(void* context, void* element);

struct ListElement { uint8_t m_auData[0x20]; };
struct ListOwner
{
    uint8_t m_auGap00[0x60];
    ListElement* m_pData;  // 0x60
    uint8_t m_auGap68[8];
    uint32_t m_uCount;     // 0x70
    uint32_t m_uPad74;     // 0x74
    uint8_t m_uField78;    // 0x78
};

struct Range
{
    ListElement* m_pBegin;  // 0x00
    ListElement* m_pEnd;    // 0x08
};

static inline Range MakeRange(ListOwner* self)
{
    Range range;
    range.m_pEnd = NULL;
    range.m_pBegin = NULL;

    uint32_t count = self->m_uCount;
    if (count)
    {
        range.m_pBegin = self->m_pData;
        range.m_pEnd = range.m_pBegin + count;
    }
    return range;
}

void InventoryUserUIInterface_ForEachEntry_lambda_6a92c181(ListOwner* self, void* context)
{
    Range range = MakeRange(self);

    for (ListElement* it = range.m_pBegin; it != range.m_pEnd; ++it)
    {
        if (self->m_uField78)
            return;

        if (InventoryUserUIInterface_lambda_6a92c181_operator_call(context, it) == 0)
            return;
    }
}
}   // namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_6a92c181

// @f4 0x140af5e10
namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_1a0c8668 {
// src: reasoned name
struct Form {
    char unknown000[1];
};

// src: reasoned name
struct Handler {
    char unknown000[1];
};

// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* form;
    uint32_t* first;
    uint32_t* second;
    void* context;
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
Handler* BGSInventoryInterface_RequestInventoryItem(void* registry, Form* form);
void BGSInventoryItem_ForEachStack_lambda_9f88af28(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_1a0c8668(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        BGSInventoryItem_ForEachStack_lambda_9f88af28(handler, &pack);
    }
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_1a0c8668

// @f4 0x140af5e80
namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_900fde0c {
// src: reasoned name
struct Form {
    char unknown000[1];
};

// src: reasoned name
struct Handler {
    char unknown000[1];
};

// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* form;
    uint32_t* first;
    uint32_t* second;
    void* context;
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
Handler* BGSInventoryInterface_RequestInventoryItem(void* registry, Form* form);
void BGSInventoryItem_ForEachStack_lambda_fcae2324(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_900fde0c(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        BGSInventoryItem_ForEachStack_lambda_fcae2324(handler, &pack);
    }
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_900fde0c

// @f4 0x140af5ef0
namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_b2a4f8bf {
// src: PC_PDB_2019 0x140af5ef0
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_b2a4f8bf62ad04459a1fd73e332c0ad6> >

struct BGSInventoryItem;

// src: PDB 1.10.155 (InventoryInterface::Handle)
struct InventoryInterfaceHandle {
	unsigned int uiID; // +0x00
};

// src: PDB 1.10.155
class InventoryUserUIInterfaceEntry {
public:
	InventoryInterfaceHandle hInvHandle; // +0x00
	unsigned short usStackIndexA[4];     // +0x08
};

// src: PDB 1.10.155 (capture object of the stack visitor)
struct EntryStackSearch {
	InventoryUserUIInterfaceEntry* entry; // +0x00
	unsigned int* uiourStackID;           // +0x08
	unsigned int* uiitemStackID;          // +0x10
	const void* arFunctor;                // +0x18
};

// src: PDB 1.10.155 (BGSInventoryInterface* pinstanceS)
extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

BGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(void* inventory, unsigned int* uiID);
__int64 BGSInventoryItem_ForEachStack_lambda_5aacbcfe(BGSInventoryItem* item, EntryStackSearch* arFunctor);

void InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_b2a4f8bf(InventoryUserUIInterfaceEntry* self, const void* arFunctor)
{
	BGSInventoryItem* item = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, &self->hInvHandle.uiID);
	if (item) {
		EntryStackSearch search;
		unsigned int uiourStackID = 0;
		unsigned int uiitemStackID = 0;

		search.entry = self;
		search.uiourStackID = &uiourStackID;
		search.arFunctor = arFunctor;
		search.uiitemStackID = &uiitemStackID;
		BGSInventoryItem_ForEachStack_lambda_5aacbcfe(item, &search);
	}
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_b2a4f8bf

// @f4 0x140af5f60
namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_c799cdb4 {
// src: reasoned 0x140af5f60
struct BGSInventoryItem_x { char pad[8]; struct Stack_x* pStack; };
struct Stack_x { char pad[0x10]; Stack_x* pNext; char pad2[8]; unsigned int count; };
class BGSInventoryItem { public: char pad[8]; Stack_x* pStack; };
class BGSInventoryInterface { public: const BGSInventoryItem* RequestInventoryItem(const unsigned int& h) const; };
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
struct Entry_x {
    unsigned int handle;
    unsigned int pad;
    unsigned int cap;
    unsigned int pad2;
    union { unsigned short inl[4]; unsigned short* heap; } data;
    unsigned int size;
};
struct Lambda_x { int* total; };
void InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_c799cdb4(Entry_x* self, const Lambda_x& f) {
    const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(self->handle);
    if (!item) return;
    Stack_x* s = item->pStack;
    unsigned int idx = 0, n = 0;
    while (s) {
        int cont = 1;
        unsigned short* arr = (self->cap & 0x80000000) ? self->data.inl : self->data.heap;
        if (arr[idx] == n) {
            *f.total += s->count;
            ++idx;
            if (idx == self->size) cont = 0;
        }
        s = s->pNext;
        ++n;
        if (cont == 1) continue;
        return;
    }
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_c799cdb4

// @f4 0x140af5ff0
namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_e5254c7a {
// src: reasoned name
struct Form {
    char unknown000[1];
};

// src: reasoned name
struct Handler {
    char unknown000[1];
};

// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* form;
    uint32_t* first;
    uint32_t* second;
    void* context;
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
Handler* BGSInventoryInterface_RequestInventoryItem(void* registry, Form* form);
void BGSInventoryItem_ForEachStack_lambda_8e1ca40c(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_e5254c7a(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        BGSInventoryItem_ForEachStack_lambda_8e1ca40c(handler, &pack);
    }
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_e5254c7a

// @f4 0x140af6060
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_18b00a79 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock* lock) throw();

struct ReadLockGuard {
    EntryLock* lock;
    ReadLockGuard(EntryLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct LocalEntry {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    LocalEntry* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline LocalEntry* Begin() { return !count ? 0 : entries; }
    inline LocalEntry* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_uint(LocalEntry* entry, void* filter) throw();
uint32_t InventoryUserUIInterface_lambda_18b00a79_operator_call(EntryVisitor* visitor, LocalEntry* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* visitor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { LocalEntry* p; } it;
    it.p = list->Begin();
    LocalEntry* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_uint(it.p, 0)) {
            if (InventoryUserUIInterface_lambda_18b00a79_operator_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_18b00a79

// @f4 0x140af6380
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_8372f29c {
extern "C" int InventoryUserUIInterface_lambda_8372f29c_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_8372f29c(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!InventoryUserUIInterface_lambda_8372f29c_operator_call(self, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_8372f29c

// @f4 0x140af63f0
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_ca715b8d {
extern "C" int InventoryUserUIInterface_lambda_ca715b8d_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_ca715b8d(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!InventoryUserUIInterface_lambda_ca715b8d_operator_call(self, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_ca715b8d

// @f4 0x140af66d0
namespace ns_BGSInventoryItem_ForEachStack_lambda_5aacbcfe {
struct Text
{
    char pad00[8];
    uint32_t flags;             // 0x08
    uint32_t pad0c;
    union { uint16_t inlineData[4]; uint16_t* heapData; };   // 0x10
    uint32_t length;            // 0x18
    uint32_t length18() const { return length; }
    const uint16_t* data() const { return (flags & 0x80000000) ? inlineData : heapData; }
};

struct Info
{
    void* first;
    uint8_t* second;
};

struct Cursor
{
    Text* text;       // 0x00
    uint32_t* index;                 // 0x08
    uint32_t* target;                // 0x10
    Info* info;       // 0x18
};

struct Node
{
    char pad00[0x10];
    Node* next;       // 0x10
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
void BGSInventoryInterface_SetQuickkeyIndex(void* manager, void* a, uint32_t ch, unsigned b);

struct List
{
    char pad00[8];
    Node* head;       // 0x08
    int BGSInventoryItem_ForEachStack_lambda_5aacbcfe(Cursor* cursor);
};

int List::BGSInventoryItem_ForEachStack_lambda_5aacbcfe(Cursor* cursor)
{
    int result = 1;
    Node* node = head;
    do
    {
        if (!node)
            break;
        result = 1;
        const uint16_t* chars = cursor->text->data();
        uint32_t target = *cursor->target;
        if (chars[*cursor->index] == target)
        {
            BGSInventoryInterface_SetQuickkeyIndex(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, cursor->info->first, target, *cursor->info->second);
            ++*cursor->index;
            result = 1;
            if (*cursor->index == cursor->text->length)
                result = 0;
        }
        ++*cursor->target;
        node = node->next;
    } while (result == 1);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_5aacbcfe

// @f4 0x140af6790
namespace ns_BGSInventoryItem_ForEachStack_lambda_8e1ca40c {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult { kStop = 0, kContinue = 1 };

struct Stack {
	char pad00[0x10];
	Stack* spNextStack; // +0x10
};

struct SmallArrayUInt16 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct Entry {
	char pad00[8];
	SmallArrayUInt16 usStackIndexA;
};

struct ItemFunctor;
extern "C" ForEachResult InventoryUserUIInterface_lambda_e5254c7a_operator_call(const ItemFunctor* apThis, Stack& arStack, uint32_t auiStackID);

struct ItemFunctor {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda {
	const Entry& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor& functor;
};

struct LocalBGSInventoryItem {
	void* pObject;
	Stack* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult BGSInventoryItem_ForEachStack_lambda_8e1ca40c(const LocalBGSInventoryItem* apItem, const Lambda& arFunctor)
{
	ForEachResult result = kContinue;
	Stack* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult res = kContinue;
		const SmallArrayUInt16& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = InventoryUserUIInterface_lambda_e5254c7a_operator_call(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue);
	return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_8e1ca40c

// @f4 0x140af6840
namespace ns_BGSInventoryItem_ForEachStack_lambda_9f88af28 {
struct TESObjectREFR;
struct ExtraDataList;
struct NiPointerREFR
{
    TESObjectREFR* m_pObject;
};

// InventoryUserUIUtils::FindDroppedItemReference
extern "C" bool InventoryUserUIUtils_FindDroppedItemReference_ExtraDataList(TESObjectREFR& arRef, const ExtraDataList& arExtra, NiPointerREFR& arResult);

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct Stack
{
    char pad00[0x10];
    Stack* spNextStack;    // +0x10
    ExtraDataList* spExtra;          // +0x18
};

struct SmallArrayUInt16
{
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        uint16_t InternalA[4];
        uint16_t* pExternal;
    } Buffer;
    uint32_t size;
};

struct Entry
{
    char pad00[8];
    SmallArrayUInt16 usStackIndexA;
};

struct DropCapture
{
    TESObjectREFR& rRef;
    NiPointerREFR& rResult;
};

// captures of the dropped item stack lambda, all by reference
struct Lambda
{
    const Entry& entry;
    uint32_t& uiourStackID;
    uint32_t& uiitemStackID;
    const DropCapture& drop;
};

struct LocalBGSInventoryItem
{
    void* pObject;
    Stack* spStackData;
};

// addr: 0x140af6840
// src: public symbol name, PC_PDB_2019 0x140af6840
// BGSInventoryItem::ForEachStack with the dropped item stack lambda
ForEachResult BGSInventoryItem_ForEachStack_lambda_9f88af28(const LocalBGSInventoryItem* apItem, const Lambda& arFunctor)
{
    ForEachResult result = kContinue;
    Stack* s = apItem->spStackData;
    do
    {
        if (!s)
            break;
        ForEachResult res = kContinue;
        const SmallArrayUInt16& indices = arFunctor.entry.usStackIndexA;
        const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
        if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID)
        {
            res = InventoryUserUIUtils_FindDroppedItemReference_ExtraDataList(arFunctor.drop.rRef, *s->spExtra, arFunctor.drop.rResult) ? kStop : kContinue;
            ++arFunctor.uiourStackID;
            if (res == kContinue && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
                res = kStop;
        }
        ++arFunctor.uiitemStackID;
        result = res;
        s = s->spNextStack;
    } while (result == kContinue);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_9f88af28

// @f4 0x140af6c80
namespace ns_BGSInventoryItem_ForEachStack_lambda_fcae2324 {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult { kStop = 0, kContinue = 1 };

struct Stack {
	char pad00[0x10];
	Stack* spNextStack; // +0x10
};

struct SmallArrayUInt16 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct Entry {
	char pad00[8];
	SmallArrayUInt16 usStackIndexA;
};

struct ItemFunctor;
extern "C" ForEachResult InventoryUserUIInterface_lambda_900fde0c_operator_call(const ItemFunctor* apThis, Stack& arStack, uint32_t auiStackID);

struct ItemFunctor {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda {
	const Entry& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor& functor;
};

struct LocalBGSInventoryItem {
	void* pObject;
	Stack* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult BGSInventoryItem_ForEachStack_lambda_fcae2324(const LocalBGSInventoryItem* apItem, const Lambda& arFunctor)
{
	ForEachResult result = kContinue;
	Stack* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult res = kContinue;
		const SmallArrayUInt16& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = InventoryUserUIInterface_lambda_900fde0c_operator_call(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue);
	return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_fcae2324

// @f4 0x140af6d50
namespace ns_InventoryUserUIInterface_RemoveEntries_lambda_8db1d321 {
struct TESObjectREFR;

// src: PDB 1.10.155
struct InvInterfaceStateChangeEvent {
    uint32_t type;
    uint32_t value;
};

// src: PDB 1.10.155
struct InventoryUserUIInterfaceEntry {
    uint8_t data[0x20];
};

// src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        return size == 0 ? nullptr : (T*)data;
    }

    T* end() const
    {
        return size == 0 ? nullptr : (T*)data + size;
    }
};

extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

extern "C" {
void* BGSInventoryInterface_GetObjectA(void* self, const void* handle);
void BSTEventSource_InvInterfaceStateChangeEvent_Notify(void* self, const InvInterfaceStateChangeEvent* event);
void BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Remove(void* self, uint32_t index, uint32_t count);
}

// src: PDB 1.10.155
struct RemovalFunctor {
    bool operator()(const void* handle) const
    {
        return BGSInventoryInterface_GetObjectA((void*)BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, handle) == nullptr;
    }
};

// src: PDB 1.10.155
struct InventoryUserUIInterface {
    uint8_t pad58[0x58];
    void* hInventoryRef;
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;
    bool bEntriesInvalid;

    void RemoveEntries(const RemovalFunctor& arRemovalFunc);
};

// src: PC_PDB_2019 0x140af6d50
void InventoryUserUIInterface::RemoveEntries(const RemovalFunctor& arRemovalFunc)
{
    int flag = 0;
    uint32_t removedCount = 0;
    InvInterfaceStateChangeEvent event;
    event.type = 0;
    bool cond;
    const RemovalFunctor* funcPtr = &arRemovalFunc;

    InventoryUserUIInterfaceEntry* current = this->StackedEntriesA.begin();
    for (;;)
    {
        flag |= 1;
        InventoryUserUIInterfaceEntry* end = this->StackedEntriesA.end();
        cond = current != end;
        if ((flag & 1) != 0) {
            flag &= ~1;
        }
        if (!cond) {
            break;
        }

        bool* pCond = &cond;
        *pCond = (*funcPtr)(current);
        if (cond)
        {
            event.type = 1;
            event.value = removedCount;
            BSTEventSource_InvInterfaceStateChangeEvent_Notify(this, &event);

            uint32_t index = (uint32_t)(((char*)current - (char*)this->StackedEntriesA.data) >> 5);
            BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Remove(&this->StackedEntriesA, index, 1);
            if (this->StackedEntriesA.size == 0) {
                current = nullptr;
            } else {
                current = (InventoryUserUIInterfaceEntry*)this->StackedEntriesA.data + index;
            }
        }
        else
        {
            ++removedCount;
            ++current;
        }
    }
}
}   // namespace ns_InventoryUserUIInterface_RemoveEntries_lambda_8db1d321

// @f4 0x140af6e30
namespace ns_InventoryUserUIInterface_RemoveEntries_lambda_9f0262da {
// src: reasoned name. An object with a list at +0x60.
struct ListOwner60 {
    char unk00[0x60];
    char list[8];  // 60
};

// src: reasoned name. What the walk is given: the subject, where to count and the owner.
struct CountContext {
    void* subject;       // 00
    uint32_t* count;     // 08
    ListOwner60* owner;  // 10
};

void BSTArray_ConditionalRemove_lambda_af13aa08(void* list, CountContext* context, uint32_t start);  // the walk

// src: reasoned name. Walks the owner's list for the subject, counting into a local.
void InventoryUserUIInterface_RemoveEntries_lambda_9f0262da(ListOwner60* owner, void* subject)
{
    uint32_t count = 0;
    CountContext context = {subject, &count, owner};
    BSTArray_ConditionalRemove_lambda_af13aa08(owner->list, &context, 0);
}
}   // namespace ns_InventoryUserUIInterface_RemoveEntries_lambda_9f0262da

// @f4 0x140af6e70
namespace ns_InventoryUserUIInterface_UpdateInventory_Full_lambda_e104b686 {
extern "C" void BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear(void* self, uint8_t flag);
extern "C" void InventoryUserUIInterface_AddEntries_lambda_e104b686(void* self, void* a, void* b);

extern "C" void InventoryUserUIInterface_UpdateInventory_Full_lambda_e104b686(void* self, void* a, void* b)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear(p + 0x60, 1);
    InventoryUserUIInterface_AddEntries_lambda_e104b686(self, a, b);
    p[0x78] = 0;
}
}   // namespace ns_InventoryUserUIInterface_UpdateInventory_Full_lambda_e104b686

// @f4 0x140af6ec0
namespace ns_InventoryUserUIInterface_UpdateInventory_Partial_InventoryUserUIUtils {
// InventoryUserUIInterface::UpdateInventory_Partial<<lambda_0589...>,InventoryUserUIUtils::ItemSorter> (src: PC_PDB_2019 0x140af6ec0)
class TESForm
{
public:
    char pad[0x1a];
    unsigned char formType;   // +0x1a
};

template <class T> class FormArray
{
public:
    T* begin() const { return size == 0 ? NULL : data; }
    T* end() const { return size == 0 ? NULL : data + size; }
    T* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};

namespace InventoryUserUIUtils { class ItemSorter { public: char data[0xa0]; }; }

struct Caller { char data[8]; };

struct RemoveLambda { };

struct FormFlags
{
    const FormArray<TESForm*>* pForms;
    bool* pbWeapon;
    bool* pbArmor;
};

class InventoryUserUIInterface;

struct ConditionalRemoveLambda
{
    ConditionalRemoveLambda(FormFlags& arFlags, int& arCount, InventoryUserUIInterface* apThis) : pFlags(&arFlags), piCount(&arCount), pThis(apThis) {}
    FormFlags* pFlags;
    int* piCount;
    InventoryUserUIInterface* pThis;
};

struct AddLambda
{
    AddLambda(const FormArray<TESForm*>& arForms, bool& arWeapon, bool& arArmor, Caller& arCaller) : pForms(&arForms), pbWeapon(&arWeapon), pbArmor(&arArmor), pCaller(&arCaller) {}
    const FormArray<TESForm*>* pForms;
    bool* pbWeapon;
    bool* pbArmor;
    Caller* pCaller;
};

class EntryArray
{
public:
    // BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>::ConditionalRemove<lambda>
    void BSTArray_ConditionalRemove_lambda_af13aa08(const ConditionalRemoveLambda& arFunc, unsigned int auiStart);
    char data[0x18];
};

class InventoryUserUIInterface
{
public:
    void UpdateInventory_Partial(const FormArray<TESForm*>& arForms, Caller& arCaller, InventoryUserUIUtils::ItemSorter& arSorter);
    void RemoveEntries(const RemoveLambda& arFunc); // RemoveEntries<lambda>
    void AddEntries(const AddLambda& arFunc, InventoryUserUIUtils::ItemSorter& arSorter); // AddEntries<lambda,ItemSorter>
    char pad00[0x60];
    EntryArray kEntries;   // +0x60
    bool bDirty;                     // +0x78
};

void InventoryUserUIInterface::UpdateInventory_Partial(const FormArray<TESForm*>& arForms, Caller& arCaller, InventoryUserUIUtils::ItemSorter& arSorter)
{
    bool shouldUpdateWeaponData = false;
    bool shouldUpdateArmorData = false;
    for (TESForm* const* it = arForms.begin(), * const* last = arForms.end(); it != last; ++it)
    {
        if (*it)
        {
            shouldUpdateWeaponData = shouldUpdateWeaponData || (*it)->formType == 0x2b || (*it)->formType == 0x1d;
            shouldUpdateArmorData = shouldUpdateArmorData || (*it)->formType == 0x1d;
        }
    }
    RemoveEntries(RemoveLambda());
    {
        FormFlags kFlags = { &arForms, &shouldUpdateWeaponData, &shouldUpdateArmorData };
        int iCount = 0;
        kEntries.BSTArray_ConditionalRemove_lambda_af13aa08(ConditionalRemoveLambda(kFlags, iCount, this), 0);
    }
    AddEntries(AddLambda(arForms, shouldUpdateWeaponData, shouldUpdateArmorData, arCaller), arSorter);
    bDirty = false;
}
}   // namespace ns_InventoryUserUIInterface_UpdateInventory_Partial_InventoryUserUIUtils

// @f4 0x140af6ff0
namespace ns_BSScrapArray_BSTTuple_unsigned_int_float_ctor_InventoryUserUIInterface {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSTTuple_unsigned_int_float_ctor_InventoryUserUIInterface();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSTTuple_unsigned_int_float_ctor_InventoryUserUIInterface()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_unsigned_int_float_ctor_InventoryUserUIInterface

// @f4 0x140af7020
namespace ns_BSScrapArray_BSTTuple_BGSInventoryItem_unsigned_int_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSTTuple_BGSInventoryItem_unsigned_int_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSTTuple_BGSInventoryItem_unsigned_int_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_BGSInventoryItem_unsigned_int_ctor

// @f4 0x140af7050
namespace ns_BSScrapArray_BSStringT_char_1_DynamicMemoryManagementPol_ctor_InventoryUserUIInterface {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSStringT_char_1_DynamicMemoryManagementPol_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSStringT_char_1_DynamicMemoryManagementPol_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSStringT_char_1_DynamicMemoryManagementPol_ctor_InventoryUserUIInterface

// @f4 0x140af7080
namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_ctor_InventoryUserUIInterface {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_ctor_InventoryUserUIInterface

// @f4 0x140af70b0
namespace ns_BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_ctor_InventoryUserUIInterface {
class TESForm;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTTuple<float, TESForm*>.  src: PC_PDB_2019 (class name)
struct Unknown_Tuple {
    Unknown_Tuple(const Unknown_Tuple& other) : first(other.first), second(other.second) {}

    float first;
    TESForm* second;
};

// A BSTArray<BSTTuple<float, TESForm*> >.  src: PC_PDB_2019 0x140af70b0
class Unknown_Array {
public:
    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(Unknown_Tuple));
    }

    const Unknown_Tuple* begin() const
    {
        const Unknown_Tuple* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const Unknown_Tuple*>(allocator.data);
        }
        return first;
    }
    const Unknown_Tuple* end() const
    {
        const Unknown_Tuple* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown_Tuple*>(allocator.data) + base.size;
        }
        return last;
    }

    void Add(const Unknown_Tuple& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Tuple));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Tuple*>(allocator.data) + index) Unknown_Tuple(item);
        }
    }

    // The copy constructor.  src: PC_PDB_2019 0x140af70b0
    Unknown_Array* BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_ctor_InventoryUserUIInterface(const Unknown_Array& aCopy);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown_Array* Unknown_Array::BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_ctor_InventoryUserUIInterface(const Unknown_Array& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    const Unknown_Tuple* item = aCopy.begin();
    const Unknown_Tuple* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_ctor_InventoryUserUIInterface

// @f4 0x140af71a0
namespace ns_BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_ctor_InventoryUserUIInterface_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_ctor_InventoryUserUIInterface_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_ctor_InventoryUserUIInterface_2

// @f4 0x140af71c0
namespace ns_BSTArray_ctor_BSTTuple_BGSInventoryItem {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ctor_BSTTuple_BGSInventoryItem();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ctor_BSTTuple_BGSInventoryItem()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ctor_BSTTuple_BGSInventoryItem

// @f4 0x140af71f0
namespace ns_BSTArray_ctor_InventoryUserUIInterface {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ctor_InventoryUserUIInterface();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ctor_InventoryUserUIInterface()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ctor_InventoryUserUIInterface

// @f4 0x140af7320
namespace ns_Scaleform_Ptr_Scaleform_GFx_Movie_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_Movie_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Movie_ctor

// @f4 0x140af7360
namespace ns_BGSInventoryInterface_EquippedItemData_ctor {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned short u18;
};

void BGSObjectInstance_ctor_TESForm(Object*, unsigned int, unsigned int);

Object* BGSInventoryInterface_EquippedItemData_ctor(Object* apThis)
{
	BGSObjectInstance_ctor_TESForm(apThis, 0, 0);
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace ns_BGSInventoryInterface_EquippedItemData_ctor

// @f4 0x140af7390
namespace ns_InventoryUserUIUtils_ItemChangeComparator_ctor_InventoryUserUIInterface_2 {
struct ValueBlock;

// Copies the first part (to +0x18).
void BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_ctor_InventoryUserUIInterface(ValueBlock* a_this, const ValueBlock* a_other);

// A first part copied by BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_ctor_InventoryUserUIInterface, then thirty-two 4-byte values.
struct ValueBlock
{
	uint64_t unk00;      // 00
	uint64_t unk08;      // 08
	uint64_t unk10;      // 10
	uint32_t m_value18;  // 18
	uint32_t m_value1C;  // 1C
	uint32_t m_value20;  // 20
	uint32_t m_value24;  // 24
	uint32_t m_value28;  // 28
	uint32_t m_value2C;  // 2C
	uint32_t m_value30;  // 30
	uint32_t m_value34;  // 34
	uint32_t m_value38;  // 38
	uint32_t m_value3C;  // 3C
	uint32_t m_value40;  // 40
	uint32_t m_value44;  // 44
	uint32_t m_value48;  // 48
	uint32_t m_value4C;  // 4C
	uint32_t m_value50;  // 50
	uint32_t m_value54;  // 54
	uint32_t m_value58;  // 58
	uint32_t m_value5C;  // 5C
	uint32_t m_value60;  // 60
	uint32_t m_value64;  // 64
	uint32_t m_value68;  // 68
	uint32_t m_value6C;  // 6C
	uint32_t m_value70;  // 70
	uint32_t m_value74;  // 74
	uint32_t m_value78;  // 78
	uint32_t m_value7C;  // 7C
	uint32_t m_value80;  // 80
	uint32_t m_value84;  // 84
	uint32_t m_value88;  // 88
	uint32_t m_value8C;  // 8C
	uint32_t m_value90;  // 90
	uint32_t m_value94;  // 94

	ValueBlock* InventoryUserUIUtils_ItemChangeComparator_ctor_InventoryUserUIInterface_2(const ValueBlock* a_other);
};

// Copy assignment written out: the first part, then each value; returns this.
ValueBlock* ValueBlock::InventoryUserUIUtils_ItemChangeComparator_ctor_InventoryUserUIInterface_2(const ValueBlock* a_other)
{
	BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_ctor_InventoryUserUIInterface(this, a_other);
	m_value18 = a_other->m_value18;
	m_value1C = a_other->m_value1C;
	m_value20 = a_other->m_value20;
	m_value24 = a_other->m_value24;
	m_value28 = a_other->m_value28;
	m_value2C = a_other->m_value2C;
	m_value30 = a_other->m_value30;
	m_value34 = a_other->m_value34;
	m_value38 = a_other->m_value38;
	m_value3C = a_other->m_value3C;
	m_value40 = a_other->m_value40;
	m_value44 = a_other->m_value44;
	m_value48 = a_other->m_value48;
	m_value4C = a_other->m_value4C;
	m_value50 = a_other->m_value50;
	m_value54 = a_other->m_value54;
	m_value58 = a_other->m_value58;
	m_value5C = a_other->m_value5C;
	m_value60 = a_other->m_value60;
	m_value64 = a_other->m_value64;
	m_value68 = a_other->m_value68;
	m_value6C = a_other->m_value6C;
	m_value70 = a_other->m_value70;
	m_value74 = a_other->m_value74;
	m_value78 = a_other->m_value78;
	m_value7C = a_other->m_value7C;
	m_value80 = a_other->m_value80;
	m_value84 = a_other->m_value84;
	m_value88 = a_other->m_value88;
	m_value8C = a_other->m_value8C;
	m_value90 = a_other->m_value90;
	m_value94 = a_other->m_value94;
	return this;
}
}   // namespace ns_InventoryUserUIUtils_ItemChangeComparator_ctor_InventoryUserUIInterface_2

// @f4 0x140af74a0
namespace ns_MainStatusHandler_ctor_InventoryUserUIInterface {
extern void* MainStatusHandler_vftable[];
void MainStatus_RegisterForStageEvents(void* apThis);

void** MainStatusHandler_ctor_InventoryUserUIInterface(void** apThis)
{
	*apThis = MainStatusHandler_vftable;
	MainStatus_RegisterForStageEvents(apThis);
	return apThis;
}
}   // namespace ns_MainStatusHandler_ctor_InventoryUserUIInterface

// @f4 0x140af74d0
namespace ns_BSScrapArray_BSTTuple_unsigned_int_float_dtor {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<uint,float>, BSScrapArrayAllocator>
struct BSTTupleUintFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_unsigned_int_float_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleUintFloatArrayScrap::BSScrapArray_BSTTuple_unsigned_int_float_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_unsigned_int_float_dtor

// @f4 0x140af7500
namespace ns_BSScrapArray_BSTTuple_BGSInventoryItem_unsigned_int_dtor {
struct BSTTupleBGSInventoryItemUint;  // BSTTuple<BGSInventoryItem*,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<BGSInventoryItem*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSInventoryItemUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_BGSInventoryItem_unsigned_int_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBGSInventoryItemUintArrayScrap::BSScrapArray_BSTTuple_BGSInventoryItem_unsigned_int_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_BGSInventoryItem_unsigned_int_dtor

// @f4 0x140af7540
namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_dtor {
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

    void BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_dtor

// @f4 0x140af7570
namespace ns_BSTArray_dtor_BGSInventoryItem_uint {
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

    void BSTArray_dtor_BGSInventoryItem();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_BGSInventoryItem()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_BGSInventoryItem_uint

// @f4 0x140af75a0
namespace ns_BSTArray_dtor_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_dtor_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator(int64_t argument1)
{
  int64_t value1;
  int64_t *value2;
  uint64_t value3;

  value2 = *(int64_t **)(argument1 + 8);
  if (value2 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value3 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        value1 = *value2;
        if (value1 != 0) {
          if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
          }
          MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value1), (uint64_t)(0));
          *value2 = 0;
        }
        value2 = value2 + 2;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x18));
  return;
}
}   // namespace ns_BSTArray_dtor_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator

// @f4 0x140af76c0
namespace ns_BSTCachedCalculation_lambda_6e506556_dtor {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: reasoned name. An optional intrusively counted pointer at +8 with its flag at +0x10.
struct OptionalIntrusivePtrF10 {
    char unk00[8];
    IntrusiveCountedObject* object;  // 08
    bool present;                    // 10
};

// src: reasoned name (one instance of an optional reset template). Drops the counted reference when one is held
// (deleting the object at zero) and clears the flag.
void BSTCachedCalculation_lambda_6e506556_dtor(OptionalIntrusivePtrF10* optional)
{
    if (optional->present) {
        IntrusiveCountedObject* object = optional->object;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
        optional->present = false;
    }
}
}   // namespace ns_BSTCachedCalculation_lambda_6e506556_dtor

// @f4 0x140af7700
namespace ns_BSTOptional_BGSObjectInstanceT_TESObjectWEAP_dtor {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: reasoned name. An optional intrusively counted pointer at +8 with its flag at +0x10.
struct OptionalIntrusivePtrF10 {
    char unk00[8];
    IntrusiveCountedObject* object;  // 08
    bool present;                    // 10
};

// src: reasoned name (one instance of an optional reset template). Drops the counted reference when one is held
// (deleting the object at zero) and clears the flag.
void BSTOptional_BGSObjectInstanceT_TESObjectWEAP_dtor(OptionalIntrusivePtrF10* optional)
{
    if (optional->present) {
        IntrusiveCountedObject* object = optional->object;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
        optional->present = false;
    }
}
}   // namespace ns_BSTOptional_BGSObjectInstanceT_TESObjectWEAP_dtor

// @f4 0x140af7770
namespace ns_MainStatusHandler_dtor_InventoryUserUIInterface {
extern void* MainStatusHandler_vftable[];
extern void* BSTEventSink_MainStatus_StageEvent_vftable[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void MainStatusHandler_dtor_InventoryUserUIInterface(void** apThis)
{
	*apThis = MainStatusHandler_vftable;
	MainStatus_UnregisterForStageEvents(apThis);
	*apThis = BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_MainStatusHandler_dtor_InventoryUserUIInterface

// @f4 0x140af78f0
namespace ns_BSTCachedCalculation_lambda_6e506556_operator_call {
struct RefObj
{
    virtual ~RefObj() throw();
    long refCount;      // 0x8
};

struct Holder
{
    void* first;                // 0x0
    RefObj* obj;      // 0x8
};

struct Target;

void* BGSInventoryItem_GetInstanceData(Target** src, int arg) throw();
Holder* BGSObjectInstance_ctor_TESForm(Holder* out, void* a, void* b) throw();
void BGSObjectInstance_ctor(void* self, Holder* value) throw();
void BGSObjectInstance_operator_assign(void* self, Holder* value) throw();

struct LazyHolder
{
    Holder value;     // 0x0
    bool valid;                 // 0x10
    Target*** src;    // 0x18
    uint32_t* index;            // 0x20

    LazyHolder* BSTCachedCalculation_lambda_6e506556_operator_call();
};

static inline void Release(RefObj* o)
{
    if (o && _InterlockedDecrement(&o->refCount) == 0)
        delete o;
}

LazyHolder* LazyHolder::BSTCachedCalculation_lambda_6e506556_operator_call()
{
    if (!valid)
    {
        Holder tmp;
        Holder made;
        Target* t = **src;
        Holder* h = BGSObjectInstance_ctor_TESForm(&tmp, t, BGSInventoryItem_GetInstanceData(*src, *index));
        BGSObjectInstance_ctor_TESForm(&made, h->first, h->obj);
        Release(tmp.obj);
        if (valid)
            BGSObjectInstance_operator_assign(this, &made);
        else
        {
            BGSObjectInstance_ctor(this, &made);
            valid = true;
        }
        Release(made.obj);
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_6e506556_operator_call

// @f4 0x140af79b0
namespace ns_BGSObjectInstanceT_TESObjectWEAP_scalar_deleting_dtor {
// Releases a held reference-counted object and optionally frees the holder.

extern MemoryManager MemoryManager_Instance_cbuffer;

struct RefCountedObject
{
    virtual void DeleteThis(unsigned int a_flags);
    long refCount;
};

struct RefHolder
{
    void* owner;
    RefCountedObject* object;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, unsigned int* a_state);

RefHolder* BGSObjectInstanceT_TESObjectWEAP_scalar_deleting_dtor(RefHolder* a_this, unsigned int a_flags)
{
    RefCountedObject* object = a_this->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis(1);
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(a_this, false);
    }
    return a_this;
}
}   // namespace ns_BGSObjectInstanceT_TESObjectWEAP_scalar_deleting_dtor

// @f4 0x140af7a20
namespace ns_MainStatusHandler_scalar_deleting_dtor_InventoryUserUIInterface {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char MainStatusHandler_vftable[];
    extern char BSTEventSink_MainStatus_StageEvent_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void MainStatus_UnregisterForStageEvents(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct MainStatusHandler_scalar_deleting_dtor_InventoryUserUIInterface {
    void* vptr;

    MainStatusHandler_scalar_deleting_dtor_InventoryUserUIInterface(int flag);
};

MainStatusHandler_scalar_deleting_dtor_InventoryUserUIInterface::MainStatusHandler_scalar_deleting_dtor_InventoryUserUIInterface(int flag)
{
    vptr = MainStatusHandler_vftable;
    MainStatus_UnregisterForStageEvents(this);
    vptr = BSTEventSink_MainStatus_StageEvent_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_MainStatusHandler_scalar_deleting_dtor_InventoryUserUIInterface

// @f4 0x140af7a90
namespace ns_BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_Add {
// BSTTuple<float,TESForm*>
struct BSTTupleFloatTESForm {
    BSTTupleFloatTESForm(const BSTTupleFloatTESForm& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint64_t value1;
};

// BSTArray<BSTTuple<float,TESForm*>, BSTArrayHeapAllocator>
struct BSTTupleFloatTESFormArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleFloatTESForm& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleFloatTESFormArray::Add(const BSTTupleFloatTESForm& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleFloatTESForm));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleFloatTESForm*>(data)[index]) BSTTupleFloatTESForm(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_Add

// @f4 0x140af7af0
namespace ns_BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_AddUninitialized {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_AddUninitialized(HeapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace ns_BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140af7b30
namespace ns_BSTArray_AddUninitialized_BGSInventoryItem_uint {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BGSInventoryItem_uint(ScrapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSInventoryItem_uint

// @f4 0x140af7b70
namespace ns_Scaleform_GFx_Value_ChangeType {
class ObjectInterface;

struct ScriptValue {
    ObjectInterface* objectInterface;
    uint32_t flags;
    void* data;

    bool IsManagedValue() const { return ((flags >> 6) & 1) != 0; }
};

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface* objectInterface, ScriptValue* value, void* data);

// Changes the value's type, releasing a managed value first.
void Scaleform_GFx_Value_ChangeType(ScriptValue* value, uint32_t type) {
    if (value->IsManagedValue()) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value->objectInterface, value, value->data);
        value->objectInterface = 0;
    }
    value->flags = type;
}
}   // namespace ns_Scaleform_GFx_Value_ChangeType

// @f4 0x140af7bc0
namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Clear

// @f4 0x140af7bf0
namespace ns_BSTArray_Clear_BGSInventoryItem_uint {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BGSInventoryItem(bool enable);
};

void NiCamera::BSTArray_Clear_BGSInventoryItem(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSInventoryItem_uint

// @f4 0x140af7c20
namespace ns_BSTArray_Clear_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_Clear_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator(int64_t argument1,char argument2)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;

  destination2 = *(int64_t **)(argument1 + 8);
  if (destination2 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value3 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
          }
          MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 2;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (argument2 != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_Clear_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator

// @f4 0x140af7ce0
namespace ns_BSTOptional_BGSObjectInstanceT_TESObjectWEAP_ClearValue {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: reasoned name. An optional intrusively counted pointer at +8 with its flag at +0x10.
struct OptionalIntrusivePtrF10 {
    char unk00[8];
    IntrusiveCountedObject* object;  // 08
    bool present;                    // 10
};

// src: reasoned name (one instance of an optional reset template). Drops the counted reference when one is held
// (deleting the object at zero) and clears the flag.
void BSTOptional_BGSObjectInstanceT_TESObjectWEAP_ClearValue(OptionalIntrusivePtrF10* optional)
{
    if (optional->present) {
        IntrusiveCountedObject* object = optional->object;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
        optional->present = false;
    }
}
}   // namespace ns_BSTOptional_BGSObjectInstanceT_TESObjectWEAP_ClearValue

// @f4 0x140af7d30
namespace ns_BSTOptional_BGSObjectInstanceT_TESObjectWEAP_Create {
// src: reasoned name. An optional value constructed in place, with its flag at +0x10.
struct OptionalPlacedF10 {
    char value[0x10];  // 00
    bool present;       // 10
};

void BGSObjectInstance_ctor(OptionalPlacedF10* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void BSTOptional_BGSObjectInstanceT_TESObjectWEAP_Create(OptionalPlacedF10* optional)
{
    if (optional) {
        BGSObjectInstance_ctor(optional);
    }
    optional->present = true;
}
}   // namespace ns_BSTOptional_BGSObjectInstanceT_TESObjectWEAP_Create

// @f4 0x140af7d80
namespace ns_BSTArray_DestructItems_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();

template<class Char, int MaxLength> class DynamicMemoryManagementPol {};
template<class Char, int MaxLength, template<class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
    Char* pString;
    unsigned short sLen, sMaxLen;
public:
    ~BSStringT() {
        Char* buffer = pString;
        if (buffer) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, false);
            pString = 0;
        }
    }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    unsigned capacity;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140af7d80
void BSTArray<String, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    String* item = static_cast<String*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~String();
}
}   // namespace ns_BSTArray_DestructItems_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator

// @f4 0x140af7e00
namespace ns_BSTOptional_BGSObjectInstanceT_TESObjectWEAP_DestructValue {
// src: reasoned name. A counted object (count at +8, deleted through its virtual destructor at zero).
class OptionalCountedObject {
public:
    virtual ~OptionalCountedObject();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An optional counted reference: the reference at +0x8 and the present flag at +0x10.
struct OptionalCountedRef_8_10 {
    char unk00[0x8];
    OptionalCountedObject* object;  // 8
    bool present;                   // 10
};

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Releases the
// reference and marks the optional empty.
void BSTOptional_BGSObjectInstanceT_TESObjectWEAP_DestructValue(OptionalCountedRef_8_10* optional)
{
    OptionalCountedObject* held = optional->object;
    if (held) {
        held->DecRef();
    }
    optional->present = false;
}
}   // namespace ns_BSTOptional_BGSObjectInstanceT_TESObjectWEAP_DestructValue

// @f4 0x140af7e70
namespace ns_Scaleform_GFx_Value_GetMember {
struct Object {
    void* unknown000;
    uint32_t unknown008;
    uint8_t unknown00c[4];
    void* unknown010;
};

void Scaleform_GFx_Value_ObjectInterface_GetMember(void* object, void* target, void* source, void* context, bool condition);

void Scaleform_GFx_Value_GetMember(Object* object, void* source, void* context)
{
    uint32_t flags = object->unknown008;
    void* destination = object->unknown010;
    void* target = object->unknown000;
    Scaleform_GFx_Value_ObjectInterface_GetMember(target, destination, source, context, (flags & 0x8f) == 0xa);
}
}   // namespace ns_Scaleform_GFx_Value_GetMember

// @f4 0x140af7f20
namespace ns_BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_InitialReserve {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x10 bytes
// through a temporary heap-allocator functor.
void BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_InitialReserve(HeapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0x10);
}
}   // namespace ns_BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140af7fc0
namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_MoveItems {
struct InventoryUserUIInterfaceEntry;  // InventoryUserUIInterfaceEntry

// BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>
struct InventoryUserUIInterfaceEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void InventoryUserUIInterfaceEntryArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 32  /* sizeof(InventoryUserUIInterfaceEntry) */);
}
}   // namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_MoveItems

// @f4 0x140af8010
namespace ns_MainStatusHandler_ProcessEvent_InventoryUserUIInterface {
void InitResistanceActorValuePointers(void* owner, const uint32_t* event);  // handles the event

// src: reasoned name. Passes events of type 2 to 0x140af1700; returns 0.
uint32_t MainStatusHandler_ProcessEvent_InventoryUserUIInterface(void* owner, const uint32_t* event)
{
    if (*event == 2) {
        InitResistanceActorValuePointers(owner, event);
    }
    return 0;
}
}   // namespace ns_MainStatusHandler_ProcessEvent_InventoryUserUIInterface

// @f4 0x140af8060
namespace ns_ActorValue_QMAGIC_RESISTANCE {
// src: reasoned name. What the getter returns: a record whose word at +0x2f8 is wanted.
struct GotRecord2f8 {
    char unk00[0x2f8];
    void* field;  // 2f8
};

GotRecord2f8* BSTSingletonImplicit_ActorValue_QInstance(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x2f8 of the source's record.
void* ActorValue_QMAGIC_RESISTANCE(void* source)
{
    return BSTSingletonImplicit_ActorValue_QInstance(source)->field;
}
}   // namespace ns_ActorValue_QMAGIC_RESISTANCE

// @f4 0x140af81c0
namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_RemoveAt {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class InventoryUserUIInterfaceEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140af81c0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<InventoryUserUIInterfaceEntry> BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<InventoryUserUIInterfaceEntry>);
}   // namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140af8250
namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class InventoryUserUIInterfaceEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void RemoveFast(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140af8250
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveFast(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    RemoveFast(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<InventoryUserUIInterfaceEntry> BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<InventoryUserUIInterfaceEntry>);
}   // namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x140af82c0
namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_RemoveFast_uint {
extern void BSTArray_DestructItems_InventoryUserUIInterfaceEntry(void* self, uint32_t index, uint32_t count);

void BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_RemoveFast(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    BSTArray_DestructItems_InventoryUserUIInterfaceEntry(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x20);
    base->size -= count;
}
}   // namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x140af8340
namespace ns_Scaleform_GFx_Value_SetInt {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VTC_ManagedBit = 0x40
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    // Scaleform::GFx::Value::SetInt  // src: modding community (Buffout 4 PDB)
    void SetInt(int32_t v);

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// src: modding community (Buffout 4 PDB)
void Scaleform::GFx::Value::SetInt(int32_t v)
{
    if (IsManagedValue()) {
        ReleaseManagedValue();
    }
    Type = VT_Int;
    mValue.IValue = v;
}
}   // namespace ns_Scaleform_GFx_Value_SetInt

// @f4 0x140af83a0
namespace ns_Scaleform_GFx_Value_SetMember {
struct ObjectInterface;
struct ScriptValue
{
    ObjectInterface* objectInterface;
    enum ValueType { DisplayObject = 10, TypeMask = 0x8f } type;
    void* objectData;
};

bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface* objectInterface, void* objectData,
                   const char* name, ScriptValue* result, bool displayObject);

bool Scaleform_GFx_Value_SetMember(const ScriptValue* object, const char* name, ScriptValue* result)
{
    const uint32_t type = object->type;
    return Scaleform_GFx_Value_ObjectInterface_SetMember(object->objectInterface, object->objectData, name, result,
                         (type & ScriptValue::TypeMask) == ScriptValue::DisplayObject);
}
}   // namespace ns_Scaleform_GFx_Value_SetMember

// @f4 0x140af83d0
namespace ns_Scaleform_GFx_Value_SetNumber {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VTC_ManagedBit = 0x40
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    // Scaleform::GFx::Value::SetNumber  // src: modding community (Buffout 4 PDB)
    void SetNumber(double v);

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// src: modding community (Buffout 4 PDB)
void Scaleform::GFx::Value::SetNumber(double v)
{
    if (IsManagedValue()) {
        ReleaseManagedValue();
    }
    Type = VT_Number;
    mValue.NValue = v;
}
}   // namespace ns_Scaleform_GFx_Value_SetNumber

// @f4 0x140af8430
namespace ns_BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_SetSize {
// The same machine code as BSTArray<BSTTuple<BGSKeyword*,bool>,BSTArrayHeapAllocator>::SetSize(uint) (0x1400dd3a0); the declarations below are named after that copy's types.

struct BSTTupleBGSKeywordBool;  // BSTTuple<BGSKeyword*,bool>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBGSKeywordBoolArray::BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_SetSize

// @f4 0x140af84c0
namespace ns_Scaleform_GFx_Value_SetString {
uint64_t Scaleform_GFx_Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_Value_SetString(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    if (!((static_cast<uint8_t>((value1 >> 6)) & 1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value3, arg1, value2);
        *reinterpret_cast<uint64_t*>(arg1) = 0;
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 6;
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 6;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    return;
}
}   // namespace ns_Scaleform_GFx_Value_SetString

// @f4 0x140af8520
namespace ns_BSTOptional_BGSObjectInstanceT_TESObjectWEAP_SetValue {
struct TESForm;
struct InstanceData;
struct ObjectInstance
{
    TESForm* form;
    InstanceData* data;
};

void BGSObjectInstance_ctor(ObjectInstance* destination, const ObjectInstance& source);
void BGSObjectInstance_operator_assign(ObjectInstance* destination, const ObjectInstance& source);

struct OptionalObjectInstance
{
    ObjectInstance instance;
    bool engaged;

    void BSTOptional_BGSObjectInstanceT_TESObjectWEAP_SetValue(const ObjectInstance& source);
};

void OptionalObjectInstance::BSTOptional_BGSObjectInstanceT_TESObjectWEAP_SetValue(const ObjectInstance& source)
{
    if (engaged)
        return BGSObjectInstance_operator_assign(&instance, source);

    BGSObjectInstance_ctor(&instance, source);
    engaged = true;
}
}   // namespace ns_BSTOptional_BGSObjectInstanceT_TESObjectWEAP_SetValue

// @f4 0x142a822d0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_InventoryUserUIInterface {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_InventoryUserUIInterface();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_InventoryUserUIInterface() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_InventoryUserUIInterface);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_InventoryUserUIInterface

// @f4 0x142a82300
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_InventoryUserUIInterface {
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void BSReadWriteLock_ctor(void *object);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_InventoryUserUIInterface() { BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock); }
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_InventoryUserUIInterface

// @f4 0x142a82310
namespace ns_init_InventoryUserUIInterface_INVALID_ENTRY {
extern int BSUntypedPointerHandle_21_5_hNull;
extern unsigned char InventoryUserUIInterface_INVALID_ENTRY[];
extern unsigned char InventoryUserUIInterface_INVALID_ENTRY_usStackIndexA_iSize[];
extern unsigned int InventoryUserUIInterface_INVALID_ENTRY_usStackIndexA_ExtendedBuffer_Core_uiAllocSize;
void InventoryInterface_Handle_ctor_TESBoundObject(void*, void*, int);
void InventoryUserUIInterfaceEntry_AddStackID(void*, int);
void BSTArrayBase_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_InventoryUserUIInterface_INVALID_ENTRY();

void init_InventoryUserUIInterface_INVALID_ENTRY()
{
    {
        int tmp;
        tmp = BSUntypedPointerHandle_21_5_hNull;
        InventoryInterface_Handle_ctor_TESBoundObject(InventoryUserUIInterface_INVALID_ENTRY, &tmp, 0);
    }
    InventoryUserUIInterface_INVALID_ENTRY_usStackIndexA_ExtendedBuffer_Core_uiAllocSize = 0x80000000;
    BSTArrayBase_ctor(InventoryUserUIInterface_INVALID_ENTRY_usStackIndexA_iSize);
    InventoryUserUIInterfaceEntry_AddStackID(InventoryUserUIInterface_INVALID_ENTRY, 0);
    atexit_atonexit(atexit_InventoryUserUIInterface_INVALID_ENTRY);
}
}   // namespace ns_init_InventoryUserUIInterface_INVALID_ENTRY

// @f4 0x142a82400
namespace ns_init_DEG_15_InventoryUserUIInterface {
extern float DEG_1_InventoryUserUIInterface;
extern float DEG_15_InventoryUserUIInterface;

// Derives one global setting from another at startup.
void init_DEG_15_InventoryUserUIInterface()
{
    DEG_15_InventoryUserUIInterface = DEG_1_InventoryUserUIInterface * 15.0f;
}
}   // namespace ns_init_DEG_15_InventoryUserUIInterface

// @f4 0x142a82420
namespace ns_init_DEG_1_InventoryUserUIInterface {
extern float DEG_TO_RAD_InventoryUserUIInterface;
extern float DEG_1_InventoryUserUIInterface;

void init_DEG_1_InventoryUserUIInterface()
{
    DEG_1_InventoryUserUIInterface = DEG_TO_RAD_InventoryUserUIInterface;
}
}   // namespace ns_init_DEG_1_InventoryUserUIInterface

// @f4 0x142a82440
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_InventoryUserUIInterface {
extern unsigned char EmptyIdentifierSC_InventoryUserUIInterface[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_InventoryUserUIInterface()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_InventoryUserUIInterface, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_InventoryUserUIInterface

// @f4 0x142a82450
namespace ns_init_Resistances {
// InventoryUserUIInterface.cpp: builds the table of resistances shown in the UI,
// each entry pairing an actor value with the perk that grants immunity to it.

class ActorValueInfo;
class BGSDefaultObject;
struct Perk;

// src: PDB 1.10.155
struct ActorValue
{
	ActorValueInfo* pABSORB_CHANCE;
	ActorValueInfo* pACTION_POINTS;
	ActorValueInfo* pAGGRESSION;
	ActorValueInfo* pAGILITY;
	ActorValueInfo* pAIM_STABILITY;
	ActorValueInfo* pALCHEMY;
	ActorValueInfo* pANIMATION_MULT;
	ActorValueInfo* pARMOR_PERKS;
	ActorValueInfo* pASSISTANCE;
	ActorValueInfo* pATTACK_DAMAGE_MULT;
	ActorValueInfo* pBLINDNESS;
	ActorValueInfo* pBLOCK;
	ActorValueInfo* pBLOODY_MESS;
	ActorValueInfo* pBOW_SPEED_BONUS;
	ActorValueInfo* pBOW_STAGGER_BONUS;
	ActorValueInfo* pBRAIN_CONDITION;
	ActorValueInfo* pCARRY_WEIGHT;
	ActorValueInfo* pCHARISMA;
	ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
	ActorValueInfo* pCONFIDENCE;
	ActorValueInfo* pCRITICAL_CHANCE;
	ActorValueInfo* pDAMAGE_RESISTANCE;
	ActorValueInfo* pDEAFNESS;
	ActorValueInfo* pENCHANTING;
	ActorValueInfo* pENDURANCE;
	ActorValueInfo* pENDURANCE_CONDITION;
	ActorValueInfo* pEXPERIENCE;
	ActorValueInfo* pHEALTH;
	ActorValueInfo* pHEAL_RATE_MULT;
	ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
	ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
	ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
	ActorValueInfo* pINTELLIGENCE;
	ActorValueInfo* pINVISIBILITY;
	ActorValueInfo* pKARMA;
	ActorValueInfo* pLEFT_ATTACK_CONDITION;
	ActorValueInfo* pLEFT_ITEM_CHARGE;
	ActorValueInfo* pLEFT_MOBILITY_CONDITION;
	ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
	ActorValueInfo* pLOCKPICKING;
	ActorValueInfo* pLUCK;
	ActorValueInfo* pMASS;
	ActorValueInfo* pMELEE_DAMAGE;
	ActorValueInfo* pMORALITY;
	ActorValueInfo* pMOVEMENT_NOISE_MULT;
	ActorValueInfo* pNIGHT_EYE_BONUS;
	ActorValueInfo* pPERCEPTION;
	ActorValueInfo* pPERCEPTION_CONDITION;
	ActorValueInfo* pPICKPOCKET;
	ActorValueInfo* pPOISON_RESISTANCE;
	ActorValueInfo* pPOWER_ARMOR_BATTERY;
	ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;
	ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;
	ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;
	ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
	ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;
	ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
	ActorValueInfo* pRAD_HEALTH_MAX;
	ActorValueInfo* pRADS;
	ActorValueInfo* pFATIGUE_AP_MAX;
	ActorValueInfo* pFATIGUE;
	ActorValueInfo* pREFLECT_DAMAGE;
	ActorValueInfo* pRESTORE_CONDITION_RATE;
	ActorValueInfo* pRIGHT_ATTACK_CONDITION;
	ActorValueInfo* pRIGHT_ITEM_CHARGE;
	ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
	ActorValueInfo* pROTATION_SPEED_CONDITION;
	ActorValueInfo* pSHIELD_PERKS;
	ActorValueInfo* pSHOUT_RECOVERY_MULT;
	ActorValueInfo* pSNEAK;
	ActorValueInfo* pSPEECHCRAFT;
	ActorValueInfo* pSPEED_MULT;
	ActorValueInfo* pSTAMINA;
	ActorValueInfo* pSTRENGTH;
	ActorValueInfo* pSUSPICIOUS;
	ActorValueInfo* pTELEKINESIS;
	ActorValueInfo* pUNARMED_DAMAGE;
	ActorValueInfo* pVANS_PERK;
	ActorValueInfo* pWARD_POWER;
	ActorValueInfo* pWAITING_FOR_PLAYER;
	ActorValueInfo* pWATER_BREATHING;
	ActorValueInfo* pWATER_WALKING;
	ActorValueInfo* pWEAPON_SPEED_MULT;
	ActorValueInfo* pWEAP_RELOAD_SPEED_MULT;
	ActorValueInfo* pRESTORE_HEALTH_RATE;
	ActorValueInfo* pRESTORE_AP_RATE;
	ActorValueInfo* pAP_RATE_MULT;
	ActorValueInfo* pRESTORE_RADS_RATE;
	ActorValueInfo* pRADS_RATE_MULT;
	ActorValueInfo* pRESTORE_FATIGUE_RATE;
	ActorValueInfo* pFATIGUE_RATE_MULT;
	ActorValueInfo* pCONDITION_RATE_MULT;
	ActorValueInfo* pFIRE_RESISTANCE;
	ActorValueInfo* pELECTRICAL_RESISTANCE;
	ActorValueInfo* pFROST_RESISTANCE;
	ActorValueInfo* pMAGIC_RESISTANCE;
	ActorValueInfo* pRAD_INGESTION_RESISTANCE;
	ActorValueInfo* pRAD_EXPOSURE_RESISTANCE;
	ActorValueInfo* pENERGY;
	ActorValueInfo* pENERGY_RESISTANCE;
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

extern BGSDefaultObject PerkImmuneFire;
extern BGSDefaultObject PerkImmuneCold;
extern BGSDefaultObject PerkImmuneRadiation;
extern BGSDefaultObject PerkImmunePoison;

extern ActorValueInfo* Resistances;
extern BGSDefaultObject* Resistances_0_pImmunityPerk;
extern unsigned int Resistances_0_uiPosition;
extern ActorValueInfo* Resistances_1_pResistance;
extern BGSDefaultObject* Resistances_1_pImmunityPerk;
extern unsigned int Resistances_1_uiPosition;
extern ActorValueInfo* Resistances_2_pResistance;
extern BGSDefaultObject* Resistances_2_pImmunityPerk;
extern unsigned int Resistances_2_uiPosition;
extern ActorValueInfo* Resistances_3_pResistance;
extern BGSDefaultObject* Resistances_3_pImmunityPerk;
extern unsigned int Resistances_3_uiPosition;
extern ActorValueInfo* Resistances_4_pResistance;
extern BGSDefaultObject* Resistances_4_pImmunityPerk;
extern unsigned int Resistances_4_uiPosition;
extern ActorValueInfo* Resistances_5_pResistance;
extern BGSDefaultObject* Resistances_5_pImmunityPerk;
extern unsigned int Resistances_5_uiPosition;
extern ActorValueInfo* Resistances_6_pResistance;
extern BGSDefaultObject* Resistances_6_pImmunityPerk;
extern unsigned int Resistances_6_uiPosition;
extern ActorValueInfo* Resistances_7_pResistance;
extern BGSDefaultObject* Resistances_7_pImmunityPerk;
extern unsigned int Resistances_7_uiPosition;
extern ActorValueInfo* Resistances_8_pResistance;
extern BGSDefaultObject* Resistances_8_pImmunityPerk;
extern unsigned int Resistances_8_uiPosition;

// dynamic initializer for the resistance table
BGSDefaultObject* init_Resistances()
{
	ActorValueInfo* pDAMAGE_RESISTANCE;
	ActorValueInfo* pELECTRICAL_RESISTANCE;
	ActorValueInfo* pMAGIC_RESISTANCE;
	ActorValueInfo* pENERGY_RESISTANCE;
	ActorValueInfo* pRAD_INGESTION_RESISTANCE;
	ActorValueInfo* pRAD_EXPOSURE_RESISTANCE;
	ActorValueInfo* pFIRE_RESISTANCE;
	ActorValueInfo* pFROST_RESISTANCE;
	ActorValueInfo* pPOISON_RESISTANCE;

	pDAMAGE_RESISTANCE = BSTSingletonImplicit_ActorValue_QInstance()->pDAMAGE_RESISTANCE;
	Resistances_0_pImmunityPerk = nullptr;
	Resistances_0_uiPosition = 1;
	Resistances = pDAMAGE_RESISTANCE;

	pELECTRICAL_RESISTANCE = BSTSingletonImplicit_ActorValue_QInstance()->pELECTRICAL_RESISTANCE;
	Resistances_1_pImmunityPerk = nullptr;
	Resistances_1_uiPosition = 4;
	Resistances_1_pResistance = pELECTRICAL_RESISTANCE;

	pMAGIC_RESISTANCE = BSTSingletonImplicit_ActorValue_QInstance()->pMAGIC_RESISTANCE;
	Resistances_2_pImmunityPerk = nullptr;
	Resistances_2_uiPosition = 4;
	Resistances_2_pResistance = pMAGIC_RESISTANCE;

	pENERGY_RESISTANCE = BSTSingletonImplicit_ActorValue_QInstance()->pENERGY_RESISTANCE;
	Resistances_3_pImmunityPerk = nullptr;
	Resistances_3_uiPosition = 4;
	Resistances_3_pResistance = pENERGY_RESISTANCE;

	pRAD_INGESTION_RESISTANCE = BSTSingletonImplicit_ActorValue_QInstance()->pRAD_INGESTION_RESISTANCE;
	Resistances_4_pImmunityPerk = nullptr;
	Resistances_4_uiPosition = 6;
	Resistances_4_pResistance = pRAD_INGESTION_RESISTANCE;

	pRAD_EXPOSURE_RESISTANCE = BSTSingletonImplicit_ActorValue_QInstance()->pRAD_EXPOSURE_RESISTANCE;
	Resistances_5_uiPosition = 6;
	Resistances_5_pResistance = pRAD_EXPOSURE_RESISTANCE;
	Resistances_5_pImmunityPerk = &PerkImmuneRadiation;

	pFIRE_RESISTANCE = BSTSingletonImplicit_ActorValue_QInstance()->pFIRE_RESISTANCE;
	Resistances_6_uiPosition = 3;
	Resistances_6_pResistance = pFIRE_RESISTANCE;
	Resistances_6_pImmunityPerk = &PerkImmuneFire;

	pFROST_RESISTANCE = BSTSingletonImplicit_ActorValue_QInstance()->pFROST_RESISTANCE;
	Resistances_7_uiPosition = 5;
	Resistances_7_pResistance = pFROST_RESISTANCE;
	Resistances_7_pImmunityPerk = &PerkImmuneCold;

	pPOISON_RESISTANCE = BSTSingletonImplicit_ActorValue_QInstance()->pPOISON_RESISTANCE;
	Resistances_8_uiPosition = 2;
	Resistances_8_pResistance = pPOISON_RESISTANCE;
	Resistances_8_pImmunityPerk = &PerkImmunePoison;

	return &PerkImmunePoison;
}
}   // namespace ns_init_Resistances

// @f4 0x142a825c0
namespace ns_init_StatusHandler_InventoryUserUIInterface {
struct GlobalObject;
extern GlobalObject StatusHandler;
void MainStatus_RegisterForStageEvents(GlobalObject* object);
void atexit_StatusHandler_InventoryUserUIInterface();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_StatusHandler_InventoryUserUIInterface()
{
    MainStatus_RegisterForStageEvents(&StatusHandler);
    return atexit_atonexit(atexit_StatusHandler_InventoryUserUIInterface);
}
}   // namespace ns_init_StatusHandler_InventoryUserUIInterface

// @f4 0x142a825e0
namespace ns_init_bhkConvert_fBS2HkScaleSC_InventoryUserUIInterface {
extern float fHk2BSScaleSC_InventoryUserUIInterface;
extern float fBS2HkScaleSC_InventoryUserUIInterface;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_InventoryUserUIInterface()
{
    fBS2HkScaleSC_InventoryUserUIInterface = 1.0f / fHk2BSScaleSC_InventoryUserUIInterface;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_InventoryUserUIInterface

// @f4 0x142a82600
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_InventoryUserUIInterface {
extern float DEG_15_InventoryUserUIInterface;
extern float fMaxAngleToConsiderForwardC_InventoryUserUIInterface;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_InventoryUserUIInterface()
{
    fMaxAngleToConsiderForwardC_InventoryUserUIInterface = DEG_15_InventoryUserUIInterface;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_InventoryUserUIInterface

// @f4 0x142a82620
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_InventoryUserUIInterface {
extern float DEG_15_InventoryUserUIInterface;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_InventoryUserUIInterface;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_InventoryUserUIInterface()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_InventoryUserUIInterface = DEG_15_InventoryUserUIInterface;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_InventoryUserUIInterface

// @f4 0x142a82640
namespace ns_init_Movement_Constants_fSmallAngleS_InventoryUserUIInterface {
extern float DEG_1_InventoryUserUIInterface;
extern float fSmallAngleS_InventoryUserUIInterface;

void init_Movement_Constants_fSmallAngleS_InventoryUserUIInterface()
{
    fSmallAngleS_InventoryUserUIInterface = DEG_1_InventoryUserUIInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_InventoryUserUIInterface

// @f4 0x142a82660
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_InventoryUserUIInterface {
extern float DEG_1_InventoryUserUIInterface;
extern float fSmallAngleSpeedS_InventoryUserUIInterface;

void init_Movement_Constants_fSmallAngleSpeedS_InventoryUserUIInterface()
{
    fSmallAngleSpeedS_InventoryUserUIInterface = DEG_1_InventoryUserUIInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_InventoryUserUIInterface

// @f4 0x142a82680
namespace ns_init_bhkConvert_vBS2HkScaleSC_InventoryUserUIInterface {
extern float fBS2HkScaleSC_InventoryUserUIInterface;
extern float vBS2HkScaleSC_InventoryUserUIInterface;
extern float vBS2HkScaleSC_m128_f32_1_InventoryUserUIInterface;
extern float vBS2HkScaleSC_m128_f32_2_InventoryUserUIInterface;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_InventoryUserUIInterface()
{
    vBS2HkScaleSC_InventoryUserUIInterface = fBS2HkScaleSC_InventoryUserUIInterface;
    vBS2HkScaleSC_m128_f32_1_InventoryUserUIInterface = fBS2HkScaleSC_InventoryUserUIInterface;
    vBS2HkScaleSC_m128_f32_2_InventoryUserUIInterface = fBS2HkScaleSC_InventoryUserUIInterface;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_InventoryUserUIInterface

// @f4 0x142a826b0
namespace ns_init_bhkConvert_vHk2BSScaleSC_InventoryUserUIInterface {
extern float fHk2BSScaleSC_InventoryUserUIInterface;
extern float vHk2BSScaleSC_InventoryUserUIInterface;
extern float vHk2BSScaleSC_m128_f32_1_InventoryUserUIInterface;
extern float vHk2BSScaleSC_m128_f32_2_InventoryUserUIInterface;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_InventoryUserUIInterface()
{
    vHk2BSScaleSC_InventoryUserUIInterface = fHk2BSScaleSC_InventoryUserUIInterface;
    vHk2BSScaleSC_m128_f32_1_InventoryUserUIInterface = fHk2BSScaleSC_InventoryUserUIInterface;
    vHk2BSScaleSC_m128_f32_2_InventoryUserUIInterface = fHk2BSScaleSC_InventoryUserUIInterface;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_InventoryUserUIInterface

// @f4 0x142bcb710
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_InventoryUserUIInterface {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_InventoryUserUIInterface

// @f4 0x142bcb770
namespace ns_atexit_InventoryUserUIInterface_INVALID_ENTRY {
extern int InventoryUserUIInterface_INVALID_ENTRY_usStackIndexA_ExtendedBuffer_Core_uiAllocSize;
extern int InventoryUserUIInterface_INVALID_ENTRY_usStackIndexA_iSize;
extern unsigned char InventoryUserUIInterface_INVALID_ENTRY[];
extern void* InventoryUserUIInterface_INVALID_ENTRY_usStackIndexA_ExtendedBuffer_Core_Buffer_InternalA_0;
void InventoryInterface_Handle_dtor(void*);
void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_DestructItems(void*, int, int);
void BSTArrayBase_dtor(void*);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);

void atexit_InventoryUserUIInterface_INVALID_ENTRY()
{
    if ((InventoryUserUIInterface_INVALID_ENTRY_usStackIndexA_ExtendedBuffer_Core_uiAllocSize & 0x80000000) != 0 || InventoryUserUIInterface_INVALID_ENTRY_usStackIndexA_ExtendedBuffer_Core_Buffer_InternalA_0 != 0)
    {
        BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_DestructItems(&InventoryUserUIInterface_INVALID_ENTRY_usStackIndexA_ExtendedBuffer_Core_uiAllocSize, 0, InventoryUserUIInterface_INVALID_ENTRY_usStackIndexA_iSize);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&InventoryUserUIInterface_INVALID_ENTRY_usStackIndexA_ExtendedBuffer_Core_uiAllocSize);
        InventoryUserUIInterface_INVALID_ENTRY_usStackIndexA_iSize = 0;
    }
    BSTArrayBase_dtor(&InventoryUserUIInterface_INVALID_ENTRY_usStackIndexA_iSize);
    InventoryInterface_Handle_dtor(InventoryUserUIInterface_INVALID_ENTRY);
}
}   // namespace ns_atexit_InventoryUserUIInterface_INVALID_ENTRY

// @f4 0x142bcb820
namespace ns_atexit_StatusHandler_InventoryUserUIInterface {
extern void* StatusHandler;
extern void* MainStatusHandler_vftable[];
extern void* BSTEventSink_MainStatus_StageEvent_vftable[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void atexit_StatusHandler_InventoryUserUIInterface()
{
	StatusHandler = MainStatusHandler_vftable;
	MainStatus_UnregisterForStageEvents(&StatusHandler);
	StatusHandler = BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_atexit_StatusHandler_InventoryUserUIInterface
