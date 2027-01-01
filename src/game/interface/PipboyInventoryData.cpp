// Functions of game/interface/PipboyInventoryData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <type_traits>
#include <string.h>
#include "BSScrapArray.h"
#include "shared/ArrayCount.h"
#include "shared/BucketNode.h"
#include "shared/CountedList.h"
#include "shared/Counts.h"
#include "shared/EntryManager.h"
#include "shared/FixedString.h"
#include "shared/HandleOwner.h"
#include "shared/HashMap.h"
#include "shared/HashMapCtl.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/PipboyValue.h"
#include "shared/PointerList.h"
#include "shared/ReadWriteLock.h"
#include "shared/RemovedEntry.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/SortedRange.h"
#include "shared/TESEnchantableForm.h"
#include "shared/TableEntry.h"
#include "shared/BSTArrayConstIterator.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "shared/Output.h"
#include "BSTArray_inst.h"
#include "ENUM_FORM_ID.h"
#include "BSReadWriteLock.h"
#include "TESFileContainer.h"
#include "ActorValue.h"
#include "shared/EffectSetting.h"
#include "shared/EffectItemData.h"
#include "shared/TESCondition.h"
#include "BSTEventSource.h"
#include "shared/PipboyPrimitiveValue.h"
#include "shared/BGSLocalizedString.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/NoOpFunctor.h"
#include "shared/PipboyDataGroup.h"
#include "BSTEventSink.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "fields/EffectItem.h"
#include "types/BSFixedStringCS.h"
#include "types/TBO_InstanceData.h"
#include "types/ExtraDataList.h"
#include "types/BGSKeyword.h"
#include "types/EffectItem.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/EffectArchetypes.h"
#include "types/BGSPerkEntry.h"
#include "types/BGSInventoryItem.h"
#include "types/TESBoundObject.h"
#include "layout/BGSInventoryItem_Stack.h"
#include "layout/BSBinarySerializer.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSTList_StackEntry.h"
#include "layout/BSTSmartPointer_ExtraDataList.h"
#include "layout/PipboyPrimitiveValue_unsigned_int.h"

template <class L, class R> struct ArrayEqualFunctor;
namespace FavoriteMgr_Events { struct ComponentFavoriteEvent; }
namespace ActorEquipManagerEvent { struct Event; }
namespace PerkValueEvents { struct PerkValueChangedEvent; }

// @f4 0x140c0a670  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyInventoryData_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyInventoryData_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_PipboyInventoryData_lambda_3917b636_operator_call

// @f4 0x140c0a6c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyInventoryData_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboyInventoryData_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_PipboyInventoryData_lambda_4b841932_operator_call

// @f4 0x140c0a730  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* bres;            // 0x00
    MaskResponder14b5* __this;    // 0x08
};

int PipboyInventoryData_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->__this;
        unsigned char* flags = self->bres;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x140c0a790  bsmain/Setting.h:728
namespace ns_PipboyInventoryData_lambda_8070c6ed_operator_call {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* bres;
    Checker* __this;
};

// Folds the checker's answer for the item into the result; always continues.
int PipboyInventoryData_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* apSetting)
{
    if (apSetting)
        *state->bres &= state->__this->Check(apSetting);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryData_lambda_8070c6ed_operator_call

// @f4 0x140c0a7d0  game/interface/PipboyInventoryData.cpp:177
namespace ns_PipboyInventoryUtils_MatchesSlot {
class BGSKeyword;   // src: PDB 1.10.155

// src: reasoned - the keyword interface subobject the armor carries at 0x210.
class BGSKeywordForm
{
public:
    virtual void Destroy();                                                     // slot 0 (+0x0)
    virtual bool HasKeyword(BGSKeyword const* apKeyword, void* apOwner) const;   // slot 1 (+0x8)
    virtual void UnresolvedSlot2();                                             // slot 2 (+0x10)
};

// src: PDB 1.10.155 - the armor, up to the keyword form; size 0x2E0.
class TESObjectARMO : public TESForm
{
public:
    char pad_0020[0x1E8];              // the base classes between TESForm and BGSKeywordForm
    void* keywordFormVtbl;             // 0x208, BGSKeywordForm's own vtable pointer
    BGSKeywordForm keywordForm;  // 0x210
};

BGSKeyword* PowerArmor_GetFrameKeyword();   // PowerArmor::GetFrameKeyword

namespace PipboyInventoryUtils
{
// src: PC_PDB_2019 0x140c0a7d0
bool MatchesSlot(TESObjectARMO const* apArmor, unsigned int aSlot)
{
    unsigned int uifilledSlots = apArmor != nullptr ? apArmor->GetFilledSlots() : 0;
    bool result = false;

    if (aSlot < 9)
    {
        switch (aSlot)
        {
        case 0:
            if ((uifilledSlots & 0x7C0) == 0)
            {
                if (apArmor == nullptr || !apArmor->keywordForm.HasKeyword(PowerArmor_GetFrameKeyword(), nullptr))
                    return false;
            }
            return true;
        case 1:
            result = (uifilledSlots & 0x4000) != 0;
            break;
        case 2:
            result = (uifilledSlots & 0x8000) != 0;
            break;
        case 3:
            result = (uifilledSlots & 0x1000) != 0;
            break;
        case 4:
            result = (uifilledSlots & 0x2000) != 0;
            break;
        case 5:
            result = (uifilledSlots & 0x800) != 0;
            break;
        case 6:
            result = (uifilledSlots & 0x10001) != 0;
            break;
        case 7:
            result = (uifilledSlots & 0x20000) != 0;
            break;
        case 8:
            result = (uifilledSlots & 0xC0000) == 0xC0000;
            break;
        default:
            result = false;
            break;
        }
    }
    return result;
}
}   // namespace PipboyInventoryUtils
}   // namespace ns_PipboyInventoryUtils_MatchesSlot

// @f4 0x140c0a960  game/interface/PipboyInventoryData.cpp:234
namespace ns_PipboyInventoryUtils_GetNumSlotMatches {
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
    BGSKeyword** keywords;
    unsigned keywordCount;

public:
    bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const override;
};
class ArmorFormComponents {
    struct VirtualFunctions {
        void* formOperations[0x238 / sizeof(void*)];
        unsigned (*getSlotMask)(const ArmorFormComponents*);
    };
    unsigned char formComponents[0x208 - sizeof(void*)];

public:
    virtual ~ArmorFormComponents();
    unsigned GetSlotMask() const
    {
        return (*reinterpret_cast<const VirtualFunctions* const*>(this))->getSlotMask(this);
    }
};
class TESObjectARMO : public ArmorFormComponents, public BGSKeywordForm {};

extern "C" const BGSKeyword* PowerArmor_GetFrameKeyword();

namespace PipboyInventoryUtils {
inline bool MatchesSlot(const TESObjectARMO* armor, unsigned slot)
{
    const unsigned mask = armor ? armor->GetSlotMask() : 0;
    if (slot >= 9)
        return false;
    switch (slot) {
    case 0:
        if ((mask & 0x7c0) != 0 ||
            (armor && armor->HasKeyword(PowerArmor_GetFrameKeyword(), nullptr)))
            return true;
        break;
    case 1: return (static_cast<unsigned char>(mask >> 14) & 1) != 0;
    case 2: return (static_cast<unsigned char>(mask >> 15) & 1) != 0;
    case 3: return (static_cast<unsigned char>(mask >> 12) & 1) != 0;
    case 4: return (static_cast<unsigned char>(mask >> 13) & 1) != 0;
    case 5: return (static_cast<unsigned char>(mask >> 11) & 1) != 0;
    case 6: return (mask & 0x10001) != 0;
    case 7: return (static_cast<unsigned char>(mask >> 17) & 1) != 0;
    case 8: return (mask & 0xc0000) == 0xc0000;
    }
    return false;
}
// src: PC_PDB_2019 0x140c0a960
unsigned GetNumSlotMatches(const TESObjectARMO* armor)
{
    unsigned numSlotsMatched = 0;
    if (MatchesSlot(armor, 0)) {
        numSlotsMatched = 5;
    } else {
        if (MatchesSlot(armor, 5))
            ++numSlotsMatched;
        if (MatchesSlot(armor, 3))
            ++numSlotsMatched;
        if (MatchesSlot(armor, 4))
            ++numSlotsMatched;
        if (MatchesSlot(armor, 1))
            ++numSlotsMatched;
        if (MatchesSlot(armor, 2))
            ++numSlotsMatched;
    }
    bool coversHead = MatchesSlot(armor, 6);
    if (!coversHead)
        coversHead = MatchesSlot(armor, 7);
    if (!coversHead)
        coversHead = MatchesSlot(armor, 8);
    if (coversHead)
        ++numSlotsMatched;
    return numSlotsMatched;
}
}
}   // namespace ns_PipboyInventoryUtils_GetNumSlotMatches

// @f4 0x140c0aae0  game/interface/PipboyInventoryData.cpp:269
namespace ns_PipboyInventoryUtils_DoSlotsOverlap {
struct TESObjectARMO;
struct VTable
{
    uint8_t pad[0x238];
    unsigned (*GetFlag)(TESObjectARMO* self);
};
struct TESObjectARMO { VTable* vtbl; };

// src: PC_PDB_2019 0x140c0aae0
bool PipboyInventoryUtils_DoSlotsOverlap(TESObjectARMO* apArmor1, TESObjectARMO* apArmor2)
{
    bool overlap;
    overlap = false;
    if (apArmor1 && apArmor2)
    {
        overlap = 0 != (((&apArmor1->vtbl)[0]->GetFlag(apArmor1)) & ((&apArmor2->vtbl)[0]->GetFlag(apArmor2)));
    }
    return overlap;
}
}   // namespace ns_PipboyInventoryUtils_DoSlotsOverlap

// @f4 0x140c0ab30  game/interface/PipboyInventoryData.cpp:284
namespace ns_PipboyInventoryUtils_IsUnderwear {
class TESBoundObject
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual uint32_t GetFilledSlots();
    char pad[0x1a - 8];
    uint8_t cFormType;
};

bool PipboyInventoryUtils_IsUnderwear(TESBoundObject* apObj)
{
    if (apObj && apObj->cFormType == ARMO_ID && (apObj->GetFilledSlots() & 0x7c0) != 0)
        return true;
    return false;
}
}   // namespace ns_PipboyInventoryUtils_IsUnderwear

// @f4 0x140c0ab70  game/interface/PipboyInventoryData.cpp:311
namespace ns_PipboyInventoryUtils_IsVaultSuit {
char* BGSKeywordForm_GetFormAsKeywordFormConst();
extern char* VaultSuit_DO_pForm;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void PipboyInventoryUtils_IsVaultSuit()
{
    char* pkeyForm = BGSKeywordForm_GetFormAsKeywordFormConst();
    if (pkeyForm != 0) {
        char* value2 = VaultSuit_DO_pForm;
        char* value3 = *reinterpret_cast<char**>((pkeyForm + 0x8));
        (*reinterpret_cast<void (***)(char*, char*, uint32_t)>((pkeyForm + 0x8)))[1]((pkeyForm + 0x8), value2, 0);
    }
}
}   // namespace ns_PipboyInventoryUtils_IsVaultSuit

// @f4 0x140c0abb0  game/interface/PipboyInventoryData.cpp:292
namespace ns_PipboyInventoryUtils_GetPlayerUnderwearType {

// Holds a lock for reading for as long as it lives.
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* toLock) throw() : lock(toLock) { lock->LockForRead(); }
    ~BSAutoReadLock() throw()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class TESBoundObject;
struct InventoryStack;

// An object in an inventory with its stacks.  src: modding community
struct BGSInventoryItem {
    bool IsEquipped(uint32_t unk) const throw();

    TESBoundObject* pObject;
    InventoryStack* spStackData;
};

// Counts the items it is shown.
struct CountItems {
    uint32_t PipboyInventoryData_lambda_e99e71c7_operator_call(BGSInventoryItem& item) throw();
    uint32_t operator()(BGSInventoryItem& item) throw() { return PipboyInventoryData_lambda_e99e71c7_operator_call(item); }

    uint32_t* count;
};

// The items of an inventory, laid out as the engine's dynamic array.
struct InventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    BGSInventoryItem* begin() { return empty() ? 0 : static_cast<BGSInventoryItem*>(data); }
    BGSInventoryItem* end() { return empty() ? 0 : static_cast<BGSInventoryItem*>(data) + size; }
};

// An inventory: its items and the lock that guards them.  src: modding community (BGSInventoryList layout)
struct BGSInventoryList {
    uint64_t unk00;
    uint64_t pSinksA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    InventoryItemArray items;
    uint64_t unk70;
    BSReadWriteLock lock;
};

// The player, as far as this function needs it.
struct PlayerCharacter {
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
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
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t data_pObjectReference;
    uint64_t unkE8;
    uint64_t pLoadedData;
    BGSInventoryList* inventoryList;
};

extern PlayerCharacter* pPlayer;

namespace PipboyInventoryUtils {

// Counts the items in the player's inventory that the counting functor accepts.
uint32_t GetPlayerUnderwearType()  // src: PC_PDB_2019 0x140c0abb0
{
    uint32_t undiesType = 0;
    CountItems functor;
    functor.count = &undiesType;
    BGSInventoryList* list = pPlayer->inventoryList;
    if (list) {
        BSAutoReadLock locker(&list->lock);
        struct Cursor { BGSInventoryItem* item; } cursor = { list->items.begin() };
        BGSInventoryItem* last = list->items.end();
        for (; cursor.item != last; ++cursor.item) {
            if (cursor.item->IsEquipped(0) && functor(*cursor.item) != 1) {
                break;
            }
        }
    }
    return undiesType;
}

}  // namespace PipboyInventoryUtils
}   // namespace ns_PipboyInventoryUtils_GetPlayerUnderwearType

// @f4 0x140c0b610  game/interface/PipboyInventoryData.cpp:2182
namespace ns_PipboyInventoryUtils_GetFilterFlag {
enum ENUM_FORM_ID : uint8_t {
    ARMO_ID = 0x1d,
    BOOK_ID = 0x1e,
    INGR_ID = 0x21,
    MISC_ID = 0x23,
    WEAP_ID = 0x2b,
    AMMO_ID = 0x2c,
    ALCH_ID = 0x30,
    NOTE_ID = 0x32,
};


class TESFileArray;
class TESObjectMISC;

class TESForm : public BaseFormComponent {
public:
    ENUM_FORM_ID GetFormType() const { return formType; }
    const TESObjectMISC* AsMisc() const;
    bool IsLooseMod() const {
        return formType == MISC_ID && (static_cast<uint8_t>(formFlags >> kLooseModBit) & 1) != 0;
    }

private:
    enum { kLooseModBit = 7 };
    TESFileContainer sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    ENUM_FORM_ID formType;
};

class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};

namespace BGSTypedFormValuePair { union SharedVal { uint32_t count; float value; }; }
template <class First, class Second> struct BSTTuple { First first; Second second; };
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class TESObjectMISC : public TESBoundObject {
public:
    bool HasComponents() const { return pComponentDataA && pComponentDataA->size != 0; }

private:
    unsigned char itemData[0x138];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>* pComponentDataA;
};

inline const TESObjectMISC* TESForm::AsMisc() const {
    return GetFormType() == MISC_ID ? static_cast<const TESObjectMISC*>(this) : nullptr;
}

class ExtraDataList {
public:
    bool HasQuestObjectAlias() const;
    char GetQuickkeyIndex() const;
    enum { kNoQuickkey = -2 };
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        virtual ~Stack();
        uint32_t uiRefCount;
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

namespace PipboyInventoryUtils {
enum InventoryFilter {
    kFavorite = 1 << 0,
    kWeapon = 1 << 1,
    kArmor = 1 << 2,
    kAid = 1 << 3,
    kBook = 1 << 7,
    kMisc = 1 << 9,
    kJunk = 1 << 10,
    kMod = 1 << 11,
    kAmmo = 1 << 12,
    kNote = 1 << 13,
};

// src: PC_PDB_2019 0x140c0b610
int GetFilterFlag(const BGSInventoryItem* apInventoryItem, const BGSInventoryItem::Stack* apStack) {
    int filter;
    const TESBoundObject* pobj = apInventoryItem->pObject;
    switch (pobj->GetFormType()) {
    case WEAP_ID:
        filter = kWeapon;
        break;
    case AMMO_ID:
        filter = kAmmo;
        break;
    case ARMO_ID:
        filter = kArmor;
        break;
    case INGR_ID:
    case ALCH_ID:
        filter = kAid;
        break;
    case NOTE_ID:
        filter = kMisc | kNote;
        break;
    case MISC_ID: {
        const TESObjectMISC* pmisc = pobj->AsMisc();
        if (pmisc->IsLooseMod())
            filter = kMod;
        else if ((!apStack || !apStack->spExtra->HasQuestObjectAlias()) && pmisc->HasComponents())
            filter = kJunk;
        else
            filter = kMisc;
        break;
    }
    case BOOK_ID:
        filter = kMisc | kBook;
        break;
    default:
        filter = kMisc;
        break;
    }

    if (apStack && apStack->spExtra->GetQuickkeyIndex() != ExtraDataList::kNoQuickkey)
        filter |= kFavorite;
    return filter;
}
}
}   // namespace ns_PipboyInventoryUtils_GetFilterFlag

// @f4 0x140c0b7d0  game/interface/PipboyInventoryData.cpp:518
namespace ns_PipboyInventoryData_ctor {
extern const unsigned char PipboyInventoryData_vftable_PipboyDataGroup[];
extern const unsigned char PipboyInventoryData_vftable_BGSInventoryListEvent[];
extern const unsigned char PipboyInventoryData_vftable_ActorEquipManagerEvent[];
extern const unsigned char PipboyInventoryData_vftable_ActorValueEvents[];
extern const unsigned char PipboyInventoryData_vftable_PerkEntryUpdatedEvent[];
extern const unsigned char PipboyInventoryData_vftable_PerkValueChangedEvent[];
extern const unsigned char PipboyInventoryData_vftable_InventoryInterface[];
extern const unsigned char PipboyInventoryData_vftable_HolotapeStateChanged[];
extern const unsigned char PipboyInventoryData_vftable_BGSInventoryItemEvent[];
extern const unsigned char PipboyInventoryData_vftable_FavoriteMgr_Events[];
extern const unsigned char PipboyInventoryData_vftable_PlayerDifficultySettingChanged[];
extern unsigned char BSTScatterTableKernel_deadbeef_ENUM_FORM_ID_BSTSetKeyValuePolicy[];
extern unsigned char BSTScatterTableKernel_deadbeef_PipboyInventoryData[];
extern unsigned char BSTScatterTableKernel_deadbeef_BGSComponent[];

void PipboyDataGroup_ctor(void* self, void* throttleManager, void* inventoryObject);
void BSTArrayBase_ctor(void* self);
void BSTArrayHeapAllocator_ctor(void* self);

namespace {
struct PipboyThrottleManager; // src: PDB 1.10.155
struct PipboyObject;          // src: PDB 1.10.155

#pragma pack(push, 1)
struct C0B7D0_Base
{
    C0B7D0_Base(PipboyThrottleManager& arThrottleManager, PipboyObject& arInventoryObject)
    {
        PipboyDataGroup_ctor(this, &arThrottleManager, &arInventoryObject);
        *(void**)(this + 0xe8) = &arInventoryObject;
    }
};

struct C0B7D0_Scatter
{
    unsigned char head[0x0c];
    __int64 sizeAndFree;
    int lastFree;
    const void* terminator;
    unsigned char gap[8];
    void* table;

    C0B7D0_Scatter(const void* term)
        : sizeAndFree(0), lastFree(0), terminator(term), table(nullptr)
    {
    }
};

struct C0B7D0_Sorted
{
    unsigned char allocator[0x10];
    unsigned char base[8];
    C0B7D0_Sorted()
    {
        BSTArrayHeapAllocator_ctor(allocator);
        BSTArrayBase_ctor(base);
    }
};

struct C0B7D0_Data : C0B7D0_Base // src: PDB 1.10.155
{
    const void* dataGroupVftable;             // 0x000
    unsigned char dataGroupFields[0x90];      // 0x008
    const void* inventoryListSinkVftable;     // 0x098
    const void* equipManagerSinkVftable;      // 0x0a0
    const void* actorValueSinkVftable;        // 0x0a8
    const void* perkEntrySinkVftable;         // 0x0b0
    const void* perkValueSinkVftable;         // 0x0b8
    const void* favoriteSinkVftable;          // 0x0c0
    const void* holotapeSinkVftable;          // 0x0c8
    const void* inventoryItemSinkVftable;     // 0x0d0
    const void* componentFavoriteSinkVftable; // 0x0d8
    const void* difficultySinkVftable;        // 0x0e0
    unsigned char inventoryObjectSlot[8];     // 0x0e8
    C0B7D0_Scatter itemEntries;        // 0x0f0
    C0B7D0_Scatter invComponents;      // 0x120
    C0B7D0_Sorted sortedItems;         // 0x150
    C0B7D0_Scatter queuedCategories;   // 0x168

    C0B7D0_Data(PipboyThrottleManager& arThrottleManager, PipboyObject& arInventoryObject);
};
#pragma pack(pop)

C0B7D0_Data::C0B7D0_Data(PipboyThrottleManager& arThrottleManager, PipboyObject& arInventoryObject) // src: PC_PDB_2019 0x140c0b7d0
    : C0B7D0_Base(arThrottleManager, arInventoryObject)
    , dataGroupVftable(PipboyInventoryData_vftable_PipboyDataGroup)
    , inventoryListSinkVftable(PipboyInventoryData_vftable_BGSInventoryListEvent)
    , equipManagerSinkVftable(PipboyInventoryData_vftable_ActorEquipManagerEvent)
    , actorValueSinkVftable(PipboyInventoryData_vftable_ActorValueEvents)
    , perkEntrySinkVftable(PipboyInventoryData_vftable_PerkEntryUpdatedEvent)
    , perkValueSinkVftable(PipboyInventoryData_vftable_PerkValueChangedEvent)
    , favoriteSinkVftable(PipboyInventoryData_vftable_InventoryInterface)
    , holotapeSinkVftable(PipboyInventoryData_vftable_HolotapeStateChanged)
    , inventoryItemSinkVftable(PipboyInventoryData_vftable_BGSInventoryItemEvent)
    , componentFavoriteSinkVftable(PipboyInventoryData_vftable_FavoriteMgr_Events)
    , difficultySinkVftable(PipboyInventoryData_vftable_PlayerDifficultySettingChanged)
    , itemEntries(BSTScatterTableKernel_deadbeef_PipboyInventoryData)
    , invComponents(BSTScatterTableKernel_deadbeef_BGSComponent)
    , sortedItems()
    , queuedCategories(BSTScatterTableKernel_deadbeef_ENUM_FORM_ID_BSTSetKeyValuePolicy)
{
}

} // namespace
}   // namespace ns_PipboyInventoryData_ctor

// @f4 0x140c0bf80  game/interface/PipboyInventoryData.cpp:524
namespace ns_PipboyInventoryData_DoClearData {
void PipboyInventoryData_ClearAllItems(char*);
void PipboyObject_Clear(char*);

// src: PDB 1.10.155 (name); a short straight-line helper written out from its behaviour.
void PipboyInventoryData_DoClearData(char* self)
{
    PipboyInventoryData_ClearAllItems(self);
    char* value2 = *reinterpret_cast<char**>((self + 0xE8));
    PipboyObject_Clear(value2);
}
}   // namespace ns_PipboyInventoryData_DoClearData

// @f4 0x140c0bfb0  game/interface/PipboyInventoryData.cpp:533
namespace ns_PipboyInventoryData_DoClearSink {
// src: RTTI (PipboyInventoryData, slot 3). Removes the inventory data from the
// event sources it was registered with.

struct EventSink
{
    void* vtbl;
};

struct PipboyInventoryData
{
    void*         vtbl;
    uint64_t      unk08[18];
    EventSink     sink98;        // +0x98
    EventSink     sinkA0;        // +0xA0
    EventSink     sinkA8;        // +0xA8
    EventSink     sinkB0;        // +0xB0
    EventSink     sinkB8;        // +0xB8
    EventSink     sinkC0;        // +0xC0
    EventSink     sinkC8;        // +0xC8
    EventSink     sinkD0;        // +0xD0
    EventSink     sinkD8;        // +0xD8
    EventSink     sinkE0;        // +0xE0
    void*         rInventoryObject;        // +0xE8
};

struct InventorySources
{
    uint8_t pad00[0x60];
    uint8_t source60[0x168];     // +0x60
    uint8_t source1C8[0x58];     // +0x1C8
    uint8_t source220[8];        // +0x220
};

extern InventorySources* pPlayer;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

void BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_UnregisterSink(void* source, EventSink* sink);
void BSTEventSource_PerkValueEvents_PerkValueChangedEvent_UnregisterSink(void* source, EventSink* sink);
void BSTEventSource_ActorValueEvents_ActorValueChangedEvent_UnregisterSink(void* source, EventSink* sink);
void TESObjectREFR_UnregisterInventoryEventSink(InventorySources* source, EventSink* sink);
void BSTEventSource_ActorEquipManagerEvent_Event_UnregisterSink(void* source, EventSink* sink);
void BSTEventSource_InventoryInterface_FavoriteChangedEvent_UnregisterSink(void* source, EventSink* sink);
void HolotapeStateChanged_UnregisterSink(EventSink* sink);
void BGSInventoryItemEvent_UnregisterSink(EventSink* sink);
void PlayerDifficultySettingChanged_UnregisterSink(EventSink* sink);
void BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_UnregisterSink(void* source, EventSink* sink);

void PipboyInventoryData_DoClearSink(PipboyInventoryData* data)
{
    if (pPlayer)
    {
        BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_UnregisterSink(pPlayer->source220, data ? &data->sinkB0 : 0);
        BSTEventSource_PerkValueEvents_PerkValueChangedEvent_UnregisterSink(pPlayer->source1C8, data ? &data->sinkB8 : 0);
        BSTEventSource_ActorValueEvents_ActorValueChangedEvent_UnregisterSink(pPlayer->source60, data ? &data->sinkA8 : 0);
        TESObjectREFR_UnregisterInventoryEventSink(pPlayer, data ? &data->sink98 : 0);
    }
    BSTEventSource_ActorEquipManagerEvent_Event_UnregisterSink(BSTSingletonSDMBase_pinstanceS_ActorEquipManager + 8, data ? &data->sinkA0 : 0);
    BSTEventSource_InventoryInterface_FavoriteChangedEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface + 0x60, data ? &data->sinkC0 : 0);
    HolotapeStateChanged_UnregisterSink(data ? &data->sinkC8 : 0);
    BGSInventoryItemEvent_UnregisterSink(data ? &data->sinkD0 : 0);
    PlayerDifficultySettingChanged_UnregisterSink(data ? &data->sinkE0 : 0);
    if (BSTSingletonSDMBase_pinstanceS_FavoritesManager)
        BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_FavoritesManager + 0x38, data ? &data->sinkD8 : 0);
}
}   // namespace ns_PipboyInventoryData_DoClearSink

// @f4 0x140c0c0f0  game/interface/PipboyInventoryData.cpp:1276
// mov eax, dword ptr [rip -> ItemSorter_G]. // src: reasoned name

extern "C" { extern int ItemSorter_G; }

int PipboyInventoryData_QCurrentSort(void)
{
    return ItemSorter_G;
}

// @f4 0x140c0c260  game/interface/PipboyInventoryData.cpp:1372
namespace ns_PipboyInventoryData_GetIndexFromObjectID {
// addr: 0x140c0c260
// src: public symbol name, PC_PDB_2019 0x140c0c260

struct LocalPipboyValue;

// PipboyValue::GetId
extern "C" unsigned int PipboyValue_GetId(const LocalPipboyValue* self);

struct Iter
{
    LocalPipboyValue** p;
    Iter(LocalPipboyValue** q) : p(q) {}
    Iter(unsigned int n, LocalPipboyValue** q) : p(!n ? 0 : q + n) {}
    ~Iter() {}
    bool operator!=(const Iter& o) const { return p != o.p; }
    Iter& operator++() { ++p; return *this; }
    LocalPipboyValue* operator*() const { return *p; }
};

struct BSTArray_PipboyObject_ptr
{
    LocalPipboyValue** pBuffer;
    unsigned int iAllocSize;
    unsigned int pad2[1];
    unsigned int iSize;

    Iter begin() const { return Iter(iSize ? pBuffer : 0); }
    Iter end() const { return Iter(iSize ? pBuffer + iSize : 0); }
};

class PipboyInventoryData
{
public:
    unsigned int PipboyInventoryData_GetIndexFromObjectID(unsigned int aValueID) const;

    unsigned char m_bases[0x150];
    BSTArray_PipboyObject_ptr m_sortedItems;
};

unsigned int PipboyInventoryData::PipboyInventoryData_GetIndexFromObjectID(unsigned int aValueID) const
{
    unsigned int itemIndex = 0;
    bool foundItem = false;

    for (Iter it(!m_sortedItems.iSize ? 0 : m_sortedItems.pBuffer); !foundItem && it != Iter(m_sortedItems.iSize, m_sortedItems.pBuffer); ++it)
    {
        if (PipboyValue_GetId(*it) == aValueID)
            foundItem = true;
        else
            ++itemIndex;
    }

    return foundItem ? itemIndex : 0xFFFFFFFF;
}
}   // namespace ns_PipboyInventoryData_GetIndexFromObjectID

// @f4 0x140c0c330  game/interface/PipboyInventoryData.cpp:2696
namespace ns_PipboyInventoryData_QInventoryVersion {
// src: PC_PDB_2019 0x140c0c330

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern "C" BSFixedString PipboyInventoryData_VersionKeySC;  // the "version" member name

class PipboyValue {
public:
    virtual void v00();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void SetDirty();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            SetDirty();
        }
    }
    char pad08[0x10];
    T Value;  // 0x18
};

class PipboyObject {
public:
    struct Entry {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x24];
    unsigned int uiCapacity;  // 0x24
    char pad28[0x8];
    Entry* pSentinel;  // 0x30
    char pad38[0x8];
    Entry* pEntries;  // 0x40
};

class PipboyInventoryData {
public:
    const unsigned int QInventoryVersion() const;

    char pad00[0xE8];
    PipboyObject& rInventoryObject;  // 0xE8
};

const unsigned int PipboyInventoryData::QInventoryVersion() const
{
    PipboyValue* pValue = 0;
    rInventoryObject.GetMember(PipboyInventoryData_VersionKeySC, pValue);
    PipboyPrimitiveValue<unsigned int>* pVersion = static_cast<PipboyPrimitiveValue<unsigned int>*>(pValue);
    unsigned int uiVersion = 0;
    if (pVersion) {
        uiVersion = pVersion->Value;
    }
    return uiVersion;
}
}   // namespace ns_PipboyInventoryData_QInventoryVersion

// @f4 0x140c0c3d0  game/interface/PipboyInventoryData.cpp:2785
namespace ns_PipboyInventoryData_RepopulateItemCards {
// src: PC_PDB_2019 0x140c0c3d0 (PipboyInventoryData::RepopulateItemCards)

struct PipboyInventoryData;

struct Elem
{
    void* first;
    void* second;
};

void PipboyDataGroup_LockDataGroup(PipboyInventoryData* data);
void PipboyDataGroup_UnlockDataGroup(PipboyInventoryData* data);
void BSTScatterTableKernel_NoOpFunctor_ENUM_FORM_ID_BSTSetKeyValuePolicy(void* a, void* b);
void BSTSetBase_ForEach_ENUM_FORM_ID(void* array, PipboyInventoryData** owner);

struct PipboyInventoryData
{
    char pad[0x168];
    char array[0xc];            // 0x168
    uint32_t QueuedRepopulateCategories_uiSize;              // 0x174
    uint32_t QueuedRepopulateCategories_uiFree;             // 0x178
    uint32_t QueuedRepopulateCategories_uiLastFree;            // 0x17c
    char pad2[0x190 - 0x180];
    Elem* QueuedRepopulateCategories_pTable;      // 0x190

    void PipboyInventoryData_RepopulateItemCards(bool flag);
};

void PipboyInventoryData::PipboyInventoryData_RepopulateItemCards(bool aForceUpdate)
{
    if (QueuedRepopulateCategories_uiSize - QueuedRepopulateCategories_uiFree != 0 && aForceUpdate)
    {
        PipboyDataGroup_LockDataGroup(this);
        PipboyInventoryData* self = this;
        BSTSetBase_ForEach_ENUM_FORM_ID(array, &self);
        Elem* e = QueuedRepopulateCategories_pTable;
        if (e)
        {
            int32_t n = QueuedRepopulateCategories_uiSize;
            if (n)
            {
                do
                {
                    --n;
                    if (e->second)
                    {
                        BSTScatterTableKernel_NoOpFunctor_ENUM_FORM_ID_BSTSetKeyValuePolicy(e, e);
                        e->second = 0;
                    }
                    ++e;
                } while (n != 0);
            }
        }
        else
            QueuedRepopulateCategories_uiSize = 0;
        QueuedRepopulateCategories_uiFree = QueuedRepopulateCategories_uiSize;
        QueuedRepopulateCategories_uiLastFree = QueuedRepopulateCategories_uiSize;
        PipboyDataGroup_UnlockDataGroup(this);
    }
}
}   // namespace ns_PipboyInventoryData_RepopulateItemCards

// @f4 0x140c0ce10  game/interface/PipboyInventoryData.cpp:1528
namespace ns_PipboyInventoryData_GetAbbrev {
struct ActorValueInfo;




struct BSStringT
{
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

struct BSString;

struct PipboyInventoryData
{
    static void GetAbbrev(EffectItem const* apEffect, BSStringT& arOutAbbrev);
};

extern const char* sItemCardMax_uValue_str;

void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* str, const char* text, size_t length);
void* BSTSingletonImplicit_ActorValue_QInstance();
int BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(void* str, const char* format, ...);
const char* ActorValueInfo_GetActorValueName(void* info);
const char* ActorValueInfo_QAbbreviation(void* info);

// src: PC_PDB_2019 0x140c0ce10
void PipboyInventoryData::GetAbbrev(EffectItem const* apEffect, BSStringT& arOutAbbrev)
{
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&arOutAbbrev, "", 0);
    void* effectData = *(void* *)&(apEffect)->pEffectSetting;
    void* pinfo = *(void**)((uint8_t*)effectData + 0xd8);
    if (pinfo == 0)
        return;
    if (ActorValueInfo_QAbbreviation(pinfo) != 0)
    {
        void* effect = *(void* *)&(apEffect)->pEffectSetting;
        if (*(uint32_t*)((uint8_t*)effect + 0xd0) == 0x22)
        {
            void* value = *(void**)((uint8_t*)effect + 0xd8);
            void* instance = BSTSingletonImplicit_ActorValue_QInstance();
            if (*(void**)((uint8_t*)instance + 0xd8) == value)
            {
                const char* format = sItemCardMax_uValue_str;
                const char* abbrev = ActorValueInfo_QAbbreviation(pinfo);
                BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&arOutAbbrev, format, abbrev);
                return;
            }
            effect = *(void* *)&(apEffect)->pEffectSetting;
            value = *(void**)((uint8_t*)effect + 0xd8);
            instance = BSTSingletonImplicit_ActorValue_QInstance();
            if (*(void**)((uint8_t*)instance + 8) == value)
            {
                const char* format = sItemCardMax_uValue_str;
                const char* abbrev = ActorValueInfo_QAbbreviation(pinfo);
                BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&arOutAbbrev, format, abbrev);
                return;
            }
        }
        const char* abbrev = ActorValueInfo_QAbbreviation(pinfo);
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&arOutAbbrev, abbrev, 0);
        return;
    }
    const char* name = ActorValueInfo_GetActorValueName(pinfo);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&arOutAbbrev, name, 0);
}
}   // namespace ns_PipboyInventoryData_GetAbbrev

// @f4 0x140c0cf10  game/interface/PipboyInventoryData.cpp:2402
namespace ns_PipboyInventoryData_ProcessEvent_BGSInventoryListEvent {
// src: RTTI (PipboyInventoryData, event sink at +0x98). Under the data's lock,
// handles a change of the player's inventory: rebuilds everything, or adds,
// updates or removes the changed item.

struct Stack
{
    uint8_t pad00[0x24];
    uint16_t usFlags;              // +0x24
};

struct Event
{
    uint16_t ChangeType;
    uint16_t pad02;
    uint32_t hOwner;            // +0x04
    void*    pObjAffected;             // +0x08
    uint32_t uiCount;
    uint32_t uiStackId;             // +0x14
};

struct PipboyInventoryData;

extern uint32_t hPlayer;
class PlayerCharacter;
extern PlayerCharacter* pPlayer;
void PipboyDataGroup_LockDataGroup(PipboyInventoryData* data);
void PipboyDataGroup_UnlockDataGroup(PipboyInventoryData* data);
void PipboyInventoryData_ClearAllItems(PipboyInventoryData* data);
void PipboyInventoryData_IncrementVersion(PipboyInventoryData* data);
void* TESObjectREFR_GetInventoryItem(void* player, void* object);
Stack* BGSInventoryItem_GetStackAt(void* list, uint32_t id);
bool InventoryUserUIUtils_IsValidItem_Stack(void* list, Stack* item);
void PipboyInventoryData_RepopulateItem(PipboyInventoryData* data, void* list);
void PipboyInventoryData_RemoveItem(PipboyInventoryData* data, void* list);

struct PipboyInventoryData
{
    void* vtbl;
    int PipboyInventoryData_ProcessEvent_BGSInventoryListEvent(Event* event);
    PipboyInventoryData* Owner() { return (PipboyInventoryData*)((uint8_t*)this - 0x98); }
};

int PipboyInventoryData::PipboyInventoryData_ProcessEvent_BGSInventoryListEvent(Event* arEvent)
{
    if (arEvent->hOwner == hPlayer)
    {
        PipboyInventoryData* data = Owner();
        PipboyDataGroup_LockDataGroup(data);
        if (arEvent->ChangeType == 4)
        {
            PipboyInventoryData_ClearAllItems(data);
            PipboyInventoryData_IncrementVersion(data);
        }
        else if (arEvent->pObjAffected)
        {
            void* pinventoryItem = TESObjectREFR_GetInventoryItem(pPlayer, arEvent->pObjAffected);
            Stack* pstack = BGSInventoryItem_GetStackAt(pinventoryItem, arEvent->uiStackId);
            uint16_t type = arEvent->ChangeType;
            if (type == 3 || (pstack && !(bool)((pstack->usFlags >> 5) & 1)))
            {
                if (type == 2)
                {
                    if (InventoryUserUIUtils_IsValidItem_Stack(pinventoryItem, pstack))
                        PipboyInventoryData_RepopulateItem(data, pinventoryItem);
                }
                else if (type == 1)
                {
                    PipboyInventoryData_RepopulateItem(data, pinventoryItem);
                }
                else if (type == 0)
                {
                    PipboyInventoryData_RepopulateItem(data, pinventoryItem);
                }
                else if (type == 3)
                {
                    PipboyInventoryData_RemoveItem(data, pinventoryItem);
                }
            }
        }
        PipboyDataGroup_UnlockDataGroup(data);
    }
    return Continue;
}
}   // namespace ns_PipboyInventoryData_ProcessEvent_BGSInventoryListEvent

// @f4 0x140c0d000  game/interface/PipboyInventoryData.cpp:2511
namespace ns_PipboyInventoryData_ProcessEvent_ActorEquipManagerEvent {
extern "C" void PipboyDataGroup_LockDataGroup(void* self);
extern "C" void* TESObjectREFR_GetInventoryItem(void* self);
extern "C" void PipboyInventoryData_RepopulateItem(void* self, void* arg);
extern "C" void PipboyInventoryData_PopulateComparisonInfoForSection(void* self, uint32_t arg);
extern "C" uint32_t PipboyInventoryUtils_GetPlayerUnderwearType();
extern "C" void* PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(void* owner, const uint64_t* key);
extern "C" void PipboyInventoryData_QueueItemCardRepopulate(void* self, uint32_t arg);
extern "C" void PipboyDataGroup_UnlockDataGroup(void* self);
extern "C" uint64_t pPlayer;
extern "C" uint64_t PipboyInventoryData_UnderwearTypeKeySC;

struct PipboyInventoryData {
    uint8_t unk00[0x48];
    void* unk48;
};

struct Event {
    uint8_t unk00[8];
    void* pItemAffected;
    uint64_t pActorAffected;
};

struct ScatterEntry {
    void** vtbl;
    uint8_t unk08[0x10];
    uint32_t unk18;
};

extern "C" int PipboyInventoryData_ProcessEvent_ActorEquipManagerEvent(PipboyInventoryData* self, Event* arEvent)
{
    if (arEvent->pActorAffected == pPlayer) {
        uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0xa0;
        PipboyDataGroup_LockDataGroup(base);
        void* p = *reinterpret_cast<void**>(arEvent->pItemAffected);
        uint32_t formType = *(reinterpret_cast<uint8_t*>(p) + 0x1a);
        if (formType == 0x1d || formType == 0x2b) {
            void* pinventoryItem = TESObjectREFR_GetInventoryItem(reinterpret_cast<void*>(pPlayer));
            if (pinventoryItem != nullptr) {
                PipboyInventoryData_RepopulateItem(base, pinventoryItem);
            }
            PipboyInventoryData_PopulateComparisonInfoForSection(base, formType);
        }
        if (formType == 0x1d) {
            uint32_t v = PipboyInventoryUtils_GetPlayerUnderwearType();
            ScatterEntry* entry = static_cast<ScatterEntry*>(
                PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(self->unk48, &PipboyInventoryData_UnderwearTypeKeySC));
            if (entry->unk18 != v) {
                void** vtbl = entry->vtbl;
                entry->unk18 = v;
                reinterpret_cast<void(*)(void*)>(vtbl[5])(entry);
            }
            PipboyInventoryData_QueueItemCardRepopulate(base, WEAP_ID);
        }
        PipboyDataGroup_UnlockDataGroup(base);
    }
    return Continue;
}
}   // namespace ns_PipboyInventoryData_ProcessEvent_ActorEquipManagerEvent

// @f4 0x140c0d0e0  game/interface/PipboyInventoryData.cpp:2462
namespace ns_PipboyInventoryData_ProcessEvent_PerkEntryUpdatedEvent {
void PipboyInventoryData_QueueItemCardRepopulate(char*, uint32_t);
extern uint32_t hPlayer;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyInventoryData_ProcessEvent_PerkEntryUpdatedEvent(char* self, char* arEvent)
{
    uint32_t value1 = hPlayer;
    uint32_t value2 = *reinterpret_cast<uint32_t*>(arEvent);
    if (value2 == value1) {
        char* value3 = *reinterpret_cast<char**>((arEvent + 0x8));
        if (value3 != 0) {
            uint32_t result5 = reinterpret_cast<BGSPerkEntry*>(value3)->GetType();
            if (result5 != 1) {
                PipboyInventoryData_QueueItemCardRepopulate((self - 0xB0), WEAP_ID);
                PipboyInventoryData_QueueItemCardRepopulate((self - 0xB0), ARMO_ID);
                PipboyInventoryData_QueueItemCardRepopulate((self - 0xB0), ALCH_ID);
            }
        }
    }
    return Continue;
}
}   // namespace ns_PipboyInventoryData_ProcessEvent_PerkEntryUpdatedEvent

// @f4 0x140c0d150  game/interface/PipboyInventoryData.cpp:2495
namespace ns_PipboyInventoryData_ProcessEvent_PerkValueChangedEvent {
void PipboyInventoryData_QueueItemCardRepopulate(char*, uint32_t);
extern uint32_t hPlayer;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyInventoryData_ProcessEvent_PerkValueChangedEvent(char* self, char* arEvent)
{
    uint32_t value1 = hPlayer;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arEvent + 0x4));
    if (value2 == value1) {
        PipboyInventoryData_QueueItemCardRepopulate((self - 0xB8), WEAP_ID);
        PipboyInventoryData_QueueItemCardRepopulate((self - 0xB8), ARMO_ID);
        PipboyInventoryData_QueueItemCardRepopulate((self - 0xB8), ALCH_ID);
    }
    return Continue;
}
}   // namespace ns_PipboyInventoryData_ProcessEvent_PerkValueChangedEvent

// @f4 0x140c0d1b0  game/interface/PipboyInventoryData.cpp:2544
namespace ns_PipboyInventoryData_ProcessEvent_InventoryInterface {
void PipboyDataGroup_LockDataGroup(char*);
void PipboyDataGroup_UnlockDataGroup(char*);
void PipboyInventoryData_RepopulateItem(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyInventoryData_ProcessEvent_InventoryInterface(char* self, char* rEvent)
{
    PipboyDataGroup_LockDataGroup((self - 0xC0));
    char* value2 = *reinterpret_cast<char**>(rEvent);
    PipboyInventoryData_RepopulateItem((self - 0xC0), value2);
    PipboyDataGroup_UnlockDataGroup((self - 0xC0));
    return Continue;
}
}   // namespace ns_PipboyInventoryData_ProcessEvent_InventoryInterface

// @f4 0x140c0d200  game/interface/PipboyInventoryData.cpp:2613
namespace ns_PipboyInventoryData_ProcessEvent_HolotapeStateChanged {
void BSCRC32_GenerateCRC_uint64(uint32_t& hash, const char* key, uint32_t start);

struct BSFixedString
{
    const char* data;
};

extern BSFixedString PipboyInventoryData_HolotapeKeySC;

struct BGSScene
{
    uint8_t unk00[0x28];
    uint32_t m_uFlags;     // 28

    bool IsPlaying() const { return (m_uFlags >> 2) & 1; }
};

struct BGSNote
{
    BGSScene* BGSNote_GetNoteScene();
};

struct PlayerCharacter
{
    bool IsHolotapePlaying(bool force);

    uint8_t unk000[0xA40];
    BGSNote* pCurrHolotape;     // A40
};

extern PlayerCharacter* pPlayer;

class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void OnValueChanged();

    uint64_t unk08;
    uint64_t pParentValue;
    bool value;     // 18
};

struct PipboyEntry
{
    const char* key;
    PipboyValue* value;
    PipboyEntry* next;
};

struct PipboyIterator
{
    PipboyIterator(PipboyEntry* e) : entry(e) {}
    PipboyEntry* entry;
};

struct PipboyMemberTable
{
    uint32_t unk00;             // 00
    uint32_t capacity;          // 04
    uint32_t free;              // 08
    uint32_t good;              // 0C
    PipboyEntry* sentinel;      // 10
    uint64_t unk18;             // 18
    PipboyEntry* entries;       // 20

    PipboyIterator Find(const BSFixedString& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key.data, 0);
        PipboyEntry* found = 0;
        if (entries)
        {
            PipboyEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key.data)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return PipboyIterator(found);
    }
};

struct PipboyObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pParentValue;
    uint64_t unk18;
    PipboyMemberTable members;  // 20
};

struct PipboyInventoryData
{
    void* vtable;           // 00
    uint64_t mLock;         // 08
    uint64_t pSinksA_pBuffer;         // 10
    uint64_t unk18;         // 18
    PipboyObject* object;   // 20

    int PipboyInventoryData_ProcessEvent_HolotapeStateChanged(const void* event, void* source);
};

inline BGSScene* GetHolotapeForm()
{
    BGSNote* holotape = pPlayer->pCurrHolotape;
    return holotape->BGSNote_GetNoteScene();
}

int PipboyInventoryData::PipboyInventoryData_ProcessEvent_HolotapeStateChanged(const void*, void*)
{
    bool playing;
    if (pPlayer->pCurrHolotape && pPlayer->IsHolotapePlaying(false) && !GetHolotapeForm()->IsPlaying())
        playing = true;
    else
        playing = false;
    PipboyObject* root = object;
    PipboyValue* entry = 0;
    PipboyIterator it = root->members.Find(PipboyInventoryData_HolotapeKeySC);
    if (it.entry)
        entry = it.entry->value;
    if (entry->value != playing)
    {
        entry->value = playing;
        entry->OnValueChanged();
    }
    return Continue;
}
}   // namespace ns_PipboyInventoryData_ProcessEvent_HolotapeStateChanged

// @f4 0x140c0d2f0  game/interface/PipboyInventoryData.cpp:2672
namespace ns_PipboyInventoryData_ProcessEvent_BGSInventoryItemEvent {
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

namespace BGSInventoryItemEvent {
    struct Event {
        uint32_t hOwner;
        uint32_t hItem;
    };
}


template <class T>
class BSTEventSink {
public:
    virtual void v0();
    virtual BSEventNotifyControl ProcessEvent(const T& rEvent, BSTEventSource<T>* apSource) = 0;
};

class BGSInventoryItem {
public:
    struct Form {
        uint64_t unk00;
        uint64_t SourceFiles;
        uint32_t iFormFlags;
        uint32_t iFormID;
    };
    Form* pObject;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& aHandle) const;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint32_t aData, uint32_t aSize);
}

extern uint32_t hPlayer;
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

void PipboyDataGroup_LockDataGroup(void* apThis);
void PipboyDataGroup_UnlockDataGroup(void* apThis);

class PipboyDataGroup {
public:
    virtual void v0();
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;
};

struct BSTHashMap {
    struct Entry {
        uint32_t Key;
        uint32_t unk04;
        void* Value;
        Entry* pNext;
    };

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint64_t unk10;
    Entry* pTerminator;
    uint64_t unk20;
    Entry* pTable;

    inline Entry* GetBucket(uint32_t aHash) const {
        if (!pTable) {
            return 0;
        }
        return &pTable[aHash & (uiSize - 1)];
    }
};

class PipboyInventoryData
    : public PipboyDataGroup
    , public BSTEventSink<BGSInventoryItemEvent::Event>
{
public:
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t rInventoryObject;
    BSTHashMap ItemEntries;

private:
    void RepopulateItem(const BGSInventoryItem* apItem);

protected:
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryItemEvent::Event& rEvent, BSTEventSource<BGSInventoryItemEvent::Event>* apSource);
};

// src: PC_PDB_2019 0x140c0d2f0
BSEventNotifyControl PipboyInventoryData::ProcessEvent(const BGSInventoryItemEvent::Event& rEvent, BSTEventSource<BGSInventoryItemEvent::Event>* apSource) {
    (void)apSource;
    if (rEvent.hOwner == hPlayer) {
        PipboyDataGroup_LockDataGroup(this);
        const BGSInventoryItem* pitem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(rEvent.hItem);
        if (pitem) {
            uint32_t key = pitem->pObject->iFormID;
            uint32_t hash;
            BSCRC32::GenerateCRC(hash, key, 0);
            BSTHashMap::Entry* entry = ItemEntries.GetBucket(hash);
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == key) {
                        RepopulateItem(pitem);
                        break;
                    }
                    entry = entry->pNext;
                    if (!entry) {
                        break;
                    }
                } while (entry != ItemEntries.pTerminator);
            }
        }
        PipboyDataGroup_UnlockDataGroup(this);
    }
    return Continue;
}
}   // namespace ns_PipboyInventoryData_ProcessEvent_BGSInventoryItemEvent

// @f4 0x140c0d760  game/interface/PipboyInventoryData.cpp:2479
namespace ns_PipboyInventoryData_ProcessEvent_PlayerDifficultySettingChanged {
void PipboyInventoryData_QueueItemCardRepopulate(char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyInventoryData_ProcessEvent_PlayerDifficultySettingChanged(char* self)
{
    PipboyInventoryData_QueueItemCardRepopulate((self - 0xE0), WEAP_ID);
    PipboyInventoryData_QueueItemCardRepopulate((self - 0xE0), ARMO_ID);
    PipboyInventoryData_QueueItemCardRepopulate((self - 0xE0), ALCH_ID);
    PipboyInventoryData_QueueItemCardRepopulate((self - 0xE0), AMMO_ID);
    return Continue;
}
}   // namespace ns_PipboyInventoryData_ProcessEvent_PlayerDifficultySettingChanged

// @f4 0x140c0d7b0  game/interface/PipboyInventoryData.cpp:611
namespace ns_PipboyInventoryData_AddItemToData {
// src: PC_PDB_2019 0x140c0d7b0

// The form whose ID keys the inventory data.
class TESForm {
public:
    uint8_t unk00[0x14];
    uint32_t iFormID;      // 0x14
};

class BGSInventoryItem {
public:
    class Stack;

    TESForm* pObject;        // 0x00
};

class BGSInventoryItem::Stack {
public:
    uint8_t unk00[0x18];
};

// A scatter table's owner.
struct Owner {
};

class PipboyObject : public Owner {
public:
    uint8_t unk00[0x10];
};


class PipboyArray {
public:
    template <class T>
    PipboyPrimitiveValue<T>& CreateElement(T value);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t value, uint32_t seed);
}

void* ScatterTableFindValue(Owner* owner, const uint64_t& key);

extern uint64_t PipboyInventoryData_StackIDKeySC;

struct BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr {
    uint32_t Key;              // 0x00
    uint32_t unk04;            // 0x04
    uint64_t Value;            // 0x08
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pNext;     // 0x10
};

class PipboyHashTable {
public:
    __forceinline BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* FindEntry(const BGSInventoryItem* apInventoryItem)
    {
        uint32_t key = apInventoryItem->pObject->iFormID;
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);

        if (!ItemEntries_pTable)
            return 0;

        size_t index = static_cast<size_t>(ItemEntries_uiSize - 1) & crc;
        BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* entry = &ItemEntries_pTable[index];
        if (!entry)
            return 0;
        if (!entry->pNext)
            return 0;

        do
        {
            if (entry->Key == key)
                return entry;
            entry = entry->pNext;
        } while (entry && entry != ItemEntries_pTerminator);
        return 0;
    }

    uint8_t unk000[0xfc];
    uint32_t ItemEntries_uiSize;             // 0xfc
    uint8_t unk100[4];
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* ItemEntries_pTerminator;      // 0x108
    uint8_t unk110[8];
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* ItemEntries_pTable;     // 0x118
};

class PipboyInventoryData {
private:
    struct StackEntry {
        PipboyObject* pLinkedObject;      // 0x00
    };

    void AddItemToData(const BGSInventoryItem* apInventoryItem, const BGSInventoryItem::Stack* apStack, uint32_t auiStackID);
    void CreateItemInData(const BGSInventoryItem* apInventoryItem, const BGSInventoryItem::Stack* apStack, uint32_t auiStackID);
    StackEntry* GetMergeableStackEntry(const BGSInventoryItem* apInventoryItem, const BGSInventoryItem::Stack* apStack);
    void UpdateMergeableData(const BGSInventoryItem::Stack* apStack, PipboyObject* apObject);

    PipboyHashTable m_HashTable;
};

void PipboyInventoryData::AddItemToData(const BGSInventoryItem* apInventoryItem, const BGSInventoryItem::Stack* apStack, uint32_t auiStackID)
{
    if (!m_HashTable.FindEntry(apInventoryItem))
    {
        CreateItemInData(apInventoryItem, apStack, auiStackID);
        return;
    }

    m_HashTable.FindEntry(apInventoryItem);

    StackEntry* pstackEntry = GetMergeableStackEntry(apInventoryItem, apStack);
    if (!pstackEntry)
    {
        CreateItemInData(apInventoryItem, apStack, auiStackID);
        return;
    }

    PipboyArray* pstackids = static_cast<PipboyArray*>(ScatterTableFindValue(pstackEntry->pLinkedObject, PipboyInventoryData_StackIDKeySC));
    pstackids->CreateElement(auiStackID);
    UpdateMergeableData(apStack, pstackEntry->pLinkedObject);
}
}   // namespace ns_PipboyInventoryData_AddItemToData

// @f4 0x140c0d900  game/interface/PipboyInventoryData.cpp:1299
namespace ns_PipboyInventoryData_CreateItemInData {
struct BSFixedString {
  const char *pData;
};
class PipboyValue {
public:
  PipboyValue(PipboyValue *parent) throw();
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(void *, bool);
  virtual unsigned char GetType();
  virtual void ValueChanged();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
template <class T> struct PipboyPrimitiveValue : PipboyValue {
  __forceinline PipboyPrimitiveValue(PipboyValue *owner, T initial) throw()
      : PipboyValue(owner), value(initial) {}
  void Set(T v) {
    if (value != v) {
      value = v;
      ValueChanged();
    }
  }
  T value;
};
struct PipboyObject : PipboyValue {};
class PipboyArray : public PipboyValue {
public:
  PipboyArray(PipboyValue *owner);
};


extern void BSCRC32_GenerateCRC_uint64(unsigned &aiCRC, unsigned __int64 auiData,
                          unsigned aInitialValue);
struct MemberEntry {
  const char *key;
  PipboyValue *value;
  MemberEntry *next;
};
struct MemberMap {
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  MemberEntry *sentinel;
  void *allocator;
  MemberEntry *entries;
  __forceinline MemberEntry *Find(const BSFixedString &key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)key.pData, 0);
    MemberEntry *match = 0;
    if (entries) {
      MemberEntry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key.pData) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline PipboyValue *Get(const BSFixedString &key) {
    PipboyValue *value = 0;
    MemberEntry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      value = e->value;
    return value;
  }
};
struct PipboyObjectBody : PipboyObject {
  MemberMap members;
};

class TESBoundObject {
public:
  char formData[0x14];
  int iFormID;
};
class BGSInventoryItem {
public:
  class Stack;
  TESBoundObject *pObject;
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned bits;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle(const BSPointerHandle &h) throw() { this->bits = h.bits; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class TESObjectREFR {
public:
  ObjectHandle GetHandle() throw();
};
namespace InventoryInterface {
class Handle {
public:
  Handle(ObjectHandle, TESBoundObject *) throw();
  unsigned uiID;
};
} // namespace InventoryInterface
extern TESObjectREFR *pPlayer;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
static __forceinline void *Allocate(size_t bytes) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState((char *)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Instance_cbuffer.Allocate(bytes, 0, false);
}
struct StackEntry {
  PipboyObject *pLinkedObject;
  InventoryInterface::Handle InventoryHandle;
  StackEntry(ObjectHandle owner, TESBoundObject *obj) throw()
      : pLinkedObject(0), InventoryHandle(owner, obj) {}
};
struct ItemEntry {
  void *StackEntries;
  ItemEntry() throw() : StackEntries(0) {}
};
extern bool BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_AddBack(ItemEntry *, StackEntry *const &) throw();
struct BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr {
  int Key;
  ItemEntry *Value;
  BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr *pNext;
};
class ItemKernel;
struct PreviousValueHandler {};
extern bool BSTScatterTableKernel_SetAt_int_PipboyInventoryData_ItemEntry_NoOpPreviousValueFunctor(ItemKernel *, BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr *, unsigned, const int &,
                          ItemEntry *const &, PreviousValueHandler &) throw();
extern void BSTScatterTableBase_Rehash_PipboyInventoryData(ItemKernel *) throw();
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned) throw();
class ItemKernel {
public:
  unsigned flags, capacity, freeCount, lastFree;
  BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr *sentinel;
  void *allocator;
  BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr *entries;
  __forceinline BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr *Find(int key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr *match = 0;
    if (entries) {
      BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr *slot = entries + (hash & (capacity - 1));
      if (slot && slot->pNext) {
        do {
          if (slot->Key == key) {
            match = slot;
            break;
          }
          slot = slot->pNext;
        } while (slot && slot != sentinel);
      }
    }
    return match;
  }
  __forceinline void SetAt(const int &key, ItemEntry *const &value) {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    unsigned hashValue = hash;
    PreviousValueHandler handler;
    while (!BSTScatterTableKernel_SetAt_int_PipboyInventoryData_ItemEntry_NoOpPreviousValueFunctor(this, entries, hashValue, key, value, handler))
      BSTScatterTableBase_Rehash_PipboyInventoryData(this);
  }
};
extern char ItemSorter_G;
extern int ItemEntrySorter_operator_call(void *, PipboyObject *, PipboyObject *) throw();
extern bool BSTArrayBase_InsertUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          void *, unsigned, unsigned, unsigned) throw();
class SortedObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  static __forceinline int Compare(PipboyObject *const &lhs,
                                   PipboyObject *const &rhs) {
    return ItemEntrySorter_operator_call(&ItemSorter_G, lhs, rhs);
  }
  __forceinline int InsertSorted(PipboyObject *const &value) {
    int index = -1;
    if (!size)
      index = 0;
    else {
      int low = 0, high = size - 1;
      while (low <= high && index == -1) {
        int mid = low + ((high - low) >> 1);
        int result = Compare(
            value,
            static_cast<PipboyObject **>(data)[static_cast<unsigned>(mid)]);
        if (result > 0)
          low = mid + 1;
        else if (result < 0)
          high = mid - 1;
        else
          index = mid;
      }
      if (index == -1)
        index = low;
    }
    if (index != -1) {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f(this);
      if (BSTArrayBase_InsertUninitialized(this, f, data, capacity, index, sizeof(value)))
        new (static_cast<PipboyObject **>(data) + static_cast<unsigned>(index))
            PipboyObject *(value);
    }
    return index;
  }
};
class PipboyInventoryData {
  char dataGroup[0xe8];
  PipboyObjectBody *rInventoryObject;
  void *itemTableState;
  ItemKernel ItemEntries;
  char InvComponents[0x30];
  SortedObjectArray SortedItems;
  void CreateItemInData(const BGSInventoryItem *,
                        const BGSInventoryItem::Stack *, unsigned);
};
extern PipboyArray *PipboyInventoryData_RetrievePipboyArrayFromItem(PipboyInventoryData *,
                                  const BGSInventoryItem *) throw();
extern PipboyObject &PipboyArray_CreateElement_PipboyObject(PipboyArray *) throw();
extern void PipboyInventoryData_AddComponents(PipboyInventoryData *,
                          const BGSInventoryItem *) throw();
extern void PipboyInventoryData_InitializeItem(PipboyInventoryData *, const BGSInventoryItem *,
                          const BGSInventoryItem::Stack *, PipboyObject *,
                          const unsigned &, unsigned) throw();
extern unsigned PipboyValue_GetId(const PipboyValue *) throw();
extern void PipboyArray_InsertElement(PipboyArray *, PipboyValue *, int) throw();
extern BSFixedString PipboyInventoryData_SortedIDSKeySC, PipboyInventoryData_StimpakIDKeySC, PipboyInventoryData_StimpakIDIsValidKeySC, PipboyInventoryData_RadawayIDKeySC,
    PipboyInventoryData_RadawayIDIsValidKeySC;
extern TESBoundObject *StimpakObject_pForm, *RadAwayObject_pForm;
extern PipboyPrimitiveValue<unsigned> *
PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(PipboyObject *, const BSFixedString &) throw();
extern PipboyPrimitiveValue<bool> *PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(PipboyObject *,
                                                 const BSFixedString &) throw();

// src: PC_PDB_2019 0x140c0d900
void PipboyInventoryData::CreateItemInData(
    const BGSInventoryItem *apInventoryItem,
    const BGSInventoryItem::Stack *apStack, unsigned auiStackID) {
  PipboyObject *pnewItemData = &PipboyArray_CreateElement_PipboyObject(PipboyInventoryData_RetrievePipboyArrayFromItem(this, apInventoryItem));
  void *storage = Allocate(sizeof(StackEntry));
  StackEntry *pnewStackEntry =
      storage
          ? new (storage)
                StackEntry(pPlayer->GetHandle(), apInventoryItem->pObject)
          : 0;
  pnewStackEntry->pLinkedObject = pnewItemData;
  int formID = apInventoryItem->pObject->iFormID;
  {
    ItemEntry *pnewItemEntry;
    bool existing;
    {
      StackEntry *listValue = pnewStackEntry;
      if (ItemEntries.Find(formID)) {
        ItemEntry *pexistingItemEntry;
        BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr *slot = ItemEntries.Find(apInventoryItem->pObject->iFormID);
        if (slot)
          pexistingItemEntry = slot->Value;
        BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_AddBack(pexistingItemEntry, listValue);
        existing = true;
      } else {
        pnewItemEntry = new (Allocate(sizeof(ItemEntry))) ItemEntry;
        BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_AddBack(pnewItemEntry, listValue);
        existing = false;
      }
    }
    if (!existing) {
      int key = apInventoryItem->pObject->iFormID;
      ItemEntries.SetAt(key, pnewItemEntry);
    }
  }
  PipboyInventoryData_AddComponents(this, apInventoryItem);
  PipboyInventoryData_InitializeItem(this, apInventoryItem, apStack, pnewItemData,
                pnewStackEntry->InventoryHandle.uiID, auiStackID);
  PipboyArray *array =
      static_cast<PipboyArray *>(rInventoryObject->members.Get(PipboyInventoryData_SortedIDSKeySC));
  int index = SortedItems.InsertSorted(pnewItemData);
  unsigned id = PipboyValue_GetId(pnewItemData);
  PipboyPrimitiveValue<unsigned> *primitive =
      new (Allocate(sizeof(PipboyPrimitiveValue<unsigned>)))
          PipboyPrimitiveValue<unsigned>(array, id);
  PipboyArray_InsertElement(array, primitive, index);
  if (apInventoryItem->pObject->iFormID == StimpakObject_pForm->iFormID) {
    PipboyPrimitiveValue<unsigned> *pstimpakID =
        PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(rInventoryObject, PipboyInventoryData_StimpakIDKeySC);
    pstimpakID->Set(PipboyValue_GetId(pnewItemData));
    PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(rInventoryObject, PipboyInventoryData_StimpakIDIsValidKeySC)->Set(true);
  }
  if (apInventoryItem->pObject->iFormID == RadAwayObject_pForm->iFormID) {
    PipboyPrimitiveValue<unsigned> *pradawayID =
        PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(rInventoryObject, PipboyInventoryData_RadawayIDKeySC);
    pradawayID->Set(PipboyValue_GetId(pnewItemData));
    PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(rInventoryObject, PipboyInventoryData_RadawayIDIsValidKeySC)->Set(true);
  }
}
}   // namespace ns_PipboyInventoryData_CreateItemInData

// @f4 0x140c0de10  game/interface/PipboyInventoryData.cpp:638
namespace ns_PipboyInventoryData_AddComponents {
struct BGSComponent;
class PipboyInventoryData;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;

    T* begin() { return base.size == 0 ? 0 : (T*)data; }
    T* end() { return base.size == 0 ? 0 : (T*)data + base.size; }
};

class TESForm
{
public:
    char pad00[0x1a];
    uint8_t formType;
};

class TESBoundObject : public TESForm
{
};

typedef BSTTuple<BGSComponent*, uint32_t> ComponentEntry;

class TESObjectMISC : public TESBoundObject
{
public:
    char pad1b[0x158 - 0x1b];
    BSTArray<ComponentEntry>* pComponents;
};

class BGSInventoryItem
{
public:
    uint32_t SumStackCounts() const;

    TESBoundObject* pObject;
    void* spStackData;
};

struct lambda_7659d2c78939f22cee978fc47b83666e
{
    PipboyInventoryData* pThis;
    uint32_t* pItemCount;
    const BGSInventoryItem** ppInventoryItem;

    lambda_7659d2c78939f22cee978fc47b83666e(PipboyInventoryData* apThis, uint32_t& arItemCount, const BGSInventoryItem*& arInventoryItem)
        : pThis(apThis), pItemCount(&arItemCount), ppInventoryItem(&arInventoryItem)
    {
    }

    int operator()(const BGSComponent* apComponent, uint32_t auiCount) const;
};

template <class F>
void ForEachComponent(BSTArray<ComponentEntry>* apComponents, const F& arFunctor)
{
    if (apComponents)
    {
        ComponentEntry* it = apComponents->begin();
        ComponentEntry* last = apComponents->end();
        for (; it != last; ++it)
        {
            if (!arFunctor(it->first, it->second))
                break;
        }
    }
}

class PipboyInventoryData
{
public:
    void AddComponents(const BGSInventoryItem* apInventoryItem);
};

// src: PC_PDB_2019 0x140c0de10
void PipboyInventoryData::AddComponents(const BGSInventoryItem* apInventoryItem)
{
    if (apInventoryItem->pObject->formType == 0x23)
    {
        uint32_t itemCount = apInventoryItem->SumStackCounts();
        BSTArray<ComponentEntry>* pComponents = static_cast<TESObjectMISC*>(apInventoryItem->pObject)->pComponents;
        ForEachComponent(
            pComponents,
            lambda_7659d2c78939f22cee978fc47b83666e(this, itemCount, apInventoryItem));
    }
}
}   // namespace ns_PipboyInventoryData_AddComponents

// @f4 0x140c0deb0  game/interface/PipboyInventoryData.cpp:680
namespace ns_PipboyInventoryData_RemoveComponents {
struct BGSComponent;
class PipboyInventoryData;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;

    T* begin() { return base.size == 0 ? 0 : (T*)data; }
    T* end() { return base.size == 0 ? 0 : (T*)data + base.size; }
};

class TESForm
{
public:
    char pad00[0x1a];
    uint8_t formType;
};

class TESBoundObject : public TESForm
{
};

typedef BSTTuple<BGSComponent*, uint32_t> ComponentEntry;

class TESObjectMISC : public TESBoundObject
{
public:
    char pad1b[0x158 - 0x1b];
    BSTArray<ComponentEntry>* pComponents;
};

class BGSInventoryItem
{
public:
    uint32_t SumStackCounts() const;

    TESBoundObject* pObject;
    void* spStackData;
};

struct lambda_4ac3eecd5200524db0fa507f046e3eae
{
    PipboyInventoryData* pThis;
    uint32_t* pItemCount;
    const BGSInventoryItem** ppInventoryItem;

    lambda_4ac3eecd5200524db0fa507f046e3eae(PipboyInventoryData* apThis, uint32_t& arItemCount, const BGSInventoryItem*& arInventoryItem)
        : pThis(apThis), pItemCount(&arItemCount), ppInventoryItem(&arInventoryItem)
    {
    }

    int operator()(const void* apComponent, uint32_t auiCount) const;
};

template <class F>
void ForEachComponent(BSTArray<ComponentEntry>* apComponents, const F& arFunctor)
{
    if (apComponents)
    {
        ComponentEntry* it = apComponents->begin();
        ComponentEntry* last = apComponents->end();
        for (; it != last; ++it)
        {
            if (!arFunctor(it->first, it->second))
                break;
        }
    }
}

class PipboyInventoryData
{
public:
    void AddComponents(const BGSInventoryItem* apInventoryItem);
};

void PipboyInventoryData::AddComponents(const BGSInventoryItem* apInventoryItem)
{
    if (apInventoryItem->pObject->formType == 0x23)
    {
        uint32_t itemCount = apInventoryItem->SumStackCounts();
        BSTArray<ComponentEntry>* pComponents = static_cast<TESObjectMISC*>(apInventoryItem->pObject)->pComponents;
        ForEachComponent(
            pComponents,
            lambda_4ac3eecd5200524db0fa507f046e3eae(this, itemCount, apInventoryItem));
    }
}
}   // namespace ns_PipboyInventoryData_RemoveComponents

// @f4 0x140c0e500  game/interface/PipboyInventoryData.cpp:2103
namespace ns_PipboyInventoryData_UpdateMergeableData {
struct PipboyPrimitiveValue_int { char pad00[0x18]; int Value; };   // the members used here

// src: PC_PDB_2019 0x140c0e500 (declaration types; members are read and written at byte offsets)

extern uint8_t PipboyInventoryData_CountKeySC[];
extern uint8_t PipboyInventoryData_FavoriteKeySC[];
int8_t ExtraDataList_GetQuickkeyIndex(uint8_t*);
PipboyPrimitiveValue_int* PipboyObject_GetMember_PipboyPrimitiveValue_int(uint8_t*, uint8_t*);
layout::PipboyPrimitiveValue_unsigned_int* PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(uint8_t*, uint8_t*);

void PipboyInventoryData_UpdateMergeableData(uint8_t* self, layout::BGSInventoryItem_Stack* apStack, uint8_t* apData)
{
    layout::PipboyPrimitiveValue_unsigned_int* pcountValue;
    ExtraDataList* t1;
    int8_t quickkeyIdx;
    PipboyPrimitiveValue_int* pquickkeyValue;
    uint64_t t4;
    if (((uint64_t)apStack != (uint64_t)0)) {
        if (((uint64_t)apData != (uint64_t)0)) {
            pcountValue = PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(apData, PipboyInventoryData_CountKeySC);
            if ((pcountValue->Value != (apStack->uiCount + pcountValue->Value))) {
                pcountValue->Value = (apStack->uiCount + pcountValue->Value);
                ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(pcountValue) + 0x28))(reinterpret_cast<uint8_t*>(pcountValue));
            }
            t1 = apStack->spExtra.pPtr;
            quickkeyIdx = ExtraDataList_GetQuickkeyIndex((uint8_t*)t1);
            if (((int8_t)quickkeyIdx >= (int8_t)0x0)) {
                pquickkeyValue = PipboyObject_GetMember_PipboyPrimitiveValue_int(apData, PipboyInventoryData_FavoriteKeySC);
                if ((static_cast<uint32_t>(pquickkeyValue->Value) != (uint32_t)(int32_t)(int8_t)(uint8_t)quickkeyIdx)) {
                    t4 = *(uint64_t*)(pquickkeyValue);
                    pquickkeyValue->Value = (uint32_t)(int32_t)(int8_t)(uint8_t)quickkeyIdx;
                    ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x28))(reinterpret_cast<uint8_t*>(pquickkeyValue));
                    return;
                } else {
                    return;
                }
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace ns_PipboyInventoryData_UpdateMergeableData

// @f4 0x140c0f460  game/interface/PipboyInventoryData.cpp:1874
namespace ns_PipboyInventoryData_AddItemCardInfoEntry_float {
class PipboyInventoryData;
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    float m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char PipboyPrimitiveValue_unsigned_int_vftable[];
extern unsigned char PipboyPrimitiveValue_float_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char PipboyInventoryData_ValueKeySC[];
extern unsigned char PipboyInventoryData_ValueTypeKeySC[];
void* PipboyInventoryData_BaseAddItemCardInfoEntry(void*, void*, void*);
void* PipboyObject_AddMember(void*, void*, Object*);
void* PipboyValue_ctor(Object*, void*);
Object* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedStringCS_ctor_2(void*, void*, float, void*);
void* BSFixedStringCS_dtor(void*);

void* PipboyInventoryData_AddItemCardInfoEntry_float(PipboyInventoryData* apThis, void* apString, float aValue, void* arItemCardSection)
{
    unsigned char tmp[16];
    void* result = BSFixedStringCS_ctor_2(tmp, apString, aValue, arItemCardSection);
    void* cardInfoEntry = PipboyInventoryData_BaseAddItemCardInfoEntry(apThis, result, arItemCardSection);
    BSFixedStringCS_dtor(tmp);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Object* result5 = (Object*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x20, 0, 0));
    Object* value8;
    if (result5 != 0)
    {
        PipboyValue_ctor(result5, cardInfoEntry);
        result5->m0 = PipboyPrimitiveValue_float_vftable;
        result5->m18 = aValue;
        value8 = result5;
    }
    else
    {
        value8 = 0;
    }
    PipboyObject_AddMember(cardInfoEntry, PipboyInventoryData_ValueKeySC, value8);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Object* result9 = (Object*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x20, 0, 0));
    Object* value14;
    if (result9 != 0)
    {
        PipboyValue_ctor(result9, cardInfoEntry);
        (*(int*)&result9->m18) = 2;
        result9->m0 = PipboyPrimitiveValue_unsigned_int_vftable;
        value14 = result9;
    }
    else
    {
        value14 = 0;
    }
    PipboyObject_AddMember(cardInfoEntry, PipboyInventoryData_ValueTypeKeySC, value14);
    return cardInfoEntry;
}
}   // namespace ns_PipboyInventoryData_AddItemCardInfoEntry_float

// @f4 0x140c0f590  game/interface/PipboyInventoryData.cpp:1889
namespace ns_PipboyInventoryData_AddItemCardInfoEntry {
class PipboyInventoryData;
// src: reasoned - builds an unsigned primitive value node for a pipboy page.

struct Primitive
{
    char* m_vtbl;
    char m_pad[0x18 - 8];
    int m_kind;
};

void* BSFixedStringCS_ctor_2(void* dst, const void* src);
void BSFixedStringCS_dtor(void* slot);
void MemoryManager_UpdateInitState(void* owner, void* mode);
void PipboyValue_ctor(void* self, void* parent);
void PipboyObject_AddMember(void* self, const char* name, const void* value);
void PipboyObject_CreateMember_BSFixedStringCS(void* self, const char* name, const void* value);
void* PipboyInventoryData_BaseAddItemCardInfoEntry(void* self, const void* element, void* owner);

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char PipboyInventoryData_ValueKeySC[];
extern "C" char PipboyInventoryData_ValueTypeKeySC[];
extern "C" char PipboyPrimitiveValue_unsigned_int_vftable[];

void* PipboyInventoryData_AddItemCardInfoEntry(PipboyInventoryData* self, const void* apString, const void* aValue, void* arItemCardSection)
{
    __int64 slotA[1];
    void* element = BSFixedStringCS_ctor_2(slotA, apString);
    void* cardInfoEntry = PipboyInventoryData_BaseAddItemCardInfoEntry(self, element, arItemCardSection);
    BSFixedStringCS_dtor(slotA);

    __int64 slotB[1];
    void* value2 = BSFixedStringCS_ctor_2(slotB, aValue);
    PipboyObject_CreateMember_BSFixedStringCS(cardInfoEntry, PipboyInventoryData_ValueKeySC, value2);
    BSFixedStringCS_dtor(slotB);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Primitive* value = (Primitive*)((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
    if (value)
    {
        PipboyValue_ctor(value, cardInfoEntry);
        value->m_kind = 1;
        value->m_vtbl = PipboyPrimitiveValue_unsigned_int_vftable;
    }
    else
    {
        value = 0;
    }

    PipboyObject_AddMember(cardInfoEntry, PipboyInventoryData_ValueTypeKeySC, value);
    BSFixedStringCS_dtor((void*)aValue);
    return cardInfoEntry;
}
}   // namespace ns_PipboyInventoryData_AddItemCardInfoEntry

// @f4 0x140c0f900  game/interface/PipboyInventoryData.cpp:2310
namespace ns_PipboyInventoryData_PopulatePaperDollSection {
uint64_t PipboyObject_CreateMember_PipboyArray(uint64_t, uint64_t);
uint64_t PipboyInventoryUtils_MatchesSlot(uint64_t, uint32_t);
uint64_t PipboyArray_CreateElement_bool(uint64_t, uint32_t);

extern unsigned char PipboyInventoryData_PaperdollKeySC[];

void PipboyInventoryData_PopulatePaperDollSection(uint64_t self, BGSInventoryItem* apInventoryItem, uint64_t apItemEntry)
{
    if (apInventoryItem == 0) {
        return;
    } else {
        TESBoundObject* value101 = apInventoryItem->pObject;
        if (value101 == 0) {
            return;
        } else {
            const uint8_t value211 = value101->cFormType;
            if (value211 != 0x1d) {
                return;
            } else {
                const uint64_t callResult471 = PipboyObject_CreateMember_PipboyArray(apItemEntry, reinterpret_cast<uintptr_t>(PipboyInventoryData_PaperdollKeySC));
                uint32_t uislotIdx = 0;
                for (;;) {
                    TESBoundObject* value641 = apInventoryItem->pObject;
                    const uint64_t callResult691 = PipboyInventoryUtils_MatchesSlot(reinterpret_cast<uint64_t>(value641), uislotIdx);
                    PipboyArray_CreateElement_bool(callResult471, static_cast<uint32_t>(static_cast<uint8_t>(callResult691)));
                    uislotIdx = (uislotIdx + 1);
                    if (uislotIdx < 9) {
                        continue;
                    } else {
                        return;
                    }
                }
            }
        }
    }
}
}   // namespace ns_PipboyInventoryData_PopulatePaperDollSection

// @f4 0x140c10370  game/interface/PipboyInventoryData.cpp:2286
namespace ns_PipboyInventoryData_GetMergeableStackEntry {
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData,
                 unsigned int aInitialValue) throw();
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData,
                 unsigned int aInitialValue) throw();
}

class BSFixedString {
public:
  const char *data;
};

__forceinline void HashKey(unsigned &hash, int key) {
  BSCRC32::GenerateCRC(hash, (unsigned)key, 0);
}
__forceinline void HashKey(unsigned &hash, const BSFixedString &key) {
  BSCRC32::GenerateCRC(hash, (unsigned __int64)key.data, 0);
}
__forceinline bool KeyEquals(int a, int b) { return a == b; }
__forceinline bool KeyEquals(const BSFixedString &a, const BSFixedString &b) {
  return a.data == b.data;
}

template <class Key, class Value> struct ScatterTable {
  struct Entry {
    Key key;
    Value value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(const Key &key) const {
    unsigned hash;
    HashKey(hash, key);
    Entry *match = 0;
    if (entries) {
      Entry *e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (KeyEquals(e->key, key)) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool GetAt(const Key &key, Value &output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};

struct PipboyUInt : PipboyValue {
  unsigned value;
};
struct PipboyArray : PipboyValue {
  PipboyValue **data;
};
struct PipboyObject : PipboyValue {
  ScatterTable<BSFixedString, PipboyValue *> MemberMap;
  template <class T> __forceinline T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
extern BSFixedString PipboyInventoryData_StackIDKeySC;

class TESForm {
public:
  char formHeader[0x14];
  unsigned iFormID;
};

class BGSInventoryItem {
public:
  class Stack;
  TESForm *pObject;
  const Stack *GetStackAt(unsigned auiIndex) const throw();
};

class PipboyInventoryData {
public:
  struct StackEntry {
    PipboyObject *pLinkedObject;
  };
  struct StackList {
    struct Node {
      Node *next;
      Node *prev;
      StackEntry *value;
    };
    struct iterator {
      Node *node;
      bool operator!=(const iterator &arRhs) const {
        return node != arRhs.node;
      }
      void operator++() { node = node->next; }
      StackEntry *operator*() const { return node->value; }
    };
    Node *head;
    iterator begin() const {
      iterator it = {head ? head->next : 0};
      return it;
    }
    iterator end() const {
      iterator it = {head};
      return it;
    }
  };
  struct ItemEntry {
    StackList Stacks;
  };

private:
  StackEntry *GetMergeableStackEntry(const BGSInventoryItem *apInventoryItem,
                                     const BGSInventoryItem::Stack *apStack);
  bool IsUIMergeableStack(const BGSInventoryItem::Stack *apStack1,
                          const BGSInventoryItem::Stack *apStack2) const
      throw();
  char dataGroupAndSinks[0xe8];
  PipboyObject &rInventoryObject;
  ScatterTable<int, ItemEntry *> ItemEntries;
};

// src: PC_PDB_2019 0x140c10370
PipboyInventoryData::StackEntry *PipboyInventoryData::GetMergeableStackEntry(
    const BGSInventoryItem *apInventoryItem,
    const BGSInventoryItem::Stack *apStack) {
  ItemEntry *pItemEntry;
  if (ItemEntries.GetAt(apInventoryItem->pObject->iFormID, pItemEntry)) {
    for (StackList::iterator it = pItemEntry->Stacks.begin();
         it != pItemEntry->Stacks.end(); ++it) {
      StackEntry *pstackEntry = *it;
      PipboyArray *pStackIDs =
          pstackEntry->pLinkedObject->Get<PipboyArray>(PipboyInventoryData_StackIDKeySC);
      unsigned uiStackID =
          static_cast<PipboyUInt *>(pStackIDs->data[0])->value;
      if (IsUIMergeableStack(apInventoryItem->GetStackAt(uiStackID), apStack))
        return pstackEntry;
    }
  }
  return 0;
}
}   // namespace ns_PipboyInventoryData_GetMergeableStackEntry

// @f4 0x140c10500  game/interface/PipboyInventoryData.cpp:2379
namespace ns_PipboyInventoryData_IsUIMergeableStack {
extern "C" int ExtraDataList_ItemsInList(void* self);
extern "C" bool ExtraDataList_CompareListForUI(void* a, void* b);

struct Cls {
    uint8_t unk00[0x18];
    void* spExtra;
};

extern "C" bool PipboyInventoryData_IsUIMergeableStack(Cls* self, Cls* apStack1, Cls* apStack2)
{
    if (apStack1 == nullptr || apStack2 == nullptr) {
        return false;
    }
    void* pa = apStack1->spExtra;
    int ebp;
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(pa) + 8) == nullptr) {
        ebp = 0;
    } else {
        ebp = ExtraDataList_ItemsInList(pa);
    }
    void* pb = apStack2->spExtra;
    int ebx;
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(pb) + 8) == nullptr) {
        ebx = 0;
    } else {
        ebx = ExtraDataList_ItemsInList(pb);
    }
    if (ebp != 0 || ebx != 0) {
        if (ExtraDataList_CompareListForUI(apStack1->spExtra, apStack2->spExtra)) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_PipboyInventoryData_IsUIMergeableStack

// @f4 0x140c10b60  game/interface/PipboyInventoryData.cpp:2005
namespace ns_PipboyInventoryData_RepopulateItem {
struct PipboyValue;
struct ValueMethods {
  void (*base[5])();
  void (*Changed)(PipboyValue *) throw();
};
struct PipboyValue {
  ValueMethods *methods;
  char valueState[16];
};
struct PipboyUInt : PipboyValue {
  unsigned value;
  void Set(unsigned next) throw() {
    if (value != next) {
      value = next;
      methods->Changed(this);
    }
  }
};
class BSFixedStringCS {
public:
  const char *pData;
  BSFixedStringCS(const BSFixedStringCS &) throw();
  BSFixedStringCS(const char *) throw();
  BSFixedStringCS& operator=(const BSFixedStringCS&) throw();
  ~BSFixedStringCS() throw();
};
struct PipboyPrimitiveValue_BSFixedStringCS : PipboyValue {
  BSFixedStringCS Value;
  void Set(BSFixedStringCS replacement) throw() {
    if (Value.pData != replacement.pData) {
      Value = replacement;
      methods->Changed(this);
    }
  }
};
extern void BSCRC32_GenerateCRC_uint64(unsigned &aiCRC, unsigned __int64 auiData,
                          unsigned aInitialValue) throw();
class BSFixedString {
public:
  BSFixedString(const char*) throw();
  ~BSFixedString() throw();
  const char *pData;
};
struct MemberMapStorage {
  struct Entry {
    BSFixedString key;
    PipboyValue *value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)key.pData, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key.pData == key.pData) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool GetAt(const BSFixedString &key,
                           PipboyValue *&output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};
struct PipboyObject : PipboyValue {
  MemberMapStorage MemberMap;
  template <class T> __forceinline T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
struct PipboyArray : PipboyValue {
  PipboyValue **Elements_pBuffer;
  PipboyObject* GetObject(unsigned index) const { return static_cast<PipboyObject*>(Elements_pBuffer[index]); }
};
struct TESBoundObject {
  char formHeader[0x1a];
  unsigned char cFormType;
};
struct TESAmmo : TESBoundObject {
  char formData[0x178 - sizeof(TESBoundObject)];
  BGSLocalizedString shortDesc;
};
struct PlayerCharacter {
  char playerData[0xd80];
  TESObjectREFR* weaponAmmoRef;
};
extern PlayerCharacter* pPlayer;
class BGSInventoryItem {
public:
  struct Stack {
    char referenceData[0x10];
    Stack* spNextStack;
    void* spExtra;
    unsigned uiCount;
    unsigned short usFlags;
    bool IsTemporary() const { return (usFlags >> 5) & 1; }
  };
  TESBoundObject* pObject;
  Stack* spStackData;
  template<class Visitor> __forceinline void VisitStacks(Visitor& visit) const {
    const Stack* stack = spStackData;
    bool more;
    do {
      if (!stack) break;
      more = visit(stack);
      stack = stack->spNextStack;
    } while (more);
  }
};
class PipboyInventoryData {
  char dataGroupAndSinks[0xe8];
  PipboyObject& rInventoryObject;
  void RepopulateItem(const BGSInventoryItem* apInventoryItem);
  void IncrementVersion() throw();
};
struct StackEntry { PipboyObject* pLinkedObject; };
extern void PipboyInventoryData_RemoveItem(PipboyInventoryData*, const BGSInventoryItem*) throw();
extern bool InventoryUserUIUtils_IsValidItem_uint(const BGSInventoryItem&, unsigned) throw();
extern void PipboyInventoryData_AddItemToData(PipboyInventoryData*, const BGSInventoryItem*, const BGSInventoryItem::Stack*, unsigned) throw();
extern StackEntry* PipboyInventoryData_GetMergeableStackEntry(PipboyInventoryData*, const BGSInventoryItem*, const BGSInventoryItem::Stack*) throw();
extern void PipboyInventoryData_PopulateComparisonInfoForItem(PipboyInventoryData*, int, PipboyObject*) throw();
extern int BSsprintf_char_uint64(char*, unsigned __int64, const char*, ...) throw();
extern unsigned PipboyArray_GetSize(const PipboyArray*) throw();
extern const char* BGSLocalizedString_QString(const BGSLocalizedString*) throw();
extern bool operator_eq_char_BSFixedStringCS(const char*, const BSFixedStringCS&) throw();
extern bool TESAmmo_GetReloadsWithAmmoRef(const TESAmmo*) throw();
extern PipboyPrimitiveValue_BSFixedStringCS* PipboyObject_GetMember_PipboyPrimitiveValue_BSFixedStringCS(PipboyObject*, const BSFixedString&) throw();
extern BSFixedString PipboyInventoryData_ItemCardInfoKeySC, PipboyInventoryData_TextKeySC, PipboyInventoryData_ValueKeySC;

struct AddInventoryStack {
  PipboyInventoryData* self;
  const BGSInventoryItem* apInventoryItem;
  unsigned stackID, count;
  __forceinline bool operator()(const BGSInventoryItem::Stack* stack) {
    count += stack->uiCount;
    if (!stack->IsTemporary() && InventoryUserUIUtils_IsValidItem_uint(*apInventoryItem, stackID) && stack->uiCount > 0)
      PipboyInventoryData_AddItemToData(self, apInventoryItem, stack, stackID);
    ++stackID;
    return true;
  }
};
struct RefreshComparison {
  PipboyInventoryData* self;
  const BGSInventoryItem* apInventoryItem;
  __forceinline bool operator()(const BGSInventoryItem::Stack* stack) const {
    StackEntry* entry = PipboyInventoryData_GetMergeableStackEntry(self, apInventoryItem, stack);
    if (entry)
      PipboyInventoryData_PopulateComparisonInfoForItem(self, apInventoryItem->pObject->cFormType, entry->pLinkedObject);
    return true;
  }
};

// src: PC_PDB_2019 0x140c10b60
void PipboyInventoryData::RepopulateItem(const BGSInventoryItem* apInventoryItem) {
  PipboyInventoryData_RemoveItem(this, apInventoryItem);
  AddInventoryStack add = {this, apInventoryItem, 0, 0};
  apInventoryItem->VisitStacks(add);
  RefreshComparison update = {this, apInventoryItem};
  apInventoryItem->VisitStacks(update);
  if (apInventoryItem->pObject->cFormType == 44) {
    char arrayKeyChar[10];
    BSsprintf_char_uint64(arrayKeyChar, sizeof(arrayKeyChar), "%d", 43);
    BSFixedString arrayKey(arrayKeyChar);
    PipboyArray* items = rInventoryObject.Get<PipboyArray>(arrayKey);
    const TESAmmo* pammo = static_cast<const TESAmmo*>(apInventoryItem->pObject);
    if (items) {
      for (unsigned i = 0; i < PipboyArray_GetSize(items); ++i) {
        PipboyObject* item = static_cast<PipboyObject*>(items->Elements_pBuffer[i]);
        PipboyArray* stats = item->Get<PipboyArray>(PipboyInventoryData_ItemCardInfoKeySC);
        for (unsigned j = 0; j < PipboyArray_GetSize(stats); ++j) {
          PipboyObject* stat = stats->GetObject(j);
          PipboyPrimitiveValue_BSFixedStringCS* name = stat->Get<PipboyPrimitiveValue_BSFixedStringCS>(PipboyInventoryData_TextKeySC);
          if (!name) continue;
          bool same;
          {
            BSFixedStringCS text(name->Value);
            same = operator_eq_char_BSFixedStringCS(BGSLocalizedString_QString(&pammo->shortDesc), text);
          }
          if (!same) continue;
          if (TESAmmo_GetReloadsWithAmmoRef(pammo) && pPlayer->weaponAmmoRef) {
            PipboyPrimitiveValue_BSFixedStringCS* amount = PipboyObject_GetMember_PipboyPrimitiveValue_BSFixedStringCS(stats->GetObject(j), PipboyInventoryData_ValueKeySC);
            if (amount) amount->Set("-");
          } else {
            PipboyUInt* amount = stats->GetObject(j)->Get<PipboyUInt>(PipboyInventoryData_ValueKeySC);
            if (amount) amount->Set(add.count);
          }
        }
      }
    }
  }
  IncrementVersion();
}
}   // namespace ns_PipboyInventoryData_RepopulateItem

// @f4 0x140c10fa0  game/interface/PipboyInventoryData.cpp:2778
namespace ns_PipboyInventoryData_QueueItemCardRepopulate {

struct QueuedRepopulateCategorySet {
    uint8_t data[0x20];
    void* sentinel;
    uint8_t tail[0x10];
};

class PipboyDataGroup {
public:
    uint8_t pad00[0x170];
    QueuedRepopulateCategorySet queuedRepopulateCategories;
};


class PipboyInventoryData : public PipboyDataGroup {
public:
    void QueueItemCardRepopulate(ENUM_FORM_ID aFormType);
};

extern "C" void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
extern "C" int BSTScatterTableKernel_SetAtIfNotPresent_ENUM_FORM_ID(QueuedRepopulateCategorySet* set, void* sentinel, unsigned int hash,
                             const ENUM_FORM_ID* key, const ENUM_FORM_ID* value, void* previous);
extern "C" void BSTScatterTableBase_Rehash_ENUM_FORM_ID_BSTSetKeyValuePolicy(QueuedRepopulateCategorySet* set);

// src: PC_PDB_2019 0x140c10fa0
void PipboyInventoryData::QueueItemCardRepopulate(ENUM_FORM_ID aFormType)
{
    QueuedRepopulateCategorySet* set = &queuedRepopulateCategories;
    NoOpPreviousValueFunctor functor;
    unsigned int hashed;
    BSCRC32_GenerateCRC_2(&hashed, static_cast<unsigned int>(aFormType), 0);
    unsigned int hash = hashed;
    while (!BSTScatterTableKernel_SetAtIfNotPresent_ENUM_FORM_ID(set, set->sentinel, hash, &aFormType, &aFormType, &functor)) {
        BSTScatterTableBase_Rehash_ENUM_FORM_ID_BSTSetKeyValuePolicy(set);
    }
}
}   // namespace ns_PipboyInventoryData_QueueItemCardRepopulate

// @f4 0x140c11040  game/interface/PipboyInventoryData.cpp:2690
namespace ns_PipboyInventoryData_IncrementVersion {
// src: PC_PDB_2019 0x140c11040

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern "C" BSFixedString PipboyInventoryData_VersionKeySC;  // the "version" member name

class PipboyValue {
public:
    virtual void v00();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void SetDirty();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            SetDirty();
        }
    }
    char pad08[0x10];
    T Value;  // 0x18
};

class PipboyObject {
public:
    struct Entry {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x24];
    unsigned int uiCapacity;  // 0x24
    char pad28[0x8];
    Entry* pSentinel;  // 0x30
    char pad38[0x8];
    Entry* pEntries;  // 0x40
};

class PipboyInventoryData {
    void IncrementVersion();

    char pad00[0xE8];
    PipboyObject& rInventoryObject;  // 0xE8
};

void PipboyInventoryData::IncrementVersion()
{
    PipboyValue* pValue = 0;
    rInventoryObject.GetMember(PipboyInventoryData_VersionKeySC, pValue);
    PipboyPrimitiveValue<unsigned int>* pVersion = static_cast<PipboyPrimitiveValue<unsigned int>*>(pValue);
    pVersion->SetValue(pVersion->Value + 1);
}
}   // namespace ns_PipboyInventoryData_IncrementVersion

// @f4 0x140c110e0  game/interface/PipboyInventoryData.cpp:2084
namespace ns_PipboyInventoryData_RepopulateSortedIds {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);  // src: PC_PDB_2019 0x141b10830
}

class PipboyArray;

// src: STRING "SortedIDS"
extern BSFixedString PipboyInventoryData_SortedIDSKeySC;

namespace BSContainer {
enum ForEachResult { Stop, Continue };  // src: reasoned names for traversal results
}

class PipboyObject;
class BGSComponent;

// src: PC_PDB_2019 array specialization
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class Visitor>
    BSContainer::ForEachResult ForEach(const Visitor& visitor);
};

// src: reasoned names for the entry, bucket and allocator fields
template <class Key, class Value>
struct BSTDefaultScatterTable;

// src: reasoned names for the entry, bucket and allocator fields
template <class Key, class Value, template <class, class> class Table>
class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    Entry* Find(const BSFixedString& key, unsigned int hash) const
    {
        Entry* found = nullptr;
        Entry* buckets = entries;
        if (buckets) {
            Entry* entry = &buckets[(capacity - 1) & hash];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

private:
    uint64_t storageState;
    unsigned int growthState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* sentinel;
    uint64_t allocatorState;
    Entry* entries;
};


class PipboyArray : public PipboyValue {
public:
    unsigned int GetSize() const;  // src: PC_PDB_2019 0x140c04260
    void RemoveElement(unsigned int index);  // src: PC_PDB_2019 0x140c04270
};

class PipboyObject : public PipboyValue {
public:
    // src: modding community, typed lookup in the object's member table
    template <class T>
    T* GetMember(const BSFixedString& key)
    {
        T* member = nullptr;
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
        const auto* entry = members.Find(key, hash);
        if (entry)
            member = static_cast<T*>(entry->value);
        return member;
    }

private:
    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> members;
};

// src: PC_PDB_2019 0x140c15e70
class lambda_88d973a9abc28ee6f881faad85d12ae9 {
public:
    explicit lambda_88d973a9abc28ee6f881faad85d12ae9(PipboyArray*& sortedItems)
        : sortedItems(sortedItems)
    {}

private:
    PipboyArray*& sortedItems;
};



namespace BGSInventoryListEvent { struct Event; }
namespace ActorEquipManagerEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; struct PerkValueChangedEvent; }
namespace InventoryInterface { struct FavoriteChangedEvent; }
namespace HolotapeStateChanged { struct Event; }
namespace BGSInventoryItemEvent { struct Event; }
namespace FavoriteMgr_Events { struct ComponentFavoriteEvent; }
namespace PlayerDifficultySettingChanged { struct Event; }

// src: PC_PDB_2019 0x140c110e0
class PipboyInventoryData :
    public PipboyDataGroup,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public BSTEventSink<ActorEquipManagerEvent::Event>,
    public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
    public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSink<PerkValueEvents::PerkValueChangedEvent>,
    public BSTEventSink<InventoryInterface::FavoriteChangedEvent>,
    public BSTEventSink<HolotapeStateChanged::Event>,
    public BSTEventSink<BGSInventoryItemEvent::Event>,
    public BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>,
    public BSTEventSink<PlayerDifficultySettingChanged::Event> {
    struct ItemEntry;

    PipboyObject& rInventoryObject;
    BSTHashMap<int, ItemEntry*, BSTDefaultScatterTable> ItemEntries;
    BSTHashMap<const BGSComponent*, PipboyObject*, BSTDefaultScatterTable> InvComponents;
    BSTArray<PipboyObject*, BSTArrayHeapAllocator> SortedItems;

    void IncrementVersion();  // src: PC_PDB_2019 0x140c11040
    void RepopulateSortedIds();
};

// src: PC_PDB_2019 0x140c110e0
void PipboyInventoryData::RepopulateSortedIds()
{
    PipboyArray* psortedItemsData = rInventoryObject.GetMember<PipboyArray>(PipboyInventoryData_SortedIDSKeySC);
    while (psortedItemsData->GetSize())
        psortedItemsData->RemoveElement(0);

    SortedItems.ForEach(lambda_88d973a9abc28ee6f881faad85d12ae9(psortedItemsData));
    IncrementVersion();
}
}   // namespace ns_PipboyInventoryData_RepopulateSortedIds

// @f4 0x140c111d0  game/interface/PipboyInventoryData.cpp:1931
namespace ns_PipboyInventoryData_RemoveObjectFromSortData {
namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& a_crc, uint64_t a_value, uint32_t a_seed);
}

// The engine's dynamic array: the heap block followed by the element count.  src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // An element pointer into the array.
    struct iterator
    {
        bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
        iterator& operator++()
        {
            ++ptr;
            return *this;
        }
        T& operator*() const { return *ptr; }

        T* ptr;
    };

    iterator begin()
    {
        iterator it;
        it.ptr = size == 0 ? 0 : (T*)data;
        return it;
    }
    iterator end()
    {
        iterator it;
        it.ptr = size == 0 ? 0 : (T*)data + size;
        return it;
    }

    // Removes the element at the iterator.
    void erase(const iterator& a_where)
    {
        uint32_t index = (uint32_t)(a_where.ptr - (T*)data);
        if (size == 1) {
            if (data) {
                size = 0;
            }
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

// A hash map keyed by pooled strings (hashed by their data pointer).  src: reasoned name
template <class Value>
class BSTFixedStringHashMap
{
public:
    struct Entry
    {
        BSFixedString Key;
        Value value;
        Entry* pNext;
    };

    // The entry holding the key, or null.
    const Entry* GetAt(const Entry* a_entries, uint32_t a_hash, const BSFixedString& a_key) const
    {
        const Entry* result = 0;
        if (a_entries) {
            const Entry* entry = &a_entries[a_hash & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key.pData == a_key.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    bool GetAt(const Entry* a_entries, uint32_t a_hash, const BSFixedString& a_key, Value& a_value) const
    {
        const Entry* entry = GetAt(a_entries, a_hash, a_key);
        if (entry) {
            a_value = entry->value;
            return true;
        }
        return false;
    }

    bool GetValue(const BSFixedString& a_key, Value& a_value) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)a_key.pData, 0);
        return GetAt(pTable, hash, a_key, a_value);
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    uint64_t unk20;
    Entry* pTable;
};


class PipboyArray : public PipboyValue
{
public:
    // src: PC_PDB_2019 0x140c04270
    void RemoveElement(uint32_t aiIndex);
};

class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T* GetMember(const BSFixedString& a_name)
    {
        PipboyValue* value = 0;
        MemberMap.GetValue(a_name, value);
        return static_cast<T*>(value);
    }

    BSTFixedStringHashMap<PipboyValue*> MemberMap;
};

// PipboyInventoryData::SortedIDSKeySC
extern const BSFixedString PipboyInventoryData_SortedIDSKeySC;

class PipboyInventoryData
{
public:
    virtual ~PipboyInventoryData();

    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t PipboyDataMutex_CriticalSection_DebugInfo;
    uint64_t unk68;
    uint64_t PipboyDataMutex_CriticalSection_OwningThread;
    uint64_t PipboyDataMutex_CriticalSection_LockSemaphore;
    uint64_t PipboyDataMutex_CriticalSection_SpinCount;
    uint64_t rThrottleManager;
    uint64_t rRootValue;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    PipboyObject* rInventoryObject;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t ItemEntries_pTerminator;
    uint64_t unk110;
    uint64_t ItemEntries_pTable;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t InvComponents_pTerminator;
    uint64_t unk140;
    uint64_t InvComponents_pTable;
    BSTArray<PipboyObject*> SortedItems;

private:
    void RemoveObjectFromSortData(PipboyObject* apObjectToRemove);
};

// src: PC_PDB_2019 0x140c111d0
void PipboyInventoryData::RemoveObjectFromSortData(PipboyObject* apObjectToRemove)
{
    PipboyArray* pSortedIDs = rInventoryObject->GetMember<PipboyArray>(PipboyInventoryData_SortedIDSKeySC);
    uint32_t uiindex = 0;
    for (BSTArray<PipboyObject*>::iterator it = SortedItems.begin(); it != SortedItems.end(); ++uiindex, ++it) {
        if (*it == apObjectToRemove) {
            pSortedIDs->RemoveElement(uiindex);
            SortedItems.erase(it);
            return;
        }
    }
}
}   // namespace ns_PipboyInventoryData_RemoveObjectFromSortData

// @f4 0x140c11880  game/interface/PipboyInventoryData.cpp:2708
namespace ns_PipboyInventoryData_ClearAllItems {
class BGSComponent;
class PipboyObject;
struct TableId;

void TableId_Lookup(TableId*);

namespace BSCRC32 {
    void GenerateCRC(unsigned int&, unsigned __int64, unsigned int);
}

class MemoryManager {
public:
    void Deallocate(void*, bool);
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char*, unsigned int*);
};

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

inline void FreeInventoryStorage(void* storage)
{
    MemoryManager::GetSingleton().Deallocate(storage, false);
}


template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy;


template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int>
struct BSTScatterTableTraits;

template <class Traits>
struct BSTScatterTableKernel {
    static void NoOpFunctor(const BGSComponent* const&, PipboyObject* const&);
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<
    const BGSComponent*, PipboyObject*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const BGSComponent*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSComponent*, PipboyObject*,
        BSTScatterTableDefaultKVStorage> >, 8> > ComponentTableKernel;

template <class Key, class Value>
struct ScatterTableMapStorage {
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;

    template <class Visitor>
    void Clear(Visitor visit)
    {
        Entry* entry = entries;
        if (entry) {
            unsigned int remaining = capacity;
            while (remaining--) {
                if (entry->next) {
                    visit(entry->key, entry->value);
                    entry->next = nullptr;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        freeOffset = capacity;
    }

    struct Iterator {
        Entry* entry;
        Entry* end;

        Iterator() : entry(nullptr), end(nullptr) {}

        void SeekFirst(Entry* first, unsigned int capacity)
        {
            if (first) {
                entry = first;
                end = first + capacity;
            }
            while (first && entry < end && !entry->next) {
                ++entry;
            }
        }

        void operator++()
        {
            do {
                ++entry;
            } while (entry < end && !entry->next);
        }

        void GetValue(Value& value) const
        {
            if (entry) {
                value = entry->value;
            }
        }
    };


    Entry* end() const
    {
        return entries ? entries + capacity : nullptr;
    }

    Entry* Find(const Key& key, unsigned int hash) const
    {
        if (!entries) {
            return nullptr;
        }
        Entry* entry = entries + (hash & (capacity - 1));
        Entry* result = nullptr;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
        return result;
    }

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* chainEnd;
    void* allocatorData;
    Entry* entries;
};

enum ENUM_FORM_ID {
    SCRL_ID = 0x1a,
    ARMO_ID = 0x1d,
    BOOK_ID = 0x1e,
    INGR_ID = 0x21,
    MISC_ID = 0x23,
    WEAP_ID = 0x2b,
    AMMO_ID = 0x2c,
    KEYM_ID = 0x2f,
    ALCH_ID = 0x30,
    NOTE_ID = 0x32
};

class BGSInventoryItem {
public:
    class Stack;
};

template <class Key>
struct ScatterTableSetStorage {
    struct Entry {
        Key key;
        Entry* next;
    };

    template <class Visitor>
    void Clear(Visitor visit)
    {
        Entry* entry = entries;
        if (entry) {
            unsigned int remaining = capacity;
            while (remaining--) {
                if (entry->next) {
                    visit(entry->key, entry->key);
                    entry->next = nullptr;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        freeOffset = capacity;
    }

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* chainEnd;
    void* allocatorData;
    Entry* entries;
};

class BSFixedString {
public:
    const void* entry;

    bool operator==(const BSFixedString& other) const
    {
        return entry == other.entry;
    }
};

class PipboyArray {
public:
    void Clear();
};

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void Visit();
    virtual void Write();
    virtual void Read();
    virtual void Reset();

private:
    unsigned char valueState[0x10];
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(T newValue)
    {
        if (value != newValue) {
            value = newValue;
            OnValueChanged();
        }
    }

protected:
    virtual void OnValueChanged();

private:
    T value;
};

class PipboyObject {
public:
    template <class T>
    T* GetMember(const BSFixedString& name)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(name.entry), 0);
        const auto* entry = members.Find(name, hash);
        return entry ? reinterpret_cast<T*>(entry->value) : nullptr;
    }

private:
    unsigned char objectState[0x20];
    ScatterTableMapStorage<BSFixedString, PipboyValue*> members;
};

extern "C" {
    extern BSFixedString PipboyInventoryData_InventoryComponentsKeySC; // InvComponents
    extern BSFixedString PipboyInventoryData_SortedIDSKeySC; // sortedIDS
    extern BSFixedString PipboyInventoryData_StimpakIDIsValidKeySC; // stimpakObjectIDIsValid
    extern BSFixedString PipboyInventoryData_RadawayIDIsValidKeySC; // radawayObjectIDIsValid

    void BSTScatterTableKernel_NoOpFunctor_ENUM_FORM_ID_BSTSetKeyValuePolicy(const BGSInventoryItem::Stack* const&, const BGSInventoryItem::Stack* const&);
}

template <class Element>
struct BSTList {
    struct Node {
        Node* next;
        Node* previous;
        Element item;
    };

    struct Iterator {
        Node* node;

        explicit Iterator(Node* current) : node(current) {}
        bool operator!=(Iterator other) const { return node != other.node; }
        void operator++() { node = node->next; }
        const Element& operator*() const { return node->item; }
    };

    Iterator begin() const
    {
        return Iterator(sentinel ? sentinel->next : nullptr);
    }

    Iterator end() const { return Iterator(sentinel); }

    void Clear()
    {
        if (sentinel) {
            for (Node* node = sentinel->next; node != sentinel;) {
                Node* next = node->next;
                FreeInventoryStorage(node);
                node = next;
            }
            sentinel->previous = sentinel;
            sentinel->next = sentinel;
        }
    }

    ~BSTList()
    {
        Clear();
        if (sentinel) {
            FreeInventoryStorage(sentinel);
            sentinel = nullptr;
        }
    }

    Node* sentinel;
};

struct TableId {
    unsigned int uiID;
};

class PipboyObjectPtrArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class PipboyInventoryData {
public:
    struct StackEntry {
        PipboyObject* object;
        TableId stackId;

        ~StackEntry() { TableId_Lookup(&stackId); }
    };

    struct ItemEntry : BSTList<StackEntry*> {};

private:
    void ClearAllItems();
    void ClearAllItemsOnSection(ENUM_FORM_ID);

    unsigned char baseState[0xe8];
    PipboyObject* rInventoryObject;
    unsigned char inventoryState[8];
    ScatterTableMapStorage<int, ItemEntry*> items;
    unsigned char itemMapState[8];
    ScatterTableMapStorage<const BGSComponent*, PipboyObject*> components;
    PipboyObjectPtrArray SortedItems;
    unsigned char sortState[8];
    ScatterTableSetStorage<const BGSInventoryItem::Stack*> pendingStacks;
};

// The item map's empty visitor shares the pointer-map no-op body.
extern "C" void BSTScatterTableKernel_NoOpFunctor_PipboyInventoryData(const int&, PipboyInventoryData::ItemEntry* const&);

// src: PC_PDB_2019 0x140c11880
void PipboyInventoryData::ClearAllItems()
{
    components.Clear(ComponentTableKernel::NoOpFunctor);

    SortedItems.Clear();

    pendingStacks.Clear(BSTScatterTableKernel_NoOpFunctor_ENUM_FORM_ID_BSTSetKeyValuePolicy);

    ScatterTableMapStorage<int, ItemEntry*>::Iterator it;
    it.SeekFirst(items.entries, items.capacity);
    for (; it.entry != items.end(); ++it) {
        ItemEntry* pitemEntry;
        it.GetValue(pitemEntry);
        for (auto node = pitemEntry->begin(); node != pitemEntry->end(); ++node) {
            if (StackEntry* stack = *node) {
                stack->~StackEntry();
                FreeInventoryStorage(stack);
            }
        }
        pitemEntry->~ItemEntry();
        FreeInventoryStorage(pitemEntry);
    }
    items.Clear(BSTScatterTableKernel_NoOpFunctor_PipboyInventoryData);

    if (auto* componentsArray = rInventoryObject->GetMember<PipboyArray>(PipboyInventoryData_InventoryComponentsKeySC)) {
        componentsArray->Clear();
    }
    if (auto* sortedIds = rInventoryObject->GetMember<PipboyArray>(PipboyInventoryData_SortedIDSKeySC)) {
        sortedIds->Clear();
    }
    if (auto* stimValid = rInventoryObject->GetMember<PipboyPrimitiveValue<bool> >(PipboyInventoryData_StimpakIDIsValidKeySC)) {
        stimValid->SetValue(false);
    }
    if (auto* radAwayValid = rInventoryObject->GetMember<PipboyPrimitiveValue<bool> >(PipboyInventoryData_RadawayIDIsValidKeySC)) {
        radAwayValid->SetValue(false);
    }

    ClearAllItemsOnSection(WEAP_ID);
    ClearAllItemsOnSection(AMMO_ID);
    ClearAllItemsOnSection(ARMO_ID);
    ClearAllItemsOnSection(NOTE_ID);
    ClearAllItemsOnSection(ALCH_ID);
    ClearAllItemsOnSection(INGR_ID);
    ClearAllItemsOnSection(BOOK_ID);
    ClearAllItemsOnSection(SCRL_ID);
    ClearAllItemsOnSection(KEYM_ID);
    ClearAllItemsOnSection(MISC_ID);
}
}   // namespace ns_PipboyInventoryData_ClearAllItems

// @f4 0x140c11f00  game/interface/PipboyInventoryData.cpp:296
namespace ns_PipboyInventoryData_lambda_e99e71c7_operator_call {
// src: PDB 1.10.155

// src: PDB 1.10.155 (TESForm_vtbl, slot 71)
struct TESFormVtbl
{
    void* fn[71];
    unsigned int (*GetFilledSlots)(TESForm* form);
};


// src: PDB 1.10.155
struct BGSInventoryItem
{
    TESForm* pObject;   // 0x00
    void* spStackData;  // 0x08
};

struct IKeywordFormBase;

// src: PDB 1.10.155 (IKeywordFormBase_vtbl)
struct IKeywordFormBaseVtbl
{
    void* dtr;
    bool (*HasKeyword)(const IKeywordFormBase* self, const TESForm* keyword, const void* instanceData);
};

// src: PDB 1.10.155
struct IKeywordFormBase
{
    IKeywordFormBaseVtbl* pVtbl;  // 0x00

    bool HasKeyword(const TESForm* keyword, const void* instanceData) const
    {
        return pVtbl->HasKeyword(this, keyword, instanceData);
    }
};

// src: PDB 1.10.155
struct BGSKeywordForm
{
    void** pComponentVtbl;          // 0x00 (BaseFormComponent)
    IKeywordFormBase keywordBase;   // 0x08
};

// Callback of the equipped-item scan; holds the captured result variable.
struct InventoryTypeCapture
{
    unsigned int* undiesType;
};

extern TESForm* VaultSuit_DO_pForm;

const BGSKeywordForm* BGSKeywordForm_GetFormAsKeywordFormConst(const TESForm* form);

// True while no equipped item has matched yet.
unsigned int PipboyInventoryData_lambda_e99e71c7_operator_call(InventoryTypeCapture* capture, const BGSInventoryItem* arItem)
{
    TESForm* form = arItem->pObject;
    bool empty = false;
    if (arItem->pObject->cFormType == ARMO_ID && form != nullptr &&
        form->cFormType == ARMO_ID && (form->GetFilledSlots() & 0x7C0) != 0)
    {
        const BGSKeywordForm* keywords = BGSKeywordForm_GetFormAsKeywordFormConst(arItem->pObject);
        bool hasKeyword = false;
        if (keywords != nullptr)
            hasKeyword = keywords->keywordBase.HasKeyword(VaultSuit_DO_pForm, nullptr);
        *capture->undiesType = (hasKeyword != 0) + 1;
    }
    empty = *capture->undiesType == 0;
    return empty;
}
}   // namespace ns_PipboyInventoryData_lambda_e99e71c7_operator_call

// @f4 0x140c12200  game/interface/PipboyInventoryData.cpp:405
namespace ns_PipboyInventoryData_lambda_e2ac6d63_operator_call {
struct GlobalState;

struct EffectSetting
{
    uint8_t unk00[0x70];
    uint32_t data_iFlags;
};

struct EffectItem
{
    uint64_t unk00;
    uint64_t unk08;
    EffectSetting* pEffectSetting;
};

struct BSTTuple_unsigned_int_float
{
    int32_t First;
    float Second;
};

struct BSScrapArray_BSTTuple_unsigned_int_float
{
    uint64_t pScrapHeap;
    BSTTuple_unsigned_int_float* pBuffer;
    uint64_t unk10;
    uint32_t iSize;
};

struct Context
{
    void* enchantment;
    void* unknownTarget;
    BSScrapArray_BSTTuple_unsigned_int_float* aDamageValuesPerType;
};

class PlayerCharacter;
extern "C" PlayerCharacter* pPlayer;

void* EffectSetting_GetResistanceVariable(EffectSetting* object);
float EffectItem_GetMagnitude(EffectItem* arg);
void BGSEntryPoint_HandleEntryPoint(int code, void* data, void* first, void* second, float* out);
int InventoryUserUIUtils_GetDamageTypePosition_ActorValueInfo(void* handle);

int PipboyInventoryData_lambda_e2ac6d63_operator_call(Context* context, EffectItem* arg)
{
    EffectSetting* object = arg->pEffectSetting;
    if (object != 0 && !((uint8_t)(object->data_iFlags >> 15) & 1))
    {
    void* pinfo = EffectSetting_GetResistanceVariable(object);
    float mag = EffectItem_GetMagnitude(arg);
    BGSEntryPoint_HandleEntryPoint(0x1d, (*&pPlayer), context->enchantment, context->unknownTarget, &mag);

    if (pinfo != 0 && mag > 0.0f)
    {
        int match = InventoryUserUIUtils_GetDamageTypePosition_ActorValueInfo(pinfo);
        BSScrapArray_BSTTuple_unsigned_int_float* array = context->aDamageValuesPerType;
        uint32_t count = array->iSize;
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < count; ++i)
        {
            if (index != 0xFFFFFFFF)
                break;
            if (match == array->pBuffer[i].First)
                index = i;
        }
        if (index != 0xFFFFFFFF)
            array->pBuffer[index].Second += mag;
    }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryData_lambda_e2ac6d63_operator_call

// @f4 0x140c12330  game/interface/PipboyInventoryData.cpp:491
namespace ns_PipboyInventoryData_lambda_c82a2352_operator_call {
struct TBO_InstanceData
{
    virtual ~TBO_InstanceData();
    volatile long refCount;
};

struct Handle
{
    ~Handle() throw()
    {
        TBO_InstanceData* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }
    void* pad00;
    TBO_InstanceData* object;
};

struct ActorValue
{
    char pad00[0xa8];
    void* pDAMAGE_RESISTANCE;
};

struct Source
{
    char pad00[0x20];
    void* key;
};

struct BSTTuple_unsigned_int_float
{
    uint32_t First;
    float Second;
};

struct BSScrapArray_BSTTuple_unsigned_int_float
{
    char pad00[8];
    BSTTuple_unsigned_int_float* pBuffer;
    char pad10[8];
    uint32_t iSize;
};

struct Modifier
{
    float* farmorRating;
    float* aScale;
    BSScrapArray_BSTTuple_unsigned_int_float* aResistValuesPerType;
};

Handle BGSObjectInstance_ctor_TESForm(void* source, void* extra) throw();
ActorValue* BSTSingletonImplicit_ActorValue_QInstance() throw();
uint32_t InventoryUserUIUtils_GetDamageTypePosition_BGSDamageType(void* source) throw();

int PipboyInventoryData_lambda_c82a2352_operator_call(Modifier* self, Source* apForm, int aValue)
{
    Handle damageTypeInstance = BGSObjectInstance_ctor_TESForm(apForm, 0);
    float total = (float)aValue;
    void* key = apForm->key;
    if (key == BSTSingletonImplicit_ActorValue_QInstance()->pDAMAGE_RESISTANCE)
        total += *self->aScale * *self->farmorRating;
    uint32_t id = InventoryUserUIUtils_GetDamageTypePosition_BGSDamageType(apForm);
    BSScrapArray_BSTTuple_unsigned_int_float* table = self->aResistValuesPerType;
    uint32_t found = (uint32_t)-1;
    for (uint32_t i = 0; i < table->iSize && found == (uint32_t)-1; ++i)
    {
        if (id == table->pBuffer[i].First)
            found = i;
    }
    if (found != (uint32_t)-1)
    {
        total *= *self->aScale;
        table->pBuffer[found].Second += total;
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryData_lambda_c82a2352_operator_call

// @f4 0x140c12430  game/interface/PipboyInventoryData.cpp:580
namespace ns_PipboyInventoryData_lambda_54ba5e51_operator_call {
// src: PC_PDB_2019 0x140c12430

namespace BSContainer
{
    enum ForEachResult { Stop = 0, Continue = 1 };
}

class TESBoundObject;
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad00[0x10];
        Stack* spNextStack;          // +0x10 (smart pointer)
        void* spExtra;               // +0x18
        unsigned int uiCount;       // +0x20
        bool IsHidden() const { return static_cast<bool>((usFlags >> 5) & 1); }
        unsigned short usFlags;     // +0x24
    };

    TESBoundObject* pObject;          // +0x00
    Stack* spStackData;      // +0x08 (smart pointer)
};

namespace InventoryUserUIUtils
{
    bool IsValidItem(const BGSInventoryItem& arItem, unsigned int auiStackIndex);
}

struct InventoryItemClosure;

class PipboyInventoryData
{
    friend struct InventoryItemClosure;

private:
    void AddItemToData(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack, unsigned int auiStackIndex);
};

// The item lambda of the inventory rebuild: adds every valid stack of an item.
struct InventoryItemClosure
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arInventoryItem) const;
    PipboyInventoryData* __this;
};

BSContainer::ForEachResult InventoryItemClosure::operator()(const BGSInventoryItem& arInventoryItem) const
{
    unsigned int uistackID = 0;
    const BGSInventoryItem::Stack* pStack = arInventoryItem.spStackData;
    bool bDone = false;
    do {
        if (pStack) {
            if (!pStack->IsHidden() && InventoryUserUIUtils::IsValidItem(arInventoryItem, uistackID) && pStack->uiCount > 0)
                __this->AddItemToData(&arInventoryItem, pStack, uistackID);
            pStack = pStack->spNextStack;
            ++uistackID;
        } else {
            bDone = true;
        }
    } while (!bDone);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryData_lambda_54ba5e51_operator_call

// @f4 0x140c124d0  game/interface/PipboyInventoryData.cpp:583
namespace ns_PipboyInventoryData_lambda_3d2fbbf5_operator_call {
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        unsigned char pad[0x20];
        unsigned int uiCount;
        unsigned short usFlags;

        bool IsFlagSet() const { return ((usFlags >> 5) & 1) != 0; }
    };
};

namespace InventoryUserUIUtils
{
    bool IsValidItem(const BGSInventoryItem& item, unsigned int index);
}

struct InventoryAddClosure;

class PipboyInventoryData
{
private:
    void AddItemToData(const BGSInventoryItem* item, const BGSInventoryItem::Stack* stack, unsigned int index);

    friend int PipboyInventoryData_lambda_3d2fbbf5_operator_call(InventoryAddClosure* self, BGSInventoryItem::Stack* stack);
};

struct InventoryAddClosure
{
    const BGSInventoryItem* arInventoryItem;
    unsigned int* uistackID;
    PipboyInventoryData** __this;
};

int PipboyInventoryData_lambda_3d2fbbf5_operator_call(InventoryAddClosure* self, BGSInventoryItem::Stack* arStack)
{
    if (!arStack->IsFlagSet()
        && InventoryUserUIUtils::IsValidItem(*self->arInventoryItem, *self->uistackID)
        && arStack->uiCount > 0)
    {
        (*self->__this)->AddItemToData(self->arInventoryItem, arStack, *self->uistackID);
    }
    ++(*self->uistackID);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryData_lambda_3d2fbbf5_operator_call

// @f4 0x140c12d70  game/interface/PipboyInventoryData.cpp:803
namespace ns_PipboyInventoryData_lambda_b561313f_operator_call {
class PipboyInventoryData;
struct BSScrapArray_PipboyInventoryData_StackEntry_ptr { char pad00[0x8]; void* pBuffer; unsigned int uiAllocSize; };   // the members used here
struct lambda_b561313f   // the members used here
{
    int* aItemTypeID;   // 0x00
    PipboyInventoryData* __this;   // 0x08
    BSScrapArray_PipboyInventoryData_StackEntry_ptr* aComparisonItems;   // 0x10
};

// src: PC_PDB_2019 0x140c12d70 (declaration types; members are read and written at byte offsets)

extern uint8_t BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
bool BGSInventoryItem_IsEquipped_uint(BGSInventoryItem*, uint32_t);
uint32_t BGSInventoryItem_GetEquippedStackID(BGSInventoryItem*);
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);
uint8_t* BGSInventoryItem_GetStackAt(BGSInventoryItem*, uint32_t);
uint8_t* PipboyInventoryData_GetMergeableStackEntry(uint8_t*, BGSInventoryItem*, uint8_t*);

uint32_t PipboyInventoryData_lambda_b561313f_operator_call(lambda_b561313f* self, BGSInventoryItem* arItem)
{
    uint64_t l18[2];
    bool uint;
    uint32_t equippedStackID;
    uint8_t* stackAt;
    PipboyInventoryData* t3;
    uint8_t* mergeableStackEntry;
    BSScrapArray_PipboyInventoryData_StackEntry_ptr* t5;
    uint32_t t6;
    uint32_t addUninitialized;
    if (((uint32_t)arItem->pObject->cFormType == *(uint32_t*)((uint8_t*)(uint8_t*)self->aItemTypeID))) {
        uint = BGSInventoryItem_IsEquipped_uint(arItem, 0);
        if (((uint8_t)uint != (uint8_t)0x0)) {
            equippedStackID = BGSInventoryItem_GetEquippedStackID(arItem);
            stackAt = BGSInventoryItem_GetStackAt(arItem, equippedStackID);
            t3 = self->__this;
            mergeableStackEntry = PipboyInventoryData_GetMergeableStackEntry((uint8_t*)t3, arItem, stackAt);
            if (((uint64_t)mergeableStackEntry != (uint64_t)0)) {
                t5 = self->aComparisonItems;
                t6 = t5->uiAllocSize;
                *(uint64_t*)(l18) = (uint64_t)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                *(uint64_t*)((uint8_t*)l18 + 0x8) = reinterpret_cast<uint64_t>(t5);
                addUninitialized = BSTArrayBase_AddUninitialized((uint8_t*)(reinterpret_cast<uint64_t>(t5) + (uint64_t)0x18), ((uint8_t*)l18), t6, 8);
                if ((addUninitialized != 0xffffffffu)) {
                    if (((reinterpret_cast<uint64_t>(t5->pBuffer) + ((uint64_t)addUninitialized * (uint64_t)8)) != (uint64_t)0)) {
                        *(uint64_t*)((uint8_t*)(uint8_t*)(reinterpret_cast<uint64_t>(t5->pBuffer) + ((uint64_t)addUninitialized * (uint64_t)8))) = (uint64_t)mergeableStackEntry;
                        return BSContainer::Continue;
                    } else {
                        return BSContainer::Continue;
                    }
                } else {
                    return BSContainer::Continue;
                }
            } else {
                return BSContainer::Continue;
            }
        } else {
            return BSContainer::Continue;
        }
    } else {
        return BSContainer::Continue;
    }
}
}   // namespace ns_PipboyInventoryData_lambda_b561313f_operator_call

// @f4 0x140c12fd0  game/interface/PipboyInventoryData.cpp:870
namespace ns_GetItemCardDamageEntry {
// src: PC_PDB_2019 0x140c12fd0 (`anonymous namespace'::GetItemCardDamageEntry, PipboyInventoryData.cpp)

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed);
}

// src: PC_PDB_2019 (BSFixedString, reduced to its handle)
struct BSFixedString
{
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    bool operator!=(const BSFixedString& other) const { return data != other.data; }

    const char* data;
};

// src: symbol map (PipboyObject::GetMember<PipboyArray>, bound under this name)
struct Owner;
void* ScatterTableFindValue(Owner* object, const unsigned __int64& name);

// src: symbol map (PipboyArray::GetSize, bound under this name)
struct ObjectWithValue28;
unsigned int ReadValue28(const ObjectWithValue28* object);

extern unsigned __int64 PipboyInventoryData_ItemCardInfoKeySC;    // member name of the item's damage list
extern BSFixedString PipboyInventoryData_DamageTypeKeySC;    // member name of a damage entry's type

class PipboyValue;

// src: PC_PDB_2019 (BSTScatterTableEntry<K, V>)
struct PipboyMemberEntry
{
    BSFixedString key;       // 00
    PipboyValue* value;         // 08
    PipboyMemberEntry* pNext;   // 10
};

// src: PC_PDB_2019 (PipboyValue)
class PipboyValue
{
public:
    virtual ~PipboyValue();
};

// src: PC_PDB_2019 (PipboyPrimitiveValue<unsigned int>)
class PipboyUIntValue : public PipboyValue
{
public:
    unsigned __int64 parentLink;   // 08
    unsigned __int64 id;           // 10
    unsigned int value;            // 18
};

// src: PC_PDB_2019 (PipboyObject; MemberMap is a BSTHashMap<BSFixedString, PipboyValue*>)
class PipboyObject : public PipboyValue
{
public:
    unsigned __int64 parentLink;   // 08
    unsigned __int64 id;           // 10
    unsigned __int64 mapPad;       // 18
    unsigned int mapPad2;          // 20
    unsigned int uiSize;           // 24
    unsigned int uiFree;           // 28
    unsigned int uiLastFree;       // 2c
    PipboyMemberEntry* pSentinel;  // 30
    unsigned __int64 mapPad3;      // 38
    PipboyMemberEntry* pEntries;   // 40

    const PipboyMemberEntry* Find(const BSFixedString& name) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)name.data, 0);
        if (!pEntries)
            return 0;
        const PipboyMemberEntry* p = &pEntries[hash & (uiSize - 1)];
        if (!p || !p->pNext)
            return 0;
        const PipboyMemberEntry* pFound = 0;
        do
        {
            if (p->key == name)
            {
                pFound = p;
                break;
            }
            p = p->pNext;
            if (!p)
                break;
        } while (p != pSentinel);
        return pFound;
    }

    PipboyValue* GetMember(const BSFixedString& name) const
    {
        const PipboyMemberEntry* p = Find(name);
        return p ? p->value : 0;
    }
};

// src: PC_PDB_2019 (PipboyArray: BSTArray<PipboyValue*> elements at 0x18)
class PipboyArray : public PipboyValue
{
public:
    unsigned __int64 parentLink;   // 08
    unsigned __int64 id;           // 10
    PipboyValue** elements;        // 18
};

namespace
{
    PipboyObject* GetItemCardDamageEntry(PipboyObject* apItemObj, unsigned int aDamageType)
    {
        PipboyObject* preturnVal = 0;
        if (apItemObj)
        {
            PipboyArray* pDamages = static_cast<PipboyArray*>(
                ScatterTableFindValue(reinterpret_cast<Owner*>(apItemObj), PipboyInventoryData_ItemCardInfoKeySC));
            unsigned int index = 0;
            do
            {
                if (index >= ReadValue28(reinterpret_cast<ObjectWithValue28*>(pDamages)))
                    break;
                PipboyObject* pEntry = static_cast<PipboyObject*>(pDamages->elements[index]);
                if (pEntry)
                {
                    PipboyUIntValue* pType = static_cast<PipboyUIntValue*>(pEntry->GetMember(PipboyInventoryData_DamageTypeKeySC));
                    if (pType && pType->value == aDamageType)
                        preturnVal = pEntry;
                }
                ++index;
            } while (!preturnVal);
        }
        return preturnVal;
    }
}
}   // namespace ns_GetItemCardDamageEntry

// @f4 0x140c13880  game/interface/PipboyInventoryData.cpp:1658
namespace ns_PipboyInventoryData_lambda_7dfd42c3_operator_call {
// The object whose localized text is used.
struct TESForm
{
    unsigned char pad1a[0x1a];
    uint8_t cFormType;             // 0x1a
};

// The owner of the destination pair.
struct Owner
{
    void* __this;             // 0x00
    void* ritemCardSection;             // 0x08
};

extern "C" const char* ActorValueInfo_QAbbreviation(TESForm* object);
extern "C" BSFixedString* BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
extern "C" void BSFixedStringCS_dtor(BSFixedString* string);
extern "C" void PipboyInventoryData_AddItemCardInfoEntry_int(void* field0, BSFixedString* string, uint32_t flags, void* field8);

// Sends the object's localized text when it is the expected type.
extern "C" int32_t PipboyInventoryData_lambda_7dfd42c3_operator_call(Owner* owner, TESForm* object, uint32_t aValue)
{
    if (object != 0 && object->cFormType == 0x62)
    {
        const char* text = ActorValueInfo_QAbbreviation(object);
        if (text != 0 && text[0] != 0)
        {
            const char* message = ActorValueInfo_QAbbreviation(object);
            BSFixedString string;
            BSFixedString* built = BSFixedStringCS_ctor_char(&string, message);
            PipboyInventoryData_AddItemCardInfoEntry_int(owner->__this, built, aValue, owner->ritemCardSection);
            BSFixedStringCS_dtor(&string);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryData_lambda_7dfd42c3_operator_call

// @f4 0x140c139d0  game/interface/PipboyInventoryData.cpp:1709
namespace ns_PipboyInventoryData_lambda_4ce1469b_operator_call {
typedef uint64_t vfunc_t(...);

extern uint8_t PipboyPrimitiveValue_bool_vftable;
extern uint8_t PipboyPrimitiveValue_unsigned_int_vftable;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_FavoritesManager;
extern uint8_t PipboyInventoryData_TextKeySC;
extern uint8_t PipboyInventoryData_CountKeySC;
extern uint8_t PipboyInventoryData_TaggedForSearchKeySC;
uint8_t * PipboyArray_CreateElement_PipboyObject(uint8_t *);
uint8_t * PipboyObject_CreateMember_BSFixedStringCS(uint8_t *, uint8_t *, uint8_t *);
void PipboyObject_AddMember(uint8_t *, uint8_t *, uint8_t *);
uint8_t PipboyValue_ctor(uint8_t *, uint64_t);
bool FavoritesManager_IsComponentFavorite(uint8_t *, uint8_t *);
uint8_t * MemoryManager_Allocate(uint8_t *, uint64_t, uint32_t, bool);
void MemoryManager_UpdateInitState(char *, uint32_t *);
uint64_t BSFixedStringCS_ctor_char(uint8_t *, char *);
void BSFixedStringCS_dtor(uint8_t *);

struct Context {
    uint8_t *componentArray;
    uint64_t PipboyInventoryData_lambda_4ce1469b_operator_call(uint8_t *a2,uint32_t a3);
};

uint64_t Context::PipboyInventoryData_lambda_4ce1469b_operator_call(uint8_t *apForm,uint32_t aCount)
{
    uint8_t PVar1;
    uint8_t *self;
    char *v2;
    uint8_t *v3;
    uint8_t *v4;
    uint64_t home_8;

    if ((apForm == (uint8_t *)0x0) || (apForm[0x1a] != (uint8_t)0x8)) {
        apForm = (uint8_t *)0x0;
    }
    self = PipboyArray_CreateElement_PipboyObject(componentArray);
    v2 = (char *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(apForm + 0x68) + 0x40)))(apForm + 0x68);
    v3 = (uint8_t *)BSFixedStringCS_ctor_char((uint8_t *)&home_8,v2);
    PipboyObject_CreateMember_BSFixedStringCS(self,(uint8_t *)&PipboyInventoryData_TextKeySC,v3);
    BSFixedStringCS_dtor((uint8_t *)&home_8);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState((char *)(&MemoryManager_Instance_cbuffer),(uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    v4 = MemoryManager_Allocate((uint8_t *)&MemoryManager_Instance_cbuffer,0x20,0,false);
    if (v4 != (uint8_t *)0x0) {
        PipboyValue_ctor(v4,(uint64_t)self);
        *(uint32_t *)(v4 + 0x18) = aCount;
        *(uint8_t ***)v4 = (uint8_t **)(&PipboyPrimitiveValue_unsigned_int_vftable);
    }
    else {
        v4 = (uint8_t *)0x0;
    }
    PipboyObject_AddMember(self,(uint8_t *)&PipboyInventoryData_CountKeySC,v4);
    PVar1 = (uint8_t)FavoritesManager_IsComponentFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager,apForm);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState((char *)(&MemoryManager_Instance_cbuffer),(uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    v4 = MemoryManager_Allocate((uint8_t *)&MemoryManager_Instance_cbuffer,0x20,0,false);
    if (v4 != (uint8_t *)0x0) {
        PipboyValue_ctor(v4,(uint64_t)self);
        v4[0x18] = PVar1;
        *(uint8_t ***)v4 = (uint8_t **)(&PipboyPrimitiveValue_bool_vftable);
    }
    else {
        v4 = (uint8_t *)0x0;
    }
    PipboyObject_AddMember(self,(uint8_t *)&PipboyInventoryData_TaggedForSearchKeySC,v4);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryData_lambda_4ce1469b_operator_call

// @f4 0x140c13b70  game/interface/PipboyInventoryData.cpp:1728
namespace ns_PipboyInventoryData_lambda_5333a19a_operator_call {


struct __declspec(align(8)) BSStringT : DynamicMemoryManagementPol  // src: PDB 1.10.155
{
	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;

	unsigned int GetLength() const
	{
		if (sLen == 0xFFFF)
		{
			return (unsigned int)strlen(pString);
		}
		return sLen;
	}
};

struct TESConditionItem;  // src: PDB 1.10.155



struct ActorValueInfo;       // src: PDB 1.10.155
struct MagicItem;            // src: PDB 1.10.155
struct PipboyObject;         // src: PDB 1.10.155
struct PipboyArray;          // src: PDB 1.10.155
struct PipboyInventoryData;  // src: PDB 1.10.155

struct EffectSettingData  // src: PDB 1.10.155
{
	unsigned int iFlags;         // 0x00
	char pad0[0x5C];             // 0x04
	int eArchetype;              // 0x60
	ActorValueInfo* pPrimaryAV;  // 0x68
};

struct EffectSetting  // src: PDB 1.10.155
{
	char pad0[0x70];
	EffectSettingData data;  // 0x70
};

struct EffectItem  // src: PDB 1.10.155
{
	EffectItemData data;            // 0x00
	EffectSetting* pEffectSetting;  // 0x10
	float fRawCost;                 // 0x18
	TESCondition Conditions;        // 0x20
};

struct ActorValue  // src: PDB 1.10.155
{
	char pad0[0xD0];
	ActorValueInfo* pEXPERIENCE;  // 0xD0
};

// The outer locals the item-card callback captures by reference, in order.
struct ItemCardContext  // src: reasoned
{
	bool* isSyringerAmmo;     // 0x00
	MagicItem** pitem;           // 0x08
	float* totalHPGain;          // 0x10
	PipboyInventoryData* __this;  // 0x18
	PipboyArray* ritemCardSection;          // 0x20
};

// A pipboy value that holds a bool.
struct PipboyPrimitiveValueBool  // src: reasoned
{
	void* __vftable;  // 0x00
	char pad0[0x10];  // 0x08
	bool value;       // 0x18
};

// Once the abbreviation text has been copied into the card entry its buffer is
// free, and the same storage holds the fixed string built from it.
union AbbrevStorage  // src: reasoned
{
	BSStringT text;        // 16 bytes of text
	BSFixedStringCS fixed;  // the first 8 bytes as a fixed string
};

// The array walk continues while the callback returns 1.
enum class ForEachResult : unsigned int
{
	Continue = 1,
	Stop = 0
};

// ---------------------------------------------------------------------------
// Callees, by their real names
// ---------------------------------------------------------------------------
extern bool TESCondition_IsTrue_TESObjectREFR(TESCondition* apCondition, TESObjectREFR* apTarget, TESObjectREFR* apTarget2);  // TESCondition::IsTrue
extern bool EffectSetting_CheckConditions(EffectSetting* apEffectSetting, TESObjectREFR* apTarget, TESObjectREFR* apTarget2);  // EffectSetting::CheckConditions
extern void nsStatsMenuUtils_GetEffectDisplayInfo(MagicItem* apItem, EffectItem* apEffect, float* apfMagnitude, float* apfDuration);  // nsStatsMenuUtils::GetEffectDisplayInfo
extern void* BSTSingletonImplicit_ActorValue_QInstance();  // BSTSingletonImplicit<ActorValue>::QInstance
extern void PipboyInventoryData_GetAbbrev(EffectItem* apEffect, BSStringT* apAbbrev);  // PipboyInventoryData::GetAbbrev
extern void EffectItem_GetDescription(EffectItem* apEffect, BSStringT* apDescription, const char* apPrefix, const char* apSuffix, float afMagnitude, float afDuration);  // EffectItem::GetDescription
extern float UIUtils_GetEffectHPGain(MagicItem* apItem, EffectItem* apEffect, float afTime);  // UIUtils::GetEffectHPGain
extern PipboyObject* PipboyInventoryData_AddItemCardInfoEntry_float(PipboyInventoryData* apThis, const BSFixedStringCS& arName, float afMagnitude, PipboyArray* apArray);  // PipboyInventoryData::AddItemCardInfoEntry
extern PipboyObject* PipboyInventoryData_AddItemCardInfoEntry_int(PipboyInventoryData* apThis, const BSFixedStringCS* apName, int aValue, PipboyArray* apArray);  // PipboyInventoryData::AddItemCardInfoEntry
extern void PipboyObject_CreateMember_float_PipboyInventoryData(PipboyObject* apThis, const BSFixedStringCS& arName, const float& arValue);  // PipboyObject::CreateMember<float>
extern void PipboyObject_CreateMember_bool_PipboyInventoryData(PipboyObject* apThis, const BSFixedStringCS& arName, const bool& arValue);  // PipboyObject::CreateMember<bool>
extern void PipboyObject_AddMember(PipboyObject* apThis, const BSFixedStringCS& arName, PipboyValue* apValue);  // PipboyObject::AddMember
extern void PipboyValue_ctor(PipboyValue* apThis, PipboyObject* apParent);  // PipboyValue::PipboyValue
extern BSFixedStringCS* BSFixedStringCS_QEmptyString();  // BSFixedStringCS::QEmptyString
extern void* MemoryManager_Allocate(char* apBuffer, unsigned int aSize, unsigned int aFlags, bool abFlag);  // MemoryManager::Allocate
extern void MemoryManager_Deallocate(char* apBuffer, void* apBlock, unsigned int aFlags);  // MemoryManager::Deallocate
extern void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitFence);  // MemoryManager::UpdateInitState
extern int atexit_atonexit(void (*pFunc)(void));  // atexit
extern void atexit_BSFixedStringCS_QEmptyString_empty();  // atexit destructor of the shared empty string
extern void BSFixedStringCS_ctor(BSFixedStringCS* apString);  // BSFixedStringCS::BSFixedStringCS
extern BSFixedStringCS* BSFixedStringCS_ctor_char(BSFixedStringCS* apDest, const char* apText);  // BSFixedStringCS::BSFixedStringCS
extern void BSFixedStringCS_dtor(BSFixedStringCS* apString);  // BSFixedStringCS::~BSFixedStringCS
extern void BSFixedStringCS_operator_assign_2(BSFixedStringCS* apDest, const BSFixedStringCS* apSource);  // BSFixedStringCS::operator=

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------
extern const unsigned char PipboyPrimitiveValue_bool_vftable[];   // vtable of the bool pipboy value
extern char MemoryManager_Instance_cbuffer[];                  // the memory manager's buffer
extern unsigned int MemoryManager_Instance_uiinitFence;            // its one-time init state
extern BSFixedStringCS BSFixedStringCS_QEmptyString_empty;         // the shared empty fixed string
extern unsigned int BSFixedStringCS_QEmptyString_local_static_guard;            // its one-time init guard
class PlayerCharacter;
extern PlayerCharacter* pPlayer;        // the player reference
extern BSFixedStringCS PipboyInventoryData_DurationKeySC;         // the duration key
extern BSFixedStringCS PipboyInventoryData_ShowAsPercentKeySC;         // the show-as-percent key
extern BSFixedStringCS PipboyInventoryData_ScaleWithDurationKeySC;         // the show-as-duration key
extern BSFixedStringCS PipboyInventoryData_ShowAsDescriptionKeySC;         // the show-as-description key

// <lambda_5333a19a0ad5104d4ceb386ef1b49ad0>::operator()
// src: PC_PDB_2019 0x140c13b70
// Adds the item-card line of one magic effect and adds the effect's health gain
// to the running total.
ForEachResult PipboyInventoryData_lambda_5333a19a_operator_call(ItemCardContext* pContext, EffectItem* apItem)
{
	if (((unsigned char)(apItem->pEffectSetting->data.iFlags >> 15) & 1) != 0
		|| (!*pContext->isSyringerAmmo
			&& (!TESCondition_IsTrue_TESObjectREFR(&apItem->Conditions, (TESObjectREFR*)pPlayer, (TESObjectREFR*)pPlayer)
				|| !EffectSetting_CheckConditions(apItem->pEffectSetting, (TESObjectREFR*)pPlayer, (TESObjectREFR*)pPlayer))))
	{
		return ForEachResult::Continue;
	}

	float magnitude = 0.0f;
	float duration = 0.0f;
	nsStatsMenuUtils_GetEffectDisplayInfo(*pContext->pitem, apItem, &magnitude, &duration);

	BSFixedStringCS entryText;
	BSFixedStringCS_ctor(&entryText);
	bool bShowAsPercent = false;
	AbbrevStorage abbrevStorage;
	BSStringT& abbrev = abbrevStorage.text;
	BSFixedStringCS& builtText = abbrevStorage.fixed;
	BSStringT effectDescription;
	effectDescription.pString = nullptr;
	effectDescription.sLen = 0;
	effectDescription.sMaxLen = 0;
	abbrev.pString = nullptr;
	abbrev.sLen = 0;
	abbrev.sMaxLen = 0;

	bool bShowAsDescription = true;
	bool bShowAsDuration = apItem->pEffectSetting->data.eArchetype == EffectArchetypes::VALUE_MODIFIER
		&& duration > 0.0f
		&& ((unsigned char)(apItem->pEffectSetting->data.iFlags >> 1) & 1) == 0;

	PipboyInventoryData_GetAbbrev(apItem, &abbrev);

	char* pAbbrevText = abbrev.pString;
	if (abbrev.sLen != 0)
	{
		BSFixedStringCS_operator_assign_2(&entryText, BSFixedStringCS_ctor_char(&builtText, pAbbrevText != nullptr ? pAbbrevText : ""));
		BSFixedStringCS_dtor(&builtText);
	}

	if (apItem->pEffectSetting->data.eArchetype == EffectArchetypes::STIMPAK)
	{
		bShowAsDescription = false;
		bShowAsPercent = true;
		bShowAsDuration = false;
	}
	else
	{
		ActorValueInfo* pPrimaryAV = apItem->pEffectSetting->data.pPrimaryAV;
		if (((ActorValue*)BSTSingletonImplicit_ActorValue_QInstance())->pEXPERIENCE == pPrimaryAV)
		{
			bShowAsPercent = true;
		}
		else if (entryText.pData == BSFixedStringCS_QEmptyString()->pData)
		{
			EffectItem_GetDescription(apItem, &effectDescription, "", "", magnitude, duration);
			if (effectDescription.pString != nullptr)
			{
			char cFirst = effectDescription.pString != nullptr ? effectDescription.pString[0] : 0;
			if (cFirst == '$' || effectDescription.pString[0] == '%')
			{
				bShowAsPercent = effectDescription.pString[0] == '%';
				BSFixedStringCS_operator_assign_2(&entryText, BSFixedStringCS_ctor_char(&builtText, effectDescription.pString + 1));
				BSFixedStringCS_dtor(&builtText);
			}
			}
		}
	}

	*pContext->totalHPGain = UIUtils_GetEffectHPGain(*pContext->pitem, apItem, 0.0f) + *pContext->totalHPGain;

	if ((BSFixedStringCS_QEmptyString_local_static_guard & 1) == 0)
	{
		BSFixedStringCS_QEmptyString_local_static_guard |= 1;
		BSFixedStringCS_ctor_char(&BSFixedStringCS_QEmptyString_empty, "");
		atexit_atonexit(atexit_BSFixedStringCS_QEmptyString_empty);
	}

	if (entryText.pData != BSFixedStringCS_QEmptyString_empty.pData)
	{
		PipboyObject* pEntry = PipboyInventoryData_AddItemCardInfoEntry_float(pContext->__this, entryText, magnitude, pContext->ritemCardSection);
		if (bShowAsDescription)
		{
			PipboyObject_CreateMember_float_PipboyInventoryData(pEntry, PipboyInventoryData_DurationKeySC, duration);
		}

		if (MemoryManager_Instance_uiinitFence != 2)
		{
			MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		}
		PipboyPrimitiveValueBool* pPercentValue = (PipboyPrimitiveValueBool*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
		if (pPercentValue != nullptr)
		{
			PipboyValue_ctor((PipboyValue*)pPercentValue, pEntry);
			pPercentValue->__vftable = (void*)PipboyPrimitiveValue_bool_vftable;
			pPercentValue->value = bShowAsPercent;
		}
		else
		{
			pPercentValue = nullptr;
		}
		PipboyObject_AddMember(pEntry, PipboyInventoryData_ShowAsPercentKeySC, (PipboyValue*)pPercentValue);

		if (MemoryManager_Instance_uiinitFence != 2)
		{
			MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		}
		PipboyPrimitiveValueBool* pDurationValue = (PipboyPrimitiveValueBool*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
		if (pDurationValue != nullptr)
		{
			PipboyValue_ctor((PipboyValue*)pDurationValue, pEntry);
			pDurationValue->__vftable = (void*)PipboyPrimitiveValue_bool_vftable;
			pDurationValue->value = bShowAsDuration;
		}
		else
		{
			pDurationValue = nullptr;
		}
		PipboyObject_AddMember(pEntry, PipboyInventoryData_ScaleWithDurationKeySC, (PipboyValue*)pDurationValue);
	}
	else if (effectDescription.GetLength() != 0)
	{
		PipboyObject* pEntry = PipboyInventoryData_AddItemCardInfoEntry_int(pContext->__this,
			BSFixedStringCS_ctor_char(&builtText, effectDescription.pString != nullptr ? effectDescription.pString : ""),
			0, pContext->ritemCardSection);
		BSFixedStringCS_dtor(&builtText);
		bShowAsDescription = true;
		PipboyObject_CreateMember_bool_PipboyInventoryData(pEntry, PipboyInventoryData_ShowAsDescriptionKeySC, bShowAsDescription);
	}

	char* pDescriptionText = effectDescription.pString;
	if (pDescriptionText != nullptr)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
		{
			MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		}
		MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pDescriptionText, 0);
		effectDescription.pString = nullptr;
	}

	if (pAbbrevText != nullptr)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
		{
			MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		}
		MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pAbbrevText, 0);
	}

	BSFixedStringCS_dtor(&entryText);

	return ForEachResult::Continue;
}
}   // namespace ns_PipboyInventoryData_lambda_5333a19a_operator_call

// @f4 0x140c14000  game/interface/PipboyInventoryData.cpp:1830
namespace ns_PipboyInventoryData_lambda_21694398_operator_call {
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155

uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);  // BSTArrayBase::AddUninitialized  // src: PDB 1.10.155

// BSTArray<EffectItem*, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct EffectItemArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// An effect item holds a pointer to its data-component array.  // src: PDB 1.10.155
struct EffectItem {
    EffectItemArray* data;  // +0x00
};

// The allocator callback value passed to BSTArrayBase::AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctor {
    const void* vftable;
    void* allocator;
};

// <lambda_21694398a247d460163b71caaa8f2437>::operator()  // src: PDB 1.10.155
uint32_t PipboyInventoryData_lambda_21694398_operator_call(EffectItem* apItem, uint64_t a2)
{
    EffectItemArray* array = apItem->data;
    uint64_t value = a2;
    const void* vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    uint32_t capacity = array->allocator.capacity;
    AllocatorFunctor functorStorage;
    BSTArrayBase::IAllocatorFunctor* functor = reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functorStorage);
    BSTArrayBase* arrayBase = &array->base;
    uint32_t itemSize = 8;
    functorStorage.vftable = vtable;
    functorStorage.allocator = array;
    uint32_t index = BSTArrayBase_AddUninitialized(arrayBase, *functor, capacity, itemSize);
    if (index != 0xFFFFFFFFu) {
        uint64_t* slot = reinterpret_cast<uint64_t*>(array->allocator.data) + index;
        if (slot != nullptr) {
            *slot = value;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryData_lambda_21694398_operator_call

// @f4 0x140c140a0  game/interface/PipboyInventoryData.cpp:1673
namespace ns_PipboyInventoryData_lambda_2be16369_operator_call {
class PlayerCharacter;
extern PlayerCharacter* pPlayer;

class Str_BSFixedStringCS_dtor
{
public:
    ~Str_BSFixedStringCS_dtor() throw();
    void* pData;
};

Str_BSFixedStringCS_dtor* BSFixedStringCS_ctor_char(Str_BSFixedStringCS_dtor* self, const char* s) throw();

struct Data
{
    char pad[0xd8];
    void* effect;       // 0xd8
};

struct EffectSetting
{
    char pad[0x70];
    uint32_t data_iFlags;     // 0x70
    bool IsFlagSet() const { return (data_iFlags >> 15) & 1; }
};

struct Base
{
    char pad[0x10];
    Data* data;    // 0x10
    char pad2[8];
    char list[1];            // 0x20
    bool TESCondition_IsTrue_TESObjectREFR(void* a, void* b) throw();
};

struct EffectItem
{
    char pad[0x10];
    EffectSetting* pEffectSetting;     // 0x10
    char pad2[8];
    char sub[1];               // 0x20
};

struct Ctx
{
    void* ritemCardSection;
    void* __this;
};

bool TESCondition_IsTrue_TESObjectREFR(void* list, void* a, void* b) throw();
bool EffectSetting_CheckConditions(EffectSetting* form, void* a, void* b) throw();
float EffectItem_GetMagnitude(EffectItem* r) throw();
const char* ActorValueInfo_QAbbreviation(void* effect) throw();
void PipboyInventoryData_AddItemCardInfoEntry_float(void* owner, Str_BSFixedStringCS_dtor* name, float v, void* ctx) throw();

struct Owner { void* a; void** b; };

int PipboyInventoryData_lambda_2be16369_operator_call(Ctx* self, EffectItem* ref)
{
    if (ref->pEffectSetting && !ref->pEffectSetting->IsFlagSet())
    {
        if (TESCondition_IsTrue_TESObjectREFR(ref->sub, pPlayer, pPlayer) && EffectSetting_CheckConditions(ref->pEffectSetting, pPlayer, pPlayer))
        {
            void* pinfo = *(void**)((char*)ref->pEffectSetting + 0xd8);
            float mag = EffectItem_GetMagnitude(ref);
            if (pinfo && mag > 0.0f)
            {
                const char* n = ActorValueInfo_QAbbreviation(pinfo);
                if (n && *n)
                {
                    Str_BSFixedStringCS_dtor tmp;
                    const char* nn = ActorValueInfo_QAbbreviation(pinfo);
                    Str_BSFixedStringCS_dtor* r = BSFixedStringCS_ctor_char(&tmp, nn);
                    PipboyInventoryData_AddItemCardInfoEntry_float(*(void**)self->__this, r, mag, self->ritemCardSection);
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryData_lambda_2be16369_operator_call

// @f4 0x140c141b0  game/interface/PipboyInventoryData.cpp:2010
namespace ns_PipboyInventoryData_lambda_f61abdd6_operator_call {
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        bool IsHidden() const { return (static_cast<uint8_t>(usFlags >> 5) & 1) != 0; }

        void* vtable;
        void* pNextStack;
        void* spNextStack;
        uint64_t spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };
};

namespace InventoryUserUIUtils
{
    bool IsValidItem(const BGSInventoryItem& arItem, uint32_t auiStackIndex);
}

class PipboyInventoryData
{
public:
    void AddItemToData(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack, uint32_t auiStackIndex);
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

struct AddStackFunctor
{
    uint32_t& totalCount;
    const BGSInventoryItem*& apInventoryItem;
    uint32_t& uistackID;
    PipboyInventoryData* __this;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack);
};

// src: PC_PDB_2019 0x140c141b0
BSContainer::ForEachResult AddStackFunctor::operator()(const BGSInventoryItem::Stack& arStack)
{
    totalCount += arStack.uiCount;
    if (!arStack.IsHidden() && InventoryUserUIUtils::IsValidItem(*apInventoryItem, uistackID) && arStack.uiCount > 0)
    {
        __this->AddItemToData(apInventoryItem, &arStack, uistackID);
    }
    ++uistackID;
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryData_lambda_f61abdd6_operator_call

// @f4 0x140c14250  game/interface/PipboyInventoryData.cpp:2025
namespace ns_PipboyInventoryData_lambda_c53eda14_operator_call {
extern "C" void* PipboyInventoryData_GetMergeableStackEntry(void* self, void* key, void* arg);
extern "C" void PipboyInventoryData_PopulateComparisonInfoForItem(void* self, uint8_t flag, void* key);

struct PipboyInventoryData_lambda_c53eda14_operator_call_Struct {
    void* __this;
    void** apInventoryItem;
};

extern "C" int PipboyInventoryData_lambda_c53eda14_operator_call(PipboyInventoryData_lambda_c53eda14_operator_call_Struct* self, void* arStack)
{
    void* pstackEntry = PipboyInventoryData_GetMergeableStackEntry(self->__this, *self->apInventoryItem, arStack);
    if (pstackEntry != nullptr) {
        void** p = self->apInventoryItem;
        void* v = *p;
        void* inner = *static_cast<void**>(v);
        uint8_t flag = *(static_cast<uint8_t*>(inner) + 0x1A);
        PipboyInventoryData_PopulateComparisonInfoForItem(self->__this, flag, *static_cast<void**>(pstackEntry));
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryData_lambda_c53eda14_operator_call

// @f4 0x140c142b0  game/interface/PipboyInventoryData.cpp:2092
namespace ns_PipboyInventoryData_lambda_88d973a9_operator_call {
uint32_t PipboyValue_GetId(char*);
void PipboyArray_CreateElement_unsigned_int(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyInventoryData_lambda_88d973a9_operator_call(char* self, char* apItementry)
{
    uint32_t result1 = PipboyValue_GetId(apItementry);
    char* value2 = *reinterpret_cast<char**>(self);
    char* value3 = *reinterpret_cast<char**>(value2);
    PipboyArray_CreateElement_unsigned_int(value3, result1);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryData_lambda_88d973a9_operator_call

// @f4 0x140c146a0  game/interface/PipboyInventoryData.cpp:2624
namespace ns_HC_ActorValueCausesAlchemyItemRepopulate {
struct ActorValueInfo {
    uint8_t pad[0x1a];
    uint8_t cFormType; // +0x1a
};

struct Iter {
    ActorValueInfo** p;

    ActorValueInfo* operator*() const { return *p; }
    Iter& operator++() { ++p; return *this; }
    bool operator!=(Iter const& other) const { return p != other.p; }
};

struct ValueList {
    uint8_t pad[0x20];
    ActorValueInfo** data; // +0x20
    uint32_t capacity; // +0x28
    uint32_t pad2c;
    uint32_t size; // +0x30

    bool empty() const { return size == 0; }
    Iter begin() const { Iter it; it.p = empty() ? 0 : data; return it; }
    Iter end() const { Iter it; it.p = empty() ? 0 : data + size; return it; }
};

class PlayerCharacter;
extern PlayerCharacter* pPlayer;
extern ValueList* HC_ActorValueCausesAlchemyItemRepopulateList_pForm;
int PlayerCharacter_GetDifficultyLevel(void*) throw();

bool HC_ActorValueCausesAlchemyItemRepopulate(ActorValueInfo const& rActorValue)
{
    if (PlayerCharacter_GetDifficultyLevel(pPlayer) == 6)
    {
        if (HC_ActorValueCausesAlchemyItemRepopulateList_pForm != 0)
        {
            for (ActorValueInfo* info : *HC_ActorValueCausesAlchemyItemRepopulateList_pForm)
            {
                if (info && info->cFormType == 0x62 && info == &rActorValue)
                    return true;
            }
        }
    }
    return false;
}
}   // namespace ns_HC_ActorValueCausesAlchemyItemRepopulate

// @f4 0x140c14780  game/interface/PipboyInventoryData.cpp:2791
namespace ns_PipboyInventoryData_lambda_5fb977fc_operator_call {
struct Target;
void PipboyInventoryData_RepopulateItemCardOnSection(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PipboyInventoryData_lambda_5fb977fc_operator_call(Target** slot)
{
    PipboyInventoryData_RepopulateItemCardOnSection(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryData_lambda_5fb977fc_operator_call

// @f4 0x140c147b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyInventoryData_lambda_e7f582eb_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool PipboyInventoryData_lambda_e7f582eb_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_PipboyInventoryData_lambda_e7f582eb_operator_call

// @f4 0x140c14830  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyInventoryData_lambda_7dc1a13e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyInventoryData_lambda_7dc1a13e_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_PipboyInventoryData_lambda_7dc1a13e_operator_call

// @f4 0x140c148b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyInventoryData_lambda_2d2985a7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyInventoryData_lambda_2d2985a7_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_PipboyInventoryData_lambda_2d2985a7_operator_call

// @f4 0x140c14940  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyInventoryData_lambda_2655a015_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyInventoryData_lambda_2655a015_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyInventoryData_lambda_2655a015_operator_call

// @f4 0x140c14960  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyInventoryData_lambda_2655a015_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyInventoryData_lambda_2655a015_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyInventoryData_lambda_2655a015_helper_func_cdecl

// @f4 0x140c149b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyInventoryData_lambda_387be83e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyInventoryData_lambda_387be83e_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PipboyInventoryData_lambda_387be83e_operator_call

// @f4 0x140c14a00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyInventoryData_lambda_387be83e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyInventoryData_lambda_387be83e_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PipboyInventoryData_lambda_387be83e_helper_func_cdecl

// @f4 0x140c14a80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyInventoryData_lambda_e58b7b7f_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboyInventoryData_lambda_e58b7b7f_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_PipboyInventoryData_lambda_e58b7b7f_operator_call

// @f4 0x140c14ad0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyInventoryData_lambda_e58b7b7f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyInventoryData_lambda_e58b7b7f_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PipboyInventoryData_lambda_e58b7b7f_helper_func_cdecl

// @f4 0x140c14b90  shared/tesforms/world/TESObjectREFR.h:1072
namespace ns_PipboyInventoryData_lambda_de3bfc3d_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void*, int);
extern "C" int PipboyInventoryData_lambda_e99e71c7_operator_call(void*, void*);
int PipboyInventoryData_lambda_de3bfc3d_operator_call(void** self, void* arItem) {
    if (BGSInventoryItem_IsEquipped_uint(arItem, 0)) {
        return PipboyInventoryData_lambda_e99e71c7_operator_call(*self, arItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyInventoryData_lambda_de3bfc3d_operator_call

// @f4 0x140c14d10  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_PipboyObject {
class PipboyObject;

namespace {
struct ItemEntrySorter {};
}

extern int ItemEntrySorter_operator_call(const void* self, PipboyObject* apP0, PipboyObject* apP1);

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef PipboyObject* ItemPtr;
typedef ItemEntrySorter ItemOrder;

template <>
// src: PC_PDB_2019 0x140c14d10
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && ItemEntrySorter_operator_call(&arFunctor, arArray[last], pivot) > 0)
            --last;
        while (left < last && ItemEntrySorter_operator_call(&arFunctor, arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_PipboyObject

// @f4 0x140c14e00  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_PipboyObject {
unsigned int ArrayPartitionRecursive_PipboyObject(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_PipboyObject(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int pivotPosition = ArrayPartitionRecursive_PipboyObject(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (pivotPosition != 0) {
            ArrayQuickSortRecursive_PipboyObject(arArray, arFunctor, aiLowIndex, pivotPosition - 1);
        }
        if (pivotPosition >= arArray->count - 1) {
            break;
        }
        aiLowIndex = pivotPosition + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_PipboyObject

// @f4 0x140c14e90  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSComponent_PipboyInventoryData: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSComponent_PipboyInventoryData(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x140c14eb0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSComponent_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BGSComponent_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_BGSComponent_BSIntToType

// @f4 0x140c14ed0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSInventoryItem_Stack_PipboyInventoryData: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSInventoryItem_Stack_PipboyInventoryData(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x140c14ef0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSInventoryItem_Stack_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BGSInventoryItem_Stack_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_BGSInventoryItem_Stack_BSIntToType

// @f4 0x140c14f10  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_ENUM_FORM_ID_PipboyInventoryData {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t BSCRC32_CRC_ENUM_FORM_ID_PipboyInventoryData(const uint32_t* aData, int aInitialValue)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *aData, aInitialValue);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_ENUM_FORM_ID_PipboyInventoryData

// @f4 0x140c14f30  bscore/BSCRC32.h:88
namespace ns_BSCRC32_CRC_ENUM_FORM_ID_BSIntToType {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_ENUM_FORM_ID_BSIntToType(int* aData, int aInitialValue, void* apUnused)
{
	int uiCRC;
	BSCRC32_GenerateCRC_2(&uiCRC, *aData, aInitialValue);
	return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_ENUM_FORM_ID_BSIntToType

// @f4 0x140c14fd0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PipboyInventoryData {
struct BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr
{
    uint32_t Key;
    uint64_t Value;
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pNext;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pprev = 0;
            do {
                if (pentry->Key == *arKey) {
                    removed = true;
                    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pfree = pentry->pNext;
                    if (pfree == table->sentinel) {
                        if (pprev)
                            pprev->pNext = table->sentinel;
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(*pentry), pfree, sizeof(*pentry));
                        pfree->pNext = 0;
                    }
                    ++table->free;
                } else {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PipboyInventoryData

// @f4 0x140c150a0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSComponent {
// Bucket of a scatter table keyed by an 8-byte value.
struct BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr {
    uint64_t Key;
    uint64_t Value;
    BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr* pNext;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr* pprev = 0;
            do {
                if (pentry->Key == *arKey) {
                    BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr* pfree = pentry->pNext;
                    removed = true;
                    if (pfree == table->sentinel) {
                        if (pprev) {
                            pprev->pNext = table->sentinel;
                        }
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr), pfree, sizeof(BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr));
                        pfree->pNext = 0;
                    }
                    ++table->freeCount;
                } else {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSComponent

// @f4 0x140c15260  game/interface/PipboyArray.h:158
namespace ns_PipboyArray_CreateElement_unsigned_int {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* PipboyPrimitiveValue_unsigned_int_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void PipboyValue_ctor(Result1*, unsigned __int64);
void PipboyArray_AddElement(unsigned __int64, Result1*);

Result1* PipboyArray_CreateElement_unsigned_int(unsigned __int64 auiArg0, unsigned int aValue)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false));
	Result1* v0;
	if (r1)
	{
	PipboyValue_ctor(r1, auiArg0);
	r1->u18 = (unsigned int)aValue;
	r1->pVtable = PipboyPrimitiveValue_unsigned_int_vftable;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	PipboyArray_AddElement(auiArg0, v0);
	return v0;
}
}   // namespace ns_PipboyArray_CreateElement_unsigned_int

// @f4 0x140c152f0  game/interface/PipboyArray.h:125
namespace ns_PipboyArray_CreateElement_PipboyObject {
struct MemoryManager;
struct Menu;
struct MenuView;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
extern MenuView* PipboyObject_ctor(void*, Menu*);
extern void PipboyArray_AddElement(Menu*, MenuView*);

static inline void* AllocateView()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x98, 0, false);
}

MenuView* PipboyArray_CreateElement_PipboyObject(Menu* menu)
{
    void* storage = AllocateView();
    MenuView* pelement = storage ? PipboyObject_ctor(storage, menu) : 0;
    PipboyArray_AddElement(menu, pelement);
    return pelement;
}
}   // namespace ns_PipboyArray_CreateElement_PipboyObject

// @f4 0x140c15360  game/interface/PipboyArray.h:158
namespace ns_PipboyArray_CreateElement_bool {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned char u18;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* PipboyPrimitiveValue_bool_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void PipboyValue_ctor(Result1*, unsigned __int64);
void PipboyArray_AddElement(unsigned __int64, Result1*);

Result1* PipboyArray_CreateElement_bool(unsigned __int64 auiArg0, unsigned char aValue)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false));
	Result1* v0;
	if (r1)
	{
	PipboyValue_ctor(r1, auiArg0);
	r1->u18 = (unsigned char)((unsigned char)aValue);
	r1->pVtable = PipboyPrimitiveValue_bool_vftable;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	PipboyArray_AddElement(auiArg0, v0);
	return v0;
}
}   // namespace ns_PipboyArray_CreateElement_bool

// @f4 0x140c153f0  game/interface/PipboyArray.h:172
namespace ns_PipboyArray_CreateElementAt_unsigned_int {
struct PipboyArray;
struct PipboyPrimitiveValue_unsigned_int
{
    const void* dispatch;
    PipboyArray* parent;
    uint64_t pParentValue;
    uint32_t Value;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const char PipboyPrimitiveValue_unsigned_int_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void PipboyValue_ctor(PipboyPrimitiveValue_unsigned_int* value, PipboyArray* parent);
void PipboyArray_SetElement(PipboyArray* array, uint32_t index, PipboyPrimitiveValue_unsigned_int* value);
void PipboyArray_InsertElement(PipboyArray* array, PipboyPrimitiveValue_unsigned_int* value, uint32_t index);

inline void* AllocateValue(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

PipboyPrimitiveValue_unsigned_int* PipboyArray_CreateElementAt_unsigned_int(PipboyArray* array, uint32_t aiIndex, uint32_t aValue, bool abReplace)
{
    PipboyPrimitiveValue_unsigned_int* pelement = static_cast<PipboyPrimitiveValue_unsigned_int*>(AllocateValue(sizeof(PipboyPrimitiveValue_unsigned_int)));
    if (pelement)
    {
        PipboyValue_ctor(pelement, array);
        pelement->Value = aValue;
        pelement->dispatch = PipboyPrimitiveValue_unsigned_int_vftable;
    }
    else
    {
        pelement = 0;
    }
    if (abReplace)
    {
        PipboyArray_SetElement(array, aiIndex, pelement);
    }
    else
    {
        PipboyArray_InsertElement(array, pelement, aiIndex);
    }
    return pelement;
}
}   // namespace ns_PipboyArray_CreateElementAt_unsigned_int

// @f4 0x140c154b0  game/interface/PipboyObject.h:163
namespace ns_PipboyObject_CreateMember_int {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void PipboyValue_ctor(void* self, void* src);
extern "C" void PipboyObject_AddMember(void* self, void* a, void* b);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void* PipboyPrimitiveValue_int_vftable;

struct PipboyPrimitiveValue {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    int32_t value18;
};

extern "C" void* PipboyObject_CreateMember_int(void* self, void* arName, int32_t* aValue)
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    PipboyPrimitiveValue* obj;
    if (mem != nullptr) {
        int32_t v = *aValue;
        PipboyValue_ctor(mem, self);
        obj = static_cast<PipboyPrimitiveValue*>(mem);
        obj->value18 = v;
        obj->vtable = &PipboyPrimitiveValue_int_vftable;
    } else {
        obj = nullptr;
    }
    PipboyObject_AddMember(self, arName, obj);
    return obj;
}
}   // namespace ns_PipboyObject_CreateMember_int

// @f4 0x140c15550  game/interface/PipboyObject.h:163
namespace ns_PipboyObject_CreateMember_unsigned_int {
struct Arg2;
struct Result1;

struct Arg2
{
	unsigned int u0;
};

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* PipboyPrimitiveValue_unsigned_int_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void PipboyValue_ctor(Result1*, unsigned __int64);
void PipboyObject_AddMember(unsigned __int64, unsigned __int64, Result1*);

Result1* PipboyObject_CreateMember_unsigned_int(unsigned __int64 auiArg0, unsigned __int64 arName, Arg2* aValue)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false));
	Result1* v1;
	if (r1)
	{
	unsigned int v0 = aValue->u0;
	PipboyValue_ctor(r1, auiArg0);
	r1->u18 = v0;
	r1->pVtable = PipboyPrimitiveValue_unsigned_int_vftable;
	v1 = r1;
	}
	else
	{
	v1 = 0;
	}
	PipboyObject_AddMember(auiArg0, arName, v1);
	return v1;
}
}   // namespace ns_PipboyObject_CreateMember_unsigned_int

// @f4 0x140c155f0  game/interface/PipboyObject.h:163
namespace ns_PipboyObject_CreateMember_float_PipboyInventoryData {
// A value the pipboy reads out.  The constructor this function calls (PipboyValue_ctor) writes the
// vtable, an id taken from a process-wide counter, a type word and the object the value belongs
// to; this function writes the number itself and the finished object's own vtable, so the object
// only answers as its complete class once both have run.

struct PipboyValue
{
    const void* vftbl;              // 0x00: the base's vtable until the value is complete
    unsigned int uiId;                // 0x08
    unsigned short type;            // 0x0c
    char pad000E[2];                // 0x0e
    PipboyDataGroup* owner;         // 0x10
    float Value;                    // 0x18
};

// The vtable a complete float value answers to - the shared symbol map's RTTI name for it is the
// vtable of PipboyPrimitiveValue<float>.  Only its address is used here, so no slot is declared.
struct ValueVftbl
{
    const void* objectLocator;      // 0x00
};

extern "C" {

extern const ValueVftbl PipboyPrimitiveValue_float_vftable;

// Builds the value's base: vtable, id from a counter, type word and the object it belongs to.
PipboyValue* PipboyValue_ctor(PipboyValue* self, PipboyDataGroup* owner);
// Registers a finished value under an interned name; reads the name's text pointer.
void PipboyObject_AddMember(PipboyDataGroup* group, const BSFixedString* name, PipboyValue* value);
}

extern "C" {

extern MemoryManager MemoryManager_Instance_cbuffer;      // the allocator object
extern unsigned int MemoryManager_Instance_uiinitFence;       // its one-time-init state: 2 means done
void MemoryManager_UpdateInitState(MemoryManager* self, unsigned int* state);
}

PipboyValue* PipboyObject_CreateMember_float_PipboyInventoryData(PipboyDataGroup* group, const BSFixedString* arName, const float* aValue)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* block = MemoryManager_Instance_cbuffer.Allocate(sizeof(PipboyValue), 0, false);
    PipboyValue* value;
    if (block != 0)
    {
        value = static_cast<PipboyValue*>(block);
        float amount = *aValue;         // read before the value's base is built, used after
        PipboyValue_ctor(value, group);
        value->Value = amount;
        value->vftbl = &PipboyPrimitiveValue_float_vftable;
    }
    else
    {
        value = 0;
    }

    PipboyObject_AddMember(group, arName, value);
    return value;
}
}   // namespace ns_PipboyObject_CreateMember_float_PipboyInventoryData

// @f4 0x140c156a0  game/interface/PipboyObject.h:163
namespace ns_PipboyObject_CreateMember_BSFixedStringCS {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();


class StrBase_BSFixedStringCS_dtor
{
public:
    ~StrBase_BSFixedStringCS_dtor() throw();
    const char* data;
};

// By-value copy of a BSFixedStringCS (copy ctor BSFixedStringCS_ctor_2, dtor BSFixedStringCS_dtor).
class StrArg_BSFixedStringCS_ctor_2 : public StrBase_BSFixedStringCS_dtor
{
public:
    StrArg_BSFixedStringCS_ctor_2(const StrArg_BSFixedStringCS_ctor_2& other) throw();
};

void BSFixedStringCS_ctor_2(void* self, const void* source) throw();

class PipboyValue
{
public:
    PipboyValue(uint64_t id) throw();
    virtual void v0();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(uint64_t id, StrArg_BSFixedStringCS_ctor_2 source) throw() : PipboyValue(id)
    {
        BSFixedStringCS_ctor_2(&value, &source);
    }
    virtual void SerializeChanges();

    char pad[0x10];
    T value;        // 0x18
};

struct Registry;
void PipboyObject_AddMember(uint64_t id, Registry* registry, PipboyValue* value);

PipboyValue* PipboyObject_CreateMember_BSFixedStringCS(uint64_t id, Registry* arName, const StrArg_BSFixedStringCS_ctor_2* aValue)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
    PipboyValue* value = memory ? new (memory) PipboyPrimitiveValue<BSFixedStringCS>(id, *aValue) : 0;
    PipboyObject_AddMember(id, arName, value);
    return value;
}
}   // namespace ns_PipboyObject_CreateMember_BSFixedStringCS

// @f4 0x140c15760  game/interface/PipboyObject.h:163
namespace ns_PipboyObject_CreateMember_bool_PipboyInventoryData {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void PipboyValue_ctor(void* self, void* src);
extern "C" void PipboyObject_AddMember(void* self, void* a, void* b);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void* PipboyPrimitiveValue_bool_vftable;

struct PipboyPrimitiveValue_bool {
    void* vtable;
    uint64_t unk08;
    uint64_t pParentValue;
    uint8_t Value;
};

extern "C" void* PipboyObject_CreateMember_bool_PipboyInventoryData(void* self, void* arName, uint8_t* aValue)
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    PipboyPrimitiveValue_bool* obj = static_cast<PipboyPrimitiveValue_bool*>(mem);
    if (obj != nullptr) {
        uint8_t val = *aValue;
        PipboyValue_ctor(obj, self);
        obj->Value = val;
        obj->vtable = &PipboyPrimitiveValue_bool_vftable;
    } else {
        obj = nullptr;
    }
    PipboyObject_AddMember(self, arName, obj);
    return obj;
}
}   // namespace ns_PipboyObject_CreateMember_bool_PipboyInventoryData

// @f4 0x140c15800  bscore/bstarrayalg.h:197
namespace ns_Find_FavoriteMgr_Events_ComponentFavoriteEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_FavoriteMgr_Events_ComponentFavoriteEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*,BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_FavoriteMgr_Events_ComponentFavoriteEvent_ArrayEqualFunctor

// @f4 0x140c15850  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_FavoriteMgr_Events_ComponentFavoriteEvent {
struct BSTArray {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_FavoriteMgr_Events_ComponentFavoriteEvent(BSTArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_FavoriteMgr_Events_ComponentFavoriteEvent

// @f4 0x140c158a0  bscore/bstarrayalg.h:197
namespace ns_Find_ActorEquipManagerEvent_Event_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ActorEquipManagerEvent_Event_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<ActorEquipManagerEvent::Event>*,BSTEventSink<ActorEquipManagerEvent::Event>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ActorEquipManagerEvent_Event_ArrayEqualFunctor

// @f4 0x140c158f0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ActorEquipManagerEvent_Event {
struct BSTArray_BSTEventSink_ActorEquipManagerEvent_Event__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_ActorEquipManagerEvent_Event(BSTArray_BSTEventSink_ActorEquipManagerEvent_Event__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ActorEquipManagerEvent_Event

// @f4 0x140c15940  bscore/bstarrayalg.h:197
namespace ns_Find_PerkValueEvents_PerkValueChangedEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_PerkValueEvents_PerkValueChangedEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*,BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PerkValueEvents_PerkValueChangedEvent_ArrayEqualFunctor

// @f4 0x140c15990  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PerkValueEvents_PerkValueChangedEvent {
struct BSTArray_BSTEventSink_PerkValueEvents_PerkValueChangedEvent__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_PerkValueEvents_PerkValueChangedEvent(BSTArray_BSTEventSink_PerkValueEvents_PerkValueChangedEvent__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PerkValueEvents_PerkValueChangedEvent

// @f4 0x140c159e0  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_PipboyObject {
class PipboyObject;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::ItemEntrySorter); its operator() is out of line
struct ItemEntrySorter
{
    int operator()(PipboyObject* apLeft, PipboyObject* apRight) const { return ItemEntrySorter_operator_call(apLeft, apRight); }
    // The sorter's operator() (0x140c18df0); its anonymous-namespace name cannot be bound from here.
    int ItemEntrySorter_operator_call(PipboyObject* apLeft, PipboyObject* apRight) const;
};
}

// src: PC_PDB_2019 0x140c159e0
// Binary search of a sorted array with a three-way comparison (value against element): the index of an equal
// element, else the index where the value would be inserted.
unsigned int FindFirstGreaterEqualSorted_PipboyObject(const BSTArray<PipboyObject*, BSTArrayHeapAllocator>& arArray, PipboyObject* const& arValue, const ItemEntrySorter& arFunctor)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.size == 0) {
        iFound = iLow;
    } else {
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = ((iHigh - iLow) >> 1) + iLow;
            const int iResult = arFunctor(arValue, arArray[iMid]);
            if (iResult > 0) {
                iLow = iMid + 1;
            } else if (iResult < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
            }
        }
        if (iFound == -1) {
            iFound = iLow;
        }
    }
    return iFound;
}
}   // namespace ns_FindFirstGreaterEqualSorted_PipboyObject

// @f4 0x140c15a80  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_PipboyObject_ItemEntrySorter_bool {
class PipboyObject;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }

    const T& operator[](uint32_t index) const {
        return static_cast<const T*>(data)[index];
    }
};

struct ItemEntrySorter;
int32_t ItemEntrySorter_operator_call(const ItemEntrySorter* sorter, PipboyObject* left, PipboyObject* right);

struct ItemEntrySorter {
    int32_t operator()(PipboyObject* left, PipboyObject* right) const {
        return ItemEntrySorter_operator_call(this, left, right);
    }
};

// src: PC_PDB_2019 0x140c15a80
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
                                         const Value& arValue,
                                         const Functor& arFunctor,
                                         bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted<PipboyObject*, ItemEntrySorter, BSTArrayHeapAllocator, PipboyObject*>(
    const BSTArray<PipboyObject*, BSTArrayHeapAllocator>& arArray,
    PipboyObject* const& arValue,
    const ItemEntrySorter& arFunctor,
    bool& arbFoundExact) {
    arbFoundExact = false;
    uint32_t uiFound = 0xFFFFFFFFu;
    int32_t iLow = 0;
    uint32_t uiSize = arArray.QSize();
    if (uiSize == 0) {
        uiFound = 0;
    } else {
        int32_t iback = static_cast<int32_t>(uiSize) - 1;
        while (iLow <= iback && uiFound == 0xFFFFFFFFu) {
            int32_t imid = iLow + ((iback - iLow) >> 1);
            int32_t icompareResult = arFunctor(arValue, arArray[static_cast<uint32_t>(imid)]);
            if (icompareResult > 0) {
                iLow = imid + 1;
            } else if (icompareResult < 0) {
                iback = imid - 1;
            } else {
                uiFound = static_cast<uint32_t>(imid);
                arbFoundExact = true;
            }
        }
        if (uiFound == 0xFFFFFFFFu) {
            uiFound = static_cast<uint32_t>(iLow);
        }
    }
    return uiFound;
}
}   // namespace ns_FindFirstGreaterEqualSorted_PipboyObject_ItemEntrySorter_bool

// @f4 0x140c15b30  bscore/BSTArray.h:712
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_21694398 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class EffectItem;


// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1,
};

// A BSTArray<EffectItem*> on the heap allocator.
class Unknown_Entries : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(EffectItem* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(EffectItem*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            EffectItem** slot = static_cast<EffectItem**>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// Adds every visited effect to another array.
struct Unknown_Lambda {
    Unknown_Result operator()(EffectItem* entry) const
    {
        copies.Add(entry);
        return kContinue;
    }

    Unknown_Entries& copies;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(EffectItem** item) : item(item) {}
    EffectItem**& Get() { return item; }
    EffectItem*& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    EffectItem** item;
};

// A BSTArray<BGSCharacterEffectItem*> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        EffectItem** first = nullptr;
        if (size) {
            first = static_cast<EffectItem**>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        EffectItem** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<EffectItem**>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // Visits every effect until the functor stops.  src: PC_PDB_2019 0x140c15b30 (BSTArray::ForEach)
    Unknown_Result BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_21694398(Unknown_Lambda& functor);
};

Unknown_Result Unknown_Array::BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_21694398(Unknown_Lambda& functor)
{
    Unknown_Result result = kContinue;
    for (auto& item : *this) {
        result = functor(item);
        if (result != kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_21694398

// @f4 0x140c15bf0  bscore/BSTArray.h:712
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_2be16369 {
struct Item;
struct Context;

uint32_t PipboyInventoryData_lambda_2be16369_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_2be16369(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = PipboyInventoryData_lambda_2be16369_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_2be16369

// @f4 0x140c15c60  bscore/BSTArray.h:712
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_5333a19a {
struct Item;
struct Context;

uint32_t PipboyInventoryData_lambda_5333a19a_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_5333a19a(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = PipboyInventoryData_lambda_5333a19a_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_5333a19a

// @f4 0x140c15cd0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_54ba5e51 {
// src: PC_PDB_2019 0x140c15cd0

namespace BSContainer
{
    enum ForEachResult { Stop = 0, Continue = 1 };
}

class TESBoundObject;
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad00[0x10];
        Stack* spNextStack;          // +0x10 (smart pointer)
        void* spExtra;               // +0x18
        unsigned int uiCount;       // +0x20
        bool IsHidden() const { return static_cast<bool>((usFlags >> 5) & 1); }
        unsigned short usFlags;     // +0x24
    };

    TESBoundObject* pObject;          // +0x00
    Stack* spStackData;      // +0x08 (smart pointer)
};

namespace InventoryUserUIUtils
{
    bool IsValidItem(const BGSInventoryItem& arItem, unsigned int auiStackIndex);
}

struct InventoryItemClosure;

class PipboyInventoryData
{
    friend struct InventoryItemClosure;

private:
    void AddItemToData(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack, unsigned int auiStackIndex);
};

// The item lambda of the inventory rebuild: adds every valid stack of an item.
struct InventoryItemClosure
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arInventoryItem) const
    {
        unsigned int uiIndex = 0;
        const BGSInventoryItem::Stack* pStack = arInventoryItem.spStackData;
        bool bDone = false;
        do {
            if (pStack) {
                if (!pStack->IsHidden() && InventoryUserUIUtils::IsValidItem(arInventoryItem, uiIndex) && pStack->uiCount > 0)
                    pThis->AddItemToData(&arInventoryItem, pStack, uiIndex);
                pStack = pStack->spNextStack;
                ++uiIndex;
            } else {
                bDone = true;
            }
        } while (!bDone);
        return BSContainer::Continue;
    }

    PipboyInventoryData* pThis;
};


template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    const_iterator begin() const { return const_iterator(!size ? 0 : static_cast<const T*>(A::data)); }
    const_iterator end() const { return const_iterator(!size ? 0 : static_cast<const T*>(A::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

template <class T, class A>
template <class F>
BSContainer::ForEachResult BSTArray<T, A>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator kIter = begin(), kEnd = end(); kIter != kEnd && eResult == BSContainer::Continue; ++kIter)
        eResult = functor(*kIter);
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<InventoryItemClosure>(const InventoryItemClosure&) const;
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_54ba5e51

// @f4 0x140c15d80  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_54ba5e51 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock RWLock;  // 78

    void BGSInventoryList_ForEach_lambda_54ba5e51(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_54ba5e51(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_54ba5e51 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_54ba5e51(void* arFunctor)
{
    ReadLockGuard guard(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_54ba5e51(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_54ba5e51

// @f4 0x140c15dd0  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_ENUM_FORM_ID {
// One slot of the entry table: the key, the payload and a link.  src: reasoned name
struct Entry {
    uint32_t m_uiKey;           // 0x00
    uint32_t m_uiPad4;          // 0x04
    void* m_pValue;             // 0x08
};

// The entry table.  src: reasoned name
struct BSTSetBase {
    uint8_t pad000[0x0c];
    uint32_t uiSize;         // 0x0c
    uint8_t pad010[0x18];
    Entry* pTable;             // 0x28
};

// The argument passed to each callback.  src: reasoned name
struct DispatchArg {
    void* __this;            // 0x00
};

extern "C" void PipboyInventoryData_RepopulateItemCardOnSection(void* target, uint32_t key);

// Calls the callback for every used entry of the table.  src: reasoned name
void BSTSetBase_ForEach_ENUM_FORM_ID(BSTSetBase* self, DispatchArg* arFunctor)
{
    Entry* p = NULL;
    Entry* end = NULL;
    if (self->pTable != NULL) {
        p = self->pTable;
        end = p + self->uiSize;
        for (;;) {
            bool stop = p >= end || p->m_pValue != NULL;
            if (stop)
                break;
            ++p;
        }
    }

    Entry* limit = self->pTable != NULL ? self->pTable + self->uiSize : NULL;

    while (p != limit) {
        PipboyInventoryData_RepopulateItemCardOnSection(arFunctor->__this, p->m_uiKey);
        do {
            ++p;
        } while (p < end && p->m_pValue == NULL);
    }
}
}   // namespace ns_BSTSetBase_ForEach_ENUM_FORM_ID

// @f4 0x140c15f60  bscore/BSTArray.h:712
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_9f7090dd {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

class EffectItem;
class lambda_9f7090dd335f61535d6a9f8f8742851e;

// src: PC_PDB_2019 (EnchantmentItem, a MagicItem: its effects at 0x98)
class EnchantmentItem
{
public:
    char cMagicItem[0x98];
    BSTArray<EffectItem*> listOfEffects;
};

// The per-effect lambda of PipboyInventoryData.cpp (its operator() is out of line).
class lambda_2be16369557feea04d819a563e5dfc49
{
public:
    BSContainer::ForEachResult operator()(EffectItem* apEffect) const { return PipboyInventoryData_lambda_2be16369_operator_call(apEffect); }
    BSContainer::ForEachResult PipboyInventoryData_lambda_2be16369_operator_call(EffectItem* apEffect) const;   // <lambda_2be1...>::operator()

    void* const& __this;
    const lambda_9f7090dd335f61535d6a9f8f8742851e* ritemCardSection;
};

// The per-enchantment lambda of PipboyInventoryData.cpp: hands every effect of the enchantment to the effect lambda.
class lambda_9f7090dd335f61535d6a9f8f8742851e
{
public:
    BSContainer::ForEachResult operator()(EnchantmentItem* apEnchantment) const
    {
        if (apEnchantment)
        {
            const lambda_2be16369557feea04d819a563e5dfc49 kEffectFunctor = { rData, this };
            apEnchantment->listOfEffects.ForEach(kEffectFunctor);
        }
        return BSContainer::Continue;
    }

    void* const& rOwner;
    void* const& rData;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x140c15f60
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<EnchantmentItem*>::ForEach<lambda_9f7090dd335f61535d6a9f8f8742851e>(
    const lambda_9f7090dd335f61535d6a9f8f8742851e& functor) const;
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_9f7090dd

// @f4 0x140c16040  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b561313f {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t pObject;
    uint64_t spStackData;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t PipboyInventoryData_lambda_b561313f_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b561313f(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = PipboyInventoryData_lambda_b561313f_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b561313f

// @f4 0x140c160b0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_b561313f {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock RWLock;  // 78

    void BGSInventoryList_ForEach_lambda_b561313f(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b561313f(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b561313f on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_b561313f(void* arFunctor)
{
    ReadLockGuard guard(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b561313f(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_b561313f

// @f4 0x140c16100  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_de3bfc3d {
struct Element {
    uint64_t pObject;
    uint64_t spStackData;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped_uint(Element* element, int flags);
extern int PipboyInventoryData_lambda_e99e71c7_operator_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped_uint(element, 0)) {
        return PipboyInventoryData_lambda_e99e71c7_operator_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_de3bfc3d(ElementList* list, void** functor) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, functor);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_de3bfc3d

// @f4 0x140c16190  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_de3bfc3d {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock RWLock;  // 78

    void BGSInventoryList_ForEach_lambda_de3bfc3d(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_de3bfc3d(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_de3bfc3d on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_de3bfc3d(void* arFunctor)
{
    ReadLockGuard guard(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_de3bfc3d(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_de3bfc3d

// @f4 0x140c161e0  bscore/BSTArray.h:712
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_e2ac6d63 {
struct Item;
struct Context;

uint32_t PipboyInventoryData_lambda_e2ac6d63_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_e2ac6d63(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = PipboyInventoryData_lambda_e2ac6d63_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_e2ac6d63

// @f4 0x140c16250  bscore/BSTArray.h:712
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_ecc0a0cc {
struct Item;
struct Context;

uint32_t PipboyInventoryData_lambda_ecc0a0cc_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_ecc0a0cc(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = PipboyInventoryData_lambda_ecc0a0cc_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_ecc0a0cc

// @f4 0x140c162c0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_fae258e1 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_cf2873d9_lambda_6ad8a051(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_fae258e1(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_cf2873d9_lambda_6ad8a051(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_fae258e1

// @f4 0x140c16350  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_cf2873d9_lambda_6ad8a051 {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_cf2873d9_lambda_6ad8a051(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_cf2873d9_lambda_6ad8a051(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_cf2873d9_lambda_6ad8a051

// @f4 0x140c16420  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_02fc1470 {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t uiCount;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* ritem;
    void* arFunctor;
};

uint32_t PipboyInventoryData_lambda_b561313f_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->ritem;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->uiCount = count < 1 ? 1 : count;
        result = PipboyInventoryData_lambda_b561313f_operator_call(holder->arFunctor, holder->ritem);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_02fc1470(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_02fc1470

// @f4 0x140c164b0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_3689ff35 {
namespace BSContainer { enum ForEachResult {Stop,Continue}; }
template<unsigned int Bits,unsigned int Flags>class BSUntypedPointerHandle {public:unsigned int value;};
class ExtraDataList {
public:
 void GetUniqueID(unsigned short&,unsigned int&)const;
 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > GetOriginalReference()const;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;T* operator->()const{return pPtr;} T* get()const{return pPtr;}};
class TESBoundObject:public TESForm {};
class BGSTerminal:public TESBoundObject {};
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 bool IsFlag20Set()const{return ((usFlags>>5)&1)!=0;}
 };
 template<class F> BSContainer::ForEachResult ForEachStack(const F& func)const {
  BSContainer::ForEachResult result=BSContainer::Continue;
  for(const Stack* stack=spStackData.get();result==BSContainer::Continue&&stack;stack=stack->spNextStack.get())
   result=func(*stack);
  return result;
 }
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int i_count;TESBoundObject* pObj;};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};

namespace InventoryUserUIUtils {bool IsValidItem(const BGSInventoryItem&,unsigned int);}
struct InventoryDataVisitor;
class PipboyInventoryData {
 friend struct InventoryDataVisitor;
 void AddItemToData(const BGSInventoryItem*,const BGSInventoryItem::Stack*,unsigned int);
};
struct InventoryDataVisitor {
 PipboyInventoryData* owner;
 BSContainer::ForEachResult operator()(const BGSInventoryItem& item)const {
  unsigned int index=0;
  return item.ForEachStack([&](const BGSInventoryItem::Stack& stack) {
   if(!stack.IsFlag20Set()&&InventoryUserUIUtils::IsValidItem(item,index)&&stack.uiCount>0)
    owner->AddItemToData(&item,&stack,index);
   ++index;
   return BSContainer::Continue;
  });
 }
};
struct ContainerInventoryVisitor {
 BGSInventoryItem& item;InventoryDataVisitor& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::Continue;
  if(entry) {
   unsigned int count=entry->i_count;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObj;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x140c164b0
// src: reasoned names for the inventory visitor and its captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerInventoryVisitor>(const ContainerInventoryVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=Continue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=Continue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_3689ff35

// @f4 0x140c16620  shared/formcomponents/TESEnchantableForm.h:84
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_9f7090dd {
struct Node {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetEnchantmentArray();
};


Node* ExtraDataList_GetInstanceData(ExtraDataList* owner);
void* ExtraDataList_GetEnchantment(ExtraDataList* owner);
void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_9f7090dd(void* target, Output* output);
void PipboyInventoryData_lambda_9f7090dd_operator_call(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void TESEnchantableForm_ForEachEnchantingOnForm_lambda_9f7090dd(TESForm* apForm, ExtraDataList* apExtra, Node* apData, Output* arFunc)
{
    TESEnchantableForm* pEF = dynamic_cast<TESEnchantableForm*>(apForm);
    if (pEF) {
        if (!apData && apExtra) {
            apData = ExtraDataList_GetInstanceData(apExtra);
        }
        if (apData) {
            void* pencharray = apData->GetEnchantmentArray();
            if (pencharray) {
                BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_9f7090dd(pencharray, arFunc);
            }
        }
        void* pench = pEF->field_08;
        if (!pench && apExtra) {
            pench = ExtraDataList_GetEnchantment(apExtra);
        }
        PipboyInventoryData_lambda_9f7090dd_operator_call(arFunc, pench);
    }
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_9f7090dd

// @f4 0x140c166d0  shared/formcomponents/TESEnchantableForm.h:84
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_ecc0a0cc {
struct Node {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetEnchantmentArray();
};


Node* ExtraDataList_GetInstanceData(ExtraDataList* owner);
void* ExtraDataList_GetEnchantment(ExtraDataList* owner);
void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_ecc0a0cc(void* target, Output* output);
void PipboyInventoryData_lambda_ecc0a0cc_operator_call(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void TESEnchantableForm_ForEachEnchantingOnForm_lambda_ecc0a0cc(TESForm* apForm, ExtraDataList* apExtra, Node* apData, Output* arFunc)
{
    TESEnchantableForm* pEF = dynamic_cast<TESEnchantableForm*>(apForm);
    if (pEF) {
        if (!apData && apExtra) {
            apData = ExtraDataList_GetInstanceData(apExtra);
        }
        if (apData) {
            void* pencharray = apData->GetEnchantmentArray();
            if (pencharray) {
                BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_ecc0a0cc(pencharray, arFunc);
            }
        }
        void* pench = pEF->field_08;
        if (!pench && apExtra) {
            pench = ExtraDataList_GetEnchantment(apExtra);
        }
        PipboyInventoryData_lambda_ecc0a0cc_operator_call(arFunc, pench);
    }
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_ecc0a0cc

// @f4 0x140c16780  shared/tesforms/world/TESObjectREFR.h:1068
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_e99e71c7 {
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
    void* pObject;
    void* spStackData;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct BGSInventoryList {
    uint8_t unk00[0x58];
    LocalEntry* DataA_pBuffer;
    uint32_t DataA_iAllocSize;
    uint32_t pad64;
    uint32_t DataA_iSize;
    uint8_t unk6C[0xc];
    EntryLock RWLock;

    inline LocalEntry* Begin() { return !DataA_iSize ? 0 : DataA_pBuffer; }
    inline LocalEntry* End() { return !DataA_iSize ? 0 : DataA_pBuffer + DataA_iSize; }
};

struct TESObjectREFR {
    uint8_t unk00[0xf8];
    BGSInventoryList* pInventoryList;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_uint(LocalEntry* entry, void* filter) throw();
uint32_t PipboyInventoryData_lambda_e99e71c7_operator_call(EntryVisitor* visitor, LocalEntry* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(TESObjectREFR* owner, EntryVisitor* arFunctor)
{
    BGSInventoryList* list = owner->pInventoryList;
    if (!list)
        return;
    ReadLockGuard guard(&list->RWLock);
    struct { LocalEntry* p; } it;
    it.p = list->Begin();
    LocalEntry* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_uint(it.p, 0)) {
            if (PipboyInventoryData_lambda_e99e71c7_operator_call(arFunctor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_e99e71c7

// @f4 0x140c16830  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_ENUM_FORM_ID {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    Stop,
    Continue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return Continue;
    }
};
}



// src: RTTI
class PipboyInventoryData {
public:
    // PipboyInventoryData::RepopulateItemCardOnSection  // src: modding community (Buffout 4 PDB)
    void RepopulateItemCardOnSection(ENUM_FORM_ID type);
};

// A hash table: a set.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BSTScatterTableBase {
public:
    struct Entry {
        ENUM_FORM_ID key;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<ENUM_FORM_ID,BSTScatterTableDefaultHashPolicy,BSTScatt  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_ENUM_FORM_ID(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

// SetForEachConstShimFunctor<_lambda_5fb977fcfb2515b7176882f7d5d7e881_>: fills the item card of each form type section again (the lambda's type has no name in C++).
struct SetWork5fb977fc {
    BSContainer::ForEachResult operator()(const ENUM_FORM_ID& key)
    {
        data->RepopulateItemCardOnSection(key);
        return BSContainer::Continue;
    }

    PipboyInventoryData*& data;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BSTScatterTableBase::BSTScatterTableBase_ForEachImpl_ENUM_FORM_ID<SetWork5fb977fc>(SetWork5fb977fc& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (entry != stop && result == BSContainer::Continue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_ENUM_FORM_ID

// @f4 0x140c16a40  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_4ac3eecd {
extern "C" int PipboyInventoryData_lambda_4ac3eecd_operator_call(void* self, void* a, uint32_t b);
struct BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal {
    void* First;
    uint32_t Second;
};
struct BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal {
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk;
    uint32_t iSize;
};
void BGSTypedFormValuePair_ForEachPair_lambda_4ac3eecd(void* arFunc, BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal* apPairs) {
    if (!apPairs) return;
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* end = 0;
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* begin = 0;
    uint32_t n = apPairs->iSize;
    if (n) {
        begin = apPairs->pBuffer;
        end = begin + n;
    }
    for (BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* it = begin; it != end; ++it) {
        if (!PipboyInventoryData_lambda_4ac3eecd_operator_call(arFunc, it->First, it->Second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_4ac3eecd

// @f4 0x140c16ab0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_4ce1469b {
extern "C" int PipboyInventoryData_lambda_4ce1469b_operator_call(void* self, void* a, uint32_t b);
struct BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal {
    void* First;
    uint32_t Second;
};
struct BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal {
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk;
    uint32_t iSize;
};
void BGSTypedFormValuePair_ForEachPair_lambda_4ce1469b(void* arFunc, BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal* apPairs) {
    if (!apPairs) return;
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* end = 0;
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* begin = 0;
    uint32_t n = apPairs->iSize;
    if (n) {
        begin = apPairs->pBuffer;
        end = begin + n;
    }
    for (BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* it = begin; it != end; ++it) {
        if (!PipboyInventoryData_lambda_4ce1469b_operator_call(arFunc, it->First, it->Second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_4ce1469b

// @f4 0x140c16b20  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_7659d2c7 {
extern "C" int PipboyInventoryData_lambda_7659d2c7_operator_call(void* self, void* a, uint32_t b);
struct BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal {
    void* First;
    uint32_t Second;
};
struct BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal {
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk;
    uint32_t iSize;
};
void BGSTypedFormValuePair_ForEachPair_lambda_7659d2c7(void* arFunc, BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal* apPairs) {
    if (!apPairs) return;
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* end = 0;
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* begin = 0;
    uint32_t n = apPairs->iSize;
    if (n) {
        begin = apPairs->pBuffer;
        end = begin + n;
    }
    for (BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* it = begin; it != end; ++it) {
        if (!PipboyInventoryData_lambda_7659d2c7_operator_call(arFunc, it->First, it->Second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_7659d2c7

// @f4 0x140c16b90  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_7dfd42c3 {
extern "C" void* BSFixedStringCS_ctor_char(void*, char const*);
extern "C" void BSFixedStringCS_dtor(void*);
extern "C" void* PipboyInventoryData_AddItemCardInfoEntry_int(void*, void*, int, void*);
extern "C" char const* ActorValueInfo_QAbbreviation(void*);

struct BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal
{
    void* First;
    int Second;
    int pad;
};

struct BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal
{
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* pBuffer;
    uint64_t pad8;
    uint32_t iSize;

    bool empty() const { return iSize == 0; }
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* begin() const { return empty() ? 0 : pBuffer; }
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* end() const { return empty() ? 0 : pBuffer + iSize; }
};

struct Lambda
{
    void* pOwner;
    void* pArray;

    void operator()(void* str, int value) const
    {
        PipboyInventoryData_AddItemCardInfoEntry_int(pOwner, str, value, pArray);
    }
};

void BGSTypedFormValuePair_ForEachPair_lambda_7dfd42c3(Lambda const& arFunc, BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal const* apPairs)
{
    if (!apPairs)
        return;
    for (BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal const& pair : *apPairs)
    {
        void* form = pair.First;
        int value = pair.Second;
        if (form && *((uint8_t*)form + 0x1a) == 0x62)
        {
            char const* abbr = ActorValueInfo_QAbbreviation(form);
            if (abbr && *abbr)
            {
                uint64_t storage;
                void* str = BSFixedStringCS_ctor_char(&storage, ActorValueInfo_QAbbreviation(form));
                arFunc(str, value);
                BSFixedStringCS_dtor(&storage);
            }
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_7dfd42c3

// @f4 0x140c16c50  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_c82a2352 {
extern "C" int PipboyInventoryData_lambda_c82a2352_operator_call(void* self, void* a, uint32_t b);
struct BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal {
    void* First;
    uint32_t Second;
};
struct BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal {
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk;
    uint32_t iSize;
};
void BGSTypedFormValuePair_ForEachPair_lambda_c82a2352(void* arFunc, BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal* apPairs) {
    if (!apPairs) return;
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* end = 0;
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* begin = 0;
    uint32_t n = apPairs->iSize;
    if (n) {
        begin = apPairs->pBuffer;
        end = begin + n;
    }
    for (BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* it = begin; it != end; ++it) {
        if (!PipboyInventoryData_lambda_c82a2352_operator_call(arFunc, it->First, it->Second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_c82a2352

// @f4 0x140c16cc0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_fd9100b3 {
extern "C" int PipboyInventoryData_lambda_fd9100b3_operator_call(void* self, void* a, uint32_t b);
struct BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal {
    void* First;
    uint32_t Second;
};
struct BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal {
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk;
    uint32_t iSize;
};
void BGSTypedFormValuePair_ForEachPair_lambda_fd9100b3(void* arFunc, BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal* apPairs) {
    if (!apPairs) return;
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* end = 0;
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* begin = 0;
    uint32_t n = apPairs->iSize;
    if (n) {
        begin = apPairs->pBuffer;
        end = begin + n;
    }
    for (BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* it = begin; it != end; ++it) {
        if (!PipboyInventoryData_lambda_fd9100b3_operator_call(arFunc, it->First, it->Second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_fd9100b3

// @f4 0x140c16d30  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_3d2fbbf5 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    Stop,
    Continue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return Continue;
    }
};
}


// A form.  src: RTTI

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI


// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

struct BGSInventoryItem;

namespace InventoryUserUIUtils {
// InventoryUserUIUtils::IsValidItem  // src: modding community (Buffout 4 PDB)
bool IsValidItem(BGSInventoryItem& item, uint32_t stackIndex);
}

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* spNextStack;      // src: reasoned (+0x10)
        ExtraDataList* spExtra;  // src: reasoned (+0x18)
        uint32_t uiCount;        // src: reasoned (+0x20)
        uint16_t usFlags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (usFlags & 0x20) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_3d2fbbf543270b37750d1a2d1c664e76_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_3d2fbbf5(F& functor);

    TESBoundObject* pObject;
    Stack* spStackData;
};

// The Pip-Boy's copy of the player's inventory.  src: RTTI
class PipboyInventoryData {
public:
    // PipboyInventoryData::AddItemToData  // src: modding community (Buffout 4 PDB)
    void AddItemToData(BGSInventoryItem* item, BGSInventoryItem::Stack* stack, uint32_t stackIndex);
};

// _lambda_3d2fbbf543270b37750d1a2d1c664e76_: adds each valid stack of an item to the Pip-Boy data (its type has no
// name in C++).
struct AddStacks3d2fbbf5 {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        if (!stack.IsFlag20() && InventoryUserUIUtils::IsValidItem(item, index) && stack.uiCount > 0) {
            data->AddItemToData(&item, &stack, index);
        }
        ++index;
        return BSContainer::Continue;
    }

    BGSInventoryItem& item;
    uint32_t& index;
    PipboyInventoryData*& data;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack_lambda_3d2fbbf5<AddStacks3d2fbbf5>(AddStacks3d2fbbf5& arFunctor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    Stack* pstack = spStackData;
    while (result == BSContainer::Continue && pstack) {
        result = arFunctor(*pstack);
        pstack = pstack->spNextStack;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_3d2fbbf5

// @f4 0x140c16da0  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_c53eda14 {
// src: PC_PDB_2019 0x140c16da0
// BGSInventoryItem::ForEachStack<lambda> instantiated from PipboyInventoryData.cpp.
// Lambda-template target, written as ForEachStack taking a named functor.

class TESBoundObject;
class PipboyObject;
enum ENUM_FORM_ID : unsigned char {};

namespace BSContainer {
enum ForEachResult { Stop = 0, Continue = 1 };
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RP>
class BSTSmartPointer {
public:
	T* get() const { return pPtr; }
	T* pPtr;
};

class TESForm {
public:
	char pad00[0x1a];
	ENUM_FORM_ID formType;  // 1a
};

class BGSInventoryItem {
public:
	class Stack {
	public:
		void* vtbl;  // 00
		unsigned int uiRefCount;  // 08
		BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;  // 10
	};

	BSContainer::ForEachResult ForEachStack(const struct ForEachStackFunctor& arFunctor) const;

	TESBoundObject* pObject;  // 00
	BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;  // 08
};

class PipboyInventoryData {
public:
	struct StackEntry {
		PipboyObject* pLinkedObject;
	};
	friend struct ForEachStackFunctor;

private:
	StackEntry* GetMergeableStackEntry(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack);
	void PopulateComparisonInfoForItem(ENUM_FORM_ID aeType, PipboyObject* apObject);
};

// Closure of the lambda: [this, &pItem]
struct ForEachStackFunctor {
	BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack* apStack) const {
		PipboyInventoryData::StackEntry* pEntry = pThis->GetMergeableStackEntry(rpItem, apStack);
		if (pEntry)
			pThis->PopulateComparisonInfoForItem(
				reinterpret_cast<TESForm*>(rpItem->pObject)->formType, pEntry->pLinkedObject);
		return BSContainer::Continue;
	}
	PipboyInventoryData* pThis;
	const BGSInventoryItem*& rpItem;
};

BSContainer::ForEachResult BGSInventoryItem::ForEachStack(const ForEachStackFunctor& arFunctor) const {
	BSContainer::ForEachResult eResult = BSContainer::Continue;
	Stack* pstack = spStackData.get();
	do {
		if (!pstack)
			break;
		eResult = arFunctor(pstack);
		pstack = pstack->spNextStack.get();
	} while (eResult == BSContainer::Continue);
	return eResult;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_c53eda14

// @f4 0x140c16e00  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_f61abdd6 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    Stop,
    Continue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return Continue;
    }
};
}


// A form.  src: RTTI

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI


// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

struct BGSInventoryItem;

namespace InventoryUserUIUtils {
// InventoryUserUIUtils::IsValidItem  // src: modding community (Buffout 4 PDB)
bool IsValidItem(BGSInventoryItem& item, uint32_t stackIndex);
}

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* spNextStack;      // src: reasoned (+0x10)
        ExtraDataList* spExtra;  // src: reasoned (+0x18)
        uint32_t uiCount;        // src: reasoned (+0x20)
        uint16_t usFlags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (usFlags & 0x20) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_f61abdd64f98f3dd697c4165d71befde_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_f61abdd6(F& functor);

    TESBoundObject* pObject;
    Stack* spStackData;
};

// The Pip-Boy's copy of the player's inventory.  src: RTTI
class PipboyInventoryData {
public:
    // PipboyInventoryData::AddItemToData  // src: modding community (Buffout 4 PDB)
    void AddItemToData(BGSInventoryItem* item, BGSInventoryItem::Stack* stack, uint32_t stackIndex);
};

// _lambda_f61abdd64f98f3dd697c4165d71befde_: counts the stacks of an item and adds each valid one to the Pip-Boy data
// (its type has no name in C++).
struct AddStacksF61abdd6 {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        total += stack.uiCount;
        if (!stack.IsFlag20() && InventoryUserUIUtils::IsValidItem(*item, index) && stack.uiCount > 0) {
            self->AddItemToData(item, &stack, index);
        }
        ++index;
        return BSContainer::Continue;
    }

    uint32_t& total;
    BGSInventoryItem*& item;
    uint32_t& index;
    PipboyInventoryData* self;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack_lambda_f61abdd6<AddStacksF61abdd6>(AddStacksF61abdd6& arFunctor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    Stack* pstack = spStackData;
    while (result == BSContainer::Continue && pstack) {
        result = arFunctor(*pstack);
        pstack = pstack->spNextStack;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_f61abdd6

// @f4 0x140c16e80  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_int_PipboyInventoryData_PipboyInventoryData {
struct BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr
{
	uint32_t Key;
	void* Value;
	BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pNext;
};

struct BSTScatterTableKernel
{
	uint32_t unk00;
	uint32_t uiSize;
	uint64_t unk08;
	BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pTerminator;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_int_PipboyInventoryData_PipboyInventoryData(BSTScatterTableKernel* table, BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* found = NULL;
	if (apTable)
	{
		BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* entry = &apTable[auiHashValue & (table->uiSize - 1)];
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_int_PipboyInventoryData_PipboyInventoryData

// @f4 0x140c16ef0  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSComponent_PipboyObject_PipboyInventoryData(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x140c16fc0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_int_PipboyInventoryData_ItemEntry_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pNext;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* sentinel;
};

bool BSTScatterTableKernel_GetAt_int_PipboyInventoryData_ItemEntry_NoOpPreviousValueFunctor(HashTable* table, BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* apTable, unsigned int auiHashValue, const unsigned int* aKey)
{
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* found = 0;
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->pNext != 0) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_int_PipboyInventoryData_ItemEntry_NoOpPreviousValueFunctor

// @f4 0x140c17030  game/interface/PipboyObject.h:102
namespace ns_PipboyObject_GetMember_PipboyPrimitiveValue_int {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct BSTScatterTableEntry_BSFixedString_PipboyValue_ptr { uint64_t Key; void* Value; BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* pNext; };

struct BSTDefaultScatterTable_BSFixedString_PipboyValue_ptr {
    uint32_t pad0;
    uint32_t uiSize;
    uint8_t pad8[8];
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* pTerminator;
    uint8_t pad18[8];
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* pTable;

    __forceinline BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* result = 0;
        if (pTable) {
            BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* e = &pTable[hash & (uiSize - 1)];
            if (e && e->pNext) {
                do {
                    if (e->Key == key) { result = e; break; }
                    e = e->pNext;
                } while (e && e != pTerminator);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    BSTDefaultScatterTable_BSFixedString_PipboyValue_ptr table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* e = self->table.find(arName);
    if (e)
        value = e->Value;
    return value;
}
}   // namespace ns_PipboyObject_GetMember_PipboyPrimitiveValue_int

// @f4 0x140c170c0  game/interface/PipboyObject.h:102
namespace ns_PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct BSTScatterTableEntry_BSFixedString_PipboyValue_ptr { uint64_t Key; void* Value; BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* pNext; };

struct BSTDefaultScatterTable_BSFixedString_PipboyValue_ptr {
    uint32_t pad0;
    uint32_t uiSize;
    uint8_t pad8[8];
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* pTerminator;
    uint8_t pad18[8];
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* pTable;

    __forceinline BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* result = 0;
        if (pTable) {
            BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* e = &pTable[hash & (uiSize - 1)];
            if (e && e->pNext) {
                do {
                    if (e->Key == key) { result = e; break; }
                    e = e->pNext;
                } while (e && e != pTerminator);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    BSTDefaultScatterTable_BSFixedString_PipboyValue_ptr table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* e = self->table.find(arName);
    if (e)
        value = e->Value;
    return value;
}
}   // namespace ns_PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData

// @f4 0x140c17150  game/interface/PipboyObject.h:102
namespace ns_PipboyObject_GetMember_PipboyPrimitiveValue_BSFixedStringCS {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct BSTScatterTableEntry_BSFixedString_PipboyValue_ptr { uint64_t Key; void* Value; BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* pNext; };

struct BSTDefaultScatterTable_BSFixedString_PipboyValue_ptr {
    uint32_t pad0;
    uint32_t uiSize;
    uint8_t pad8[8];
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* pTerminator;
    uint8_t pad18[8];
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* pTable;

    __forceinline BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* result = 0;
        if (pTable) {
            BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* e = &pTable[hash & (uiSize - 1)];
            if (e && e->pNext) {
                do {
                    if (e->Key == key) { result = e; break; }
                    e = e->pNext;
                } while (e && e != pTerminator);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    BSTDefaultScatterTable_BSFixedString_PipboyValue_ptr table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* e = self->table.find(arName);
    if (e)
        value = e->Value;
    return value;
}
}   // namespace ns_PipboyObject_GetMember_PipboyPrimitiveValue_BSFixedStringCS

// @f4 0x140c171e0  game/interface/PipboyObject.h:102
namespace ns_PipboyObject_GetMember_PipboyPrimitiveValue_bool_PipboyInventoryData {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct BSTScatterTableEntry_BSFixedString_PipboyValue_ptr { uint64_t Key; void* Value; BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* pNext; };

struct BSTDefaultScatterTable_BSFixedString_PipboyValue_ptr {
    uint32_t pad0;
    uint32_t uiSize;
    uint8_t pad8[8];
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* pTerminator;
    uint8_t pad18[8];
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* pTable;

    __forceinline BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* result = 0;
        if (pTable) {
            BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* e = &pTable[hash & (uiSize - 1)];
            if (e && e->pNext) {
                do {
                    if (e->Key == key) { result = e; break; }
                    e = e->pNext;
                } while (e && e != pTerminator);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    BSTDefaultScatterTable_BSFixedString_PipboyValue_ptr table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* e = self->table.find(arName);
    if (e)
        value = e->Value;
    return value;
}
}   // namespace ns_PipboyObject_GetMember_PipboyPrimitiveValue_bool_PipboyInventoryData

// @f4 0x140c17270  bscore/bstarrayalg.h:305
namespace ns_IsInArray_FavoriteMgr_Events_ComponentFavoriteEvent_ArrayEqualFunctor {
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent;  // BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>

// BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*, BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*>: tells whether two items are the same.
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventEqualFunctor {
    bool operator()(const BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent* a, const BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray& arArray, BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent*& arValue, BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_FavoriteMgr_Events_ComponentFavoriteEvent_ArrayEqualFunctor

// @f4 0x140c172d0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_FavoriteMgr_Events_ComponentFavoriteEvent {
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent;  // BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>

// BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray& arArray, BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_FavoriteMgr_Events_ComponentFavoriteEvent

// @f4 0x140c17330  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ActorEquipManagerEvent_Event_ArrayEqualFunctor {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTEventSink<ActorEquipManagerEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkActorEquipManagerEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkActorEquipManagerEvent_Event* a, const BSTEventSinkActorEquipManagerEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkActorEquipManagerEvent_EventPtrArray& arArray, BSTEventSinkActorEquipManagerEvent_Event*& arValue, BSTEventSinkActorEquipManagerEvent_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkActorEquipManagerEvent_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ActorEquipManagerEvent_Event_ArrayEqualFunctor

// @f4 0x140c17390  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ActorEquipManagerEvent_Event {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkActorEquipManagerEvent_EventPtrArray& arArray, BSTEventSinkActorEquipManagerEvent_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorEquipManagerEvent_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ActorEquipManagerEvent_Event

// @f4 0x140c173f0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PerkValueEvents_PerkValueChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkPerkValueEvents_PerkValueChangedEvent;  // BSTEventSink<PerkValueEvents::PerkValueChangedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*, BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkPerkValueEvents_PerkValueChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkPerkValueEvents_PerkValueChangedEvent* a, const BSTEventSinkPerkValueEvents_PerkValueChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray& arArray, BSTEventSinkPerkValueEvents_PerkValueChangedEvent*& arValue, BSTEventSinkPerkValueEvents_PerkValueChangedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkPerkValueEvents_PerkValueChangedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PerkValueEvents_PerkValueChangedEvent_ArrayEqualFunctor

// @f4 0x140c17450  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PerkValueEvents_PerkValueChangedEvent {
struct BSTEventSinkPerkValueEvents_PerkValueChangedEvent;  // BSTEventSink<PerkValueEvents::PerkValueChangedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray& arArray, BSTEventSinkPerkValueEvents_PerkValueChangedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPerkValueEvents_PerkValueChangedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_PerkValueEvents_PerkValueChangedEvent

// @f4 0x140c174b0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSInventoryItem {
struct BSTScatterTableEntry {
    void* Item;
    void* pNext;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    BSTScatterTableEntry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_BGSInventoryItem(EntryTable* table, void (*aFunctor)(BSTScatterTableEntry*, BSTScatterTableEntry*), bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = table->entries;
    if (pentry) {
        uint32_t uisize = table->count;
        if (uisize != 0) {
            do {
                --uisize;
                if (pentry->pNext) {
                    aFunctor(pentry, pentry);
                    pentry->pNext = 0;
                }
                ++pentry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSInventoryItem

// @f4 0x140c17580  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_PipboyObject_ItemEntrySorter_BSTArrayHeapAllocator {
uint32_t ArrayPartitionRecursive_PipboyObject(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_PipboyObject(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_PipboyObject_ItemEntrySorter_BSTArrayHeapAllocator(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_PipboyObject(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_PipboyObject(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_PipboyObject(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_PipboyObject_ItemEntrySorter_BSTArrayHeapAllocator

// @f4 0x140c17600  bscompanion/BSBinarySerializer.h:46
namespace ns_BSBinarySerializer_Serialize_int {
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to BSByteBuffer_Write with mode 4, then answers 4).
uint32_t BSBinarySerializer_Serialize_int(layout::BSBinarySerializer* holder, void* aValue)
{
    BSByteBuffer_Write(holder->rByteBuffer, aValue, 4);
    return 4;
}
}   // namespace ns_BSBinarySerializer_Serialize_int

// @f4 0x140c17620  bscompanion/BSBinarySerializer.h:46
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to BSByteBuffer_Write with mode 4, then answers 4).
uint32_t BSBinarySerializer_Serialize_float(layout::BSBinarySerializer* holder, void* aValue)
{
    BSByteBuffer_Write(holder->rByteBuffer, aValue, 4);
    return 4;
}

// @f4 0x140c17640  bscompanion/BSBinarySerializer.h:46
namespace ns_BSBinarySerializer_Serialize_bool {
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to BSByteBuffer_Write with mode 1, then answers 1).
uint32_t BSBinarySerializer_Serialize_bool(void** holder, void* aValue)
{
    BSByteBuffer_Write(*holder, aValue, 1);
    return 1;
}
}   // namespace ns_BSBinarySerializer_Serialize_bool

// @f4 0x140c17660  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_int_PipboyInventoryData_ItemEntry_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pTerminator;
};

extern BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* BSTScatterTableKernel_GetNewEntry_PipboyInventoryData(BSTScatterTableKernel* table, BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* entry, BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* next, const uint32_t* key, const uintptr_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* start, const uint32_t* key)
{
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_int_PipboyInventoryData_ItemEntry_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pentry = BSTScatterTableKernel_GetNewEntry_PipboyInventoryData(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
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
}   // namespace ns_BSTScatterTableKernel_SetAt_int_PipboyInventoryData_ItemEntry_NoOpPreviousValueFunctor

// @f4 0x140c177d0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSComponent_PipboyObject_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSComponent(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSComponent_PipboyObject_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSComponent_PipboyObject_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->next) {
            phead->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = phead;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSComponent(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->key, 0);
                    ScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aKey, *aValue, phead->next);
                        phead->next = freeEntry;
                    } else {
                        while (pcoll->next != phead) {
                            pcoll = pcoll->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            phead,
                            sizeof(ScatterTableEntry));
                        pcoll->next = freeEntry;
                        phead->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSComponent_PipboyObject_NoOpPreviousValueFunctor

// @f4 0x140c17940  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSInventoryItem_Stack_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry {
    uint64_t Item;
    BSTScatterTableEntry* pNext;

    BSTScatterTableEntry(const uint64_t& newKey, BSTScatterTableEntry* nextEntry)
        : Item(newKey), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSInventoryItem(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(BSTScatterTableEntry* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable::InsertEntry(BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint64_t* aKey) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Item == *aKey) {
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSInventoryItem(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->Item, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSInventoryItem_Stack_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x140c17a70  bscore/BSTScatterTable.h:527
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_ENUM_FORM_ID {
struct BSTScatterTableEntry {
    uint32_t Item;
    BSTScatterTableEntry* pNext;
    BSTScatterTableEntry(const uint32_t& newKey, BSTScatterTableEntry* nextEntry)
        : Item(newKey), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_ENUM_FORM_ID_BSTSetKeyValuePolicy(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;
    int SetAtIfNotPresent(BSTScatterTableEntry* entries, uint32_t hash, const uint32_t* key);
};

// src: PC_PDB_2019 0x140c17a70
int ScatterTable::SetAtIfNotPresent(BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint32_t* aKey) {
    int result = 0;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, sentinel);
            --freeCount;
            result = 1;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Item == *aKey) {
                    result = -1;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ENUM_FORM_ID_BSTSetKeyValuePolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, phead->Item, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_ENUM_FORM_ID

// @f4 0x140c17bc0  bscore/BSTScatterTable.h:1098
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_ENUM_FORM_ID_BSTSetKeyValuePolicy_BSTScatterTableKernel {
// BSTScatterTableBase_SetAtIfNotPresentImpl_ENUM_FORM_ID_BSTSetKeyValuePolicy_BSTScatterTableKernel: inserts a 32-bit key into a scatter table: the key is hashed (BSCRC32_GenerateCRC_2), then the insert at that
// hash (BSTScatterTableKernel_SetAtIfNotPresent_ENUM_FORM_ID, with the two given values) is tried; while it reports the table full (0), the table grows
// (BSTScatterTableBase_Rehash_ENUM_FORM_ID_BSTSetKeyValuePolicy) and the insert is tried again. The answer is whether the insert answered 1. The table is a private
// stand-in of BSTScatterTable (CommonLibF4 BSTHashMap.h) with field names in own words until include/ has it.

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

class BSTScatterTableBase
{
public:
    struct Entry;

    bool BSTScatterTableBase_SetAtIfNotPresentImpl_ENUM_FORM_ID_BSTSetKeyValuePolicy_BSTScatterTableKernel(const uint32_t& key, void* first, void* second);
    uint32_t BSTScatterTableKernel_SetAtIfNotPresent_ENUM_FORM_ID(Entry* entries, uint32_t hash, const uint32_t& key, void* first, void* second);
    void BSTScatterTableBase_Rehash_ENUM_FORM_ID_BSTSetKeyValuePolicy();   // grows the table

    uint8_t unknown000[0x20];
    Entry* pTable;
};

bool BSTScatterTableBase::BSTScatterTableBase_SetAtIfNotPresentImpl_ENUM_FORM_ID_BSTSetKeyValuePolicy_BSTScatterTableKernel(const uint32_t& aKey, void* aValue, void* arPreviousValue)
{
    uint32_t hash = HashKey(aKey);
    uint32_t iresult = BSTScatterTableKernel_SetAtIfNotPresent_ENUM_FORM_ID(pTable, hash, aKey, aValue, arPreviousValue);
    while (iresult == 0)
    {
        BSTScatterTableBase_Rehash_ENUM_FORM_ID_BSTSetKeyValuePolicy();
        iresult = BSTScatterTableKernel_SetAtIfNotPresent_ENUM_FORM_ID(pTable, hash, aKey, aValue, arPreviousValue);
    }
    return iresult == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_ENUM_FORM_ID_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x140c17c60  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_int_PipboyInventoryData_ItemEntry_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_int_PipboyInventoryData_ItemEntry_NoOpPreviousValueFunctor(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_PipboyInventoryData(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_int_PipboyInventoryData_ItemEntry_BSTScatterTableKernel(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_int_PipboyInventoryData_ItemEntry_NoOpPreviousValueFunctor(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_PipboyInventoryData(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_int_PipboyInventoryData_ItemEntry_BSTScatterTableKernel

// @f4 0x140c17cf0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSComponent_PipboyObject_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSComponent(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSComponent_PipboyObject_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSComponent_PipboyObject_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSComponent_PipboyObject_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSComponent(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSComponent_PipboyObject_BSTScatterTableKernel

// @f4 0x140c17d80  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSInventoryItem_Stack_BSTSetKeyValuePolicy_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSInventoryItem(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSInventoryItem_Stack_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSInventoryItem_Stack_BSTSetKeyValuePolicy_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSInventoryItem_Stack_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSInventoryItem(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSInventoryItem_Stack_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x140c18010  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_PipboyObject_ItemEntrySorter_BSTArrayHeapAllocator {
class SortedArray;
class SortedObject;
class EntryOrder;

extern int32_t FindFirstGreaterEqualSorted_PipboyObject(const SortedArray* entries, SortedObject* const& entry, const EntryOrder& compare);
extern void BSTArray_PipboyObject_BSTArrayHeapAllocator_Insert(SortedArray* entries, uint32_t index, SortedObject* const& entry);

int32_t SortedInsert_PipboyObject_ItemEntrySorter_BSTArrayHeapAllocator(SortedArray* arArray, SortedObject* const& arValue, const EntryOrder& arFunctor)
{
    const int32_t index = FindFirstGreaterEqualSorted_PipboyObject(arArray, arValue, arFunctor);
    if (index != -1)
        BSTArray_PipboyObject_BSTArrayHeapAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_PipboyObject_ItemEntrySorter_BSTArrayHeapAllocator

// @f4 0x140c18050  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_PipboyInventoryData_StackEntry_ctor {
extern void BSTArrayBase_ctor(void*);

// Record whose tail storage is handed to the allocator.
struct BSScrapArray_PipboyInventoryData_StackEntry_ptr {
    void* pScrapHeap;        // +0x00
    void* pBuffer;        // +0x08
    uint32_t uiAllocSize;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

BSScrapArray_PipboyInventoryData_StackEntry_ptr* BSScrapArray_PipboyInventoryData_StackEntry_ctor(BSScrapArray_PipboyInventoryData_StackEntry_ptr* rec)
{
    rec->pScrapHeap = 0;
    rec->pBuffer = 0;
    rec->uiAllocSize = 0;
    BSTArrayBase_ctor(rec->slot18);
    return rec;
}
}   // namespace ns_BSScrapArray_PipboyInventoryData_StackEntry_ctor

// @f4 0x140c18080  bscore/BSTArray.inl:43
namespace ns_BSTArray_PipboyInventoryData_StackEntry_BSScrapArrayAllocator_ctor {
extern void BSTArrayBase_ctor(void*);

// Record whose tail storage is handed to the allocator.
struct BSTArray {
    void* pScrapHeap;        // +0x00
    void* pBuffer;        // +0x08
    uint32_t uiAllocSize;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

BSTArray* BSTArray_PipboyInventoryData_StackEntry_BSScrapArrayAllocator_ctor(BSTArray* rec)
{
    rec->pScrapHeap = 0;
    rec->pBuffer = 0;
    rec->uiAllocSize = 0;
    BSTArrayBase_ctor(rec->slot18);
    return rec;
}
}   // namespace ns_BSTArray_PipboyInventoryData_StackEntry_BSScrapArrayAllocator_ctor

// @f4 0x140c180b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_PipboyObject_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_ctor

// @f4 0x140c185d0  game/interface/PipboyPrimitiveValue.h:72
namespace ns_PipboyPrimitiveValue_int_ctor {
void PipboyValue_ctor(char*, void*);
extern char PipboyPrimitiveValue_int_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_int_ctor(char* self, uint32_t aValue, void* apParent)
{
    PipboyValue_ctor(self, apParent);
    *reinterpret_cast<uint32_t*>((self + 0x18)) = aValue;
    *reinterpret_cast<char**>(self) = PipboyPrimitiveValue_int_vftable;
    return self;
}
}   // namespace ns_PipboyPrimitiveValue_int_ctor

// @f4 0x140c18610  game/interface/PipboyPrimitiveValue.h:72
namespace ns_PipboyPrimitiveValue_unsigned_int_ctor {
// The base record of a Pipboy value binding: vtable, a serial number, two
// one-byte type/flag fields and the name.  src: reasoned name (PipboyValue)
struct PipboyValue {
    void* vfptr;                     // 0x00
    int32_t uiId;                  // 0x08
    uint8_t IsDirtyToGame;                    // 0x0C
    uint8_t IsDirtyToCompanion;                   // 0x0D
    uint16_t pad0E;                  // 0x0E
    const char* pParentValue;                // 0x10
};

// A value binding that stores one unsigned integer.  src: RTTI
// (PipboyPrimitiveValue<unsigned int>)
struct PipboyPrimitiveValue_unsigned_int {
    PipboyValue base;                // 0x00
    uint32_t Value;                  // 0x18
};

extern "C" void* PipboyValue_ctor(void* apSelf, const char* apName);
extern "C" void* PipboyPrimitiveValue_unsigned_int_vftable[];    // PipboyPrimitiveValue<unsigned int> vtable

// Initialises the value binding and returns it.  src: RTTI
// (PipboyPrimitiveValue<unsigned int>::PipboyPrimitiveValue)
PipboyPrimitiveValue_unsigned_int* PipboyPrimitiveValueUInt_Construct(PipboyPrimitiveValue_unsigned_int* self, uint32_t aValue, const char* apParent)
{
    PipboyValue_ctor(self, apParent);
    self->base.vfptr = PipboyPrimitiveValue_unsigned_int_vftable;
    self->Value = aValue;
    return self;
}
}   // namespace ns_PipboyPrimitiveValue_unsigned_int_ctor

// @f4 0x140c18650  game/interface/PipboyPrimitiveValue.h:72
namespace ns_PipboyPrimitiveValue_float_ctor {
struct PipboyPrimitiveValue_float;

struct PipboyPrimitiveValue_float
{
	void** pVtable;
	char pad08[0x10];
	float Value;
};

extern void* PipboyPrimitiveValue_float_vftable[];
void PipboyValue_ctor(PipboyPrimitiveValue_float*, unsigned __int64);

PipboyPrimitiveValue_float* PipboyPrimitiveValue_float_ctor(PipboyPrimitiveValue_float* apThis, float aValue, unsigned __int64 apParent)
{
	PipboyValue_ctor(apThis, apParent);
	apThis->Value = aValue;
	apThis->pVtable = PipboyPrimitiveValue_float_vftable;
	return apThis;
}
}   // namespace ns_PipboyPrimitiveValue_float_ctor

// @f4 0x140c18690  game/interface/PipboyPrimitiveValue.h:72
namespace ns_PipboyPrimitiveValue_BSFixedStringCS_ctor {
// The fixed-string primitive value of the Pipboy.  src: RTTI
struct PipboyPrimitiveValue {
    void** vtable;      // +0x00
    char pad08[0x10];
    void* Value;        // +0x18  BSFixedStringCS
};

// PipboyPrimitiveValue<BSFixedStringCS> vtable.  src: RTTI
extern "C" void* PipboyPrimitiveValue_BSFixedStringCS_vftable[];

void PipboyValue_ctor(void* self, void* arg);
void* BSFixedStringCS_ctor_2(void* dest, const void* source);
void BSFixedStringCS_dtor(void* self);

// Builds a fixed-string primitive value from the given string.  src: reasoned name
void* PipboyPrimitiveValue_BSFixedStringCS_ctor(PipboyPrimitiveValue* self, void* aValue, void* apParent)
{
    PipboyValue_ctor(self, apParent);
    *(void**)self = PipboyPrimitiveValue_BSFixedStringCS_vftable;
    BSFixedStringCS_ctor_2(&self->Value, aValue);
    BSFixedStringCS_dtor(aValue);
    return self;
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedStringCS_ctor

// @f4 0x140c186e0  game/interface/PipboyPrimitiveValue.h:72
namespace ns_PipboyPrimitiveValue_bool_ctor {
extern "C" void PipboyValue_ctor(void* self, void* arg);
extern "C" void* PipboyPrimitiveValue_bool_vftable;

struct PipboyPrimitiveValue_bool {
    void* vtable;
    uint64_t unk08;
    uint64_t pParentValue;
    uint8_t Value;
};

extern "C" PipboyPrimitiveValue_bool* PipboyPrimitiveValue_bool_ctor(PipboyPrimitiveValue_bool* self, uint8_t aValue, void* apParent)
{
    PipboyValue_ctor(self, apParent);
    self->Value = aValue;
    self->vtable = &PipboyPrimitiveValue_bool_vftable;
    return self;
}
}   // namespace ns_PipboyPrimitiveValue_bool_ctor

// @f4 0x140c18770  game/interface/PipboyInventoryData.h:380
void InventoryInterface_Handle_ctor_TESBoundObject(char*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PipboyInventoryData_StackEntry_ctor(char* self, char* ahItemOwner)
{
    uint32_t out1;
    *reinterpret_cast<char**>(self) = 0;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(ahItemOwner);
    out1 = value1;
    InventoryInterface_Handle_ctor_TESBoundObject((self + 0x8), &out1);
    return self;
}

// @f4 0x140c187b0
namespace ns_BSScrapArray_PipboyInventoryData_StackEntry_dtor {
struct PipboyInventoryData_StackEntry;  // PipboyInventoryData::StackEntry
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<PipboyInventoryData::StackEntry*, BSScrapArrayAllocator>
struct PipboyInventoryData_StackEntryPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_PipboyInventoryData_StackEntry_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void PipboyInventoryData_StackEntryPtrArrayScrap::BSScrapArray_PipboyInventoryData_StackEntry_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_PipboyInventoryData_StackEntry_dtor

// @f4 0x140c187e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_PipboyInventoryData_StackEntry_BSScrapArrayAllocator_dtor {
struct BSTArray {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_PipboyInventoryData_StackEntry_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray::BSTArray_PipboyInventoryData_StackEntry_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_PipboyInventoryData_StackEntry_BSScrapArrayAllocator_dtor

// @f4 0x140c18840  bscore/bstlist.inl:138
namespace ns_BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_Clear(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_dtor(layout::BSTList_StackEntry* apArg1)
{
    BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_Clear(apArg1);
    void* obj = apArg1->pList;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        apArg1->pList = nullptr;
    }
}
}   // namespace ns_BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_dtor

// @f4 0x140c188d0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSInventoryItem {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    Counts counts;
    uint32_t uiLastFree;
    uint8_t field_10[16];
    Entry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_BGSInventoryItem(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_BGSInventoryItem(BSTScatterTableBase* container)
{
    Entry* entries = container->pTable;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_BGSInventoryItem(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->pTable = 0;
        container->uiLastFree = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSInventoryItem

// @f4 0x140c18a30  game/interface/PipboyPrimitiveValue.h:78
namespace ns_PipboyPrimitiveValue_BSFixedStringCS_dtor {

struct LocalBSFixedStringCS
{
    void BSFixedStringCS_dtor(); // destructor

    const char* pData;
};

// src: RTTI
class PipboyValue
{
public:
    PipboyValue() {}
    virtual ~PipboyValue() {}

    uint8_t unk08[0x10];
};

void PipboyValue_dtor(PipboyValue* value); // base class destructor

// src: RTTI
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue() {}
    virtual ~PipboyPrimitiveValue() {}

    void PipboyPrimitiveValue_BSFixedStringCS_dtor();

    LocalBSFixedStringCS Value; // 0x18
};

// Destructor: releases the string and runs the base destructor.
template <>
void PipboyPrimitiveValue<BSFixedStringCS>::PipboyPrimitiveValue_BSFixedStringCS_dtor()
{
    // A destructor first reinstalls its own vtable; the trivial constructor does exactly that.
    this->PipboyPrimitiveValue::PipboyPrimitiveValue();
    Value.BSFixedStringCS_dtor();
    PipboyValue_dtor(this);
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedStringCS_dtor

// @f4 0x140c18a90
namespace ns_PipboyInventoryData_ItemEntry_dtor {
struct ItemEntry { layout::BSTList_StackEntry StackEntries; };   // the members used here

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_Clear(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void PipboyInventoryData_ItemEntry_dtor(ItemEntry* apArg1)
{
    BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_Clear(apArg1);
    void* obj = apArg1->StackEntries.pList;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        apArg1->StackEntries.pList = nullptr;
    }
}
}   // namespace ns_PipboyInventoryData_ItemEntry_dtor

// @f4 0x140c18b10  game/interface/PipboyPrimitiveValue.h:87
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_int_operator_assign(char* self, uint32_t aValue)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x18));
    if (value1 != aValue) {
        char* value2 = *reinterpret_cast<char**>(self);
        *reinterpret_cast<uint32_t*>((self + 0x18)) = aValue;
        (*reinterpret_cast<void (***)(char*)>(self))[5](self);
    }
    return self;
}

// @f4 0x140c18b30  game/interface/PipboyPrimitiveValue.h:87
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_unsigned_int_operator_assign(char* self, uint32_t aValue)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x18));
    if (value1 != aValue) {
        char* value2 = *reinterpret_cast<char**>(self);
        *reinterpret_cast<uint32_t*>((self + 0x18)) = aValue;
        (*reinterpret_cast<void (***)(char*)>(self))[5](self);
    }
    return self;
}

// @f4 0x140c18b80  game/interface/PipboyPrimitiveValue.h:87
namespace ns_PipboyPrimitiveValue_BSFixedStringCS_operator_assign {
void BSFixedStringCS_operator_assign(char*);
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_BSFixedStringCS_operator_assign(char* self, char* aValue)
{
    char* value1 = *reinterpret_cast<char**>(aValue);
    char* value2 = *reinterpret_cast<char**>((self + 0x18));
    if (value2 != value1) {
        BSFixedStringCS_operator_assign((self + 0x18));
        char* value4 = *reinterpret_cast<char**>(self);
        (*reinterpret_cast<void (***)(char*)>(self))[5](self);
    }
    BSFixedStringCS_dtor(aValue);
    return self;
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedStringCS_operator_assign

// @f4 0x140c18bc0  game/interface/PipboyPrimitiveValue.h:87
// An option object that rebuilds itself when its setting changes; slot 5 applies the change.
class Option
{
public:
    virtual ~Option();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void OnChanged();

    uint8_t unk08[0x10];
    bool enabled;  // 0x18

    Option& PipboyPrimitiveValue_bool_operator_assign(bool aValue);
};

// Sets the flag, notifying the object only when the value actually changes.
Option& Option::PipboyPrimitiveValue_bool_operator_assign(bool aValue)
{
    if (enabled != aValue)
    {
        enabled = aValue;
        OnChanged();
    }
    return *this;
}

// @f4 0x140c18db0  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_5fb977fc_operator_call {
struct Owner;
void PipboyInventoryData_RepopulateItemCardOnSection(Owner* owner, uint32_t value);

// Hands each value to the captured owner; always continues.
int BSTSetBase_SetForEachConstShimFunctor_lambda_5fb977fc_operator_call(Owner*** capture, const uint32_t* akKey)
{
    PipboyInventoryData_RepopulateItemCardOnSection(**capture, *akKey);
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_5fb977fc_operator_call

// @f4 0x140c19210
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSInventoryItem(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140c19260
namespace ns_PipboyPrimitiveValue_int_scalar_deleting_dtor {
extern const void* const PipboyPrimitiveValue_int_vftable[];
void PipboyValue_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI PipboyPrimitiveValueInt; REASONED destroys the object and conditionally releases its storage.
void* DeletePipboyPrimitiveValueInt(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = PipboyPrimitiveValue_int_vftable;
    PipboyValue_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_PipboyPrimitiveValue_int_scalar_deleting_dtor

// @f4 0x140c192c0
namespace ns_PipboyPrimitiveValue_unsigned_int_scalar_deleting_dtor {
extern const void* const PipboyPrimitiveValue_unsigned_int_vftable[];
void PipboyValue_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI PipboyPrimitiveValueUnsignedInt; REASONED destroys the object and conditionally releases its storage.
void* DeletePipboyPrimitiveValueUnsignedInt(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = PipboyPrimitiveValue_unsigned_int_vftable;
    PipboyValue_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_PipboyPrimitiveValue_unsigned_int_scalar_deleting_dtor

// @f4 0x140c19320
namespace ns_PipboyPrimitiveValue_float_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

class PipboyValue;
void PipboyValue_dtor(PipboyValue* value) throw();

class __declspec(novtable) PipboyValue
{
public:
    virtual ~PipboyValue() throw()
    {
        PipboyValue_dtor(this);
    }
};

template<class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    ~PipboyPrimitiveValue() throw() {}
    PipboyPrimitiveValue* PipboyPrimitiveValue_float_scalar_deleting_dtor(uint32_t flags);
};

template<>
PipboyPrimitiveValue<float>* PipboyPrimitiveValue<float>::PipboyPrimitiveValue_float_scalar_deleting_dtor(uint32_t flags)
{
    this->PipboyPrimitiveValue::~PipboyPrimitiveValue();

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_PipboyPrimitiveValue_float_scalar_deleting_dtor

// @f4 0x140c19380
namespace ns_PipboyPrimitiveValue_BSFixedStringCS_scalar_deleting_dtor {

void BSFixedStringCS_dtor(void* p);
void PipboyValue_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

template <class T>
class PipboyPrimitiveValue {
public:
    virtual void slot0() = 0;

    uint32_t uiId;
    uint32_t unk0c;
    void* pParentValue;
    T Value;

    PipboyPrimitiveValue(int arg);
};

template <class T>
PipboyPrimitiveValue<T>::PipboyPrimitiveValue(int arg) {
    BSFixedStringCS_dtor(&Value);
    PipboyValue_dtor(this);
    if (arg & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}

template class PipboyPrimitiveValue<BSFixedStringCS>;
}   // namespace ns_PipboyPrimitiveValue_BSFixedStringCS_scalar_deleting_dtor

// @f4 0x140c193f0
namespace ns_PipboyPrimitiveValue_bool_scalar_deleting_dtor {
extern const void* const PipboyPrimitiveValue_bool_vftable[];
void PipboyValue_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI PipboyPrimitiveValueBool; REASONED destroys the object and conditionally releases its storage.
void* DeletePipboyPrimitiveValueBool(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = PipboyPrimitiveValue_bool_vftable;
    PipboyValue_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_PipboyPrimitiveValue_bool_scalar_deleting_dtor

// @f4 0x140c19450
namespace ns_PipboyInventoryData_ItemEntry_scalar_deleting_dtor {
struct ItemEntry;

struct ItemEntry
{
    void* StackEntries; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_Clear(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PipboyInventoryData_ItemEntry_scalar_deleting_dtor(ItemEntry* apArg1, int apArg2)
{
    BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_Clear(apArg1, apArg2);
    void* value6 = apArg1->StackEntries;
    if (apArg1->StackEntries != 0)
    {
        void* value4 = apArg1->StackEntries;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value2 = apArg1->StackEntries;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value4 = value2;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value4, 0);
        apArg1->StackEntries = 0;
        value6 = value4;
    }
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
}   // namespace ns_PipboyInventoryData_ItemEntry_scalar_deleting_dtor

// @f4 0x140c194f0
namespace ns_PipboyInventoryData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PipboyInventoryData;

void PipboyInventoryData_dtor(PipboyInventoryData* object);  // PipboyInventoryData's destructor

// src: RTTI (slot 0 of PipboyInventoryData's vtable, .?AVPipboyInventoryData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyInventoryData* object, unsigned int flags)
{
    PipboyInventoryData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyInventoryData_scalar_deleting_dtor

// @f4 0x140c19550
namespace ns_PipboyInventoryData_StackEntry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void InventoryInterface_Handle_dtor(void*, int);

void* PipboyInventoryData_StackEntry_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    InventoryInterface_Handle_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_PipboyInventoryData_StackEntry_scalar_deleting_dtor

// @f4 0x140c195b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_PipboyInventoryData_StackEntry_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_PipboyInventoryData_StackEntry_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t iindex = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (iindex != uint32_t(-1))
    {
        new (array->elements + iindex) void*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_PipboyInventoryData_StackEntry_BSScrapArrayAllocator_Add

// @f4 0x140c19610  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_FavoriteMgr_Events {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_FavoriteMgr_Events(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_FavoriteMgr_Events

// @f4 0x140c19670  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_ActorEquipManagerEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_ActorEquipManagerEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_ActorEquipManagerEvent

// @f4 0x140c196d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_PerkValueChangedEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_PerkValueChangedEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_PerkValueChangedEvent

// @f4 0x140c19760  bscore/bstlist.inl:311
namespace ns_BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_AddBack {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

namespace BSGraphics {
namespace RenderTargetManager {
    struct TargetHandle;
}
}

struct BSTListHeapAllocator {
    static void* Allocate(uint64_t size) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
    }
};

template <typename T, typename Allocator>
class BSTList {
public:
    struct Node {
        Node* pNext;
        Node* pPrev;
        T Data;
    };
    Node* AllocNode() { return static_cast<Node*>(Allocator::Allocate(sizeof(Node))); }
    bool AddBack(T const& aValue);
    Node* pList;
};

// src: PC_PDB_2019 0x140c19760
bool BSTList<BSGraphics::RenderTargetManager::TargetHandle*, BSTListHeapAllocator>::AddBack(BSGraphics::RenderTargetManager::TargetHandle* const& aValue) {
    bool bResult = false;
    if (!pList) {
        pList = AllocNode();
        if (pList) {
            pList->pNext = pList;
            pList->pPrev = pList;
        }
    }
    if (pList) {
        Node* pNode = AllocNode();
        if (pNode) {
            new (&pNode->Data) BSGraphics::RenderTargetManager::TargetHandle*(aValue);
            pNode->pNext = pList;
            pNode->pPrev = pList->pPrev;
            pList->pPrev->pNext = pNode;
            pList->pPrev = pNode;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_AddBack

// @f4 0x140c19870  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PipboyInventoryData {
struct PipboyInventoryData_StackEntry;  // PipboyInventoryData::StackEntry
class ScrapHeap;

// BSTArray<PipboyInventoryData::StackEntry*, BSScrapArrayAllocator>
struct PipboyInventoryData_StackEntryPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PipboyInventoryData_StackEntryPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(PipboyInventoryData_StackEntry*));
}
}   // namespace ns_BSTArray_AddUninitialized_PipboyInventoryData

// @f4 0x140c198b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_FavoriteMgr_Events {
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent;  // BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>

// BSTArray<BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkFavoriteMgr_Events_ComponentFavoriteEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_FavoriteMgr_Events

// @f4 0x140c198f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ActorEquipManagerEvent {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkActorEquipManagerEvent_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkActorEquipManagerEvent_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_ActorEquipManagerEvent

// @f4 0x140c19930  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PerkValueChangedEvent {
struct BSTEventSinkPerkValueEvents_PerkValueChangedEvent;  // BSTEventSink<PerkValueEvents::PerkValueChangedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPerkValueEvents_PerkValueChangedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_PerkValueChangedEvent

// @f4 0x140c19970  bscore/bstlist.inl:1306
namespace ns_BSTListHeapAllocator_PipboyInventoryData_StackEntry_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTListHeapAllocator_PipboyInventoryData_StackEntry_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_BSTListHeapAllocator_PipboyInventoryData_StackEntry_Allocate

// @f4 0x140c199b0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_PipboyInventoryData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PipboyInventoryData(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PipboyInventoryData

// @f4 0x140c19a00  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSComponent {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSComponent(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSComponent

// @f4 0x140c19a50  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSInventoryItem {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSInventoryItem(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSInventoryItem

// @f4 0x140c19aa0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_ENUM_FORM_ID_BSTSetKeyValuePolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_ENUM_FORM_ID_BSTSetKeyValuePolicy(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ENUM_FORM_ID_BSTSetKeyValuePolicy

// @f4 0x140c19c20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_PipboyInventoryData_StackEntry_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_PipboyInventoryData_StackEntry_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_PipboyInventoryData_StackEntry_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_PipboyInventoryData_StackEntry_BSScrapArrayAllocator_Clear

// @f4 0x140c19c90  bscore/bstlist.inl:970
namespace ns_BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_Clear {
struct MemoryPool;

struct BSTListNode_PipboyInventoryData_StackEntry_ptr
{
    BSTListNode_PipboyInventoryData_StackEntry_ptr* pNext;
    BSTListNode_PipboyInventoryData_StackEntry_ptr* pPrev;
};

struct BSTList_PipboyInventoryData_StackEntry_ptr_BSTListHeapAllocator
{
    BSTListNode_PipboyInventoryData_StackEntry_ptr* pList;
};

void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);

extern MemoryPool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_Clear(BSTList_PipboyInventoryData_StackEntry_ptr_BSTListHeapAllocator* owner)
{
    if (owner->pList != NULL)
    {
        BSTListNode_PipboyInventoryData_StackEntry_ptr* pcurrent = owner->pList->pNext;
        while (pcurrent != owner->pList)
        {
            BSTListNode_PipboyInventoryData_StackEntry_ptr* pnext = pcurrent->pNext;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pcurrent, 0);
            pcurrent = pnext;
        }
        owner->pList->pPrev = owner->pList;
        owner->pList->pNext = owner->pList;
    }
}
}   // namespace ns_BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_Clear

// @f4 0x140c19e00  bscore/bstlist.inl:1057
namespace ns_BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_CreateList {
struct ListNode
{
    ListNode* pNext;
    ListNode* pPrev;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* initState);

bool BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_CreateList(ListNode** result)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ListNode* node = (ListNode*)MemoryManager_Instance_cbuffer.Allocate(0x18, 0, false);
    *result = node;
    if (node != NULL)
    {
        node->pNext = node;
        (*result)->pPrev = *result;
    }
    return *result != NULL;
}
}   // namespace ns_BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_CreateList

// @f4 0x140c19e60  bscore/bstlist.inl:1095
namespace ns_BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_CreateNode {
// BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_CreateNode: makes a new 24-byte node on the heap and builds a copy of the given value in it; returns the node (or
// null). The list's own fields are not used. The list, its node and the value are private stand-ins in own words;
// MemoryManager::Allocate is bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct NodeValue
{
    void* data;
};

struct BSTListNode_PipboyInventoryData_StackEntry_ptr
{
    BSTListNode_PipboyInventoryData_StackEntry_ptr* links[2];
    NodeValue Data;
};

struct NodeList
{
    BSTListNode_PipboyInventoryData_StackEntry_ptr* BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_CreateNode(const NodeValue& value);
};

BSTListNode_PipboyInventoryData_StackEntry_ptr* NodeList::BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_CreateNode(const NodeValue& aP0)
{
    BSTListNode_PipboyInventoryData_StackEntry_ptr* node = static_cast<BSTListNode_PipboyInventoryData_StackEntry_ptr*>(GetMemoryManager().Allocate(sizeof(BSTListNode_PipboyInventoryData_StackEntry_ptr), 0, false));
    if (node)
        new (&node->Data) NodeValue(aP0);
    return node;
}
}   // namespace ns_BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_CreateNode

// @f4 0x140c19ec0  bscore/bstlist.inl:1314
namespace ns_BSTListHeapAllocator_PipboyInventoryData_StackEntry_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTListHeapAllocator_PipboyInventoryData_StackEntry_Deallocate(void*, void* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apNode, false);
}
}   // namespace ns_BSTListHeapAllocator_PipboyInventoryData_StackEntry_Deallocate

// @f4 0x140c19f00  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSInventoryItem {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSInventoryItem(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSInventoryItem

// @f4 0x140c19f40  bscore/bstlist.inl:1077
namespace ns_BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_DestroyList {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_DestroyList(layout::BSTList_StackEntry* apArg1)
{
    void* lValue = apArg1->pList;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, lValue, 0);
    apArg1->pList = nullptr;
}
}   // namespace ns_BSTList_PipboyInventoryData_StackEntry_BSTListHeapAllocator_DestroyList

// @f4 0x140c1a0c0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_int_PipboyInventoryData_PipboyInventoryData_2 {
// One entry of the hash map: key, value, chain link.
struct BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr {
    uint32_t Key;            // 00
    void* Value;             // 08
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pNext;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct BSTScatterTableKernel {
    char pad00[4];
    uint32_t uiSize;          // 04
    char pad08[8];
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pTerminator;   // 10 (end of chain)

    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_int_PipboyInventoryData_PipboyInventoryData_2(BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_int_PipboyInventoryData_PipboyInventoryData_2(BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* presult = NULL;
    if (apTable != NULL)
    {
        BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry != NULL && pentry->pNext != NULL)
        {
            do
            {
                if (pentry->Key == aKey)
                {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry != NULL && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_int_PipboyInventoryData_PipboyInventoryData_2

// @f4 0x140c1a120  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSComponent_PipboyObject_PipboyInventoryData_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSComponent_PipboyObject_PipboyInventoryData_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSComponent_PipboyObject_PipboyInventoryData_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSComponent_PipboyObject_PipboyInventoryData_2

// @f4 0x140c1a1d0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_PipboyInventoryData {
struct BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr {
    uint32_t Key;
    uint32_t unk04;
    void* Value;
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pNext;
};

struct BSTScatterTableBase {
    uint32_t unk00;
    uint32_t uiSize;
    uint8_t unk08[0x8];
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pTerminator;
    uint8_t unk18[0x8];
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks the key up in the table and copies its value out when present.
bool BSTScatterTableBase_GetAtImpl_PipboyInventoryData(BSTScatterTableBase* table, const uint32_t* aKey, void** aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* found = nullptr;
    if (table->pTable) {
        BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* entry = &table->pTable[hash & (table->uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }
    bool present = found != nullptr;
    if (present)
        *aValue = found->Value;
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_PipboyInventoryData

// @f4 0x140c1a260  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSComponent {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr {
    const void *Key;    // +0x00
    uint64_t Value;     // +0x08
    BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr *pNext;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct BSTScatterTableBase {
    uint32_t unk000;      // +0x00
    uint32_t uiSize;        // +0x04
    uint32_t uiFree;      // +0x08
    uint32_t uiLastFree;      // +0x0c
    BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr *pTerminator;       // +0x10
    uint64_t unk018;      // +0x18
    BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr *pTable;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BGSComponent(BSTScatterTableBase *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr *found = 0;
    BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr *buckets = table->pTable;
    if (buckets) {
        uint64_t index = (table->uiSize - 1) & (uint64_t)hash;
        BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr *entry = &buckets[index];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->Value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSComponent

// @f4 0x140c1a300  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSInventoryItem {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTableEntry {
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase {
    uint32_t f00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
    uint64_t f18;
    BSTScatterTableEntry* pTable;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find(const uint64_t* key, uint64_t* out);
};

bool BSTScatterTableBase::Find(const uint64_t* aKey, uint64_t* aValue) {
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, *aKey, 0);
    BSTScatterTableEntry* found = 0;
    if (pTable) {
        BSTScatterTableEntry* cur = &pTable[h & (uiSize - 1)];
        if (cur && cur->pNext) {
            uint64_t k = *aKey;
            do {
                if (cur->Item == k) {
                    found = cur;
                    break;
                }
                cur = cur->pNext;
            } while (cur && cur != pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->Item;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSInventoryItem

// @f4 0x140c1a3a0  bscore/bstset.h:68
namespace ns_BSTSetBase_GetIsElement_BGSInventoryItem {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct BSTScatterTableEntry { uint64_t Item; BSTScatterTableEntry* pNext; };

struct BSTScatterTable {
    uint32_t pad0;
    uint32_t uiSize;
    uint8_t pad8[8];
    BSTScatterTableEntry* pTerminator;
    uint8_t pad18[8];
    BSTScatterTableEntry* pTable;

    __forceinline BSTScatterTableEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        BSTScatterTableEntry* result = 0;
        if (pTable) {
            BSTScatterTableEntry* e = &pTable[hash & (uiSize - 1)];
            if (e && e->pNext) {
                do {
                    if (e->Item == key) { result = e; break; }
                    e = e->pNext;
                } while (e && e != pTerminator);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    BSTScatterTable table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains(Owner* owner, const uint64_t& arElem)
{
    return owner->table.find(arElem) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_BGSInventoryItem

// @f4 0x140c1a430  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyInventoryData {
// BSTScatterTableEntry<int, PipboyInventoryData::ItemEntry*>: one slot of the hash table.
struct BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pNext;
};

// BSTScatterTableKernel for keys int and values PipboyInventoryData::ItemEntry*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* GetNewEntry(BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* apTable)
{
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyInventoryData

// @f4 0x140c1a490  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSComponent {
// BSTScatterTableEntry<BGSComponent*, PipboyObject*>: one slot of the hash table.
struct BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr {
    void* Key;
    void* Value;
    BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr* pNext;
};

// BSTScatterTableKernel for keys BGSComponent* and values PipboyObject*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr* GetNewEntry(BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr* apTable)
{
    BSTScatterTableEntry_BGSComponent_ptr_PipboyObject_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSComponent

// @f4 0x140c1a4f0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSInventoryItem {
struct BSTScatterTableEntry
{
    uint64_t Item;     // 00
    BSTScatterTableEntry* pNext;    // 08
};

struct BSTScatterTableKernel
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSInventoryItem(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSInventoryItem

// @f4 0x140c1a540  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ENUM_FORM_ID_BSTSetKeyValuePolicy {
struct BSTScatterTableEntry
{
    uint64_t value;     // 00
    BSTScatterTableEntry* pNext;    // 08
};

struct BSTScatterTableKernel
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_ENUM_FORM_ID_BSTSetKeyValuePolicy(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ENUM_FORM_ID_BSTSetKeyValuePolicy

// @f4 0x140c1a590  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_PipboyInventoryData {
// addr: 0x140cd2190
// src: reasoned name

struct BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr {
    char pad[0x10];
    void* pNext;
};

BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* BSTScatterTableKernel_GetOccupied_PipboyInventoryData(BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* apStart, BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* apEnd)
{
    auto keepGoing = [](BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* c, BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* e) {
        return c < e && c->pNext == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_PipboyInventoryData

// @f4 0x140c1a5b0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_ENUM_FORM_ID {
// BSTScatterTableKernel_GetOccupied_ENUM_FORM_ID: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct BSTScatterTableEntry {
    uint64_t unk00;  // 00
    void*    pNext;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const BSTScatterTableEntry* a_it, const BSTScatterTableEntry* a_end)
{
    return a_it < a_end && a_it->pNext == 0;
}

BSTScatterTableEntry* BSTScatterTableKernel_GetOccupied_ENUM_FORM_ID(BSTScatterTableEntry* apStart, BSTScatterTableEntry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_ENUM_FORM_ID

// @f4 0x140c1a5d0  game/interface/PipboyPrimitiveValue.h:234
unsigned char PipboyPrimitiveValue_int_GetType(void* self)
{
    return PipboyValue::SDT_INT_32;
}

// @f4 0x140c1a5e0  game/interface/PipboyPrimitiveValue.h:235
// Returns the constant byte value.
uint8_t PipboyPrimitiveValue_unsigned_int_GetType()
{
    return PipboyValue::SDT_UINT_32;
}

// @f4 0x140c1a5f0  game/interface/PipboyPrimitiveValue.h:236
// Returns the constant byte value.
uint8_t PipboyPrimitiveValue_float_GetType()
{
    return PipboyValue::SDT_FLOAT;
}

// @f4 0x140c1a600  game/interface/PipboyPrimitiveValue.h:238
// Type-code accessor for the BSFixedStringCS specialization of
// PipboyPrimitiveValue (virtual slot 4): the string primitive's code is 6.
unsigned char PipboyPrimitiveValue_BSFixedStringCS_GetType()
{
    return PipboyValue::SDT_STRING;
}

// @f4 0x140c1a610  game/interface/PipboyPrimitiveValue.h:231
namespace ns_PipboyPrimitiveValue_bool_GetType {
template <class T>
class PipboyPrimitiveValue;

template <>
class PipboyPrimitiveValue<bool> {
public:
    virtual bool GetType() const;
};

bool PipboyPrimitiveValue<bool>::GetType() const
{
    return false;
}
}   // namespace ns_PipboyPrimitiveValue_bool_GetType

// @f4 0x140c1a620  bscore/bsthashmap.h:394
namespace ns_BSTHashMapBase_GetValue_int {
struct StandInStruct {
    uint64_t pCurr;
    uint64_t pEnd;
};

void BSTHashMapBase_GetValue_int(uint64_t* a, StandInStruct* aWhere, uint64_t* aValue)
{
    uint64_t* ptr = (uint64_t*)aWhere->pCurr;
    if (ptr != 0)
    {
        *aValue = ptr[1];
    }
}
}   // namespace ns_BSTHashMapBase_GetValue_int

// @f4 0x140c1a640  bscore/BSTScatterTable.h:1369
namespace ns_BSTScatterTableBase_GetValueImpl_int {
struct StandInStruct {
    uint64_t pCurr;
    uint64_t pEnd;
};

void BSTScatterTableBase_GetValueImpl_int(uint64_t* a, StandInStruct* aWhere, uint64_t* aValue)
{
    uint64_t* ptr = (uint64_t*)aWhere->pCurr;
    if (ptr != 0)
    {
        *aValue = ptr[1];
    }
}
}   // namespace ns_BSTScatterTableBase_GetValueImpl_int

// @f4 0x140c1a660  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BGSComponent_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_BGSComponent_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSComponent_Hash

// @f4 0x140c1a680  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BGSInventoryItem_Stack_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_BGSInventoryItem_Stack_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSInventoryItem_Stack_Hash

// @f4 0x140c1a6a0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_ENUM_FORM_ID_Hash {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t flag);

uint32_t BSTScatterTableDefaultHashPolicy_ENUM_FORM_ID_Hash(void* self, const uint32_t* aKey)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, *aKey, 0);
    return result;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_ENUM_FORM_ID_Hash

// @f4 0x140c1a7e0  game/interface/PipboyInventoryData.cpp:1153
namespace ns_ItemEntrySorter_HealthSorter {
class BGSInventoryItem;
extern "C" void* BGSInventoryItem_GetInstanceData(void* self, uint32_t a);

struct Cls {
    uint8_t unk00[0x78];
};

extern "C" int ItemEntrySorter_HealthSorter(void* self, void* apItem1, uint32_t auiStackID1, void* apItem2, uint32_t auiStackID2)
{
    void* rsi;
    if (apItem1 != nullptr) {
        rsi = BGSInventoryItem_GetInstanceData(apItem1, auiStackID1);
    } else {
        rsi = nullptr;
    }
    void* rdi;
    if (apItem2 != nullptr) {
        rdi = BGSInventoryItem_GetInstanceData(apItem2, auiStackID2);
    } else {
        rdi = nullptr;
    }
    int result = 0;
    if (rsi != nullptr && rdi != nullptr) {
        uint32_t ihealth1 = reinterpret_cast<TBO_InstanceData*>(rsi)->GetHealth();
        uint32_t ihealth2 = reinterpret_cast<TBO_InstanceData*>(rdi)->GetHealth();
        if (ihealth2 > ihealth1) {
            return 1;
        }
        if (ihealth1 > ihealth2) {
            result = -1;
        }
    }
    return result;
}
}   // namespace ns_ItemEntrySorter_HealthSorter

// @f4 0x140c1a900  bscore/BSTArray.inl:745
namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_Insert {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_PipboyObject_BSTArrayHeapAllocator_Insert(ItemArray* array, uint32_t aiIndex, void* const* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool bres = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, aiIndex, sizeof(void*));
    if (bres) {
        void** element = static_cast<void**>(array->allocator.data) + aiIndex;
        if (element != nullptr) {
            *element = *aValue;
        }
    }
    return bres;
}
}   // namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_Insert

// @f4 0x140c1a970  bscore/BSTArray.inl:1024
namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_PipboyObject_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_PipboyObject_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x140c1ab50  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_FavoriteMgr_Events {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems_FavoriteMgr_Events(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_MoveItems_FavoriteMgr_Events

// @f4 0x140c1ab80  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ActorEquipManagerEvent {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActorEquipManagerEvent_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkActorEquipManagerEvent_Event*));
}
}   // namespace ns_BSTArray_MoveItems_ActorEquipManagerEvent

// @f4 0x140c1abb0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PerkValueChangedEvent {
struct BSTEventSinkPerkValueEvents_PerkValueChangedEvent;  // BSTEventSink<PerkValueEvents::PerkValueChangedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkPerkValueEvents_PerkValueChangedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_PerkValueChangedEvent

// @f4 0x140c1abe0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_MoveItems {
struct PipboyObject;  // PipboyObject

// BSTArray<PipboyObject*, BSTArrayHeapAllocator>
struct PipboyObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void PipboyObjectPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(PipboyObject*));
}
}   // namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_MoveItems

// @f4 0x140c1ac10  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSInventoryItem()
{
}

// @f4 0x140c1ac20  game/interface/PipboyPrimitiveValue.h:102
namespace ns_PipboyPrimitiveValue_int_OnValueChanged {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_int_OnValueChanged(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace ns_PipboyPrimitiveValue_int_OnValueChanged

// @f4 0x140c1ac30  game/interface/PipboyPrimitiveValue.h:102
namespace ns_PipboyPrimitiveValue_unsigned_int_OnValueChanged {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_unsigned_int_OnValueChanged(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace ns_PipboyPrimitiveValue_unsigned_int_OnValueChanged

// @f4 0x140c1ac40  game/interface/PipboyPrimitiveValue.h:102
namespace ns_PipboyPrimitiveValue_float_OnValueChanged {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_float_OnValueChanged(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace ns_PipboyPrimitiveValue_float_OnValueChanged

// @f4 0x140c1ac50  game/interface/PipboyPrimitiveValue.h:102
namespace ns_PipboyPrimitiveValue_BSFixedStringCS_OnValueChanged {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_BSFixedStringCS_OnValueChanged(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedStringCS_OnValueChanged

// @f4 0x140c1ac60  game/interface/PipboyPrimitiveValue.h:102
namespace ns_PipboyPrimitiveValue_bool_OnValueChanged {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_bool_OnValueChanged(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace ns_PipboyPrimitiveValue_bool_OnValueChanged

// @f4 0x140c1ac70  shared/ai/ActorValue.h:198
namespace ns_ActorValue_QARMOR_PERKS {
// The engine's process-wide singleton. Only the fields this unit touches are named.
struct ActorValue {
    void* pABSORB_CHANCE;
    void* pACTION_POINTS;
    void* pAGGRESSION;
    void* pAGILITY;
    void* pAIM_STABILITY;
    void* pALCHEMY;
    void* pANIMATION_MULT;
    void* pARMOR_PERKS;
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

// Returns the pointer stored at offset 0x38 of the process-wide singleton.
void* ActorValue_QARMOR_PERKS()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pARMOR_PERKS;
}
}   // namespace ns_ActorValue_QARMOR_PERKS

// @f4 0x140c1aca0  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_int {
struct BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pNext;
};

struct BSTScatterTableKernel
{
    unsigned int pad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int pad0C;
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pTerminator;
};

bool BSTScatterTableKernel_QContainsKey_int(BSTScatterTableKernel* table, BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* apTable, unsigned int auiHashValue, const unsigned int* aKey)
{
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* found = 0;
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->uiSize - 1)];
        if (entry && entry->pNext != 0) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_int

// @f4 0x140c1ad00  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_int {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, int unused);

struct BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr
{
    unsigned int Key;     // 0x00
    void* Value;          // 0x08
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pNext;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* eol;       // 0x10
    void* allocator;      // 0x18
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* entries;   // 0x20
};

bool BSTScatterTableBase_QContainsKeyImpl_int(HashTable* table, const unsigned int* aKey)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* found = 0;
    if (table->entries) {
        BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_int

// @f4 0x140c1ae50  bscore/bstevent.h:131
namespace ns_BSTEventSource_ActorValueEvents_ActorValueChangedEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct BSTEventSource_ActorValueEvents_ActorValueChangedEvent
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_ActorValueEvents_ActorValueChangedEvent_RegisterSink(BSTEventSource_ActorValueEvents_ActorValueChangedEvent* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->mLock, 0);
	if (lists->cNotifying > 0)
		lists->pPendingRegistersA.AddUnique(pSink);
	else
		lists->pSinksA.AddUnique(pSink);
	uint32_t index = lists->pPendingUnregistersA.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pPendingUnregistersA.RemoveAt(index);
	lists->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_ActorValueEvents_ActorValueChangedEvent_RegisterSink

// @f4 0x140c1b000  bscore/bstevent.h:131
namespace ns_BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingRegistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingRegistersA.Push(pSink);
        }
    } else {
        if (pSinksA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pSinksA.Push(pSink);
        }
    }

    uint32_t unregIdx = pPendingUnregistersA.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingUnregistersA.RemoveFast(unregIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_RegisterSink

// @f4 0x140c1b1b0  bscore/bstevent.h:131
namespace ns_BSTEventSource_ActorEquipManagerEvent_Event_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct BSTEventSource_ActorEquipManagerEvent_Event
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_ActorEquipManagerEvent_Event_RegisterSink(BSTEventSource_ActorEquipManagerEvent_Event* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->mLock, 0);
	if (lists->cNotifying > 0)
		lists->pPendingRegistersA.AddUnique(pSink);
	else
		lists->pSinksA.AddUnique(pSink);
	uint32_t index = lists->pPendingUnregistersA.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pPendingUnregistersA.RemoveAt(index);
	lists->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_ActorEquipManagerEvent_Event_RegisterSink

// @f4 0x140c1b360  bscore/bstevent.h:131
namespace ns_BSTEventSource_InventoryInterface_FavoriteChangedEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct BSTEventSource_InventoryInterface_FavoriteChangedEvent
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_InventoryInterface_FavoriteChangedEvent_RegisterSink(BSTEventSource_InventoryInterface_FavoriteChangedEvent* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->mLock, 0);
	if (lists->cNotifying > 0)
		lists->pPendingRegistersA.AddUnique(pSink);
	else
		lists->pSinksA.AddUnique(pSink);
	uint32_t index = lists->pPendingUnregistersA.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pPendingUnregistersA.RemoveAt(index);
	lists->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_InventoryInterface_FavoriteChangedEvent_RegisterSink

// @f4 0x140c1b510  bscore/bstevent.h:131
namespace ns_BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_RegisterSink(BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->mLock, 0);
	if (lists->cNotifying > 0)
		lists->pPendingRegistersA.AddUnique(pSink);
	else
		lists->pSinksA.AddUnique(pSink);
	uint32_t index = lists->pPendingUnregistersA.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pPendingUnregistersA.RemoveAt(index);
	lists->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_RegisterSink

// @f4 0x140c1b6c0  bscore/bstevent.h:131
namespace ns_BSTEventSource_PerkValueEvents_PerkValueChangedEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct BSTEventSource_PerkValueEvents_PerkValueChangedEvent
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_PerkValueEvents_PerkValueChangedEvent_RegisterSink(BSTEventSource_PerkValueEvents_PerkValueChangedEvent* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->mLock, 0);
	if (lists->cNotifying > 0)
		lists->pPendingRegistersA.AddUnique(pSink);
	else
		lists->pSinksA.AddUnique(pSink);
	uint32_t index = lists->pPendingUnregistersA.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pPendingUnregistersA.RemoveAt(index);
	lists->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_PerkValueEvents_PerkValueChangedEvent_RegisterSink

// @f4 0x140c1b870  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_PipboyInventoryData {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pNext;
};

struct Table_BSTScatterTableBase_Rehash_PipboyInventoryData
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* entries;
};

void BSTScatterTableKernel_SetAt_int_PipboyInventoryData_ItemEntry_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_PipboyInventoryData* table, BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* entries, unsigned int hash, BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* source);

void BSTScatterTableBase_Rehash_PipboyInventoryData(Table_BSTScatterTableBase_Rehash_PipboyInventoryData* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* entries = (BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr), 0, false);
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
        BSTScatterTableEntry_int_PipboyInventoryData_ItemEntry_ptr* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_int_PipboyInventoryData_ItemEntry_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PipboyInventoryData

// @f4 0x140c1b980  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSComponent {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSComponent_PipboyObject_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSComponent();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSComponent() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_BGSComponent_PipboyObject_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSComponent

// @f4 0x140c1ba90  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSInventoryItem {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct BSTScatterTableEntry
{
    unsigned __int64 Item;
    BSTScatterTableEntry* pNext;
};

struct Table_BSTScatterTableBase_Rehash_BGSInventoryItem
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry* entries;
};

void BSTScatterTableKernel_SetAt_BGSInventoryItem_Stack_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_BGSInventoryItem* table, BSTScatterTableEntry* entries, unsigned int hash, BSTScatterTableEntry* source);

void BSTScatterTableBase_Rehash_BGSInventoryItem(Table_BSTScatterTableBase_Rehash_BGSInventoryItem* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry* entries = (BSTScatterTableEntry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry), 0, false);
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
        BSTScatterTableEntry* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->Item, 0);
                BSTScatterTableKernel_SetAt_BGSInventoryItem_Stack_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSInventoryItem

// @f4 0x140c1bba0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ENUM_FORM_ID_BSTSetKeyValuePolicy {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry
{
    unsigned int Item;
    unsigned int pad04;
    BSTScatterTableEntry* pNext;
};

struct Table_BSTScatterTableBase_Rehash_ENUM_FORM_ID_BSTSetKeyValuePolicy
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry* entries;
};

void BSTScatterTableKernel_SetAt_ENUM_FORM_ID_BSTSetKeyValuePolicy(Table_BSTScatterTableBase_Rehash_ENUM_FORM_ID_BSTSetKeyValuePolicy* table, BSTScatterTableEntry* entries, unsigned int hash, BSTScatterTableEntry* source);

void BSTScatterTableBase_Rehash_ENUM_FORM_ID_BSTSetKeyValuePolicy(Table_BSTScatterTableBase_Rehash_ENUM_FORM_ID_BSTSetKeyValuePolicy* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry* entries = (BSTScatterTableEntry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry), 0, false);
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
        BSTScatterTableEntry* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Item, 0);
                BSTScatterTableKernel_SetAt_ENUM_FORM_ID_BSTSetKeyValuePolicy(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ENUM_FORM_ID_BSTSetKeyValuePolicy

// @f4 0x140c1bcb0  bscore/BSTArray.inl:1040
void BSTArray_PipboyObject_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140c1bd10  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_PipboyInventoryData {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_PipboyInventoryData(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_PipboyInventoryData(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_PipboyInventoryData(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_PipboyInventoryData

// @f4 0x140c1bd60  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSComponent {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSComponent(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSComponent(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSComponent(table, table->pTable, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSComponent

// @f4 0x140c1bdb0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_PipboyInventoryData {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_PipboyInventoryData(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_PipboyInventoryData(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_PipboyInventoryData(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_PipboyInventoryData

// @f4 0x140c1bdd0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSComponent {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_BGSComponent(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_BGSComponent(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSComponent(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSComponent

// @f4 0x140c1bdf0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_RemoveAt {
struct BSTArrayIterator_PipboyObject_ptr {
    BSTArrayIterator_PipboyObject_ptr(void** p) : pCurrent(p) {}
    BSTArrayIterator_PipboyObject_ptr(const BSTArrayIterator_PipboyObject_ptr& other) : pCurrent(other.pCurrent) {}
    ~BSTArrayIterator_PipboyObject_ptr() {}

    void** pCurrent;
};

struct PointerArray {
    BSTArrayIterator_PipboyObject_ptr BSTArray_PipboyObject_BSTArrayHeapAllocator_RemoveAt(BSTArrayIterator_PipboyObject_ptr pos);

    uint32_t IndexOf(BSTArrayIterator_PipboyObject_ptr it) { return (uint32_t)(it.pCurrent - Data()); }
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

BSTArrayIterator_PipboyObject_ptr PointerArray::BSTArray_PipboyObject_BSTArrayHeapAllocator_RemoveAt(BSTArrayIterator_PipboyObject_ptr aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return BSTArrayIterator_PipboyObject_ptr(0);
    }
    return BSTArrayIterator_PipboyObject_ptr(Data() + index);
}
}   // namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140c1be90  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_FavoriteMgr_Events {
void BSTArray_RemoveFast_FavoriteMgr_Events(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_FavoriteMgr_Events

// @f4 0x140c1bef0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ActorEquipManagerEvent {
void BSTArray_RemoveFast_ActorEquipManagerEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ActorEquipManagerEvent

// @f4 0x140c1bf50  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PerkValueChangedEvent {
void BSTArray_RemoveFast_PerkValueChangedEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_PerkValueChangedEvent

// @f4 0x140c1bfb0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_PipboyInventoryData {
struct BSTScatterTableBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_PipboyInventoryData(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_PipboyInventoryData(BSTScatterTableBase* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_PipboyInventoryData(map, map->pTable, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_PipboyInventoryData

// @f4 0x140c1c000  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSComponent {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSComponent(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSComponent(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSComponent(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSComponent

// @f4 0x140c1c050  game/interface/PipboyPrimitiveValue.h:216
namespace ns_PipboyPrimitiveValue_BSFixedStringCS_SerialiseString_BSBinarySerializer {
struct PipboyPrimitiveValue_BSFixedStringCS {
    uint8_t unknown000[0x18];
    void* Value;
};

uint32_t BSFixedStringCS_QLength(void* data);
void* BSFixedStringCS_QString(void* data);
void BSBinarySerializer_Serialize(void* source, void* data, uint32_t count);

void PipboyPrimitiveValue_BSFixedStringCS_SerialiseString_BSBinarySerializer(PipboyPrimitiveValue_BSFixedStringCS* object, void* arSerializer)
{
    uint32_t count = BSFixedStringCS_QLength(&object->Value);
    void* data = BSFixedStringCS_QString(&object->Value);
    BSBinarySerializer_Serialize(arSerializer, data, count);
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedStringCS_SerialiseString_BSBinarySerializer

// @f4 0x140c1c0a0  game/interface/PipboyPrimitiveValue.h:159
namespace ns_PipboyPrimitiveValue_BSFixedStringCS_SerialiseString_Json {

struct PipboyPrimitiveValue_BSFixedStringCS
{
    uint8_t resourceState[0x18];
    FixedString Value;
};

struct StaticString
{
    const char* text;
};

struct Value
{
    uint64_t value_;
    uint32_t typeAndFlags;
    void* comments_;
    int64_t start_;
    int64_t limit_;
};

const char* BSFixedStringCS_QString(const FixedString* name);
Value* Json_Value_ctor_StaticString(Value* value, const StaticString& text);
void Json_Value_operator_assign(Value* destination, Value* replacement);

void PipboyPrimitiveValue_BSFixedStringCS_SerialiseString_Json(const PipboyPrimitiveValue_BSFixedStringCS* resource, Value* arJson)
{
    StaticString text = { BSFixedStringCS_QString(&resource->Value) };
    Value replacement;
    Json_Value_operator_assign(arJson, Json_Value_ctor_StaticString(&replacement, text));
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedStringCS_SerialiseString_Json

// @f4 0x140c1c100  game/interface/PipboyPrimitiveValue.h:119
namespace ns_PipboyPrimitiveValue_int_Serialize {
// The engine's generic Pipboy value object (0x28 bytes): 64-bit payload at 0,
// flag word at 8, and three operands at 0x10/0x18/0x20.
// src: RTTI (class keys and vtable).
class PipboyValue {
public:
    PipboyValue(const PipboyValue& other);
    ~PipboyValue();

    uint64_t payload;
    uint32_t flags;
    uint32_t flagsHigh;
    PipboyValue* operand10;
    void* operand18;
    void* operand20;
};

// PipboyPrimitiveValue<int> stores its primitive payload at 0x18.
struct PipboyPrimitiveValue_int {
    unsigned char pad[0x18];
    int Value;
};

// Builds a PipboyValue from an integer value (out-of-line engine routine).
PipboyValue Json_Value_ctor_int(int value);

// Copy-assigns a PipboyValue by value (out-of-line engine routine).
PipboyValue& Json_Value_operator_assign(PipboyValue* self, PipboyValue other);

// src: RTTI, ?$PipboyPrimitiveValue@H virtual function slot 2.
PipboyValue* PipboyPrimitiveValue_int_Serialize(PipboyPrimitiveValue_int* self, PipboyValue* arJson)
{
    return &Json_Value_operator_assign(arJson, Json_Value_ctor_int(self->Value));
}
}   // namespace ns_PipboyPrimitiveValue_int_Serialize

// @f4 0x140c1c150  game/interface/PipboyPrimitiveValue.h:119
namespace ns_PipboyPrimitiveValue_unsigned_int_Serialize {
struct PipboyPrimitiveValue_unsigned_int;
struct Localm38;

struct PipboyPrimitiveValue_unsigned_int
{
	char pad00[0x18];
	unsigned int Value;
};

struct Localm38
{
	char pad00[0x30];
};

unsigned __int64 Json_Value_ctor_uint(void*, unsigned int);
void Json_Value_operator_assign(unsigned __int64, unsigned __int64);

void PipboyPrimitiveValue_unsigned_int_Serialize(PipboyPrimitiveValue_unsigned_int* apThis, unsigned __int64 arJson)
{
	Localm38 kLocalm38;
	unsigned __int64 u182 = Json_Value_ctor_uint(&kLocalm38, apThis->Value);
	Json_Value_operator_assign(arJson, u182);
}
}   // namespace ns_PipboyPrimitiveValue_unsigned_int_Serialize

// @f4 0x140c1c1a0  game/interface/PipboyPrimitiveValue.h:119
namespace ns_PipboyPrimitiveValue_float_Serialize {
// Initialises the value record.  src: reasoned name
extern "C" void* Json_Value_ctor_double(void* aOut, double aValue);

// Moves the record into the destination.  src: reasoned name
extern "C" void Json_Value_operator_assign(void* aDest, void* aValue);

// The owner.  src: reasoned name
struct PipboyPrimitiveValue_float
{
    char pad000[0x18];
    float Value;  // 0x18
};

// The value record.  src: reasoned name
struct Value
{
    char m_auData[0x28];
};

// Builds a value from the owner's float and moves it to the destination.
// src: reasoned name
void PipboyPrimitiveValue_float_Serialize(PipboyPrimitiveValue_float* self, void* arJson)
{
    Value local;
    Value* value = (Value*)Json_Value_ctor_double(&local, self->Value);
    Json_Value_operator_assign(arJson, value);
}
}   // namespace ns_PipboyPrimitiveValue_float_Serialize

// @f4 0x140c1c1d0  game/interface/PipboyPrimitiveValue.h:200
namespace ns_PipboyPrimitiveValue_BSFixedStringCS_Serialize_BSBinarySerializer {
struct PipboyPrimitiveValue_BSFixedStringCS {
    uint8_t unknown000[0x18];
    void* Value;
};

uint32_t BSFixedStringCS_QLength(void* data);
void* BSFixedStringCS_QString(void* data);
void BSBinarySerializer_Serialize(void* source, void* data, uint32_t count);

void PipboyPrimitiveValue_BSFixedStringCS_Serialize_BSBinarySerializer(PipboyPrimitiveValue_BSFixedStringCS* object, void* arSerializer)
{
    uint32_t count = BSFixedStringCS_QLength(&object->Value);
    void* data = BSFixedStringCS_QString(&object->Value);
    BSBinarySerializer_Serialize(arSerializer, data, count);
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedStringCS_Serialize_BSBinarySerializer

// @f4 0x140c1c220  game/interface/PipboyPrimitiveValue.h:143
namespace ns_PipboyPrimitiveValue_BSFixedStringCS_Serialize_Json {
// ?$PipboyPrimitiveValue@VBSFixedStringCS@@, virtual slot 2.  src: RTTI.

struct BSFixedStringCS {
    void* value_;          // 0x00
    uint32_t flags;      // 0x08
    uint32_t gap0c;      // 0x0c
    void* gap10;         // 0x10
    void* gap18;         // 0x18
    void* gap20;         // 0x20
};

struct PipboyPrimitiveValueString {
    uint8_t gap00[0x18];
    BSFixedStringCS value;  // 0x18
};

extern "C" void* BSFixedStringCS_QString(void* obj);
extern "C" BSFixedStringCS* Json_Value_ctor_StaticString(BSFixedStringCS* dst, void** src);
extern "C" BSFixedStringCS* Json_Value_operator_assign(BSFixedStringCS* a, BSFixedStringCS* b);

void PipboyPrimitiveValue_BSFixedStringCS_Serialize_Json(PipboyPrimitiveValueString* self, BSFixedStringCS* arJson)
{
    void* raw = BSFixedStringCS_QString(&self->value);
    BSFixedStringCS tmp;
    Json_Value_operator_assign(arJson, Json_Value_ctor_StaticString(&tmp, &raw));
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedStringCS_Serialize_Json

// @f4 0x140c1c280  game/interface/PipboyPrimitiveValue.h:119
namespace ns_PipboyPrimitiveValue_bool_Serialize {
struct PipboyPrimitiveValue_bool
{
    uint8_t unknown000[0x18];
    uint8_t Value;
};

struct Local
{
    uint8_t unknown000[0x30];
};

void* Json_Value_ctor_bool(void* destination, uint8_t value);
void Json_Value_operator_assign(void* object, void* value);

void PipboyPrimitiveValue_bool_Serialize(PipboyPrimitiveValue_bool* source, void* arJson)
{
    Local local;
    void* value = Json_Value_ctor_bool(&local, source->Value);
    Json_Value_operator_assign(arJson, value);
}
}   // namespace ns_PipboyPrimitiveValue_bool_Serialize

// @f4 0x140c1c2b0  game/interface/PipboyPrimitiveValue.h:167
namespace ns_PipboyPrimitiveValue_int_SerializeChanges {
extern "C" void PipboyValue_SerializeChanges(void* self);
extern "C" void BSByteBuffer_Write(void* dst, void* src, uint32_t size);

extern "C" void PipboyPrimitiveValue_int_SerializeChanges(void* self, void* arSerializer)
{
    PipboyValue_SerializeChanges(self);
    void* p = *reinterpret_cast<void**>(arSerializer);
    BSByteBuffer_Write(p, reinterpret_cast<uint8_t*>(self) + 0x18, 4);
}
}   // namespace ns_PipboyPrimitiveValue_int_SerializeChanges

// @f4 0x140c1c2f0  game/interface/PipboyPrimitiveValue.h:167
namespace ns_PipboyPrimitiveValue_unsigned_int_SerializeChanges {
extern "C" void PipboyValue_SerializeChanges(void* self);
extern "C" void BSByteBuffer_Write(void* dst, void* src, uint32_t size);

extern "C" void PipboyPrimitiveValue_unsigned_int_SerializeChanges(void* self, void* arSerializer)
{
    PipboyValue_SerializeChanges(self);
    void* p = *reinterpret_cast<void**>(arSerializer);
    BSByteBuffer_Write(p, reinterpret_cast<uint8_t*>(self) + 0x18, 4);
}
}   // namespace ns_PipboyPrimitiveValue_unsigned_int_SerializeChanges

// @f4 0x140c1c330  game/interface/PipboyPrimitiveValue.h:167
namespace ns_PipboyPrimitiveValue_float_SerializeChanges {
class PipboyValue_SerializeChanges_
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Serialize(void** stream);     // slot 3
    void PipboyValue_SerializeChanges() throw();
};

void BSByteBuffer_Write(void* stream, void* data, uint32_t size) throw();

template <class T>
class PipboyPrimitiveValue : public PipboyValue_SerializeChanges_
{
public:
    virtual void Serialize(void** stream);

    char pad[0x10];
    T value;        // 0x18
};

template <class T>
void PipboyPrimitiveValue<T>::Serialize(void** arSerializer)
{
    PipboyValue_SerializeChanges();
    BSByteBuffer_Write(*arSerializer, &value, 4);
}

template class PipboyPrimitiveValue<float>;
}   // namespace ns_PipboyPrimitiveValue_float_SerializeChanges

// @f4 0x140c1c370  game/interface/PipboyPrimitiveValue.h:167
namespace ns_PipboyPrimitiveValue_BSFixedStringCS_SerializeChanges {
extern "C" void PipboyValue_SerializeChanges(void* self);
extern "C" uint32_t BSFixedStringCS_QLength(void* self);
extern "C" void* BSFixedStringCS_QString(void* self);
extern "C" void BSBinarySerializer_Serialize(void* dst, void* src, uint32_t size);

struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void PipboyPrimitiveValue_BSFixedStringCS_SerializeChanges(Obj* self, void* arSerializer)
{
    PipboyValue_SerializeChanges(self);
    uint32_t size = BSFixedStringCS_QLength(&self->unk18);
    void* src = BSFixedStringCS_QString(&self->unk18);
    BSBinarySerializer_Serialize(arSerializer, src, size);
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedStringCS_SerializeChanges

// @f4 0x140c1c3c0  game/interface/PipboyPrimitiveValue.h:167
namespace ns_PipboyPrimitiveValue_bool_SerializeChanges {
void PipboyValue_SerializeChanges(char*);
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyPrimitiveValue_bool_SerializeChanges(char* self, char* arSerializer)
{
    PipboyValue_SerializeChanges(self);
    char* value2 = *reinterpret_cast<char**>(arSerializer);
    BSByteBuffer_Write(value2, (self + 0x18), 1);
}
}   // namespace ns_PipboyPrimitiveValue_bool_SerializeChanges

// @f4 0x140c1c420  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_int_PipboyInventoryData_ItemEntry_BSTScatterTableHeapAllocator {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PipboyInventoryData(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_int_PipboyInventoryData_ItemEntry_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_PipboyInventoryData(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_int_PipboyInventoryData_ItemEntry_BSTScatterTableHeapAllocator

// @f4 0x140c1c570  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSComponent_PipboyObject_BSTScatterTableHeapAllocator {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t Key;
        uint64_t Value;
        Entry* pNext;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSComponent_PipboyObject_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BGSComponent(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSComponent_PipboyObject_BSTScatterTableHeapAllocator(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
            phead->pNext = sentinel;
            --freeCount;
        } else {
            Entry* pentry = BSTScatterTableKernel_GetNewEntry_BGSComponent(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, phead->Key, 0);
            Entry* pcoll = &entries[existingHash & (capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(Entry), apEntry, sizeof(Entry));
                pentry->pNext = phead->pNext;
                phead->pNext = pentry;
            } else {
                while (pcoll->pNext != phead) {
                    pcoll = pcoll->pNext;
                }
                memcpy_s(pentry, sizeof(Entry), phead, sizeof(Entry));
                pcoll->pNext = pentry;
                memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
                phead->pNext = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSComponent_PipboyObject_BSTScatterTableHeapAllocator

// @f4 0x140c1c6c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSInventoryItem_Stack_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct BSTScatterTableEntry
{
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline BSTScatterTableEntry* GetFreeEntry(BSTScatterTableKernel* table, BSTScatterTableEntry* entries)
{
    BSTScatterTableEntry* result = 0;
    if (table->uiFree) {
        do {
            table->uiLastFree = (table->uiLastFree - 1) & (table->uiSize - 1);
            BSTScatterTableEntry* entry = &entries[table->uiLastFree];
            if (!entry->pNext) {
                result = entry;
            }
        } while (!result);
        --table->uiFree;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BGSInventoryItem_Stack_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t auiHashValue, const BSTScatterTableEntry* apEntry)
{
    if (entries) {
    BSTScatterTableEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
    if (!phead->pNext) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
        --table->uiFree;
        return true;
    }
    BSTScatterTableEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Item, 0);
    BSTScatterTableEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->pNext = phead->pNext;
        phead->pNext = freeEntry;
    } else {
        while (pcoll->pNext != phead) {
            pcoll = pcoll->pNext;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->pNext = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSInventoryItem_Stack_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140c1c860  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_ENUM_FORM_ID_BSTSetKeyValuePolicy {
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_ENUM_FORM_ID_BSTSetKeyValuePolicy(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!phead->next) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
    SetEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = phead->next;
        phead->next = freeEntry;
    } else {
        while (pcoll->next != phead) {
            pcoll = pcoll->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->next = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ENUM_FORM_ID_BSTSetKeyValuePolicy

// @f4 0x140c1c9f0  bscore/BSTScatterTable.h:1120
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_ENUM_FORM_ID {
// src: PC_PDB_2019 0x140c1c9f0

extern "C" void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t key, uint32_t seed);
extern "C" int BSTScatterTableKernel_SetAtIfNotPresent_ENUM_FORM_ID(void* self, void* table, uint32_t crc, const uint32_t& key, const uint32_t& value, void* functor);
extern "C" void BSTScatterTableBase_Rehash_ENUM_FORM_ID_BSTSetKeyValuePolicy(void* self);

struct BSTScatterTableBase { uint8_t pad[0x20]; void* pTable; };

bool BSTScatterTableBase_SetAtIfNotPresentImpl_ENUM_FORM_ID(BSTScatterTableBase* self, const uint32_t& aKey, const uint32_t& aValue)
{
    uint32_t crcRaw;
    BSCRC32_GenerateCRC_2(crcRaw, aKey, 0);
    uint32_t crc = crcRaw;
    NoOpFunctor functor;
    int result = BSTScatterTableKernel_SetAtIfNotPresent_ENUM_FORM_ID(self, self->pTable, crc, aKey, aValue, &functor);
    while (result == 0) {
        BSTScatterTableBase_Rehash_ENUM_FORM_ID_BSTSetKeyValuePolicy(self);
        result = BSTScatterTableKernel_SetAtIfNotPresent_ENUM_FORM_ID(self, self->pTable, crc, aKey, aValue, &functor);
    }
    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_ENUM_FORM_ID

// @f4 0x140c1ca90  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_int_PipboyInventoryData_ItemEntry_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_int_PipboyInventoryData_ItemEntry_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_PipboyInventoryData(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_int_PipboyInventoryData_ItemEntry_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_int_PipboyInventoryData_ItemEntry_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_PipboyInventoryData(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_int_PipboyInventoryData_ItemEntry_BSTScatterTableHeapAllocator

// @f4 0x140c1cb20  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSComponent_PipboyObject_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSComponent_PipboyObject_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSComponent(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSComponent_PipboyObject_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSComponent_PipboyObject_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSComponent(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSComponent_PipboyObject_BSTScatterTableHeapAllocator

// @f4 0x140c1cbb0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSInventoryItem {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSInventoryItem_Stack_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSInventoryItem(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSInventoryItem(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSInventoryItem_Stack_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSInventoryItem(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSInventoryItem

// @f4 0x140c1cce0  game/interface/PipboyInventoryData.cpp:1119
namespace ns_ItemEntrySorter_StackCountSorter {
// src: PC_PDB_2019 0x140c1cce0

class BGSInventoryItem {
public:
    class Stack {
    public:
        char _pad00[0x20];
        unsigned int uiCount;
    };

    Stack const* GetStackAt(unsigned int auiStackID) const;
};

namespace {
    struct ItemEntrySorter {
        int StackCountSorter(BGSInventoryItem const* apItem1, unsigned int auiStackID1, BGSInventoryItem const* apItem2, unsigned int auiStackID2) const;
    };
}

int ItemEntrySorter::StackCountSorter(BGSInventoryItem const* apItem1, unsigned int auiStackID1, BGSInventoryItem const* apItem2, unsigned int auiStackID2) const
{
    int iretVal = 0;
    BGSInventoryItem::Stack const* pstack1 = apItem1->GetStackAt(auiStackID1);
    BGSInventoryItem::Stack const* pstack2 = apItem2->GetStackAt(auiStackID2);

    if (pstack1 && pstack2) {
        if (pstack2->uiCount > pstack1->uiCount)
            iretVal = 1;
        else if (pstack1->uiCount > pstack2->uiCount)
            iretVal = -1;
    }

    return iretVal;
}
}   // namespace ns_ItemEntrySorter_StackCountSorter

// @f4 0x140c1cd80  bscore/bstevent.h:166
namespace ns_BSTEventSource_ActorValueEvents_ActorValueChangedEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct BSTEventSource_ActorValueEvents_ActorValueChangedEvent {
    BSSpinLock mLock;
    ListedObjectArray pSinksA;
    ListedObjectArray pPendingRegistersA;
    ListedObjectArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_ActorValueEvents(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_ActorValueEvents_ActorValueChangedEvent_UnregisterSink(BSTEventSource_ActorValueEvents_ActorValueChangedEvent* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->mLock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->cNotifying > 0) {
        ListedObjectArray& deferred = lists->pPendingUnregistersA;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->pSinksA;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_ActorValueEvents(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pPendingRegistersA;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->mLock.lockCount;
    if (lockCount - 1 == 0) {
        lists->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_ActorValueEvents_ActorValueChangedEvent_UnregisterSink

// @f4 0x140c1cf20  bscore/bstevent.h:166
namespace ns_BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent {
    BSSpinLock mLock;
    ListedObjectArray pSinksA;
    ListedObjectArray pPendingRegistersA;
    ListedObjectArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_FavoriteMgr_Events(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_UnregisterSink(BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->mLock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->cNotifying > 0) {
        ListedObjectArray& deferred = lists->pPendingUnregistersA;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->pSinksA;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_FavoriteMgr_Events(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pPendingRegistersA;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->mLock.lockCount;
    if (lockCount - 1 == 0) {
        lists->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_UnregisterSink

// @f4 0x140c1d0c0  bscore/bstevent.h:166
namespace ns_BSTEventSource_ActorEquipManagerEvent_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct BSTEventSource_ActorEquipManagerEvent_Event {
    BSSpinLock mLock;
    ListedObjectArray pSinksA;
    ListedObjectArray pPendingRegistersA;
    ListedObjectArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_ActorEquipManagerEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_ActorEquipManagerEvent_Event_UnregisterSink(BSTEventSource_ActorEquipManagerEvent_Event* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->mLock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->cNotifying > 0) {
        ListedObjectArray& deferred = lists->pPendingUnregistersA;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->pSinksA;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_ActorEquipManagerEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pPendingRegistersA;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->mLock.lockCount;
    if (lockCount - 1 == 0) {
        lists->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_ActorEquipManagerEvent_Event_UnregisterSink

// @f4 0x140c1d260  bscore/bstevent.h:166
namespace ns_BSTEventSource_InventoryInterface_FavoriteChangedEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct BSTEventSource_InventoryInterface_FavoriteChangedEvent {
    BSSpinLock mLock;
    ListedObjectArray pSinksA;
    ListedObjectArray pPendingRegistersA;
    ListedObjectArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_FavoriteChangedEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_InventoryInterface_FavoriteChangedEvent_UnregisterSink(BSTEventSource_InventoryInterface_FavoriteChangedEvent* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->mLock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->cNotifying > 0) {
        ListedObjectArray& deferred = lists->pPendingUnregistersA;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->pSinksA;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_FavoriteChangedEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pPendingRegistersA;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->mLock.lockCount;
    if (lockCount - 1 == 0) {
        lists->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_InventoryInterface_FavoriteChangedEvent_UnregisterSink

// @f4 0x140c1d400  bscore/bstevent.h:166
namespace ns_BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PerkEntryUpdatedEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PerkEntryUpdatedEvent(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_UnregisterSink

// @f4 0x140c1d5a0  bscore/bstevent.h:166
namespace ns_BSTEventSource_PerkValueEvents_PerkValueChangedEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PerkValueChangedEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PerkValueChangedEvent(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_PerkValueEvents_PerkValueChangedEvent_UnregisterSink

// @f4 0x142a8ece0  game/interface/PipboyInventoryData.cpp:69
namespace ns_init_PipboyInventoryData_CanFavoriteKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_CanFavoriteKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_CanFavoriteKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCanFavoriteFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_CanFavoriteKeySC, "canFavorite");
    atexit_atonexit(atexit_PipboyInventoryData_CanFavoriteKeySC);
}
}   // namespace ns_init_PipboyInventoryData_CanFavoriteKeySC

// @f4 0x142a8ed10  game/interface/PipboyInventoryData.cpp:70
namespace ns_init_PipboyInventoryData_ComponentFormIDKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_ComponentFormIDKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_ComponentFormIDKeySC();

// src: The initializer's string literal supplies the name.
void InitializeComponentFormIDFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_ComponentFormIDKeySC, "componentFormID");
    atexit_atonexit(atexit_PipboyInventoryData_ComponentFormIDKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ComponentFormIDKeySC

// @f4 0x142a8ed40  game/interface/PipboyInventoryData.cpp:84
namespace ns_init_PipboyInventoryData_ComponentOwnersKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_ComponentOwnersKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_ComponentOwnersKeySC();

// src: The initializer's string literal supplies the name.
void InitializeComponentOwnersFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_ComponentOwnersKeySC, "componentOwners");
    atexit_atonexit(atexit_PipboyInventoryData_ComponentOwnersKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ComponentOwnersKeySC

// @f4 0x142a8ed70  game/interface/PipboyInventoryData.cpp:83
namespace ns_init_PipboyInventoryData_ComponentsKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_ComponentsKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_ComponentsKeySC();

// src: The initializer's string literal supplies the name.
void InitializeComponentsFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_ComponentsKeySC, "components");
    atexit_atonexit(atexit_PipboyInventoryData_ComponentsKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ComponentsKeySC

// @f4 0x142a8eda0  game/interface/PipboyInventoryData.cpp:65
namespace ns_init_PipboyInventoryData_CountKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_CountKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_CountKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCountFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_CountKeySC, "count");
    atexit_atonexit(atexit_PipboyInventoryData_CountKeySC);
}
}   // namespace ns_init_PipboyInventoryData_CountKeySC

// @f4 0x142a8edd0  game/interface/PipboyInventoryData.cpp:80
namespace ns_init_PipboyInventoryData_DamageTypeKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_DamageTypeKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_DamageTypeKeySC();

// src: The initializer's string literal supplies the name.
void InitializeDamageTypeFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_DamageTypeKeySC, "damageType");
    atexit_atonexit(atexit_PipboyInventoryData_DamageTypeKeySC);
}
}   // namespace ns_init_PipboyInventoryData_DamageTypeKeySC

// @f4 0x142a8ee00  game/interface/PipboyInventoryData.cpp:75
namespace ns_init_PipboyInventoryData_DiffRatingKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_DiffRatingKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_DiffRatingKeySC();

// src: The initializer's string literal supplies the name.
void InitializeDiffRatingFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_DiffRatingKeySC, "diffRating");
    atexit_atonexit(atexit_PipboyInventoryData_DiffRatingKeySC);
}
}   // namespace ns_init_PipboyInventoryData_DiffRatingKeySC

// @f4 0x142a8ee30  game/interface/PipboyInventoryData.cpp:74
namespace ns_init_PipboyInventoryData_DifferenceKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_DifferenceKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_DifferenceKeySC();

// src: The initializer's string literal supplies the name.
void InitializeDifferenceFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_DifferenceKeySC, "difference");
    atexit_atonexit(atexit_PipboyInventoryData_DifferenceKeySC);
}
}   // namespace ns_init_PipboyInventoryData_DifferenceKeySC

// @f4 0x142a8ee60  game/interface/PipboyInventoryData.cpp:76
namespace ns_init_PipboyInventoryData_DurationKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_DurationKeySC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryData_DurationKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "duration" string and schedules its release.  src: STRING "duration"
int init_PipboyInventoryData_DurationKeySC()
{
    BSFixedString_ctor_char(&PipboyInventoryData_DurationKeySC, "duration");
    return atexit_atonexit(atexit_PipboyInventoryData_DurationKeySC);
}
}   // namespace ns_init_PipboyInventoryData_DurationKeySC

// @f4 0x142a8ee90  game/interface/PipboyInventoryData.cpp:66
namespace ns_init_PipboyInventoryData_EquipStateKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_EquipStateKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_EquipStateKeySC();

// src: The initializer's string literal supplies the name.
void InitializeEquipStateFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_EquipStateKeySC, "equipState");
    atexit_atonexit(atexit_PipboyInventoryData_EquipStateKeySC);
}
}   // namespace ns_init_PipboyInventoryData_EquipStateKeySC

// @f4 0x142a8eec0  game/interface/PipboyInventoryData.cpp:105
namespace ns_init_PipboyInventoryData_FavoriteIconTypeKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_FavoriteIconTypeKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_FavoriteIconTypeKeySC();

// src: The initializer's string literal supplies the name.
void InitializeFavIconTypeFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_FavoriteIconTypeKeySC, "favIconType");
    atexit_atonexit(atexit_PipboyInventoryData_FavoriteIconTypeKeySC);
}
}   // namespace ns_init_PipboyInventoryData_FavoriteIconTypeKeySC

// @f4 0x142a8eef0  game/interface/PipboyInventoryData.cpp:67
namespace ns_init_PipboyInventoryData_FavoriteKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_FavoriteKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_FavoriteKeySC();

// src: The initializer's string literal supplies the name.
void InitializeFavoriteFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_FavoriteKeySC, "favorite");
    atexit_atonexit(atexit_PipboyInventoryData_FavoriteKeySC);
}
}   // namespace ns_init_PipboyInventoryData_FavoriteKeySC

// @f4 0x142a8ef20  game/interface/PipboyInventoryData.cpp:82
class BSFixedString;

extern BSFixedString PipboyInventoryData_FilterFlagKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_FilterFlagKeySC();

// src: The initializer's string literal supplies the name.
void InitializeFilterFlagFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_FilterFlagKeySC, "filterFlag");
    atexit_atonexit(atexit_PipboyInventoryData_FilterFlagKeySC);
}

// @f4 0x142a8ef50  game/interface/PipboyInventoryData.cpp:64
namespace ns_init_PipboyInventoryData_FormIDKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_FormIDKeySC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryData_FormIDKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "formID" string and schedules its release.  src: STRING "formID"
int init_PipboyInventoryData_FormIDKeySC()
{
    BSFixedString_ctor_char(&PipboyInventoryData_FormIDKeySC, "formID");
    return atexit_atonexit(atexit_PipboyInventoryData_FormIDKeySC);
}
}   // namespace ns_init_PipboyInventoryData_FormIDKeySC

// @f4 0x142a8ef80  game/interface/PipboyInventoryData.cpp:79
namespace ns_init_PipboyInventoryData_HPGainKeySC {
struct FixedString;
extern FixedString PipboyInventoryData_HPGainKeySC;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_PipboyInventoryData_HPGainKeySC();

int init_PipboyInventoryData_HPGainKeySC()
{
    BSFixedString_ctor_char(&PipboyInventoryData_HPGainKeySC, "CurrentHPGain");
    return atexit_atonexit(atexit_PipboyInventoryData_HPGainKeySC);
}
}   // namespace ns_init_PipboyInventoryData_HPGainKeySC

// @f4 0x142a8efe0  game/interface/PipboyInventoryData.cpp:71
namespace ns_init_PipboyInventoryData_HandleIDKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_HandleIDKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_HandleIDKeySC();

// src: The initializer's string literal supplies the name.
void InitializeHandleIDFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_HandleIDKeySC, "HandleID");
    atexit_atonexit(atexit_PipboyInventoryData_HandleIDKeySC);
}
}   // namespace ns_init_PipboyInventoryData_HandleIDKeySC

// @f4 0x142a8f020  game/interface/PipboyInventoryData.cpp:100
namespace ns_init_PipboyInventoryData_HolotapeKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_HolotapeKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_HolotapeKeySC();

// src: The initializer's string literal supplies the name.
void InitializeHolotapePlayingFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_HolotapeKeySC, "HolotapePlaying");
    atexit_atonexit(atexit_PipboyInventoryData_HolotapeKeySC);
}
}   // namespace ns_init_PipboyInventoryData_HolotapeKeySC

// @f4 0x142a8f0a0  game/interface/PipboyInventoryData.cpp:99
namespace ns_init_PipboyInventoryData_InventoryComponentsKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_InventoryComponentsKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_InventoryComponentsKeySC();

// src: The initializer's string literal supplies the name.
void InitializeInvComponentsFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_InventoryComponentsKeySC, "InvComponents");
    atexit_atonexit(atexit_PipboyInventoryData_InventoryComponentsKeySC);
}
}   // namespace ns_init_PipboyInventoryData_InventoryComponentsKeySC

// @f4 0x142a8f0d0  game/interface/PipboyInventoryData.cpp:106
namespace ns_init_PipboyInventoryData_IsLegendaryKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_IsLegendaryKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_IsLegendaryKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsLegendaryFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_IsLegendaryKeySC, "isLegendary");
    atexit_atonexit(atexit_PipboyInventoryData_IsLegendaryKeySC);
}
}   // namespace ns_init_PipboyInventoryData_IsLegendaryKeySC

// @f4 0x142a8f100  game/interface/PipboyInventoryData.cpp:107
namespace ns_init_PipboyInventoryData_IsPowerArmorItemKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_IsPowerArmorItemKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_IsPowerArmorItemKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsPowerArmorItemFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_IsPowerArmorItemKeySC, "isPowerArmorItem");
    atexit_atonexit(atexit_PipboyInventoryData_IsPowerArmorItemKeySC);
}
}   // namespace ns_init_PipboyInventoryData_IsPowerArmorItemKeySC

// @f4 0x142a8f130  game/interface/PipboyInventoryData.cpp:87
namespace ns_init_PipboyInventoryData_ItemCardAccuracyKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardAccuracyKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryData_ItemCardAccuracyKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "$acc" string and schedules its release.  src: STRING "$acc"
int init_PipboyInventoryData_ItemCardAccuracyKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryData_ItemCardAccuracyKeySC, "$acc");
    return atexit_atonexit(atexit_PipboyInventoryData_ItemCardAccuracyKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ItemCardAccuracyKeySC

// @f4 0x142a8f160  game/interface/PipboyInventoryData.cpp:89
namespace ns_init_PipboyInventoryData_ItemCardAttackSpeedKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardAttackSpeedKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryData_ItemCardAttackSpeedKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "$speed" string and schedules its release.  src: STRING "$speed"
int init_PipboyInventoryData_ItemCardAttackSpeedKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryData_ItemCardAttackSpeedKeySC, "$speed");
    return atexit_atonexit(atexit_PipboyInventoryData_ItemCardAttackSpeedKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ItemCardAttackSpeedKeySC

// @f4 0x142a8f190  game/interface/PipboyInventoryData.cpp:96
namespace ns_init_PipboyInventoryData_ItemCardChargeKeySC {
extern FixedString PipboyInventoryData_ItemCardChargeKeySC;

void BSFixedStringCS_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_PipboyInventoryData_ItemCardChargeKeySC();

// Static initialiser: interns "$charge" and schedules its release at exit.
void init_PipboyInventoryData_ItemCardChargeKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryData_ItemCardChargeKeySC, "$charge");
    atexit_atonexit(atexit_PipboyInventoryData_ItemCardChargeKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ItemCardChargeKeySC

// @f4 0x142a8f1c0  game/interface/PipboyInventoryData.cpp:91
namespace ns_init_PipboyInventoryData_ItemCardDamageKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardDamageKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryData_ItemCardDamageKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "$dmg" string and schedules its release.  src: STRING "$dmg"
int init_PipboyInventoryData_ItemCardDamageKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryData_ItemCardDamageKeySC, "$dmg");
    return atexit_atonexit(atexit_PipboyInventoryData_ItemCardDamageKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ItemCardDamageKeySC

// @f4 0x142a8f1f0  game/interface/PipboyInventoryData.cpp:95
namespace ns_init_PipboyInventoryData_ItemCardDefenseRatingKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardDefenseRatingKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryData_ItemCardDefenseRatingKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "$dr" string and schedules its release.  src: STRING "$dr"
int init_PipboyInventoryData_ItemCardDefenseRatingKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryData_ItemCardDefenseRatingKeySC, "$dr");
    return atexit_atonexit(atexit_PipboyInventoryData_ItemCardDefenseRatingKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ItemCardDefenseRatingKeySC

// @f4 0x142a8f220  game/interface/PipboyInventoryData.cpp:94
namespace ns_init_PipboyInventoryData_ItemCardHPKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardHPKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryData_ItemCardHPKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "$HP" string and schedules its release.  src: STRING "$HP"
int init_PipboyInventoryData_ItemCardHPKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryData_ItemCardHPKeySC, "$HP");
    return atexit_atonexit(atexit_PipboyInventoryData_ItemCardHPKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ItemCardHPKeySC

// @f4 0x142a8f250  game/interface/PipboyInventoryData.cpp:93
namespace ns_init_PipboyInventoryData_ItemCardHealthKeySC {
extern unsigned char PipboyInventoryData_ItemCardHealthKeySC[];  // ItemCardHealthKeySC fixed string

void BSFixedStringCS_ctor_char(__int64, __int64);  // BSFixedStringCS::BSFixedStringCS(const char*)  // src: PDB 1.10.155
__int64 atexit_atonexit(__int64);        // register an atexit callback
void atexit_PipboyInventoryData_ItemCardHealthKeySC();                  // dynamic atexit destructor for ItemCardHealthKeySC  // src: PDB 1.10.155

// dynamic initializer for 'PipboyInventoryData::ItemCardHealthKeySC'  // src: PDB 1.10.155
__int64 init_PipboyInventoryData_ItemCardHealthKeySC()
{
	BSFixedStringCS_ctor_char((__int64)PipboyInventoryData_ItemCardHealthKeySC, (__int64)"$health");
	return atexit_atonexit((__int64)atexit_PipboyInventoryData_ItemCardHealthKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ItemCardHealthKeySC

// @f4 0x142a8f280  game/interface/PipboyInventoryData.cpp:73
namespace ns_init_PipboyInventoryData_ItemCardInfoKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_ItemCardInfoKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_ItemCardInfoKeySC();

// src: The initializer's string literal supplies the name.
void InitializeItemCardInfoListFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_ItemCardInfoKeySC, "itemCardInfoList");
    atexit_atonexit(atexit_PipboyInventoryData_ItemCardInfoKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ItemCardInfoKeySC

// @f4 0x142a8f2b0  game/interface/PipboyInventoryData.cpp:88
namespace ns_init_PipboyInventoryData_ItemCardRangeKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardRangeKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryData_ItemCardRangeKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "$rng" string and schedules its release.  src: STRING "$rng"
int init_PipboyInventoryData_ItemCardRangeKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryData_ItemCardRangeKeySC, "$rng");
    return atexit_atonexit(atexit_PipboyInventoryData_ItemCardRangeKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ItemCardRangeKeySC

// @f4 0x142a8f2e0  game/interface/PipboyInventoryData.cpp:92
namespace ns_init_PipboyInventoryData_ItemCardRatioFormatSC {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardRatioFormatSC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryData_ItemCardRatioFormatSC();
int atexit_atonexit(void (*function)());

// Builds the global "%u/%u" string and schedules its release.  src: STRING "%u/%u"
int init_PipboyInventoryData_ItemCardRatioFormatSC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryData_ItemCardRatioFormatSC, "%u/%u");
    return atexit_atonexit(atexit_PipboyInventoryData_ItemCardRatioFormatSC);
}
}   // namespace ns_init_PipboyInventoryData_ItemCardRatioFormatSC

// @f4 0x142a8f310  game/interface/PipboyInventoryData.cpp:90
namespace ns_init_PipboyInventoryData_ItemCardRoFKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardRoFKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryData_ItemCardRoFKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "$ROF" string and schedules its release.  src: STRING "$ROF"
int init_PipboyInventoryData_ItemCardRoFKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryData_ItemCardRoFKeySC, "$ROF");
    return atexit_atonexit(atexit_PipboyInventoryData_ItemCardRoFKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ItemCardRoFKeySC

// @f4 0x142a8f340  game/interface/PipboyInventoryData.cpp:86
namespace ns_init_PipboyInventoryData_ItemCardValueKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardValueKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryData_ItemCardValueKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "$val" string and schedules its release.  src: STRING "$val"
int init_PipboyInventoryData_ItemCardValueKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryData_ItemCardValueKeySC, "$val");
    return atexit_atonexit(atexit_PipboyInventoryData_ItemCardValueKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ItemCardValueKeySC

// @f4 0x142a8f370  game/interface/PipboyInventoryData.cpp:85
namespace ns_init_PipboyInventoryData_ItemCardWeightKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ItemCardWeightKeySC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryData_ItemCardWeightKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "$wt" string and schedules its release.  src: STRING "$wt"
int init_PipboyInventoryData_ItemCardWeightKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyInventoryData_ItemCardWeightKeySC, "$wt");
    return atexit_atonexit(atexit_PipboyInventoryData_ItemCardWeightKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ItemCardWeightKeySC

// @f4 0x142a8f3e0  game/interface/PipboyInventoryData.cpp:97
namespace ns_init_PipboyInventoryData_PaperdollKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_PaperdollKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_PaperdollKeySC();

// src: The initializer's string literal supplies the name.
void InitializePaperdollSectionFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_PaperdollKeySC, "PaperdollSection");
    atexit_atonexit(atexit_PipboyInventoryData_PaperdollKeySC);
}
}   // namespace ns_init_PipboyInventoryData_PaperdollKeySC

// @f4 0x142a8f410  game/interface/PipboyInventoryData.cpp:78
namespace ns_init_PipboyInventoryData_PrecisionKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_PrecisionKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_PrecisionKeySC();

// src: The initializer's string literal supplies the name.
void InitializePrecisionFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_PrecisionKeySC, "precision");
    atexit_atonexit(atexit_PipboyInventoryData_PrecisionKeySC);
}
}   // namespace ns_init_PipboyInventoryData_PrecisionKeySC

// @f4 0x142a8f440  game/interface/PipboyInventoryData.cpp:113
namespace ns_init_PipboyInventoryData_RadawayIDIsValidKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_RadawayIDIsValidKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_RadawayIDIsValidKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRadawayObjectIDIsValidFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_RadawayIDIsValidKeySC, "radawayObjectIDIsValid");
    atexit_atonexit(atexit_PipboyInventoryData_RadawayIDIsValidKeySC);
}
}   // namespace ns_init_PipboyInventoryData_RadawayIDIsValidKeySC

// @f4 0x142a8f470  game/interface/PipboyInventoryData.cpp:111
namespace ns_init_PipboyInventoryData_RadawayIDKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_RadawayIDKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_RadawayIDKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRadawayObjectIDFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_RadawayIDKeySC, "radawayObjectID");
    atexit_atonexit(atexit_PipboyInventoryData_RadawayIDKeySC);
}
}   // namespace ns_init_PipboyInventoryData_RadawayIDKeySC

// @f4 0x142a8f4a0  game/interface/PipboyInventoryData.cpp:104
namespace ns_init_PipboyInventoryData_ScaleWithDurationKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_ScaleWithDurationKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_ScaleWithDurationKeySC();

// src: The initializer's string literal supplies the name.
void InitializeScaleWithDurationFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_ScaleWithDurationKeySC, "scaleWithDuration");
    atexit_atonexit(atexit_PipboyInventoryData_ScaleWithDurationKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ScaleWithDurationKeySC

// @f4 0x142a8f4d0  game/interface/PipboyInventoryData.cpp:108
namespace ns_init_PipboyInventoryData_ShowAsDescriptionKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_ShowAsDescriptionKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_ShowAsDescriptionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeShowAsDescriptionFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_ShowAsDescriptionKeySC, "showAsDescription");
    atexit_atonexit(atexit_PipboyInventoryData_ShowAsDescriptionKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ShowAsDescriptionKeySC

// @f4 0x142a8f500  game/interface/PipboyInventoryData.cpp:103
namespace ns_init_PipboyInventoryData_ShowAsPercentKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ShowAsPercentKeySC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryData_ShowAsPercentKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "showAsPercent" string and schedules its release.  src: STRING "showAsPercent"
int init_PipboyInventoryData_ShowAsPercentKeySC()
{
    BSFixedString_ctor_char(&PipboyInventoryData_ShowAsPercentKeySC, "showAsPercent");
    return atexit_atonexit(atexit_PipboyInventoryData_ShowAsPercentKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ShowAsPercentKeySC

// @f4 0x142a8f530  game/interface/PipboyInventoryData.cpp:114
namespace ns_init_PipboyInventoryData_SortModeKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_SortModeKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_SortModeKeySC();

// src: The initializer's string literal supplies the name.
void InitializeSortModeFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_SortModeKeySC, "sortMode");
    atexit_atonexit(atexit_PipboyInventoryData_SortModeKeySC);
}
}   // namespace ns_init_PipboyInventoryData_SortModeKeySC

// @f4 0x142a8f560  game/interface/PipboyInventoryData.cpp:102
namespace ns_init_PipboyInventoryData_SortedIDSKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_SortedIDSKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_SortedIDSKeySC();

// src: The initializer's string literal supplies the name.
void InitializeSortedIDSFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_SortedIDSKeySC, "sortedIDS");
    atexit_atonexit(atexit_PipboyInventoryData_SortedIDSKeySC);
}
}   // namespace ns_init_PipboyInventoryData_SortedIDSKeySC

// @f4 0x142a8f590  game/interface/PipboyInventoryData.cpp:72
namespace ns_init_PipboyInventoryData_StackIDKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_StackIDKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_StackIDKeySC();

// src: The initializer's string literal supplies the name.
void InitializeStackIDFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_StackIDKeySC, "StackID");
    atexit_atonexit(atexit_PipboyInventoryData_StackIDKeySC);
}
}   // namespace ns_init_PipboyInventoryData_StackIDKeySC

// @f4 0x142a8f5c0  game/interface/PipboyInventoryData.cpp:112
namespace ns_init_PipboyInventoryData_StimpakIDIsValidKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_StimpakIDIsValidKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_StimpakIDIsValidKeySC();

// src: The initializer's string literal supplies the name.
void InitializeStimpakObjectIDIsValidFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_StimpakIDIsValidKeySC, "stimpakObjectIDIsValid");
    atexit_atonexit(atexit_PipboyInventoryData_StimpakIDIsValidKeySC);
}
}   // namespace ns_init_PipboyInventoryData_StimpakIDIsValidKeySC

// @f4 0x142a8f5f0  game/interface/PipboyInventoryData.cpp:110
class BSFixedString;

extern BSFixedString PipboyInventoryData_StimpakIDKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_StimpakIDKeySC();

// src: The initializer's string literal supplies the name.
void InitializeStimpakObjectIDFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_StimpakIDKeySC, "stimpakObjectID");
    atexit_atonexit(atexit_PipboyInventoryData_StimpakIDKeySC);
}

// @f4 0x142a8f620  game/interface/PipboyInventoryData.cpp:68
namespace ns_init_PipboyInventoryData_TaggedForSearchKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_TaggedForSearchKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_TaggedForSearchKeySC();

// src: The initializer's string literal supplies the name.
void InitializeTaggedForSearchFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_TaggedForSearchKeySC, "taggedForSearch");
    atexit_atonexit(atexit_PipboyInventoryData_TaggedForSearchKeySC);
}
}   // namespace ns_init_PipboyInventoryData_TaggedForSearchKeySC

// @f4 0x142a8f650  game/interface/PipboyInventoryData.cpp:63
namespace ns_init_PipboyInventoryData_TextKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_TextKeySC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryData_TextKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "text" string and schedules its release.  src: STRING "text"
int init_PipboyInventoryData_TextKeySC()
{
    BSFixedString_ctor_char(&PipboyInventoryData_TextKeySC, "text");
    return atexit_atonexit(atexit_PipboyInventoryData_TextKeySC);
}
}   // namespace ns_init_PipboyInventoryData_TextKeySC

// @f4 0x142a8f680  game/interface/PipboyInventoryData.cpp:98
namespace ns_init_PipboyInventoryData_UnderwearTypeKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_UnderwearTypeKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_UnderwearTypeKeySC();

// src: The initializer's string literal supplies the name.
void InitializeUnderwearTypeFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_UnderwearTypeKeySC, "UnderwearType");
    atexit_atonexit(atexit_PipboyInventoryData_UnderwearTypeKeySC);
}
}   // namespace ns_init_PipboyInventoryData_UnderwearTypeKeySC

// @f4 0x142a8f6b0  game/interface/PipboyInventoryData.cpp:77
namespace ns_init_PipboyInventoryData_ValueKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_ValueKeySC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryData_ValueKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "value" string and schedules its release.  src: STRING "value"
int init_PipboyInventoryData_ValueKeySC()
{
    BSFixedString_ctor_char(&PipboyInventoryData_ValueKeySC, "value");
    return atexit_atonexit(atexit_PipboyInventoryData_ValueKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ValueKeySC

// @f4 0x142a8f6e0  game/interface/PipboyInventoryData.cpp:101
namespace ns_init_PipboyInventoryData_ValueTypeKeySC {
class BSFixedString;

extern BSFixedString PipboyInventoryData_ValueTypeKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyInventoryData_ValueTypeKeySC();

// src: The initializer's string literal supplies the name.
void InitializeValueTypeFixedString()
{
    BSFixedString_ctor_char(&PipboyInventoryData_ValueTypeKeySC, "ValueType");
    atexit_atonexit(atexit_PipboyInventoryData_ValueTypeKeySC);
}
}   // namespace ns_init_PipboyInventoryData_ValueTypeKeySC

// @f4 0x142a8f710  game/interface/PipboyInventoryData.cpp:109
namespace ns_init_PipboyInventoryData_VersionKeySC {
struct BSFixedString;
extern BSFixedString PipboyInventoryData_VersionKeySC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_PipboyInventoryData_VersionKeySC();
int atexit_atonexit(void (*function)());

// Builds the global "version" string and schedules its release.  src: STRING "version"
int init_PipboyInventoryData_VersionKeySC()
{
    BSFixedString_ctor_char(&PipboyInventoryData_VersionKeySC, "version");
    return atexit_atonexit(atexit_PipboyInventoryData_VersionKeySC);
}
}   // namespace ns_init_PipboyInventoryData_VersionKeySC

// @f4 0x142a8f740  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PipboyInventoryData {
extern float DEG_1_PipboyInventoryData;
extern float DEG_15_PipboyInventoryData;

// Derives one global setting from another at startup.
void init_DEG_15_PipboyInventoryData()
{
    DEG_15_PipboyInventoryData = DEG_1_PipboyInventoryData * 15.0f;
}
}   // namespace ns_init_DEG_15_PipboyInventoryData

// @f4 0x142a8f760  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PipboyInventoryData {
extern float DEG_TO_RAD_PipboyInventoryData;
extern float DEG_1_PipboyInventoryData;

void init_DEG_1_PipboyInventoryData()
{
    DEG_1_PipboyInventoryData = DEG_TO_RAD_PipboyInventoryData;
}
}   // namespace ns_init_DEG_1_PipboyInventoryData

// @f4 0x142a8f780  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboyInventoryData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyInventoryData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyInventoryData, 0);
}

// @f4 0x142a8f790  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyInventoryData {
extern float fHk2BSScaleSC_PipboyInventoryData;
extern float fBS2HkScaleSC_PipboyInventoryData;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PipboyInventoryData()
{
    fBS2HkScaleSC_PipboyInventoryData = 1.0f / fHk2BSScaleSC_PipboyInventoryData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyInventoryData

// @f4 0x142a8fa50  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyInventoryData {
extern float DEG_15_PipboyInventoryData;
extern float fMaxAngleToConsiderForwardC_PipboyInventoryData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyInventoryData()
{
    fMaxAngleToConsiderForwardC_PipboyInventoryData = DEG_15_PipboyInventoryData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyInventoryData

// @f4 0x142a8fa70  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyInventoryData {
extern float DEG_1_PipboyInventoryData;
extern float fSmallAngleS_PipboyInventoryData;

void init_Movement_Constants_fSmallAngleS_PipboyInventoryData()
{
    fSmallAngleS_PipboyInventoryData = DEG_1_PipboyInventoryData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyInventoryData

// @f4 0x142a8fa90  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyInventoryData {
extern float DEG_1_PipboyInventoryData;
extern float fSmallAngleSpeedS_PipboyInventoryData;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyInventoryData()
{
    fSmallAngleSpeedS_PipboyInventoryData = DEG_1_PipboyInventoryData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyInventoryData

// @f4 0x142a8fb10  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyInventoryData {
extern float fBS2HkScaleSC_PipboyInventoryData;
extern float vBS2HkScaleSC_PipboyInventoryData;
extern float vBS2HkScaleSC_m128_f32_1_PipboyInventoryData;
extern float vBS2HkScaleSC_m128_f32_2_PipboyInventoryData;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PipboyInventoryData()
{
    vBS2HkScaleSC_PipboyInventoryData = fBS2HkScaleSC_PipboyInventoryData;
    vBS2HkScaleSC_m128_f32_1_PipboyInventoryData = fBS2HkScaleSC_PipboyInventoryData;
    vBS2HkScaleSC_m128_f32_2_PipboyInventoryData = fBS2HkScaleSC_PipboyInventoryData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyInventoryData

// @f4 0x142a8fb40  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyInventoryData {
extern float fHk2BSScaleSC_PipboyInventoryData;
extern float vHk2BSScaleSC_PipboyInventoryData;
extern float vHk2BSScaleSC_m128_f32_1_PipboyInventoryData;
extern float vHk2BSScaleSC_m128_f32_2_PipboyInventoryData;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PipboyInventoryData()
{
    vHk2BSScaleSC_PipboyInventoryData = fHk2BSScaleSC_PipboyInventoryData;
    vHk2BSScaleSC_m128_f32_1_PipboyInventoryData = fHk2BSScaleSC_PipboyInventoryData;
    vHk2BSScaleSC_m128_f32_2_PipboyInventoryData = fHk2BSScaleSC_PipboyInventoryData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyInventoryData

// @f4 0x142bd2560
namespace ns_atexit_PipboyInventoryData_CanFavoriteKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_CanFavoriteKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_CanFavoriteKeySC() { BSFixedString_dtor(&PipboyInventoryData_CanFavoriteKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_CanFavoriteKeySC

// @f4 0x142bd2570
namespace ns_atexit_PipboyInventoryData_ComponentFormIDKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ComponentFormIDKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_ComponentFormIDKeySC() { BSFixedString_dtor(&PipboyInventoryData_ComponentFormIDKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_ComponentFormIDKeySC

// @f4 0x142bd2580
namespace ns_atexit_PipboyInventoryData_ComponentOwnersKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ComponentOwnersKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_ComponentOwnersKeySC() { BSFixedString_dtor(&PipboyInventoryData_ComponentOwnersKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_ComponentOwnersKeySC

// @f4 0x142bd2590
namespace ns_atexit_PipboyInventoryData_ComponentsKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ComponentsKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_ComponentsKeySC() { BSFixedString_dtor(&PipboyInventoryData_ComponentsKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_ComponentsKeySC

// @f4 0x142bd25a0
namespace ns_atexit_PipboyInventoryData_CountKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_CountKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_CountKeySC() { BSFixedString_dtor(&PipboyInventoryData_CountKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_CountKeySC

// @f4 0x142bd25b0
namespace ns_atexit_PipboyInventoryData_DamageTypeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_DamageTypeKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_DamageTypeKeySC() { BSFixedString_dtor(&PipboyInventoryData_DamageTypeKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_DamageTypeKeySC

// @f4 0x142bd25c0
namespace ns_atexit_PipboyInventoryData_DiffRatingKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_DiffRatingKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_DiffRatingKeySC() { BSFixedString_dtor(&PipboyInventoryData_DiffRatingKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_DiffRatingKeySC

// @f4 0x142bd25d0
namespace ns_atexit_PipboyInventoryData_DifferenceKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_DifferenceKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_DifferenceKeySC() { BSFixedString_dtor(&PipboyInventoryData_DifferenceKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_DifferenceKeySC

// @f4 0x142bd25e0
namespace ns_atexit_PipboyInventoryData_DurationKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_DurationKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_DurationKeySC() { BSFixedString_dtor(&PipboyInventoryData_DurationKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_DurationKeySC

// @f4 0x142bd25f0
namespace ns_atexit_PipboyInventoryData_EquipStateKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_EquipStateKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_EquipStateKeySC() { BSFixedString_dtor(&PipboyInventoryData_EquipStateKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_EquipStateKeySC

// @f4 0x142bd2600
namespace ns_atexit_PipboyInventoryData_FavoriteIconTypeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_FavoriteIconTypeKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_FavoriteIconTypeKeySC() { BSFixedString_dtor(&PipboyInventoryData_FavoriteIconTypeKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_FavoriteIconTypeKeySC

// @f4 0x142bd2610
namespace ns_atexit_PipboyInventoryData_FavoriteKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_FavoriteKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_FavoriteKeySC() { BSFixedString_dtor(&PipboyInventoryData_FavoriteKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_FavoriteKeySC

// @f4 0x142bd2620
namespace ns_atexit_PipboyInventoryData_FilterFlagKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_FilterFlagKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_FilterFlagKeySC() { BSFixedString_dtor(&PipboyInventoryData_FilterFlagKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_FilterFlagKeySC

// @f4 0x142bd2630
namespace ns_atexit_PipboyInventoryData_FormIDKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_FormIDKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_FormIDKeySC() { BSFixedString_dtor(&PipboyInventoryData_FormIDKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_FormIDKeySC

// @f4 0x142bd2640
namespace ns_atexit_PipboyInventoryData_HPGainKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_HPGainKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_HPGainKeySC() { BSFixedString_dtor(&PipboyInventoryData_HPGainKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_HPGainKeySC

// @f4 0x142bd2650
// One slot of the global table: an object pointer and its reserved companion word.
struct CountedTableEntry {
    void* object;
    uint64_t reserved08;
};

// A table object: vtable pointer, then an atomic reference count. Releasing the
// last reference in a block invokes the virtual cleanup hook (slot 1).
struct CountedTableObject {
    virtual void retain();
    virtual void release();
    volatile long refCount;
};

// Marks the end of the backwards-walked table.  src: table address in the executable
extern CountedTableEntry BSTSingletonSDMBase_pinstanceS_Pathing;

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyInventoryData()
{
    int index = 0x1fffff;
    CountedTableEntry* entry = &BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; index >= 0; --index) {
        CountedTableEntry* current = entry - 1;
        void* object = current->object;
        entry = current;
        if (object != nullptr) {
            CountedTableObject* counted = static_cast<CountedTableObject*>(object);
            long remaining = _InterlockedDecrement(&counted->refCount);
            if ((remaining & 0x3ff) == 0) {
                counted->release();
            }
        }
    }
}

// @f4 0x142bd26b0
namespace ns_atexit_PipboyInventoryData_HandleIDKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_HandleIDKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_HandleIDKeySC() { BSFixedString_dtor(&PipboyInventoryData_HandleIDKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_HandleIDKeySC

// @f4 0x142bd26c0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_HolotapeKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_HolotapeKeySC() { BSFixedString_dtor(&PipboyInventoryData_HolotapeKeySC); }

// @f4 0x142bd26d0
namespace ns_atexit_PipboyInventoryData_InventoryComponentsKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_InventoryComponentsKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_InventoryComponentsKeySC() { BSFixedString_dtor(&PipboyInventoryData_InventoryComponentsKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_InventoryComponentsKeySC

// @f4 0x142bd26e0
namespace ns_atexit_PipboyInventoryData_IsLegendaryKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_IsLegendaryKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_IsLegendaryKeySC() { BSFixedString_dtor(&PipboyInventoryData_IsLegendaryKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_IsLegendaryKeySC

// @f4 0x142bd26f0
namespace ns_atexit_PipboyInventoryData_IsPowerArmorItemKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_IsPowerArmorItemKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_IsPowerArmorItemKeySC() { BSFixedString_dtor(&PipboyInventoryData_IsPowerArmorItemKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_IsPowerArmorItemKeySC

// @f4 0x142bd2700
namespace ns_atexit_PipboyInventoryData_ItemCardAccuracyKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardAccuracyKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryData_ItemCardAccuracyKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardAccuracyKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_ItemCardAccuracyKeySC

// @f4 0x142bd2710
namespace ns_atexit_PipboyInventoryData_ItemCardAttackSpeedKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardAttackSpeedKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryData_ItemCardAttackSpeedKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardAttackSpeedKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_ItemCardAttackSpeedKeySC

// @f4 0x142bd2720
namespace ns_atexit_PipboyInventoryData_ItemCardChargeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardChargeKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryData_ItemCardChargeKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardChargeKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_ItemCardChargeKeySC

// @f4 0x142bd2730
namespace ns_atexit_PipboyInventoryData_ItemCardDamageKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardDamageKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryData_ItemCardDamageKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardDamageKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_ItemCardDamageKeySC

// @f4 0x142bd2740
namespace ns_atexit_PipboyInventoryData_ItemCardDefenseRatingKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardDefenseRatingKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryData_ItemCardDefenseRatingKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardDefenseRatingKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_ItemCardDefenseRatingKeySC

// @f4 0x142bd2750
namespace ns_atexit_PipboyInventoryData_ItemCardHPKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardHPKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryData_ItemCardHPKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardHPKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_ItemCardHPKeySC

// @f4 0x142bd2760
namespace ns_atexit_PipboyInventoryData_ItemCardHealthKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardHealthKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryData_ItemCardHealthKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardHealthKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_ItemCardHealthKeySC

// @f4 0x142bd2770
namespace ns_atexit_PipboyInventoryData_ItemCardInfoKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardInfoKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_ItemCardInfoKeySC() { BSFixedString_dtor(&PipboyInventoryData_ItemCardInfoKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_ItemCardInfoKeySC

// @f4 0x142bd2780
namespace ns_atexit_PipboyInventoryData_ItemCardRangeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardRangeKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryData_ItemCardRangeKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardRangeKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_ItemCardRangeKeySC

// @f4 0x142bd2790
namespace ns_atexit_PipboyInventoryData_ItemCardRatioFormatSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardRatioFormatSC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryData_ItemCardRatioFormatSC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardRatioFormatSC); }
}   // namespace ns_atexit_PipboyInventoryData_ItemCardRatioFormatSC

// @f4 0x142bd27a0
namespace ns_atexit_PipboyInventoryData_ItemCardRoFKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardRoFKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryData_ItemCardRoFKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardRoFKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_ItemCardRoFKeySC

// @f4 0x142bd27b0
namespace ns_atexit_PipboyInventoryData_ItemCardValueKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardValueKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryData_ItemCardValueKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardValueKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_ItemCardValueKeySC

// @f4 0x142bd27c0
namespace ns_atexit_PipboyInventoryData_ItemCardWeightKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ItemCardWeightKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyInventoryData_ItemCardWeightKeySC() { BSFixedStringCS_dtor(&PipboyInventoryData_ItemCardWeightKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_ItemCardWeightKeySC

// @f4 0x142bd2810
namespace ns_atexit_PipboyInventoryData_PaperdollKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_PaperdollKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_PaperdollKeySC() { BSFixedString_dtor(&PipboyInventoryData_PaperdollKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_PaperdollKeySC

// @f4 0x142bd2820
namespace ns_atexit_PipboyInventoryData_PrecisionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_PrecisionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_PrecisionKeySC() { BSFixedString_dtor(&PipboyInventoryData_PrecisionKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_PrecisionKeySC

// @f4 0x142bd2830
namespace ns_atexit_PipboyInventoryData_RadawayIDIsValidKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_RadawayIDIsValidKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_RadawayIDIsValidKeySC() { BSFixedString_dtor(&PipboyInventoryData_RadawayIDIsValidKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_RadawayIDIsValidKeySC

// @f4 0x142bd2840
namespace ns_atexit_PipboyInventoryData_RadawayIDKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_RadawayIDKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_RadawayIDKeySC() { BSFixedString_dtor(&PipboyInventoryData_RadawayIDKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_RadawayIDKeySC

// @f4 0x142bd2850
namespace ns_atexit_PipboyInventoryData_ScaleWithDurationKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ScaleWithDurationKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_ScaleWithDurationKeySC() { BSFixedString_dtor(&PipboyInventoryData_ScaleWithDurationKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_ScaleWithDurationKeySC

// @f4 0x142bd2860
namespace ns_atexit_PipboyInventoryData_ShowAsDescriptionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ShowAsDescriptionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_ShowAsDescriptionKeySC() { BSFixedString_dtor(&PipboyInventoryData_ShowAsDescriptionKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_ShowAsDescriptionKeySC

// @f4 0x142bd2870
namespace ns_atexit_PipboyInventoryData_ShowAsPercentKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ShowAsPercentKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_ShowAsPercentKeySC() { BSFixedString_dtor(&PipboyInventoryData_ShowAsPercentKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_ShowAsPercentKeySC

// @f4 0x142bd2880
namespace ns_atexit_PipboyInventoryData_SortModeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_SortModeKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_SortModeKeySC() { BSFixedString_dtor(&PipboyInventoryData_SortModeKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_SortModeKeySC

// @f4 0x142bd2890
namespace ns_atexit_PipboyInventoryData_SortedIDSKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_SortedIDSKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_SortedIDSKeySC() { BSFixedString_dtor(&PipboyInventoryData_SortedIDSKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_SortedIDSKeySC

// @f4 0x142bd28a0
namespace ns_atexit_PipboyInventoryData_StackIDKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_StackIDKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_StackIDKeySC() { BSFixedString_dtor(&PipboyInventoryData_StackIDKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_StackIDKeySC

// @f4 0x142bd28b0
namespace ns_atexit_PipboyInventoryData_StimpakIDIsValidKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_StimpakIDIsValidKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_StimpakIDIsValidKeySC() { BSFixedString_dtor(&PipboyInventoryData_StimpakIDIsValidKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_StimpakIDIsValidKeySC

// @f4 0x142bd28c0
namespace ns_atexit_PipboyInventoryData_StimpakIDKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_StimpakIDKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_StimpakIDKeySC() { BSFixedString_dtor(&PipboyInventoryData_StimpakIDKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_StimpakIDKeySC

// @f4 0x142bd28d0
namespace ns_atexit_PipboyInventoryData_TaggedForSearchKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_TaggedForSearchKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_TaggedForSearchKeySC() { BSFixedString_dtor(&PipboyInventoryData_TaggedForSearchKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_TaggedForSearchKeySC

// @f4 0x142bd28e0
namespace ns_atexit_PipboyInventoryData_TextKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_TextKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_TextKeySC() { BSFixedString_dtor(&PipboyInventoryData_TextKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_TextKeySC

// @f4 0x142bd28f0
namespace ns_atexit_PipboyInventoryData_UnderwearTypeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_UnderwearTypeKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_UnderwearTypeKeySC() { BSFixedString_dtor(&PipboyInventoryData_UnderwearTypeKeySC); }
}   // namespace ns_atexit_PipboyInventoryData_UnderwearTypeKeySC
