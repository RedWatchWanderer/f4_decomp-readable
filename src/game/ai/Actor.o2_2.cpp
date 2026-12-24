// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <atomic>
#include "Actor.h"
#include "BSFixedString.h"
#include <new>
#include <emmintrin.h>
#include <type_traits>
#include <stdint.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include <string.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"

// @f4 0x140dd2a30
namespace ns_BGSInventoryList_ForEach_lambda_3d1c463c {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_3d1c463c(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3d1c463c(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3d1c463c on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_3d1c463c(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3d1c463c(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_3d1c463c

// @f4 0x140dd2a80
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_41326815 {
struct Element
{
    uint8_t unknown000[0x28];
};

class Visitor
{
public:
    uint32_t lambda_41326815_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_41326815(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_41326815(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->lambda_41326815_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_41326815

// @f4 0x140dd2b00
namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_ForEach_lambda_419dc0a2 {
// A 40-byte array entry; its fields are not known yet.
struct Entry_140dd2b00 {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner_140dd2b00 {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int lambda_419dc0a2_operator_call(void* context, Entry_140dd2b00* entry);

int BSTArray_EquippedWeapon_BSScrapArrayAllocator_ForEach_lambda_419dc0a2(Owner_140dd2b00* owner, void* context) {
    Entry_140dd2b00* last = 0;
    Entry_140dd2b00* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry_140dd2b00*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry_140dd2b00*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = lambda_419dc0a2_operator_call(context, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_ForEach_lambda_419dc0a2

// @f4 0x140dd2b80
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_4512e3f0 {
// BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_4512e3f0: hands each item of an array whose object has the filter's type to lambda_8d7d4a04_operator_call with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t lambda_8d7d4a04_operator_call(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? lambda_8d7d4a04_operator_call(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_4512e3f0(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_4512e3f0(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_4512e3f0

// @f4 0x140dd2d50
namespace ns_BGSInventoryList_ForEach_lambda_47a53347 {
// Only the addresses of these types matter here.  src: PDB 1.10.155
struct BGSInventoryItem;
struct InventoryForEachFunctor;

// The lock that guards the inventory's read path.  src: PDB 1.10.155
struct BSReadWriteLock {
    uint32_t readerCount;
    uint32_t writerLock;
};

// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> layout.  src: PDB 1.10.155
struct InventoryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PDB 1.10.155  BGSInventoryList
struct BGSInventoryList {
    char pad0[0x58];
    InventoryArray DataA;
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;
};

// Callees.  src: PDB 1.10.155
extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);                                         // BSReadWriteLock::LockForRead
extern void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_47a53347(InventoryArray* array, const InventoryForEachFunctor* functor); // BSTArray<...>::ForEach
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);                                         // BSReadWriteLock::UnlockRead

// Takes the lock for reading and keeps its address for the matching unlock.
struct ReadLockScope {
    BSReadWriteLock* lock;
    ReadLockScope(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(l); }
};

// BGSInventoryList::ForEach<lambda_47a53347c5ef0374903a448eff2a5f04>  src: PDB 1.10.155
void BGSInventoryList_ForEach_lambda_47a53347(BGSInventoryList* self, const InventoryForEachFunctor* arFunctor)
{
    ReadLockScope guard(&self->RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_47a53347(&self->DataA, arFunctor);
    if (guard.lock != nullptr)
        BSReadWriteLock_UnlockRead(guard.lock);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_47a53347

// @f4 0x140dd2e00
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_518907a6 {
struct TaggedObject;

// Descriptor of a tracked item; only its category is read here.
struct ItemDescriptor
{
    uint8_t pad00[0x1A];
    uint8_t category;  // 0x1A
};

// One tracked item: its descriptor and the object that handles it.
struct TrackedItem
{
    ItemDescriptor* descriptor;  // 0x00
    uint64_t pad08[3];
    TaggedObject* handler;       // 0x20
};

// Category to match, passed by address.
struct CategoryFilter
{
    const uint8_t* category;
};

void EquippedWeaponData_ReleaseSounds(TaggedObject* handler, bool flag);

// BSTArray<TrackedItem>.
struct TrackedItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TrackedItem* begin() const { return size == 0 ? 0 : static_cast<TrackedItem*>(data); }
    TrackedItem* end() const { return size == 0 ? 0 : static_cast<TrackedItem*>(data) + size; }

    int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_518907a6(const CategoryFilter& filter);
};

// Flags the handler of every item in the filter's category.
int TrackedItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_518907a6(const CategoryFilter& filter)
{
    TrackedItem* it = begin();
    TrackedItem* last = end();
    for (; it != last; ++it)
    {
        if (it->descriptor->category == *filter.category)
            EquippedWeaponData_ReleaseSounds(it->handler, true);
    }
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_518907a6

// @f4 0x140dd2e80
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_5231fff4 {
struct NiAVObject;  // src: PDB 1.10.155
class Actor;        // src: PDB 1.10.155

// A form's type byte.  src: F4SE (GameForms.h, formType at 0x1A)
struct TESForm {
    char pad00[0x1A];
    unsigned char formType;  // +0x1A
};

// The equip slot an item sits in.  src: PDB 1.10.155
struct BGSEquipIndex {
    unsigned int uiIndex;
};

// A form together with its instance data.  src: PDB 1.10.155
struct BGSObjectInstance {
    TESForm* pObject;      // +0x00
    void* spInstanceData;  // +0x08
};

// One entry of an actor's equipped-item array.  src: PDB 1.10.155
struct EquippedItem {
    BGSObjectInstance Item;     // +0x00
    const void* pEquipSlot;     // +0x10
    BGSEquipIndex EquipIndex;   // +0x18
    void* spData;               // +0x20
};

// Actor::PrecacheData::<lambda_95afeccb95e6927aee22534f2e0c0409>: the actor
// the outer closure belongs to.  src: PDB 1.10.155
struct PrecacheDataLambda {
    Actor* __this;  // +0x00
};

// AIProcess::ForEachEquippedWeapon::<lambda_0024e56185ad56e07e4691319f626faa>.
// src: PDB 1.10.155
struct EquippedWeaponLambda {
    const PrecacheDataLambda* arFunctor;  // +0x00
};

// AIProcess::ForEachEquippedItem::<lambda_5231fff4b4213e04bc5842fbce3874bf>.
// src: PDB 1.10.155
struct EquippedItemLambda {
    unsigned char* aeFormType;                // +0x00
    const EquippedWeaponLambda* arFunctor;    // +0x08
};

// BSTArray<EquippedItem,BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct EquippedItemArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10

    EquippedItem* data() const { return static_cast<EquippedItem*>(allocator.data); }

    EquippedItem* begin() const
    {
        if (base.size == 0)
            return nullptr;
        return data();
    }

    EquippedItem* end() const
    {
        EquippedItem* pItem = nullptr;
        if (base.size != 0)
            pItem = data() + base.size;
        return pItem;
    }
};

extern NiAVObject* Actor_GetFireNode(Actor* pActor, BGSEquipIndex slot);  // Actor::GetFireNode

// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_5231fff4b4213e04bc5842fbce3874bf> >  src: PC_PDB_2019 0x140dd2e80
int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_5231fff4(const EquippedItemArray* pArray, const EquippedItemLambda* pFunctor)
{
    for (EquippedItem* pItem = pArray->begin(), *pItemEnd = pArray->end(); pItem != pItemEnd; ++pItem)
    {
        if (pItem->Item.pObject->formType == *pFunctor->aeFormType)
            Actor_GetFireNode(pFunctor->arFunctor->arFunctor->__this, pItem->EquipIndex);
    }
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_5231fff4

// @f4 0x140dd2f00
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_56ca07aa {
class Entry;

extern "C" void MagicItem_Preload(Entry* entry);

class EntryArray
{
public:
    uint32_t BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_56ca07aa();

    Entry** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t EntryArray::BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_56ca07aa()
{
    Entry** current = count == 0 ? 0 : entries;
    Entry** end = count == 0 ? 0 : entries + count;
    for (; current != end; ++current)
    {
        Entry* entry = *current;
        if (entry != 0)
            MagicItem_Preload(entry);
    }
    return 1;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_56ca07aa

// @f4 0x140dd2f50
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_982407ef {
struct Item
{
    void* a;
    void* b;
};

bool BGSInventoryItem_IsEquipped_u_int(Item* item, void* arg);
int GetClothingValueVisitor_operator_call(void* visitor, Item* item);

struct ItemList
{
    Item* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Item* begin() { return size == 0 ? 0 : data; }
    Item* end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_982407ef(ItemList* list, void** visitor)
{
    Item* it = list->begin();
    Item* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (BGSInventoryItem_IsEquipped_u_int(it, 0))
        {
            result = GetClothingValueVisitor_operator_call(*visitor, it);
            if (result != 1)
                break;
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_982407ef

// @f4 0x140dd2fe0
namespace ns_BGSInventoryList_ForEach_lambda_982407ef {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_982407ef(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_982407ef(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_982407ef on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_982407ef(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_982407ef(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_982407ef

// @f4 0x140dd3030
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6952106a {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual void s145();
    virtual void s146();
    virtual void s147();
    virtual void s148();
    virtual void s149();
    virtual void s150();
    virtual void s151();
    virtual void s152();
    virtual void s153();
    virtual void s154();
    virtual void s155();
    virtual void s156();
    virtual void s157();
    virtual void s158();
    virtual void s159();
    virtual void s160();
    virtual void s161();
    virtual __int64 s162(int, __int64);
};

__declspec(noalias) void Actor_AdjustArrowsInQuiver(__int64, __int64, int, int);

struct BA_167e { struct E { char b[40]; }; E* data; __int64 pad; unsigned int size; E* begin() { return size == 0 ? 0 : data; } E* end() { return size == 0 ? 0 : data + size; } }; int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6952106a(__int64 a0, __int64 a1)
{
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    struct { __int64 rz_v; } v1010;


    __int64 v1013;
    __int64 v1014;
    unsigned int v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    __int64 v1020;
    __int64 v1021;
    unsigned int v1022;
    unsigned int v1023;
    __int64 v1024;
    __int64 v1025;
    struct { unsigned int rz_v; } v1026;
    __int64 v1027;
    __int64 v1032;
    __int64 v1041;

    __int64 v1043;
    unsigned int v1044;
    unsigned int v1062;


    v1006 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 16));
    ;
    v1008 = (__int64)((__int64)(a1));
    v1009 = (__int64)((__int64)(a0));
    ;
    v1010.rz_v = (__int64)(((BA_167e*)((__int64)(a0)))->begin()); v1007 = (__int64)(((BA_167e*)((__int64)(a0)))->end());
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    if (v1010.rz_v != v1007) {
        do {
            v1013 = (__int64)(*(__int64*)((char*)(v1008)));
            v1014 = (__int64)(*(__int64*)((char*)(v1010.rz_v)));
            v1015 = (unsigned int)(*(unsigned char*)((char*)(v1013)));
            if ((unsigned char)*(unsigned char*)((char*)(v1014) + 26) == (unsigned char)(v1015)) {
                v1016 = (__int64)(*(__int64*)((char*)(v1008) + 8));
                v1017 = (__int64)(*(__int64*)((char*)(v1010.rz_v) + 32));
                v1018 = (__int64)(*(__int64*)((char*)(v1016)));
                v1019 = (__int64)(*(__int64*)((char*)(v1018)));
                v1020 = (__int64)(*(__int64*)((char*)(v1019)));
                if ((__int64)*(__int64*)((char*)(v1017) + 16) == v1020) {
                    v1021 = (__int64)(*(__int64*)((char*)(v1018) + 8));
                    v1022 = (unsigned int)(*(int*)((char*)(v1021)));
                    v1023 = (unsigned int)(((unsigned int)*(int*)((char*)(v1017) + 24) < v1022) ? (unsigned int)*(int*)((char*)(v1017) + 24) : v1022);
                    *(int*)((char*)(v1017) + 24) = (int)(v1023);
                    v1024 = (__int64)(*(__int64*)((char*)(v1018) + 8));
                    *(int*)((char*)(v1024)) -= (int)(v1023);
                    v1025 = (__int64)(*(__int64*)((char*)(v1018) + 16));
                    v1026.rz_v = (unsigned int)(*(int*)((char*)(v1010.rz_v) + 24));
                    v1027 = (__int64)(*(__int64*)((char*)(v1025)));
                    v1032 = (__int64)((vc0*)(v1025))->s162((int)((int)(v1023)), (__int64)(v1017));
                    v1041 = (__int64)(*(__int64*)((char*)(v1018) + 16));

                    v1043 = (__int64)(v1032);
                    v1044 = (unsigned int)(v1026.rz_v);
                    Actor_AdjustArrowsInQuiver((__int64)(v1041), (__int64)(v1043), (int)((int)(v1044)), (int)((int)(((unsigned int)((unsigned int)0)))));
                }
            }
            v1010.rz_v = (__int64)(v1010.rz_v + (__int64)40);
        } while (v1010.rz_v != v1007);
    }
    v1062 = (unsigned int)((int)1);
    return (int)((int)(v1062));
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6952106a

// @f4 0x140dd3100
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7207c04f {
// src: PC_PDB_2019 0x140dd3100

namespace BSContainer {
    enum ForEachResult { STOP = 0, CONTINUE = 1 };
}

class TESObjectWEAP {
public:
    char pad[0x1a];
    unsigned char type;
};

class BGSEquipIndex {
public:
    unsigned int index;
};

class EquippedWeaponData {};

class EquippedItem {
public:
    TESObjectWEAP* object;
    char pad[0x10];
    BGSEquipIndex equipIndex;
    char pad2[4];
    EquippedWeaponData* weaponData;
};

struct Holder {
    Actor* actor;
    void** process;
};

struct MatchHolder {
    unsigned char const* type;
    Holder** holder;
};

struct NotifyArgs {
    unsigned int code;
    BGSEquipIndex index;
};

extern void* TaskQueueInterface_pInstance;
extern "C" void TaskQueueInterface_QueueReparentWeapon(void*, void*, void*, BGSEquipIndex, bool);
extern "C" void AIProcess_NotifyInventoryEvent(void*, void*);
extern "C" void EquippedWeaponData_ReleaseSounds(void*, uint8_t);

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return 0 == size ? nullptr : (T*)data; }
    T* end() const { return size == 0 ? nullptr : (T*)data + size; }
};

BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7207c04f(BSTArrayT<EquippedItem, BSTArrayHeapAllocator> const* self, MatchHolder const& functor)
{
    EquippedItem* it = self->begin();
    EquippedItem* last = self->end();
    for (; it != last; ++it) {
        if (it->object->type == *functor.type) {
            Holder* __restrict h = *functor.holder;
            TESObjectWEAP* __restrict weapon = it->object;
            if (weapon) {
                BGSEquipIndex eqi = it->equipIndex;
                TaskQueueInterface_QueueReparentWeapon(TaskQueueInterface_pInstance, h->actor, weapon, eqi, false);
            }

            void** pp = h->process;
            NotifyArgs args;
            args.code = 0x2;
            args.index = ((&it->equipIndex)[0]);
            AIProcess_NotifyInventoryEvent(*pp, &args);
            EquippedWeaponData_ReleaseSounds(it->weaponData, false);
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7207c04f

// @f4 0x140dd31d0
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_7ec0060f {
class Entry;

extern "C" void MagicItem_Preload(Entry* entry);

class EntryArray
{
public:
    uint32_t BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_7ec0060f();

    Entry** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t EntryArray::BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_7ec0060f()
{
    Entry** current = count == 0 ? 0 : entries;
    Entry** end = count == 0 ? 0 : entries + count;
    for (; current != end; ++current)
    {
        Entry* entry = *current;
        if (entry != 0)
            MagicItem_Preload(entry);
    }
    return 1;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_7ec0060f

// @f4 0x140dd3220
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_800ab743 {
struct Info
{
    char pad00[0x1a];
    uint8_t kind;               // 0x1a
};

struct Entry
{
    Info* info;       // 0x00
    char pad08[0x18 - 8];
    uint32_t id;                // 0x18
    char pad1c[0x28 - 0x1c];
};

struct Target;
void Actor_RemoveTorch(Target* target, uint32_t id);

struct Context
{
    uint8_t* kind;              // 0x00
    Target** target;  // 0x08
};

struct List
{
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_800ab743(List* list, Context* ctx)
{
    Entry* it = list->begin();
    Entry* last = list->end();
    for (; it != last; ++it)
    {
        if (it->info->kind == *ctx->kind)
            Actor_RemoveTorch(*ctx->target, it->id);
    }
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_800ab743

// @f4 0x140dd32a0
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_83310ab6 {
namespace Movement { struct MaxSpeeds; }
class BGSMovementType
{
public:
    static BGSMovementType* GetMovementTypeFromID(const BSFixedString& arID);
    char pad[0x28];
    char speeds[1];     // 0x28
};
namespace MovementUtils { bool CanStrafe(const Movement::MaxSpeeds& arSpeeds); }

struct StrafeFunctor
{
    bool* pCanStrafe;

    int operator()(const BSFixedString& arID) const
    {
        BGSMovementType* t = BGSMovementType::GetMovementTypeFromID(arID);
        *pCanStrafe = t && MovementUtils::CanStrafe(*(const Movement::MaxSpeeds*)t->speeds);
        return *pCanStrafe == 0 ? 1 : 0;
    }
};

class ArrayOfStrings
{
public:
    int BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_83310ab6(const StrafeFunctor& functor) const;

    BSFixedString* data;    // 0x00
    uint32_t cap;           // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10
};

int ArrayOfStrings::BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_83310ab6(const StrafeFunctor& functor) const
{
    const BSFixedString* it = size == 0 ? 0 : data;
    const BSFixedString* end = size == 0 ? 0 : data + size;
    int result = 1;
    for (; it != end; ++it)
    {
        result = functor(*it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_83310ab6

// @f4 0x140dd3340
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_8f566b79 {
// BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_8f566b79: hands each item of an array whose object has the filter's type to lambda_a33f43eb_operator_call with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t lambda_a33f43eb_operator_call(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? lambda_a33f43eb_operator_call(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_8f566b79(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_8f566b79(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_8f566b79

// @f4 0x140dd34d0
namespace ns_ExtraInteraction_ForEach_lambda_8fcb0e5b {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void BSTArray_ForEach_lambda_8fcb0e5b(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction_ForEach_lambda_8fcb0e5b(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_8fcb0e5b(owner->part, argument);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_8fcb0e5b

// @f4 0x140dd3540
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_971a580d {
extern "C" void MagicItem_Unload(void* element, uint8_t flag);

class ObjectArray
{
public:
    uint32_t BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_971a580d();

    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ObjectArray::BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_971a580d()
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
    {
        void* item = *element;
        if (item)
            MagicItem_Unload(item, 1);
    }
    return 1;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_971a580d

// @f4 0x140dd3590
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_98ac00c4 {
// BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_98ac00c4: hands each item of an array whose object has the filter's type to lambda_f6f6bef4_operator_call with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t lambda_f6f6bef4_operator_call(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? lambda_f6f6bef4_operator_call(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_98ac00c4(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_98ac00c4(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_98ac00c4

// @f4 0x140dd36c0
namespace ns_ExtraInteraction_ForEach_lambda_9a100de1 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void BSTArray_ForEach_lambda_9a100de1(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction_ForEach_lambda_9a100de1(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_9a100de1(owner->part, argument);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_9a100de1

// @f4 0x140dd3730
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a1711b5a {
struct Target
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
};

struct Entry
{
    Target* target;   // 0x00
    char pad08[0x18];
    void* handler;              // 0x20
};

struct Functor
{
    const uint8_t* type;        // 0x00
    uint8_t*** value;           // 0x08
};

struct Array
{
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

void EquippedWeaponData_ReleaseSounds(void* handler, uint8_t value) throw();

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a1711b5a(Array* array, Functor* functor)
{
    Entry* it = array->begin();
    Entry* last = array->end();
    for (; it != last; ++it)
    {
        if (it->target->type == *functor->type)
            EquippedWeaponData_ReleaseSounds(it->handler, ***functor->value);
    }
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a1711b5a

// @f4 0x140dd37c0
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a8ca9de1 {
// Calls EquippedWeaponData_StopLoopingFireSounds on the object (+0x20) of every 0x28-byte entry whose form has the wanted form type; always
// continues. Reached only through a pointer table, so its real name is unknown.

struct TESForm
{
    char unk00[0x1a];
    uint8_t formType;   // 1a
};

struct Target;
void EquippedWeaponData_StopLoopingFireSounds(Target* target);

struct FormEntry
{
    TESForm* form;          // 00
    char unk08[0x20 - 0x08];
    Target* target;         // 20
};

struct FormEntryArray
{
    FormEntry* data;        // 00
    uint64_t capacity;      // 08
    uint32_t size;          // 10

    FormEntry* begin() { FormEntry* p = 0; if (size) p = data; return p; }
    FormEntry* end() { FormEntry* p = 0; if (size) p = data + size; return p; }
};

struct FormTypeFilter
{
    const uint8_t* formType;
};

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a8ca9de1(FormEntryArray& entries, const FormTypeFilter& filter)
{
    for (FormEntry* it = entries.begin(), *last = entries.end(); it != last; ++it) {
        if (it->form->formType == *filter.formType)
            EquippedWeaponData_StopLoopingFireSounds(it->target);
    }
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a8ca9de1

// @f4 0x140dd3840
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_aaae007d {
// A 40-byte array entry; its fields are not known yet.
struct Entry_140dd3840 {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner_140dd3840 {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int lambda_aaae007d_operator_call(void* context, Entry_140dd3840* entry);

int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_aaae007d(Owner_140dd3840* owner, void* context) {
    Entry_140dd3840* last = 0;
    Entry_140dd3840* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry_140dd3840*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry_140dd3840*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = lambda_aaae007d_operator_call(context, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_aaae007d

// @f4 0x140dd38c0
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ac3b6c98 {
struct Form
{
    const void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t revision;
    uint8_t type;
};

struct FormEntry
{
    Form* form;
    unsigned char entryState[0x20];
};

struct FormArray
{
    FormEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    FormEntry* Begin() const
    {
        FormEntry* first = 0;
        if (count)
            first = entries;
        return first;
    }

    FormEntry* End() const
    {
        FormEntry* end = 0;
        if (count)
            end = entries + count;
        return end;
    }
};

struct Visitor;
enum VisitResult
{
    Continue = 1
};

VisitResult lambda_8f1e6343_operator_call(Visitor* visitor, FormEntry* entry);

struct VisitContext
{
    const uint8_t* formType;
    Visitor* const* visitor;


};

VisitResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ac3b6c98(const FormArray* forms, const VisitContext& context)
{
    FormEntry* entry = forms->Begin();
    FormEntry* end = forms->End();
    if (entry != end)
    {
        VisitResult result;
        do
        {
            if (entry->form->type == *context.formType)
            {
                const VisitResult callbackResult = lambda_8f1e6343_operator_call(*context.visitor, entry);
                result = callbackResult;
                if (callbackResult != Continue)
                    return callbackResult;
            }
            else
            {
                result = Continue;
            }
            ++entry;
        } while (entry != end);
        return result;
    }
    return Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ac3b6c98

// @f4 0x140dd3960
namespace ns_BSTArray_ForEach_lambda_b23d0e6b {
// BSTArray_ForEach_lambda_b23d0e6b: visits every ref-counted entry of an array with a visitor,
// stopping at the first result other than 1 (continue).

struct RefCounted
{
	void* vtable;
	uint32_t refCount;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	NiPointer(const NiPointer& a_rhs) : object(a_rhs.object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	~NiPointer()
	{
		if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
			object = 0;
	}

	T* object;
};

struct EntryArray
{
	struct iterator
	{
		iterator(RefCounted** a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		RefCounted* operator*() const { return *ptr; }

		RefCounted** ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data); }
	iterator end() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data + size); }

	BSTArrayHeapAllocator allocator;
	uint32_t size;
};

uint32_t lambda_b23d0e6b_operator_call(void* visitor, NiPointer<RefCounted> entry);

uint32_t BSTArray_ForEach_lambda_b23d0e6b(EntryArray* entries, void* visitor)
{
	uint32_t result = 1;
	for (EntryArray::iterator it = entries->begin(), last = entries->end(); it != last; ++it) {
		result = [&it, visitor]() { return lambda_b23d0e6b_operator_call(visitor, NiPointer<RefCounted>(*it)); }();
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_b23d0e6b

// @f4 0x140dd3a00
namespace ns_ExtraInteraction_ForEach_lambda_b23d0e6b {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Part
{
    char data[0x10];
};

struct Owner
{
    char pad000[0x18];
    Part part;        // 0x18
};

extern BSSpinLock ExtraInteraction_Lock;

void BSTArray_ForEach_lambda_b23d0e6b(Part* part, void* argument) throw();

void ExtraInteraction_ForEach_lambda_b23d0e6b(Owner* self, void* argument)
{
    BSAutoLock guard(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_b23d0e6b(&self->part, argument);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_b23d0e6b

// @f4 0x140dd3a70
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ba68b3c5 {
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
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
};

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// An equip slot form.  src: RTTI
class BGSEquipSlot;

// An object with its instance data.  src: modding community (CommonLibF4, name); layout src: reasoned
struct BGSObjectInstance {
    TESForm* object;
    TBO_InstanceData* instanceData;
};

// The data an equipped item carries.  src: RTTI
class EquippedItemData {
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

// An item an actor has equipped.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x28 bytes)
struct EquippedItem {
    BGSObjectInstance item;
    BGSEquipSlot* equipSlot;                  // src: reasoned (+0x10)
    uint32_t equipIndex;                      // src: reasoned (+0x18)
    BSTSmartPointer<EquippedItemData> data;   // src: reasoned (+0x20)
};

// The data of an equipped weapon.  src: RTTI
class EquippedWeaponData : public EquippedItemData {
public:
    // EquippedWeaponData::ReleaseSounds  // src: modding community (Buffout 4 PDB)
    void EquippedWeaponData_ReleaseSounds(bool immediately);
};

// The array of an actor's equipped items.  src: modding community (Buffout 4 PDB, name)
class EquippedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    EquippedItem* begin() { return empty() ? 0 : static_cast<EquippedItem*>(data); }
    EquippedItem* end() { return empty() ? 0 : static_cast<EquippedItem*>(data) + size; }

    // BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<_lambda_ba68b3c5b2f4f46fec81c7cc02385626_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ba68b3c5(F& functor);
};

// _lambda_ba68b3c5b2f4f46fec81c7cc02385626_: releases the sounds of the equipped items of one form type (its type has
// no name in C++).
struct ReleaseSoundsBa68b3c5 {
    BSContainer::ForEachResult operator()(EquippedItem& item)
    {
        if (item.item.object->formType == formType) {
            static_cast<EquippedWeaponData*>(item.data.get())->EquippedWeaponData_ReleaseSounds(false);
        }
        return BSContainer::kContinue;
    }

    const uint8_t& formType;
};

// Calls the lambda on each equipped item until it says to stop.
template <>
BSContainer::ForEachResult EquippedItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ba68b3c5<ReleaseSoundsBa68b3c5>(ReleaseSoundsBa68b3c5& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (EquippedItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ba68b3c5

// @f4 0x140dd3af0
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c535e4f1 {
struct Element
{
    unsigned char unknown000[0x10];
};

struct ElementArray
{
    Element* begin;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void BGSInventoryItem_Unequip_UnequipObjectFunctor(Element* element, const void* source);

uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c535e4f1(const ElementArray* array, const void* const& source)
{
    uint32_t count = array->count;
    Element* last = 0;
    Element* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
        BGSInventoryItem_Unequip_UnequipObjectFunctor(element, source);
    return 1;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c535e4f1

// @f4 0x140dd3be0
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_db719a40 {
class Actor;

class TESForm {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

class TESObjectWEAP : public TESForm {};

class BGSEquipIndex {
public:
    unsigned int index;
};

class TaskQueueInterface {
public:
    void QueueReparentWeapon(Actor* apActor, const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abForce);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;

struct EquippedItem {
    TESForm* object;
    uint64_t instanceData;
    uint64_t equipSlot;
    BGSEquipIndex equipIndex;
    uint32_t pad1C;
    uint64_t data;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct ActorOwner {
    Actor* actor;
};

struct ReparentWeaponsFunctor {
    const uint8_t& formType;
    ActorOwner* const& owner;

    BSContainer::ForEachResult operator()(const EquippedItem& item) const {
        TESObjectWEAP* weapon = item.object->formType == formType ? static_cast<TESObjectWEAP*>(item.object) : 0;
        if (weapon) {
            TaskQueueInterface_pInstance->QueueReparentWeapon(owner->actor, weapon, item.equipIndex, false);
        }
        return BSContainer::kContinue;
    }
};

class EquippedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct const_iterator {
        const EquippedItem* ptr;
        const_iterator() : ptr(0) {}
        explicit const_iterator(const EquippedItem* p) : ptr(p) {}
        const EquippedItem& operator*() const { return *ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const const_iterator& other) const { return ptr != other.ptr; }
    };

    const EquippedItem* GetData() const { return static_cast<const EquippedItem*>(data); }

    BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_db719a40(const ReparentWeaponsFunctor& functor) const;
};

// src: PC_PDB_2019 0x140dd3be0
BSContainer::ForEachResult EquippedItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_db719a40(const ReparentWeaponsFunctor& functor) const {
    const EquippedItem* endIt = 0;
    const EquippedItem* it = 0;
    if (size) {
        it = GetData();
    }
    if (size) {
        endIt = GetData() + size;
    }
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; it != endIt && result == BSContainer::kContinue; ++it) {
        result = functor(*it);
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_db719a40

// @f4 0x140dd3c80
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dee7d91d {
namespace BSContainer{enum ForEachResult{Stop,Continue};}
class TBO_InstanceData;class EquippedItemData;class ActorValueInfo;class Actor;class BGSSoundDescriptorForm;
class TESForm{public:virtual ~TESForm();void* SourceFiles;unsigned int iFormFlags,iFormID;unsigned short sInGameFormFlags;unsigned char cFormType;};class TESBoundObject:public TESForm{};
template<class T>class NiPointer{public:T* pObject;};
class BGSEquipSlot;
template<class T>class BSTArrayConstIterator{const T* item;public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}};
template<class T,class A>class BSTArray:public A,public BSTArrayBase{public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}template<class F>BSContainer::ForEachResult ForEach(const F& functor)const{BSTArrayConstIterator<T> current=begin();const T* finish=end();BSContainer::ForEachResult result=BSContainer::Continue;for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}return result;}};
class BGSObjectInstance{public:TESBoundObject* object;TBO_InstanceData* data;};class BGSEquipIndex{public:unsigned int value;};
class EquippedItem{public:BGSObjectInstance Item;const BGSEquipSlot* pEquipSlot;BGSEquipIndex EquipIndex;NiPointer<EquippedItemData> spData;};
class TESObjectWEAP:public TESBoundObject{public:class InstanceData{public:unsigned char precedingInstanceData[48];BGSSoundDescriptorForm* pIdleSound;};BGSSoundDescriptorForm* GetIdleSound()const{return *reinterpret_cast<BGSSoundDescriptorForm*const*>(reinterpret_cast<const char*>(this)+456);}};
template<class T>class BGSObjectInstanceT:public BGSObjectInstance{};
class EquippedItemData{};
class EquippedWeaponData:public EquippedItemData{public:void PreloadWeapon(Actor*,const BGSObjectInstanceT<TESObjectWEAP>&);void SetupFireSounds(const Actor&,const BGSObjectInstanceT<TESObjectWEAP>&);};
namespace ActorSounds{void PlayWeaponIdleSound(const Actor&,BGSEquipIndex,const BGSSoundDescriptorForm&);}
struct WeaponSetupAction{Actor* actor;const bool& playIdle;
 void operator()(const EquippedItem& entry,BGSEquipIndex index)const{
 const BGSObjectInstance& item=entry.Item;
 const BGSObjectInstanceT<TESObjectWEAP>& instance=static_cast<const BGSObjectInstanceT<TESObjectWEAP>&>(item);
 static_cast<EquippedWeaponData*>(entry.spData.pObject)->PreloadWeapon(actor,instance);static_cast<EquippedWeaponData*>(entry.spData.pObject)->SetupFireSounds(*actor,instance);
 if(playIdle){const TESObjectWEAP::InstanceData* data=static_cast<const TESObjectWEAP::InstanceData*>(static_cast<const void*>(item.data));BGSSoundDescriptorForm* sound=data?data->pIdleSound:static_cast<const TESObjectWEAP*>(item.object)->GetIdleSound();if(sound)ActorSounds::PlayWeaponIdleSound(*actor,index,*sound);}
 }
};
struct WeaponSetupVisitor{const unsigned char& formType;WeaponSetupAction*const& setup;
 BSContainer::ForEachResult operator()(const EquippedItem& item)const{if(item.Item.object->cFormType==formType)(*setup)(item,item.EquipIndex);return BSContainer::Continue;}
};
// src: PC_PDB_2019 0x140dd3c80
// src: reasoned names for weapon preload and idle-sound captures
template<>template<>BSContainer::ForEachResult BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<WeaponSetupVisitor>(const WeaponSetupVisitor& functor)const{
 BSTArrayConstIterator<EquippedItem> current=begin();const EquippedItem* finish=end();BSContainer::ForEachResult result=BSContainer::Continue;for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dee7d91d

// @f4 0x140dd3d60
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_f00d9f8d {
// BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_f00d9f8d: hands each item of an array whose object has the filter's type to lambda_05b5fd17_operator_call with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t lambda_05b5fd17_operator_call(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? lambda_05b5fd17_operator_call(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_f00d9f8d(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_f00d9f8d(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_f00d9f8d

// @f4 0x140dd3e00
namespace ns_BSTArray_ForEach_lambda_f0df1c2c {
class FilteredElement;
class FilterVisitor;

bool Projectile_Manager_IsProjectileCellAttached(FilteredElement** element);                         // whether the element takes part
uint32_t lambda_efdc1428_operator_call(FilterVisitor* visitor, FilteredElement** element);  // visits it; returns 1 to go on

// A BSTArray of element pointers.
struct FilteredElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

inline FilteredElement** BeginOf(FilteredElementArray* array)
{
    return array->size == 0 ? 0 : static_cast<FilteredElement**>(array->data);
}

inline FilteredElement** EndOf(FilteredElementArray* array)
{
    return array->size == 0 ? 0 : static_cast<FilteredElement**>(array->data) + array->size;
}

// Visits the element when it passes the filter; returns 1 (go on) for one that does not.
inline uint32_t VisitIfKept(FilterVisitor** visitor, FilteredElement** element)
{
    uint32_t result = 1;
    if (Projectile_Manager_IsProjectileCellAttached(element)) {
        result = lambda_efdc1428_operator_call(*visitor, element);
    }
    return result;
}

// src: reasoned name (one instance of a filtered walk template). Hands each element that passes the filter to the
// visitor until it asks to stop, and returns its last answer (1 when the walk reached the end).
uint32_t BSTArray_ForEach_lambda_f0df1c2c(FilteredElementArray* array, FilterVisitor** visitor)
{
    FilteredElement** it = BeginOf(array);
    FilteredElement** end = EndOf(array);
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = VisitIfKept(visitor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_f0df1c2c

// @f4 0x140dd3ea0
namespace ns_BSTArray_ForEach_lambda_f2f103e8 {
// An interaction the reference can be made to perform.  // src: PDB 1.10.155
class RefrInteraction
{
public:
    void* pVtbl;            // 0x00
    volatile long refCount; // 0x08
};

// BSTArrayIterator<BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> >  // src: PDB 1.10.155
struct InteractionIterator
{
    RefrInteraction* const* pCurrent;
};

// BSTArray<BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct InteractionArray : BSTArrayHeapAllocator, BSTArrayBase
{
    InteractionIterator begin() const
    {
        InteractionIterator it;
        it.pCurrent = nullptr;
        if (size != 0)
            it.pCurrent = reinterpret_cast<RefrInteraction* const*>(data);
        return it;
    }

    RefrInteraction* const* end() const
    {
        RefrInteraction* const* p = nullptr;
        if (size != 0)
            p = reinterpret_cast<RefrInteraction* const*>(data) + size;
        return p;
    }
};

// Actor::SetFlyState lambda.  // src: PDB 1.10.155
int lambda_f2f103e8_operator_call(void* functor, RefrInteraction** ppInteraction);

// BSTArray<...>::ForEach<Actor::SetFlyState lambda>  // src: PDB 1.10.155
int BSTArray_ForEach_lambda_f2f103e8(InteractionArray* array, void* functor)
{
    InteractionIterator it[1];
    it[0] = array->begin();
    RefrInteraction* const* pEnd = array->end();

    int result = 1;
    while (it[0].pCurrent != pEnd)
    {
        RefrInteraction* pInteraction = *it[0].pCurrent;
        if (pInteraction != nullptr)
            _InterlockedIncrement(&pInteraction->refCount);
        result = lambda_f2f103e8_operator_call(functor, &pInteraction);
        if (result != 1)
            break;
        ++it[0].pCurrent;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_f2f103e8

// @f4 0x140dd3f40
namespace ns_ExtraInteraction_ForEach_lambda_f2f103e8 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void BSTArray_ForEach_lambda_f2f103e8(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction_ForEach_lambda_f2f103e8(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_f2f103e8(owner->part, argument);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_f2f103e8

// @f4 0x140dd3fc0
namespace ns_LoadedReferenceMap_ForEach_lambda_f5c7c855 {
void BSReadWriteLock_LockForRead(void*);
void BSTScatterTableBase_ForEachImpl_lambda_f5c7c855(void*, void*);
void BSReadWriteLock_UnlockRead(void*);

void LoadedReferenceMap_ForEach_lambda_f5c7c855(void* apArg1, void* apArg2)
{
    BSReadWriteLock_LockForRead(apArg1);
    BSTScatterTableBase_ForEachImpl_lambda_f5c7c855((uint8_t*)apArg1 + 0x10, apArg2);
    if (apArg1 != 0)
    {
        BSReadWriteLock_UnlockRead(apArg1);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEach_lambda_f5c7c855

// @f4 0x140dd40f0
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ff10f3e6 {
// The object a stored entry points at.  src: reasoned name
struct EntryType
{
    char pad0[0x1A];
    unsigned char m_ucKind;  // +0x1A
};

// One stored entry.  src: reasoned name
struct Entry
{
    EntryType* m_pType;      // +0x00
    char pad08[0x10];
    unsigned int m_uiValue;  // +0x18
    char pad1C[0x0C];
};

// The array of stored entries.  src: reasoned name
struct EntryArray
{
    Entry* m_pData;          // +0x00
    char pad08[8];
    unsigned int m_uiCount;  // +0x10
};

// The lookup context.  src: reasoned name
struct LookupContext
{
    void* m_pKey;       // +0x00
    void* m_pFlagsRef;  // +0x08
};

// The engine object the lookup reads from.  src: reasoned name
extern "C" void* TaskQueueInterface_pInstance;

void TaskQueueInterface_QueueAttachTorch(void* aOwner, void* aFlags, EntryType* aType, unsigned int aValue);

// The first entry, or NULL when the array is empty.  src: reasoned name
static Entry* Begin(EntryArray* self)
{
    if (self->m_uiCount == 0)
        return NULL;
    return self->m_pData;
}

// One past the last entry, or NULL when the array is empty.  src: reasoned name
static Entry* End(EntryArray* self)
{
    if (self->m_uiCount == 0)
        return NULL;
    return self->m_pData + self->m_uiCount;
}

// Applies the context to every stored entry whose kind matches the context key.
// src: reasoned name
int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ff10f3e6(EntryArray* self, LookupContext* ctx)
{
    Entry* begin = Begin(self);
    Entry* end = End(self);

    for (Entry* entry = begin; entry != end; entry = (Entry*)((char*)entry + 0x28))
    {
        unsigned char key = *(unsigned char*)ctx->m_pKey;
        if (entry->m_pType->m_ucKind == key)
            TaskQueueInterface_QueueAttachTorch(TaskQueueInterface_pInstance, *(void**)ctx->m_pFlagsRef, entry->m_pType, entry->m_uiValue);
    }
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ff10f3e6

// @f4 0x140dd41d0
namespace ns_BSTArray_ForEach_EquipActorOutfitItemsFunctor {
struct Element
{
    uint8_t unknown000[0x10];
};

class Visitor
{
public:
    virtual void unknown000();
    virtual uint32_t unknown008(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_EquipActorOutfitItemsFunctor(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_EquipActorOutfitItemsFunctor(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->unknown008(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_EquipActorOutfitItemsFunctor

// @f4 0x140dd4240
namespace ns_BGSInventoryList_ForEach_EquipActorOutfitItemsFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_EquipActorOutfitItemsFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_EquipActorOutfitItemsFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_EquipActorOutfitItemsFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_EquipActorOutfitItemsFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_EquipActorOutfitItemsFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_EquipActorOutfitItemsFunctor

// @f4 0x140dd4290
namespace ns_BSTArray_ForEach_FindObjRefIDFunctor {
// The search arguments: the key to look for, an optional comparison function
// and the flag it or the caller sets on a match.  src: reasoned name
struct FindArgs {
    uint64_t key;     // 0x00
    int32_t compare;  // 0x08
    bool found;       // 0x0c
};

// One element of the searched array.  src: reasoned name
struct FindItem {
    uint64_t key;     // 0x00
    uint64_t value;   // 0x08
};

// The searched array: the block and the element count.  src: reasoned name
struct FindArray {
    FindItem* data;       // 0x00
    unsigned char pad08[8];
    uint32_t count;       // 0x10

    // First element of the block, or null when the array is empty.
    // src: reasoned name
    FindItem* begin() const { return count == 0 ? 0 : data; }
    // One past the last element, or null when the array is empty.
    // src: reasoned name
    FindItem* end() const { return count == 0 ? 0 : data + count; }
};

// Compares one element in detail with the search arguments.  src: traced callee
extern "C" void BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor(FindItem* item, FindArgs* args);

// Searches the array for the key; returns 0 when the arguments report a match
// and 1 when the key is not found.  src: reasoned name
int32_t BSTArray_ForEach_FindObjRefIDFunctor(FindArray* self, FindArgs* args)
{
    int32_t keep = 1;
    uint32_t count = self->count;
    FindItem* first = self->begin();
    FindItem* last = self->end();
    if (first != last) {
        for (FindItem* it = first; it != last; ++it) {
            if (it->key == args->key) {
                if (args->compare != 0)
                    BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor(it, args);
                else
                    args->found = true;
            }
            keep = args->found == false;
            if (keep != 1)
                break;
        }
    }
    return keep;
}
}   // namespace ns_BSTArray_ForEach_FindObjRefIDFunctor

// @f4 0x140dd4330
namespace ns_BGSInventoryList_ForEach_FindObjRefIDFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_FindObjRefIDFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_FindObjRefIDFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_FindObjRefIDFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_FindObjRefIDFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_FindObjRefIDFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_FindObjRefIDFunctor

// @f4 0x140dd4380
#pragma push_macro("ReferenceEffect_140dd4380")
namespace ns_BSTArray_ForEach_FlagRestartMagicShaderForActorFunctor {
// addr: 0x140dd4380
// src: public symbol name, PC_PDB_2019 0x140dd4380
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<FlagRestartMagicShaderForActorFunctor>:
// walks the temp effects and flags every reference effect of type 10 that targets the functor's actor
// for a magic shader restart.

#define ReferenceEffect_140dd4380 ReferenceEffect

class Actor;

namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1,
};
}

class BSTempEffect_140dd4380
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual int GetEffectType();

    unsigned char pad08[0x118 - 8];
    unsigned int uiFlags;
};

class ReferenceEffect_140dd4380 : public BSTempEffect_140dd4380
{
public:
    Actor* GetTargetActor();
};

struct EffectPointer
{
    BSTempEffect_140dd4380* pObject;
};

struct FlagRestartMagicShaderForActorFunctor_140dd4380
{
    Actor* pActor;

    BSContainer::ForEachResult operator()(BSTempEffect_140dd4380* apEffect) const
    {
        if (!apEffect)
            return BSContainer::Continue;

        if (apEffect->GetEffectType() != 10)
            return BSContainer::Continue;

        if (static_cast<ReferenceEffect_140dd4380*>(apEffect)->GetTargetActor() != pActor)
            return BSContainer::Continue;

        apEffect->uiFlags |= 4;
        return BSContainer::Continue;
    }
};

struct EffectArray
{
    EffectPointer* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;

    class iterator
    {
    public:
        explicit iterator(const EffectPointer* apCurrent = 0) : pCurrent(apCurrent) {}
        const EffectPointer& operator*() const { return *pCurrent; }
        iterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }

    private:
        const EffectPointer* pCurrent;
    };

    iterator begin() const
    {
        if (!uiSize)
            return iterator();
        return iterator(pData);
    }

    iterator end() const
    {
        return iterator(uiSize ? pData + uiSize : 0);
    }

    BSContainer::ForEachResult BSTArray_ForEach_FlagRestartMagicShaderForActorFunctor(FlagRestartMagicShaderForActorFunctor_140dd4380& arFunctor) const;
};

BSContainer::ForEachResult EffectArray::BSTArray_ForEach_FlagRestartMagicShaderForActorFunctor(
    FlagRestartMagicShaderForActorFunctor_140dd4380& arFunctor) const
{
    for (iterator iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
    {
        if (arFunctor((*iter).pObject) == BSContainer::Stop)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_FlagRestartMagicShaderForActorFunctor
#pragma pop_macro("ReferenceEffect_140dd4380")

// @f4 0x140dd4410
namespace ns_BSTArray_ForEach_GetBestFoodItemFunctor {
struct Actor {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual bool CanUse();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual bool IsFree();
};

struct Pair {
    Actor* object;
    void* unk08;
};

struct PairArray {
    Pair* data;         // 00
    uint32_t capacity;  // 08
    uint32_t unk0c;
    uint32_t size;      // 10
    Pair* begin() { return size == 0 ? 0 : data; }
    Pair* end() { return size == 0 ? 0 : data + size; }
};

static inline int Check(Pair* p, Actor** out)
{
    int r = 1;
    if (p->object && p->object->CanUse() && p->object->IsFree()) {
        *out = p->object;
        r = 0;
    }
    return r;
}

int BSTArray_ForEach_GetBestFoodItemFunctor(PairArray* self, Actor** out)
{
    int result = 1;
    Pair* it = self->begin();
    Pair* last = self->end();
    while (it != last) {
        result = Check(it, out);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GetBestFoodItemFunctor

// @f4 0x140dd44c0
namespace ns_BGSInventoryList_ForEach_GetBestFoodItemFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_GetBestFoodItemFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_GetBestFoodItemFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_GetBestFoodItemFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_GetBestFoodItemFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_GetBestFoodItemFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_GetBestFoodItemFunctor

// @f4 0x140dd4510
namespace ns_BSTArray_ForEach_HasObjectsFunctor {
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
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;  // src: modding community (TESForm, +0x1a)
};

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject : public TESForm {
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::SumStackCounts  // src: modding community (Buffout 4 PDB)
    int32_t SumStackCounts();

    TESBoundObject* object;
    void* stacks;
};

// The kind of object a package uses.  src: modding community (Buffout 4 PDB, name)
enum PACKAGE_OBJECT_TYPE {
    kNone = 0
};

// src: RTTI
class TESPackage {
public:
    // TESPackage::FormMatchesPackageObjectType  // src: modding community (Buffout 4 PDB)
    static bool FormMatchesPackageObjectType(TESForm* form, PACKAGE_OBJECT_TYPE type);
    // TESPackage::GetObjectTypeFromForm  // src: modding community (Buffout 4 PDB)
    static PACKAGE_OBJECT_TYPE GetObjectTypeFromForm(TESForm* form);
};

// src: RTTI
class AIProcess {
public:
    // AIProcess::SetItemBeingUsed  // src: modding community (Buffout 4 PDB)
    void SetItemBeingUsed(TESBoundObject* object);
};

// Counts the items that are one object or one package object type, up to a number.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
struct HasObjectsFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        if ((object && object == item.object) || (!object && type && TESPackage::FormMatchesPackageObjectType(item.object, type))) {
            count += item.SumStackCounts();
            if (process) {
                process->SetItemBeingUsed(item.object);
            }
            foundType = TESPackage::GetObjectTypeFromForm(item.object);
        }
        return count < wanted ? BSContainer::kContinue : BSContainer::kStop;
    }

    TESBoundObject* object;
    PACKAGE_OBJECT_TYPE type;       // src: reasoned (+0x8)
    int32_t wanted;                 // src: reasoned (+0xc)
    AIProcess* process;             // src: reasoned (+0x10)
    PACKAGE_OBJECT_TYPE foundType;  // src: reasoned (+0x18)
    int32_t count;                  // src: reasoned (+0x1c)
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<HasObjectsFunctor>(HasObjectsFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_HasObjectsFunctor

// @f4 0x140dd45d0
namespace ns_BGSInventoryList_ForEach_HasObjectsFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_HasObjectsFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_HasObjectsFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_HasObjectsFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_HasObjectsFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_HasObjectsFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_HasObjectsFunctor

// @f4 0x140dd4620
namespace ns_BSTArray_ForEach_BGSInventoryList_IsQuestObjectFunctor {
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

uint32_t BGSInventoryList_IsQuestObjectFunctor_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_BGSInventoryList_IsQuestObjectFunctor(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = BGSInventoryList_IsQuestObjectFunctor_operator_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_BGSInventoryList_IsQuestObjectFunctor

// @f4 0x140dd4690
namespace ns_BGSInventoryList_ForEach_BGSInventoryList_IsQuestObjectFunctor {
struct Visitor;
struct Entry;
struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
    void* allocator;
};

struct ReadWriteLock
{
    uint32_t writerThread;
    uint32_t state;
};

void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);
uint32_t BSTArray_ForEach_BGSInventoryList_IsQuestObjectFunctor(EntryArray* entries, Visitor* visitor);

struct ReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct GuardedEntries
{
    uint8_t ownerState[0x58];
    EntryArray entries;
    ReadWriteLock lock;

    void BGSInventoryList_ForEach_BGSInventoryList_IsQuestObjectFunctor(Visitor* visitor);
};

void GuardedEntries::BGSInventoryList_ForEach_BGSInventoryList_IsQuestObjectFunctor(Visitor* visitor)
{
    ReadScope scope;
    scope.Enter(&lock);
    BSTArray_ForEach_BGSInventoryList_IsQuestObjectFunctor(&entries, visitor);
    scope.Leave();
}
}   // namespace ns_BGSInventoryList_ForEach_BGSInventoryList_IsQuestObjectFunctor

// @f4 0x140dd46f0
namespace ns_BSTArray_ForEach_PutItemInReferenceFunctor {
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

uint32_t PutItemInReferenceFunctor_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_PutItemInReferenceFunctor(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = PutItemInReferenceFunctor_operator_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_PutItemInReferenceFunctor

// @f4 0x140dd4760
namespace ns_BGSInventoryList_ForEach_PutItemInReferenceFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_PutItemInReferenceFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_PutItemInReferenceFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_PutItemInReferenceFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_PutItemInReferenceFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_PutItemInReferenceFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_PutItemInReferenceFunctor

// @f4 0x140dd47b0
namespace ns_MagicTarget_ForEachActiveEffect_lambda_1f3cc53e {
void BSTArray_ForEach_lambda_1f3cc53e(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MagicTarget_ForEachActiveEffect_lambda_1f3cc53e(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[7](arg0);
    if (result2 != 0) {
        *reinterpret_cast<uint8_t*>((result2 + 0x18)) += 1;
        BSTArray_ForEach_lambda_1f3cc53e(result2, arg1);
        *reinterpret_cast<uint8_t*>((result2 + 0x18)) -= 1;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_1f3cc53e

// @f4 0x140dd47f0
namespace ns_AIProcess_ForEachActorKnowledge_CalculateFactionFightReactionFunctor {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

namespace { struct CalculateFactionFightReactionFunctor; }

enum FIGHT_REACTION { FIGHT_REACTION_NONE };

class ActorKnowledge
{
    friend struct CalculateFactionFightReactionFunctor;
protected:
    FIGHT_REACTION CalculateFightReaction() throw();
public:
    char pad00[0x18];
    int32_t eFightReaction;
};

struct KnowledgeEntry
{
    uint64_t Key;
    ActorKnowledge* pKnowledge;
};

struct KnowledgeArray
{
    struct Iterator
    {
        Iterator(KnowledgeEntry* ap) : p(ap) {}
        bool operator!=(const Iterator& r) const { return p != r.p; }
        Iterator& operator++() { ++p; return *this; }
        KnowledgeEntry& operator*() const { return *p; }
        KnowledgeEntry* operator->() const { return p; }
        KnowledgeEntry* p;
    };
    Iterator begin() { return Iterator(uiSize == 0 ? 0 : pData); }
    Iterator end() { return Iterator(uiSize == 0 ? 0 : pData + uiSize); }
    KnowledgeEntry* pData;
    uint32_t uiCapacity;
    uint32_t uiPad0C;
    uint32_t uiSize;
};

namespace
{
    struct CalculateFactionFightReactionFunctor
    {
        void operator()(ActorKnowledge* apKnowledge) { if (apKnowledge->eFightReaction == 4) apKnowledge->CalculateFightReaction(); }
    };
}

class AIProcess;
BSReadWriteLock* AIProcess_QKnowledgeLock(AIProcess* apProcess) throw();
KnowledgeArray* AIProcess_QKnowledgeArray(AIProcess* apProcess) throw();

class AIProcess
{
public:
    BSReadWriteLock& QKnowledgeLock() { return *AIProcess_QKnowledgeLock(this); }
    KnowledgeArray& QKnowledgeArray() { return *AIProcess_QKnowledgeArray(this); }
    template <class Functor> void ForEachActorKnowledge(Functor& arFunctor);

    void* pMiddleLow;
    void* pMiddleHigh;
    void* pHigh;
};

// src: PC_PDB_2019 0x140dd47f0
template <class Functor>
void AIProcess::ForEachActorKnowledge(Functor& arFunctor)
{
    if (pHigh)
    {
        BSAutoReadLock lock(QKnowledgeLock());
        for (KnowledgeEntry& rEntry : QKnowledgeArray())
            arFunctor(rEntry.pKnowledge);
    }
}

template void AIProcess::ForEachActorKnowledge<CalculateFactionFightReactionFunctor>(CalculateFactionFightReactionFunctor&);
}   // namespace ns_AIProcess_ForEachActorKnowledge_CalculateFactionFightReactionFunctor

// @f4 0x140dd4910
namespace ns_ActorValue_ForEachActorValue_lambda_5e633b69 {
struct VisitEntry
{
    uint8_t formData[0x16c];
    uint32_t flags;
    uint32_t category;

    bool IsHidden() const { return (flags & 2) ? true : false; }
};

struct EntryRange
{
    VisitEntry** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    VisitEntry** Begin() const
    {
        VisitEntry** begin = 0;
        if (count)
            begin = entries;
        return begin;
    }

    VisitEntry** End() const
    {
        VisitEntry** end = 0;
        if (count)
            end = entries + count;
        return end;
    }
};

struct LocalEntries
{
    uint8_t managerData[0x438];
    EntryRange activeEntries;
};

struct GlobalEntries
{
    uint8_t managerData[0x998];
    EntryRange allEntries;
};

struct EntryVisitor {
    virtual void OnEntry(VisitEntry* entry);
    virtual void Visit(VisitEntry* entry);
};

struct EntryOwner {
    uint8_t ownerState[0x58];
    EntryVisitor visitor;
};
extern GlobalEntries* BSTSingletonSDMBase_pinstanceS_17;
LocalEntries* BSTSingletonImplicit_ActorValue_QInstance();


void ActorValue_ForEachActorValue_lambda_5e633b69(EntryOwner** owner, uint32_t category)
{
    if (category == 5)
    {
        const EntryRange& range = BSTSingletonImplicit_ActorValue_QInstance()->activeEntries;
        VisitEntry** current = range.Begin();
        VisitEntry** end = range.End();
        for (; current != end; ++current)
        {
            VisitEntry* entry = *current;
            if (entry)
                (*owner)->visitor.Visit(entry);
        }
    }
    else
    {
        const EntryRange& range = BSTSingletonSDMBase_pinstanceS_17->allEntries;
        VisitEntry** current = range.Begin();
        VisitEntry** end = range.End();
        for (; current != end; ++current)
        {
            VisitEntry* entry = *current;
            if (entry && (category == 10 || entry->category == category) && !entry->IsHidden())
                (*owner)->visitor.Visit(entry);
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_5e633b69

// @f4 0x140dd4b60
namespace ns_AIProcess_ForEachAimModel_lambda_9f862c18 {
void AIProcess_ForEachEquippedItem_lambda_6c638dbb(void* owner, uint8_t kind, void* argument);   // the general form

// src: the function's name is not known. AIProcess_ForEachEquippedItem_lambda_6c638dbb with kind 0x2B and the address of a pointer to the second argument.
void AIProcess_ForEachAimModel_lambda_9f862c18(void* owner, void* value)
{
    void* copy = value;
    void* pointer = &copy;
    AIProcess_ForEachEquippedItem_lambda_6c638dbb(owner, 0x2b, &pointer);
}
}   // namespace ns_AIProcess_ForEachAimModel_lambda_9f862c18

// @f4 0x140dd4c70
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_df9493e8 {
struct RuntimeNode;

struct RuntimeNodeDispatch
{
    void* baseMethods[5];
    void (*SetState)(RuntimeNode* node, uint32_t state);
    void* intermediateMethods[14];
    void (*Reset)(RuntimeNode* node);
};

struct RuntimeNode
{
    const RuntimeNodeDispatch* dispatch;
};

struct NodeArray
{
    uint32_t capacityFlags;
    union
    {
        RuntimeNode** heapNodes;
        RuntimeNode* inlineNode;
    };
    uint32_t count;

    RuntimeNode*& At(uint32_t index)
    {
        RuntimeNode** nodes = capacityFlags & 0x80000000 ? &inlineNode : heapNodes;
        return nodes[index];
    }
};

struct RecursiveSpinLock
{
    volatile long owner;
    volatile long depth;
};

void BSSpinLock_Lock(RecursiveSpinLock* lock, uint32_t spinCount);
extern __declspec(thread) int32_t etMemContextS_2;

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }

    void Leave()
    {
        etMemContextS_2 = previous;
    }
};

struct ScopedNodeLock
{
    RecursiveSpinLock* lock;

    void Enter(RecursiveSpinLock& nodeLock)
    {
        lock = &nodeLock;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            long depth = lock->depth;
            if (depth - 1 == 0)
            {
                lock->owner = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, 0, depth);
            }
            else
            {
                _InterlockedDecrement(&lock->depth);
            }
        }
    }
};

struct RuntimeNodeGroup
{
    uint8_t groupHeader[0x40];
    NodeArray nodes;
    uint8_t groupState[0x70];
    RecursiveSpinLock nodeLock;

    void BSAnimationGraphManager_ForEachAnimationGraph_lambda_df9493e8();
};

void RuntimeNodeGroup::BSAnimationGraphManager_ForEachAnimationGraph_lambda_df9493e8()
{
    AllocationContext context;
    context.Enter(0x73);
    ScopedNodeLock guard;
    guard.Enter(nodeLock);

    for (uint32_t index = 0; index < nodes.count; ++index)
    {
        RuntimeNode*& node = nodes.At(index);
        if (node)
        {
            node->dispatch->Reset(node);
            node->dispatch->SetState(node, 0);
        }
    }

    guard.Leave();
    context.Leave();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_df9493e8

// @f4 0x140dd4d70
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_f6b56162 {
// addr: 0x140dd4d70
// src: public symbols, PC_PDB_2019 0x140dd4d70

// BSAnimationGraphManager::ForEachAnimationGraph, instantiated for a lambda in Actor.cpp

extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

// BSContainer::ForEachResult
enum ForEachResult_140dd4d70 {
    kStop = 0,
    kContinue = 1
};

class BShkbAnimationGraph {
public:
    virtual void VirtualFunction00();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual bool VirtualFunction19();
};

// The lambda: stores the graph's answer and stops at the first graph that says yes.
struct AskEachGraph {
    ForEachResult_140dd4d70 operator()(BShkbAnimationGraph* apGraph) const
    {
        rbResult = apGraph->VirtualFunction19();
        return rbResult ? kStop : kContinue;
    }
    bool& rbResult;
};

// BSTSmallArray of graph pointers with one local slot.
struct GraphSmallArray {
    typedef BShkbAnimationGraph* value_type;
    value_type* GetData() { return (uiCapacity & 0x80000000) ? &pLocalOrHeap : (value_type*)pLocalOrHeap; }
    value_type& operator[](uint32_t i) { return GetData()[i]; }
    uint32_t size() const { return uiSize; }

    uint32_t uiCapacity;                // 00 high bit set = local storage
    uint32_t pad04;
    value_type pLocalOrHeap;            // 08 heap pointer, or the local element
    uint32_t uiSize;                    // 10
    uint32_t pad14;
};

struct BSAnimationGraphManager_140dd4d70 {
    uint64_t vtable;                    // 00 BSTEventSink<BSAnimationGraphEvent>
    uint32_t refCount;                  // 08 BSIntrusiveRefCounted
    uint32_t pad0C;
    uint8_t spBoundChannelA[0x18];      // 10
    uint8_t spBumpedChannelA[0x18];     // 28
    GraphSmallArray spGraphs; // 40
    uint8_t spSubManagersA[0x18];       // 58
    uint8_t EventQueueA[0x18];          // 70
    uint8_t VariableCache[0x40];        // 88
    BSSpinLock slUpdateLock;            // c8
    BSSpinLock slDependentManagerLock;  // d0
    uint32_t uiActiveGraph;             // d8
    uint32_t uiGenerateDepth;           // dc

    void BSAnimationGraphManager_ForEachAnimationGraph_lambda_f6b56162(const AskEachGraph& arFunctor) throw();
};

void BSAnimationGraphManager_140dd4d70::BSAnimationGraphManager_ForEachAnimationGraph_lambda_f6b56162(const AskEachGraph& arFunctor) throw()
{
    ScopedMemoryContext scope(0x73);
    BSAutoLock<BSSpinLock> locker(slUpdateLock);
    ForEachResult_140dd4d70 result = kContinue;
    for (uint32_t i = 0; i < spGraphs.size() && result == kContinue; ++i) {
        result = arFunctor(spGraphs[i]);
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_f6b56162

// @f4 0x140dd4e60
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_Actor {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS_2;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int AnimationSystemUtils_GetAnimCharacterFunctor_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_Actor
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_Actor(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_Actor
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_Actor(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_BSAnimationGraphManager_ForEachAnimationGraph_Actor
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_Actor(Owner_BSAnimationGraphManager_ForEachAnimationGraph_Actor* owner, void** visitor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_Actor save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_Actor guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = AnimationSystemUtils_GetAnimCharacterFunctor_operator_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_Actor

// @f4 0x140dd61d0
namespace ns_NiNode_ForEachChild_lambda_6bdf3dfc {
// addr: 0x140dd61d0
// src: PC_PDB_2019 0x140dd61d0
// src: public symbol name, PC_PDB_2019 0x140dd61d0

// scene graph object carrying a collision object
struct ChildObject
{
    char pad0[0x100];
    void* pCollisionObject;
};

// bhkUtilFunctions::RemovePhysicsSubSystemFromWorld
extern "C" void bhkUtilFunctions_RemovePhysicsSubSystemFromWorld(ChildObject* apObject);

// BSContainer::ForEachResult
enum ForEachResult_140dd61d0
{
    kStop = 0,
    kContinue = 1
};

// visitor that removes each child from the physics world and records that it did
struct Functor
{
    bool* pbResult;

    ForEachResult_140dd61d0 operator()(ChildObject* apChild) const
    {
        if (apChild && apChild->pCollisionObject)
        {
            bhkUtilFunctions_RemovePhysicsSubSystemFromWorld(apChild);
            *pbResult = true;
        }
        return kContinue;
    }
};

struct ChildOwner
{
    char pad0[0x128];
    ChildObject** ppChildren;
    unsigned short usMaxSize;
    unsigned short usSize;

    // ForEach
    ForEachResult_140dd61d0 NiNode_ForEachChild_lambda_6bdf3dfc(Functor& arFunctor);
};

ForEachResult_140dd61d0 ChildOwner::NiNode_ForEachChild_lambda_6bdf3dfc(Functor& arFunctor)
{
    ForEachResult_140dd61d0 eResult = kContinue;
    for (unsigned int i = 0; eResult == kContinue; ++i)
    {
        if (i >= usSize)
        {
            break;
        }
        eResult = arFunctor(ppChildren[i]);
    }
    return eResult;
}
}   // namespace ns_NiNode_ForEachChild_lambda_6bdf3dfc

// @f4 0x140dd6380
namespace ns_TESContainer_ForEachContainerObject_lambda_2e089f5d {
struct Item;

struct DisplayQuantity
{
    std::aligned_storage<0x20, 8>::type displayState;
    uint32_t quantity;
};

struct InventorySelection
{
    Item* item;
    DisplayQuantity* display;

    void Set(Item* selectedItem, uint32_t quantity)
    {
        item = selectedItem;
        if (display)
        {
            display->quantity = quantity < 1 ? 1 : quantity;
        }
    }
};

struct InventoryEntry
{
    uint32_t quantity;
    Item* item;
};

struct InventoryEntries
{
    void* owner;
    InventoryEntry** entries;
    uint32_t count;
};

struct InventoryVisitor;
uint32_t BGSInventoryList_IsQuestObjectFunctor_operator_call(InventoryVisitor* visitor, InventorySelection* selection);

struct EntryVisit
{
    InventorySelection* selection;
    InventoryVisitor* visitor;

    uint32_t Visit(const InventoryEntry* entry) const
    {
        uint32_t result = 1;
        if (entry)
        {
            selection->Set(entry->item, entry->quantity);
            result = BGSInventoryList_IsQuestObjectFunctor_operator_call(visitor, selection);
        }
        return result;
    }
};

uint32_t TESContainer_ForEachContainerObject_lambda_2e089f5d(const InventoryEntries* inventory, const EntryVisit* visit)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < inventory->count; ++index)
    {
        result = visit->Visit(inventory->entries[index]);
        if (result != 1)
        {
            index = inventory->count;
        }
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_2e089f5d

// @f4 0x140dd6410
namespace ns_TESContainer_ForEachContainerObject_lambda_36dd7852 {
namespace BSContainer {enum ForEachResult {kStop,kContinue};}
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESForm:public BaseFormComponent {public:void* SourceFiles;unsigned int iFormFlags,iFormID;unsigned short sInGameFormFlags;unsigned char cFormType;
 // ABI view of TESForm virtual slot48, until the full shared interface is available.
 bool IsMagicItem()const {typedef bool(*Call)(const TESForm*);return reinterpret_cast<Call>((*reinterpret_cast<void* const* const*>(this))[48])(this);}
};
class TESBoundObject:public TESForm {};
class MagicItem:public TESBoundObject {
public:
 // ABI view of MagicItem virtual slot113, verified against the current class vtables.
 bool IsFood()const {typedef bool(*Call)(const MagicItem*);return reinterpret_cast<Call>((*reinterpret_cast<void* const* const*>(this))[113])(this);}
};
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Policy=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;T* get()const{return pPtr;}T* operator->()const{return pPtr;}};
class ExtraDataList;
class BGSInventoryItem {
public:class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 bool HasFlagBit(unsigned int bit)const {return ((usFlags>>bit)&1)!=0;}
 };
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};
// Descriptive names for the source callback and its reference captures.
struct FindFoodObject {
 TESBoundObject*& food;
 BSContainer::ForEachResult operator()(const BGSInventoryItem& item)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  TESBoundObject*& foodOutput=food;
  TESBoundObject* object=item.pObject;
  if(object&&object->IsMagicItem()&&static_cast<MagicItem*>(item.pObject)->IsFood()) {
   foodOutput=item.pObject;
   result=BSContainer::kStop;
  }
  return result;
 }
};
struct ContainerFoodVisitor {
 BGSInventoryItem& item;FindFoodObject functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x140dd6410
// src: reasoned names for the food-object visitor and captures
template<>BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerFoodVisitor>(const ContainerFoodVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}

}   // namespace ns_TESContainer_ForEachContainerObject_lambda_36dd7852

// @f4 0x140dd6500
namespace ns_TESContainer_ForEachContainerObject_lambda_5b78de36 {
namespace BSContainer {enum ForEachResult {kStop,kContinue};}
class ExtraDataList;
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;};
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESForm:public BaseFormComponent {
public:void* SourceFiles;unsigned int iFormFlags,iFormID;unsigned short sInGameFormFlags;unsigned char cFormType;
};
class TESObject:public TESForm {};
class TESBoundObject:public TESObject {};
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BGSInventoryItem {
public:
    class Stack:public BSIntrusiveRefCounted {
    public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
    };
    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
    unsigned int SumStackCounts()const;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
    template<class F>BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);
};
enum PACKAGE_OBJECT_TYPE {NoPackageObjectType=0};
class TESPackage {
public:
    static bool FormMatchesPackageObjectType(TESForm*,PACKAGE_OBJECT_TYPE);
    static PACKAGE_OBJECT_TYPE GetObjectTypeFromForm(TESForm*);
};
class AIProcess {public:void SetItemBeingUsed(TESBoundObject*);};
struct PackageItemCountVisitor {
    TESForm* form;
    PACKAGE_OBJECT_TYPE requestedType;
    int requestedCount;
    AIProcess* process;
    PACKAGE_OBJECT_TYPE matchedType;
    int count;
    BSContainer::ForEachResult operator()(const BGSInventoryItem& item) {
        if((form && form==item.pObject) || (!form && requestedType!=NoPackageObjectType && TESPackage::FormMatchesPackageObjectType(item.pObject,requestedType))) {
            count+=item.SumStackCounts();
            if(process)process->SetItemBeingUsed(item.pObject);
            matchedType=TESPackage::GetObjectTypeFromForm(item.pObject);
        }
        return count<requestedCount?BSContainer::kContinue:BSContainer::kStop;
    }
};
struct ContainerPackageItemCountVisitor {
    BGSInventoryItem& item;
    PackageItemCountVisitor& functor;
    BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
        BSContainer::ForEachResult result=BSContainer::kContinue;
        if(entry) {
            unsigned int count=entry->uiCount;
            BGSInventoryItem& current=item;
            current.pObject=entry->pObject;
            if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
            result=functor(item);
        }
        return result;
    }
};
// src: PC_PDB_2019 0x140dd6500
// src: reasoned capture names for matching a package item request and accumulating its count
 template<>BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerPackageItemCountVisitor>(const ContainerPackageItemCountVisitor& arFunc) {
    using namespace BSContainer;
    ForEachResult result=kContinue;
    for(unsigned int i=0;i<uiNumContainerObjects;++i) {
        result=arFunc(pContainerObjectsA[i]);
        if(result!=kContinue)i=uiNumContainerObjects;
    }
    return result;
}

}   // namespace ns_TESContainer_ForEachContainerObject_lambda_5b78de36

// @f4 0x140dd6600
namespace ns_TESContainer_ForEachContainerObject_lambda_92c00fa0 {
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

uint32_t GetObjectbyPackObjTypeFunctor_operator_call(void* owner, Target* target);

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
        result = GetObjectbyPackObjTypeFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_92c00fa0(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_92c00fa0

// @f4 0x140dd6690
namespace ns_TESContainer_ForEachContainerObject_lambda_9511011f {
// addr: 0x140dd6690
// src: PC_PDB_2019 0x140dd6690
// src: public symbol name, PC_PDB_2019 0x140dd6690

struct Stack
{
    char pad0[0x20];
    unsigned int uiCount;
};

struct InventoryItem
{
    void* pObject;
    Stack* pStack;
};

extern "C" bool BGSInventoryItem_IsEquipped_u_int(const void* apItem, unsigned int auiIndex);
extern "C" unsigned int BGSInventoryItem_SumStackCounts(const InventoryItem* apItem);

struct ContainerObject
{
    unsigned int uiCount;
    void* pForm;
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct Outer
{
    void** ppTarget;
    bool* pbFound;
    bool* pbActive;
    unsigned short* pusTotal;
};

struct Lambda
{
    InventoryItem* pItem;
    Outer* pOuter;

    ForEachResult operator()(ContainerObject* apObj) const
    {
        ForEachResult eResult = kContinue;
        if (apObj)
        {
            unsigned int uiCount = apObj->uiCount;
            InventoryItem* pFirst = pItem;
            pFirst->pObject = apObj->pForm;
            Stack* pStack = pFirst->pStack;
            if (pStack)
            {
                pStack->uiCount = uiCount < 1 ? 1 : uiCount;
            }
            Outer* pO = pOuter;
            InventoryItem* pCur = pItem;
            eResult = kContinue;
            if (pCur->pObject == *pO->ppTarget)
            {
                *pO->pbFound = true;
                *pO->pbActive = BGSInventoryItem_IsEquipped_u_int(pCur, 0);
                *pO->pusTotal = (unsigned short)BGSInventoryItem_SumStackCounts(pCur);
                eResult = kStop;
            }
        }
        return eResult;
    }
};

struct TESContainer
{
    char pad0[8];
    ContainerObject** ppObjects;
    unsigned int uiNum;

    ForEachResult TESContainer_ForEachContainerObject_lambda_9511011f(const Lambda& arFunc);
};

ForEachResult TESContainer::TESContainer_ForEachContainerObject_lambda_9511011f(const Lambda& arFunc)
{
    ForEachResult eResult = kContinue;
    for (unsigned int i = 0; i < uiNum; ++i)
    {
        eResult = arFunc(ppObjects[i]);
        if (eResult != kContinue)
        {
            i = uiNum;
        }
    }
    return eResult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_9511011f

// @f4 0x140dd6770
namespace ns_TESContainer_ForEachContainerObject_lambda_dc0542dd {
struct Inner
{
    uint8_t pad[0x20];
    uint32_t value;
};

struct Ctx
{
    void* key;
    Inner* inner;
};

struct Node
{
    void* key;
    uint32_t count;
    uint8_t done;
};

struct Args
{
    Ctx* ctx;
    Node* node;
};

struct Elem
{
    uint32_t count;
    void* key;
};

void BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor(Ctx* ctx, Node* node);

struct List
{
    uint8_t pad00[8];
    Elem** data;
    uint32_t size;

    int TESContainer_ForEachContainerObject_lambda_dc0542dd(Args* args);
};

int List::TESContainer_ForEachContainerObject_lambda_dc0542dd(Args* args)
{
    int result = 1;
    for (uint32_t i = 0; i < size; ++i)
    {
        Elem* e = data[i];
        int r = 1;
        if (e)
        {
            Ctx* ctx = args->ctx;
            void* key = e->key;
            uint32_t count = e->count;
            ctx->key = key;
            if (ctx->inner)
                ctx->inner->value = count < 1 ? 1 : count;
            Node* node = args->node;
            ctx = args->ctx;
            if (ctx->key == node->key)
            {
                if (node->count != 0)
                    BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor(ctx, node);
                else
                    node->done = 1;
            }
            r = node->done == 0;
        }
        result = r;
        if (r != 1)
            i = size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_dc0542dd

// @f4 0x140dd6830
namespace ns_TESContainer_ForEachContainerObject_lambda_f674fdb0 {
struct ItemEntry
{
	uint32_t count;
	void* item;
};

struct ItemExtra
{
	uint8_t unk00[0x20];
	uint32_t count;
};

struct ItemCursor
{
	void* item;
	ItemExtra* extra;
};

class ItemFunctor
{
public:
	virtual ~ItemFunctor();
	virtual uint32_t Visit(ItemCursor* cursor);
};

struct ItemVisitor
{
	ItemCursor* cursor;
	ItemFunctor* functor;
};

struct ItemEntryArray
{
	void* unk00;
	ItemEntry** entries;
	uint32_t size;
};

// Visits every entry, stopping as soon as the functor does not ask to continue (1).
uint32_t TESContainer_ForEachContainerObject_lambda_f674fdb0(ItemEntryArray* entries, ItemVisitor* visitor)
{
	uint32_t result = 1;
	for (uint32_t i = 0; i < entries->size; ++i)
	{
		uint32_t visit = 1;
		ItemEntry* entry = entries->entries[i];
		if (entry)
		{
			uint32_t count = entry->count;
			ItemCursor* cursor = visitor->cursor;
			cursor->item = entry->item;
			if (cursor->extra)
				cursor->extra->count = count < 1 ? 1 : count;
			visit = visitor->functor->Visit(visitor->cursor);
		}
		result = visit;
		if (result != 1)
			i = entries->size;
	}
	return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_f674fdb0

// @f4 0x140dd68d0
namespace ns_TESContainer_ForEachContainerObject_lambda_f7f223bd {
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

uint32_t PutItemInReferenceFunctor_operator_call(void* owner, Target* target);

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
        result = PutItemInReferenceFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_f7f223bd(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_f7f223bd

// @f4 0x140dd6960
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_56ca07aa {
class TESForm
{
public:
    virtual void ClearForm();
};

struct Enchantment;
class TESEnchantableForm
{
public:
    virtual void ClearEnchantment();

    Enchantment* enchantment;
};

struct ExtraDataList;
struct EnchantmentList
{
    Enchantment** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    Enchantment** GetIterator(uint32_t index)
    {
        Enchantment** result = 0;
        if (count)
            result = entries + index;
        return result;
    }
};

struct EnchantmentSource
{
    virtual void Delete();
    virtual void Load();
    virtual void Save();
    virtual void Reset();
    virtual void Attach();
    virtual void Detach();
    virtual void Refresh();
    virtual EnchantmentList* GetEnchantments();
};

EnchantmentSource* ExtraDataList_GetInstanceData(ExtraDataList* extraData);
Enchantment* ExtraDataList_GetEnchantment(ExtraDataList* extraData);
void MagicItem_Preload(Enchantment* enchantment);

void TESEnchantableForm_ForEachEnchantingOnForm_lambda_56ca07aa(TESForm* form, ExtraDataList* extraData, EnchantmentSource* source)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (!enchantable)
        return;

    if (!source && extraData)
        source = ExtraDataList_GetInstanceData(extraData);
    if (source)
    {
        EnchantmentList* list = source->GetEnchantments();
        if (list)
        {
            Enchantment** entry = list->GetIterator(0);
            Enchantment** end = list->GetIterator(list->count);
            while (entry != end)
            {
                if (*entry)
                    MagicItem_Preload(*entry);
                ++entry;
            }
        }
    }

    Enchantment* enchantment = enchantable->enchantment;
    if (!enchantment && extraData)
        enchantment = ExtraDataList_GetEnchantment(extraData);
    if (enchantment)
        MagicItem_Preload(enchantment);
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_56ca07aa

// @f4 0x140dd6a30
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_7ec0060f {
class TESForm;
class TESEnchantableForm
{
public:
    virtual void v0();
    void* field08;      // 0x08
};

struct ItemList
{
    void** data;        // 0x00
    uint32_t capacity;  // 0x08
    uint32_t pad0c;
    uint32_t size;      // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

class Provider
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual ItemList* GetItems();
};

void MagicItem_Preload(void* item);
Provider* ExtraDataList_GetInstanceData(void* a);
void* ExtraDataList_GetEnchantment(void* a);

class TESForm
{
public:
    virtual void v0();
};

void TESEnchantableForm_ForEachEnchantingOnForm_lambda_7ec0060f(TESForm* form, void* a, Provider* provider)
{
    TESEnchantableForm* ench = dynamic_cast<TESEnchantableForm*>(form);
    if (ench)
    {
        if (!provider && a)
            provider = ExtraDataList_GetInstanceData(a);
        if (provider)
        {
            ItemList* list = provider->GetItems();
            if (list)
            {
                void** it = list->begin();
                void** last = list->end();
                for (; it != last; ++it)
                {
                    if (*it)
                        MagicItem_Preload(*it);
                }
            }
        }
        void* obj = ench->field08;
        if (!obj && a)
            obj = ExtraDataList_GetEnchantment(a);
        if (obj)
            MagicItem_Preload(obj);
    }
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_7ec0060f

// @f4 0x140dd6b00
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_971a580d {
// src: PC_PDB_2019 0x140dd6b00
// TESEnchantableForm::ForEachEnchantingOnForm<lambda> (Game/AI/Actor.cpp): run a functor on every enchantment of an
// item: the ones of its instance data first, then the form's own (or the extra data's) enchantment. The lambda of
// this instance unloads each enchantment.

class TESFileContainer
{
public:
    void* pArray;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;   // 08
    unsigned int iFormFlags;        // 10
    unsigned int iFormID;           // 14
    unsigned short sInGameFormFlags; // 18
    unsigned char cFormType;        // 1A
};

class MagicItem
{
public:
    void Unload(bool abClearEffects);
};

class EnchantmentItem : public MagicItem
{
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced to what is read here)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(this->data);
        return p;
    }
    T* end() const
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(this->data) + size;
        return p;
    }
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    virtual void* GetKeywordData() const;
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void* GetBlockBashData() const;
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual BSTArray<EnchantmentItem*>* GetEnchantmentArray() const;

    unsigned int uiRefCount;   // 08 (BSIntrusiveRefCounted)
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    EnchantmentItem* GetEnchantment() const;
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    template <class F>
    static void ForEachEnchantingOnForm(TESForm* apForm, const ExtraDataList* apExtra, const TBO_InstanceData* apData,
        const F& arFunc);

    EnchantmentItem* pFormEnchanting;   // 08
    unsigned short eCastingType;        // 10
    unsigned short iAmountofEnchantment; // 12
};

template <class F>
void TESEnchantableForm::ForEachEnchantingOnForm(TESForm* apForm, const ExtraDataList* apExtra,
    const TBO_InstanceData* apData, const F& arFunc)
{
    TESEnchantableForm* pEnchantable = dynamic_cast<TESEnchantableForm*>(apForm);
    if (pEnchantable) {
        if (!apData && apExtra)
            apData = apExtra->GetInstanceData();
        if (apData) {
            const BSTArray<EnchantmentItem*>* pEnchantments = apData->GetEnchantmentArray();
            if (pEnchantments) {
                for (EnchantmentItem** it = pEnchantments->begin(), **itEnd = pEnchantments->end(); it != itEnd; ++it)
                    arFunc(*it);
            }
        }

        EnchantmentItem* pEnchantment = pEnchantable->pFormEnchanting;
        if (!pEnchantment && apExtra)
            pEnchantment = apExtra->GetEnchantment();
        if (pEnchantment)
            arFunc(pEnchantment);
    }
}

// The lambda of this instance (in Actor.cpp): unload every enchantment.
struct UnloadEnchantmentFunctor
{
    void operator()(EnchantmentItem* apEnchantment) const
    {
        if (apEnchantment)
            apEnchantment->Unload(true);
    }
};

template void TESEnchantableForm::ForEachEnchantingOnForm<UnloadEnchantmentFunctor>(TESForm* apForm,
    const ExtraDataList* apExtra, const TBO_InstanceData* apData, const UnloadEnchantmentFunctor& arFunc);
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_971a580d

// @f4 0x140dd6be0
namespace ns_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_80a476fc {
extern "C" void* BGSEquipType_GetEquipSlot_BGSObjectInstance_u_int(void* self, uint32_t index);
extern "C" void ActorEquipManager_UnequipObject(void* rcx, void* rdx, void* r8, uint32_t r9d, void* stack20, uint32_t stack28, uint8_t stack30, uint8_t stack38, uint8_t stack40, uint8_t stack48, uint64_t stack50);
extern "C" void* BSTSingletonSDMBase_pinstanceS_71;

struct Cls {
    uint32_t flags;
};

struct Cls_arg {
    void** unk00;
    void* unk08;
};

extern "C" uint32_t BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_80a476fc(Cls* self, Cls_arg* arg)
{
    uint32_t edi = 0;
    uint32_t ebx = 1;
    do {
        if (self->flags & ebx) {
            void* rax = BGSEquipType_GetEquipSlot_BGSObjectInstance_u_int(arg->unk08, edi);
            void* rdx = *arg->unk00;
            void* r8 = arg->unk08;
            void* rcx = BSTSingletonSDMBase_pinstanceS_71;
            ActorEquipManager_UnequipObject(rcx, rdx, r8, 1, rax, 0xffffffffU, 0, 0, 1, 0, 0);
        }
        ebx = (ebx << 1) | (ebx >> 31);
        ++edi;
    } while (edi < 3);
    return 1;
}
}   // namespace ns_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_80a476fc

// @f4 0x140dd6c90
namespace ns_AIProcess_ForEachEquippedItem_lambda_0024e561 {
namespace BSContainer {
enum ForEachResult {
    kContinue = 0,
    kBreak = 1
};
}

typedef volatile long InterlockedLong;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(reinterpret_cast<InterlockedLong*>(&lock->lockCount), 0, count);
            } else {
                _InterlockedDecrement(reinterpret_cast<InterlockedLong*>(&lock->lockCount));
            }
        }
    }
    BSSpinLock* lock;
};

struct BGSEquipIndex {
    uint32_t index;
};

struct EquippedItemInfo {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct EquippedItem {
    EquippedItemInfo* info;
    uint8_t pad08[0x10];
    BGSEquipIndex equipIndex;
    uint8_t pad1c[0xc];
};

struct EquippedItemArray {
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;

    struct Iterator {
        EquippedItem* current;
        Iterator(EquippedItem* at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        EquippedItem* operator*() const { return current; }
    };

    Iterator begin()
    {
        return Iterator(entryCount.size == 0 ? 0 : static_cast<EquippedItem*>(entries.data));
    }
    Iterator end()
    {
        return Iterator(entryCount.size == 0 ? 0 : static_cast<EquippedItem*>(entries.data) + entryCount.size);
    }
};

struct NiAVObject;

struct Actor {
    NiAVObject* GetFireNode(BGSEquipIndex equipIndex) const throw();
};

struct LambdaHolder {
    Actor* actor;
};

struct Lambda {
    LambdaHolder* holder;
};

class AIProcess {
public:
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const Lambda& arFunctor) const throw();
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess* owner) throw();
EquippedItemArray* AIProcess_GetEquippedItemArray(const AIProcess* owner) throw();

extern "C" NiAVObject* Actor_GetFireNode(Actor* actor, BGSEquipIndex equipIndex) throw();

// src: PC_PDB_2019 0x140dd6c90
BSContainer::ForEachResult AIProcess::ForEachEquippedItem(unsigned char aeFormType, const Lambda& arFunctor) const throw()
{
    BSAutoLock guard(AIProcess_GetEquippedItemArrayLock(this));
    EquippedItemArray* array = AIProcess_GetEquippedItemArray(this);
    BSContainer::ForEachResult result = BSContainer::kBreak;
    if (array) {
        for (EquippedItemArray::Iterator it = array->begin(), end = array->end(); it != end; ++it) {
            EquippedItem* item = *it;
            if (item->info->formType == aeFormType)
                Actor_GetFireNode(arFunctor.holder->actor, item->equipIndex);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_0024e561

// @f4 0x140dd6f10
namespace ns_AIProcess_ForEachEquippedItem_lambda_345806c1 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct AIProcess_140d23300;

struct TESForm {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem {
	TESForm* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray {
	EquippedItem* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor;
};

BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(AIProcess_140d23300* thisPtr);
EquippedItemArray* __fastcall AIProcess_GetEquippedItemArray(AIProcess_140d23300* thisPtr);

BSContainer::ForEachResult __fastcall lambda_05b5fd17_operator_call(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor,
	EquippedItem* arItem);

BSContainer::ForEachResult __fastcall AIProcess_ForEachEquippedItem_lambda_345806c1(
	AIProcess_140d23300* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9& arFunctor)
{
	BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray* pItems = AIProcess_GetEquippedItemArray(thisPtr);
	BSContainer::ForEachResult result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = lambda_05b5fd17_operator_call(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_345806c1

// @f4 0x140dd7100
namespace ns_AIProcess_ForEachEquippedItem_lambda_407bcde5 {
// addr: 0x140dd7100
// src: public symbol name, PC_PDB_2019 0x140dd7100
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct AIProcess_140dd7100;

struct TESForm {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem {
	TESForm* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray {
	EquippedItem* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor;
};

BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(AIProcess_140dd7100* thisPtr);
EquippedItemArray* __fastcall AIProcess_GetEquippedItemArray(AIProcess_140dd7100* thisPtr);

BSContainer::ForEachResult __fastcall lambda_a33f43eb_operator_call(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor,
	EquippedItem* arItem);

BSContainer::ForEachResult __fastcall AIProcess_ForEachEquippedItem_lambda_407bcde5(
	AIProcess_140dd7100* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9& arFunctor)
{
	BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray* pItems = AIProcess_GetEquippedItemArray(thisPtr);
	BSContainer::ForEachResult result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = lambda_a33f43eb_operator_call(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_407bcde5

// @f4 0x140dd7280
namespace ns_AIProcess_ForEachEquippedItem_lambda_55818fe8 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct AIProcess_140d23300;

struct TESForm {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem {
	TESForm* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray {
	EquippedItem* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor;
};

BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(AIProcess_140d23300* thisPtr);
EquippedItemArray* __fastcall AIProcess_GetEquippedItemArray(AIProcess_140d23300* thisPtr);

BSContainer::ForEachResult __fastcall lambda_8f1e6343_operator_call(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor,
	EquippedItem* arItem);

BSContainer::ForEachResult __fastcall AIProcess_ForEachEquippedItem_lambda_55818fe8(
	AIProcess_140d23300* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9& arFunctor)
{
	BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray* pItems = AIProcess_GetEquippedItemArray(thisPtr);
	BSContainer::ForEachResult result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = lambda_8f1e6343_operator_call(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_55818fe8

// @f4 0x140dd7370
namespace ns_AIProcess_ForEachEquippedItem_lambda_5a7c05b1 {
struct EntryTarget {
    char field_00[0x1a];
    uint8_t kind;
};

struct ListEntry {
    EntryTarget* target;
    char field_08[0x20];
};

// A BSTArray<ListEntry> laid out as the engine's arrays are.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListEntry* begin() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data);
    }
    ListEntry* end() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data) + base.size;
    }
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* container);
EntryArray* AIProcess_GetEquippedItemArray(void* container);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target, ListEntry* entry);

int AIProcess_ForEachEquippedItem_lambda_5a7c05b1(void* container, uint8_t kind, void* const* context)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(container);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    EntryArray* entries = AIProcess_GetEquippedItemArray(container);
    if (entries) {
        for (ListEntry& entry : *entries) {
            if (entry.target->kind == kind) {
                BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*context, &entry);
            }
        }
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        uint32_t newCount = lockCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            return newCount + 1;
        }
        _InterlockedDecrement((long*)&lock->lockCount);
    }
    return 1;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_5a7c05b1

// @f4 0x140dd7450
namespace ns_AIProcess_ForEachEquippedItem_lambda_5ce2c1dc {
// AIProcess::ForEachEquippedItem<lambda> from Game/AI/Actor.cpp, written as a plain member taking a named functor
// (the lambda type cannot be named). src: PC_PDB_2019 0x140dd7450
// Under the equipped-items lock, calls the functor for every equipped item whose form has the given type; here the
// functor takes every equipped torch off the actor.

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() const { return size ? (T*)data : 0; }
    T* end() const { return size ? (T*)data + size : 0; }
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    void* vtable;                 // 00
    char pad08[0x12];             // 08
    unsigned char formType;       // 1a
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    uint32_t uiIndex;   // 00
};

struct RemoveTorchFunctor;

// src: PC_PDB_2019 (Actor, reduced)
class Actor
{
    friend struct RemoveTorchFunctor;

protected:
    void RemoveTorch(BGSEquipIndex aEquipIndex) throw();
};

// src: PC_PDB_2019 (EquippedItem)
struct EquippedItem
{
    TESForm* pObject;                  // 00 BGSObjectInstance::pObject
    void* spInstanceData;              // 08 BGSObjectInstance::spInstanceData
    const void* pEquipSlot;            // 10
    BGSEquipIndex equipIndex;          // 18
    void* spData;                      // 20
};

// The lambda's captures: the actor losing its torches.
struct RemoveTorchFunctor
{
    void operator()(const EquippedItem& arItem) const
    {
        pActor->RemoveTorch(arItem.equipIndex);
    }

    Actor* pActor;   // 00
};

// src: PC_PDB_2019 (AIProcess, reduced)
class AIProcess
{
public:
    BSSpinLock* AIProcess_GetEquippedItemArrayLock() const;                        // GetEquippedItemArray (its lock)
    const BSTArray<EquippedItem>* AIProcess_GetEquippedItemArray() const;      // GetEquippedItemArray

    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const RemoveTorchFunctor& arFunctor) const;
};

BSContainer::ForEachResult AIProcess::ForEachEquippedItem(unsigned char aeFormType, const RemoveTorchFunctor& arFunctor) const
{
    BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock();
    if (pLock)
        pLock->Lock();
    const BSTArray<EquippedItem>* pItems = AIProcess_GetEquippedItemArray();
    if (pItems)
    {
        EquippedItem* pItem = !pItems->size ? 0 : (EquippedItem*)pItems->data;
        EquippedItem* pEnd = !pItems->size ? 0 : (EquippedItem*)pItems->data + pItems->size;
        for (; pItem != pEnd; ++pItem)
        {
            if (pItem->pObject->formType == aeFormType)
                arFunctor(*pItem);
        }
    }
    if (pLock)
        pLock->Unlock();
    return BSContainer::kContinue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_5ce2c1dc

// @f4 0x140dd7530
namespace ns_AIProcess_ForEachEquippedItem_lambda_67fe10fa {
struct RecursiveSpinLock
{
    uint32_t owner;
    long depth;

    void Release()
    {
        const long previous = depth;
        if (previous - 1 == 0)
        {
            owner = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, 0, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

void BSSpinLock_Lock(RecursiveSpinLock* lock, uint32_t spinCount);

struct Form
{
    const void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t formDetails;
    uint8_t type;
};

struct Target;

struct FormEntry
{
    Form* form;
    unsigned char entryState[0x10];
    uint32_t flags;
    Target* target;
};

struct FormEntryArray
{
    FormEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    FormEntry* Iterator(uint32_t index)
    {
        if (!count)
        {
            return 0;
        }
        return entries + index;
    }
};

struct Object;
struct FormCollection;
struct FormRegistry;

extern FormRegistry* TaskQueueInterface_pInstance;
RecursiveSpinLock* AIProcess_GetEquippedItemArrayLock(FormCollection* collection);
FormEntryArray* AIProcess_GetEquippedItemArray(FormCollection* collection);
void TaskQueueInterface_QueueAttachTorch(FormRegistry* registry, Object* target, Form* form, uint32_t flags);

uint32_t AIProcess_ForEachEquippedItem_lambda_67fe10fa(FormCollection* collection, uint8_t type, Object* const& target)
{
    RecursiveSpinLock* lock = AIProcess_GetEquippedItemArrayLock(collection);
    if (lock)
    {
        BSSpinLock_Lock(lock, 0);
    }

    FormEntryArray* array = AIProcess_GetEquippedItemArray(collection);
    if (array)
    {
        FormEntry* entry = array->Iterator(0);
        FormEntry* end = array->Iterator(array->count);
        for (FormEntry* current = entry; current != end; ++current)
        {
            Form* form = current->form;
            if (form->type == type)
            {
                TaskQueueInterface_QueueAttachTorch(TaskQueueInterface_pInstance, target, form, current->flags);
            }
        }
    }

    if (lock)
    {
        lock->Release();
    }
    return 1;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_67fe10fa

// @f4 0x140dd7620
namespace ns_AIProcess_ForEachEquippedItem_lambda_6c638dbb {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
	explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { if (lock) BSSpinLock_Lock(lock, 0); }
	~BSAutoLock() throw()
	{
		if (lock)
		{
			uint32_t expected = lock->lockCount;
			uint32_t count = expected - 1;
			if (count == 0)
			{
				lock->owningThread = 0;
				_mm_mfence();
				_InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
			}
			else
			{
				_InterlockedDecrement((long*)&lock->lockCount);
			}
		}
	}

	BSSpinLock* lock;
};

extern float appTimer_fDelta;

struct Target;
void AimModel_Update(Target* target, float value) throw();

struct EntryInfo
{
	char pad00[0x1a];
	uint8_t kind;           // 0x1a
};

struct EntryTarget
{
	char pad00[0x20];
	Target* target;   // 0x20
};

struct Entry
{
	EntryInfo* info;      // 0x00
	char pad08[0x20 - 0x08];
	EntryTarget* owner;   // 0x20
};

struct EntryList
{
	Entry* data;      // 0x00
	uint32_t capacity;          // 0x08
	uint32_t pad0c;
	uint32_t size;              // 0x10

	Entry* begin() { return size == 0 ? 0 : data; }
	Entry* end() { return size == 0 ? 0 : data + size; }
};

struct Owner;
BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* self) throw();
EntryList* AIProcess_GetEquippedItemArray(Owner* self) throw();

int AIProcess_ForEachEquippedItem_lambda_6c638dbb(Owner* self, uint8_t kind)
{
	BSAutoLock guard(AIProcess_GetEquippedItemArrayLock(self));
	EntryList* list = AIProcess_GetEquippedItemArray(self);
	if (list)
	{
		Entry* it = list->begin();
		Entry* last = list->end();
		for (; it != last; ++it)
		{
			if (it->info->kind == kind)
			{
				Target* target = it->owner->target;
				if (target)
					AimModel_Update(target, appTimer_fDelta);
			}
		}
	}
	return 1;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_6c638dbb

// @f4 0x140dd77d0
namespace ns_AIProcess_ForEachEquippedItem_lambda_89d643fa {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6952106a(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_89d643fa(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6952106a(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_89d643fa

// @f4 0x140dd7880
namespace ns_AIProcess_ForEachEquippedItem_lambda_8c842921 {
// The interlocked intrinsics take a pointer to a volatile long.
typedef volatile long InterlockedLong;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((InterlockedLong*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((InterlockedLong*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

struct TypedEntryInfo {
    uint8_t unknown00[0x1a];
    uint8_t type;
};

struct TypedEntry {
    TypedEntryInfo* info;
    uint8_t unknown08[0x20];
};

struct TypedEntryArray {
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;

    struct Iterator {
        TypedEntry* current;
        Iterator(TypedEntry* at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        TypedEntry* operator*() const { return current; }
    };

    Iterator begin() { return Iterator(entryCount.size == 0 ? 0 : static_cast<TypedEntry*>(entries.data)); }
    Iterator end()
    {
        return Iterator(entryCount.size == 0 ? 0 : static_cast<TypedEntry*>(entries.data) + entryCount.size);
    }
};

struct TypedEntrySink {
    void** target;
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* owner) throw();
TypedEntryArray* AIProcess_GetEquippedItemArray(void* owner) throw();
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target, TypedEntry* entry) throw();

// src: reasoned name (under the owner's lock, passes every entry of the given type to the sink's target)
int CollectEntriesOfType(void* owner, uint8_t type, TypedEntrySink* sink)
{
    BSAutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    TypedEntryArray* array = AIProcess_GetEquippedItemArray(owner);
    if (array) {
        for (TypedEntryArray::Iterator it = array->begin(), end = array->end(); it != end; ++it) {
            TypedEntry* entry = *it;
            if (entry->info->type == type)
                BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*sink->target, entry);
        }
    }
    return 1;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_8c842921

// @f4 0x140dd7960
namespace ns_AIProcess_ForEachEquippedItem_lambda_916f0b18 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_333b013a(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_916f0b18(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_333b013a(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_916f0b18

// @f4 0x140dd7a10
namespace ns_AIProcess_ForEachEquippedItem_lambda_b8a506a9 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct AIProcess_140d23300;

struct TESForm {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem {
	TESForm* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray {
	EquippedItem* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor;
};

BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(AIProcess_140d23300* thisPtr);
EquippedItemArray* __fastcall AIProcess_GetEquippedItemArray(AIProcess_140d23300* thisPtr);

BSContainer::ForEachResult __fastcall lambda_8d7d4a04_operator_call(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor,
	EquippedItem* arItem);

BSContainer::ForEachResult __fastcall AIProcess_ForEachEquippedItem_lambda_b8a506a9(
	AIProcess_140d23300* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9& arFunctor)
{
	BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray* pItems = AIProcess_GetEquippedItemArray(thisPtr);
	BSContainer::ForEachResult result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = lambda_8d7d4a04_operator_call(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_b8a506a9

// @f4 0x140dd7ce0
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_ce679d6a {
struct InventoryLists;
struct ReadWriteLock;
struct InventoryEntry;

void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_47a53347(InventoryLists* lists, InventoryEntry* const& entry);

struct Inventory
{
    InventoryLists& GetLists()
    {
        return *reinterpret_cast<InventoryLists*>(reinterpret_cast<uint8_t*>(this) + 0x58);
    }

    ReadWriteLock* GetLock()
    {
        return reinterpret_cast<ReadWriteLock*>(reinterpret_cast<uint8_t*>(this) + 0x78);
    }
};

struct InventoryOwner
{
    Inventory* GetInventory()
    {
        return *reinterpret_cast<Inventory**>(reinterpret_cast<uint8_t*>(this) + 0xf8);
    }
};

struct InventoryReadScope
{
    ReadWriteLock* lock;

    void Enter(Inventory* inventory)
    {
        lock = inventory->GetLock();
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

void TESObjectREFR_ForEachEquippedItem_lambda_ce679d6a(InventoryOwner* owner, InventoryEntry* entry)
{
    Inventory* inventory = owner->GetInventory();
    if (inventory)
    {
        InventoryEntry* entryToAdd = entry;
        InventoryReadScope scope;
        scope.Enter(inventory);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_47a53347(&inventory->GetLists(), entryToAdd);
        scope.Leave();
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_ce679d6a

// @f4 0x140dd7d30
namespace ns_AIProcess_ForEachEquippedItem_lambda_d7252f00 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct AIProcess_140d23300;

struct TESForm {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem {
	TESForm* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray {
	EquippedItem* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor;
};

BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(AIProcess_140d23300* thisPtr);
EquippedItemArray* __fastcall AIProcess_GetEquippedItemArray(AIProcess_140d23300* thisPtr);

BSContainer::ForEachResult __fastcall lambda_f6f6bef4_operator_call(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor,
	EquippedItem* arItem);

BSContainer::ForEachResult __fastcall AIProcess_ForEachEquippedItem_lambda_d7252f00(
	AIProcess_140d23300* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9& arFunctor)
{
	BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray* pItems = AIProcess_GetEquippedItemArray(thisPtr);
	BSContainer::ForEachResult result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = lambda_f6f6bef4_operator_call(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_d7252f00

// @f4 0x140dd7e20
namespace ns_AIProcess_ForEachEquippedItem_lambda_db9b5a7e {
// Holds the spin lock (if any) for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock)
    {
        if (lock)
            lock->Lock();
    }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Target
{
    char pad00[0x1a];
    uint8_t type;                   // 0x1a
};

struct Handler
{
    void EquippedWeaponData_ReleaseSounds(int arg) throw();
};

struct Entry
{
    Target* target;       // 0x00
    char pad08[0x18];
    Handler* handler;     // 0x20
};

struct EntryArray
{
    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }

    Entry* data;          // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10
};

struct Owner
{
    BSSpinLock* AIProcess_GetEquippedItemArrayLock() throw();
    EntryArray* AIProcess_GetEquippedItemArray() throw();

    int AIProcess_ForEachEquippedItem_lambda_db9b5a7e(uint8_t type);
};

// Under the owner's lock, notifies the handler of every entry whose target has this type.
int Owner::AIProcess_ForEachEquippedItem_lambda_db9b5a7e(uint8_t type)
{
    BSAutoLock guard(AIProcess_GetEquippedItemArrayLock());
    EntryArray* entries = AIProcess_GetEquippedItemArray();
    if (entries)
    {
        Entry* it = entries->begin();
        Entry* last = entries->end();
        for (; it != last; ++it)
        {
            if (it->target->type == type)
                it->handler->EquippedWeaponData_ReleaseSounds(0);
        }
    }
    return 1;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_db9b5a7e

// @f4 0x140dd7f00
namespace ns_AIProcess_ForEachEquippedItem_lambda_e166874b {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7207c04f(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_e166874b(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7207c04f(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_e166874b

// @f4 0x140dd80a0
namespace ns_AIProcess_ForEachEquippedItem_lambda_f3301b1a {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dee7d91d(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_f3301b1a(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dee7d91d(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_f3301b1a

// @f4 0x140dd8150
namespace ns_AIProcess_ForEachEquippedItem_lambda_f6a63d52 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1bb1f159(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_f6a63d52(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1bb1f159(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_f6a63d52

// @f4 0x140dd83e0
namespace ns_TESObjectREFR_ForEachEquippedItem_ActorUtils_ArmorRatingVisitor {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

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

struct Entry {
    void* first;
    void* second;
};

struct EntryList {
    uint8_t unk00[0x58];
    Entry* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline Entry* Begin() { return !count ? 0 : entries; }
    inline Entry* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_u_int(Entry* entry, void* filter) throw();
uint32_t ActorUtils_ArmorRatingVisitorBase_operator_call(EntryVisitor* visitor, Entry* entry, uint32_t index) throw();

class TESObjectREFR
{
public:
    uint8_t pad00[0xf8];
    EntryList* pInventoryList;

    template <class F> void ForEachEquippedItem(F& arFunctor) const;
};

namespace ActorUtils
{
    class ArmorRatingVisitorBase
    {
    public:
        uint8_t pad00[0x20];
    };

    class ArmorRatingVisitor : public ArmorRatingVisitorBase
    {
    public:
        uint8_t FoundArmorA[0x20];
    };
}

// src: PC_PDB_2019 0x140dd83e0
template <class F> void TESObjectREFR::ForEachEquippedItem(F& arFunctor) const
{
    EntryList* list = pInventoryList;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { Entry* p; } it;
    it.p = list->Begin();
    Entry* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_u_int(it.p, 0)) {
            if (ActorUtils_ArmorRatingVisitorBase_operator_call((EntryVisitor*)&arFunctor, it.p, (uint32_t)-1) != 1)
                break;
        }
    }
}

template void TESObjectREFR::ForEachEquippedItem<ActorUtils::ArmorRatingVisitor>(ActorUtils::ArmorRatingVisitor&) const;
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_ActorUtils_ArmorRatingVisitor

// @f4 0x140dd8490
namespace ns_TESObjectREFR_ForEachEquippedItem_CalcEquippedWeightFunctor {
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
struct Entry140dd8490 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    Entry140dd8490* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline Entry140dd8490* Begin() { return !count ? 0 : entries; }
    inline Entry140dd8490* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_u_int(Entry140dd8490* entry, void* filter) throw();
uint32_t CalcEquippedWeightFunctor_operator_call(EntryVisitor* visitor, Entry140dd8490* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* visitor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { Entry140dd8490* p; } it;
    it.p = list->Begin();
    Entry140dd8490* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_u_int(it.p, 0)) {
            if (CalcEquippedWeightFunctor_operator_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_CalcEquippedWeightFunctor

// @f4 0x140dd8540
namespace ns_TESObjectREFR_ForEachEquippedItem_GetClothingValueVisitor {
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
struct Entry140dd8540 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    Entry140dd8540* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline Entry140dd8540* Begin() { return !count ? 0 : entries; }
    inline Entry140dd8540* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_u_int(Entry140dd8540* entry, void* filter) throw();
uint32_t GetClothingValueVisitor_operator_call(EntryVisitor* visitor, Entry140dd8540* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* visitor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { Entry140dd8540* p; } it;
    it.p = list->Begin();
    Entry140dd8540* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_u_int(it.p, 0)) {
            if (GetClothingValueVisitor_operator_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_GetClothingValueVisitor

// @f4 0x140dd85f0
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_05b5fd17 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_345806c1(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_05b5fd17(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_345806c1(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_05b5fd17

// @f4 0x140dd8610
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_18c83139 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_b991f485(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_18c83139(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_b991f485(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_18c83139

// @f4 0x140dd8630
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_227351bf {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_ea6aa37b(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_227351bf(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_ea6aa37b(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_227351bf

// @f4 0x140dd8650
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_25d22f8b {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_085c1c85(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_25d22f8b(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_085c1c85(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_25d22f8b

// @f4 0x140dd8670
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_27e767d5 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_bc7914cb(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_27e767d5(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_bc7914cb(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_27e767d5

// @f4 0x140dd8690
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_299ca26b {
// Stand-in (Q5 flagged until include/ has the class).
class Rel {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_333b013a(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_299ca26b(Rel* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel* obj = (Rel*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_333b013a(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_299ca26b

// @f4 0x140dd8730
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_2bf67c7c {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_fd48fa0c(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_2bf67c7c(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_fd48fa0c(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_2bf67c7c

// @f4 0x140dd8750
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_377511b3 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_6c638dbb(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_377511b3(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_6c638dbb(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_377511b3

// @f4 0x140dd8770
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_3c1d99f4 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1bb1f159(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_3c1d99f4(Rel* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel* obj = (Rel*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1bb1f159(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_3c1d99f4

// @f4 0x140dd8810
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_41e2e89f {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_8c842921(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_41e2e89f(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_8c842921(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_41e2e89f

// @f4 0x140dd8830
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_5f10216f {
// Stand-in (Q5 flagged until include/ has the class).
class Rel {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7207c04f(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_5f10216f(Rel* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel* obj = (Rel*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_7207c04f(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_5f10216f

// @f4 0x140dd88d0
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_620db403 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_78a1ec2e(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_620db403(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_78a1ec2e(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_620db403

// @f4 0x140dd88f0
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_74ec4ce6 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_db9b5a7e(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_74ec4ce6(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_db9b5a7e(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_74ec4ce6

// @f4 0x140dd8910
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_765c7404 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6952106a(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_765c7404(Rel* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel* obj = (Rel*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6952106a(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_765c7404

// @f4 0x140dd89b0
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_777d0212 {
void AIProcess_ForEachEquippedItem_lambda_04f11981(void* owner, uint8_t eventType, void** eventData);

void AIProcess_ForEachEquippedWeapon_lambda_777d0212(void* owner, void* eventData)
{
    void* data = eventData;
    AIProcess_ForEachEquippedItem_lambda_04f11981(owner, 0x2b, &data);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_777d0212

// @f4 0x140dd89d0
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_8c509d59 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

// Holds a spin lock (when there is one) for the scope; the release clears the owner on the last level.
struct OptionalSpinLockGuard
{
    explicit OptionalSpinLockGuard(BSSpinLock* l) : lock(l)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }
    ~OptionalSpinLockGuard()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct EntryOwner;
struct EntryContainer;
struct EntryKey;

// Match criteria handed to the container's visit.
struct EntryMatcher
{
    const uint8_t* type;
    EntryKey* const* key;
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(EntryOwner* owner) throw();
EntryContainer* AIProcess_GetEquippedItemArray(EntryOwner* owner) throw();
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dee7d91d(EntryContainer* container, EntryMatcher* matcher) throw();

// Under the owner's lock, visits its entries with type 0x2b and the given key; 1 when there are none.
uint32_t AIProcess_ForEachEquippedWeapon_lambda_8c509d59(EntryOwner* owner, EntryKey* key)
{
    EntryKey* target = key;
    uint8_t type = 0x2b;
    OptionalSpinLockGuard guard(AIProcess_GetEquippedItemArrayLock(owner));
    EntryContainer* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        EntryMatcher matcher = { &type, &target };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dee7d91d(container, &matcher);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_8c509d59

// @f4 0x140dd8a70
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_8d7d4a04 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_b8a506a9(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_8d7d4a04(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_b8a506a9(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_8d7d4a04

// @f4 0x140dd8a90
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_8f1e6343 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_55818fe8(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_8f1e6343(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_55818fe8(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_8f1e6343

// @f4 0x140dd8ab0
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_95afeccb {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_0024e561(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_95afeccb(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_0024e561(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_95afeccb

// @f4 0x140dd8ad0
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_a33f43eb {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_407bcde5(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_a33f43eb(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_407bcde5(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_a33f43eb

// @f4 0x140dd8af0
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_f19ded63 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_3560a192(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_f19ded63(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_3560a192(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_f19ded63

// @f4 0x140dd8b10
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_f6f6bef4 {
// Typed setter: forwards the value by address under key 0x2B.

struct KeyedStore
{
	void* AIProcess_ForEachEquippedItem_lambda_d7252f00(uint8_t a_key, const void* a_value);
	void* AIProcess_ForEachEquippedWeapon_lambda_f6f6bef4(void* a_value);
};

void* KeyedStore::AIProcess_ForEachEquippedWeapon_lambda_f6f6bef4(void* a_value)
{
	void* value = a_value;
	return AIProcess_ForEachEquippedItem_lambda_d7252f00(0x2B, &value);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_f6f6bef4

// @f4 0x140dd8b30
namespace ns_BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor {
class TESObjectREFR;

template <unsigned A, unsigned B>
class BSUntypedPointerHandle
{
public:
    uint32_t bits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->bits = 0; }

};

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOriginalReferenceHandle() const throw();
};

struct HandleRefObject
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct TESObjectREFR_140dd8b30
{
    char pad00[0x14];
    uint32_t formID;                  // 0x14
    char pad18[8];
    HandleRefObject handleRefObject;   // 0x20
};

struct SmartPtr
{
    TESObjectREFR_140dd8b30* ptr;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t* handle, SmartPtr* out) throw();

struct ListNode
{
    char pad00[0x10];
    ListNode* next;         // 0x10
    ExtraDataList* list;              // 0x18
};

struct Query
{
    char pad00[8];
    uint32_t id;                      // 0x08
    uint8_t found;                    // 0x0c
};

struct Owner
{
    char pad00[8];
    ListNode* head;         // 0x08

    int BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor(Query* query);
};

int Owner::BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor(Query* query)
{
    int result = 1;
    ListNode* node = head;
    do
    {
        if (!node)
            break;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle = node->list->GetOriginalReferenceHandle();
        if (handle.bits != BSUntypedPointerHandle_21_5_hNull)
        {
            SmartPtr sp;
            sp.ptr = 0;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&handle.bits, &sp);
            TESObjectREFR_140dd8b30* refr = sp.ptr;
            if (refr)
            {
                if (refr->formID == query->id)
                    query->found = 1;
                HandleRefObject* o = &refr->handleRefObject;
                if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                    o->DeleteThis();
            }
        }
        node = node->next;
        result = query->found == 0;
    } while (result == 1);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor

// @f4 0x140dd8be0
namespace ns_TESDataHandler_ForEachFormOfType_FindNPCActorInFactionFunctor {
struct Form;
struct ReferenceVisitor;

uint32_t FindNPCActorInFactionFunctor_operator_call(ReferenceVisitor* visitor, Form* entry);

struct FormArray
{
    Form** entries;
    size_t capacity;
    uint32_t count;

    Form** GetIterator(uint32_t index) const
    {
        Form** iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

struct CellFormLists
{
    uint8_t cellState[0x68];
    FormArray lists[1];
};

void TESDataHandler_ForEachFormOfType_FindNPCActorInFactionFunctor(const CellFormLists* cell, int32_t category, ReferenceVisitor* visitor)
{
    const FormArray& list = cell->lists[category];
    Form** current = list.GetIterator(0);
    Form** end = list.GetIterator(list.count);
    while (current != end)
    {
        Form* entry = *current;
        if (entry && FindNPCActorInFactionFunctor_operator_call(visitor, entry) == 0)
        {
            break;
        }
        ++current;
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_FindNPCActorInFactionFunctor

// @f4 0x140dd8c50
namespace ns_TESDataHandler_ForEachFormOfType_lambda_90a2a01d {
enum ENUM_FORM_ID
{
};

class TESForm
{
public:
	char pad000[0x16c];
	unsigned int uiFlags;
	bool IsExcluded() const { return ((uiFlags >> 1) & 1) != 0; }
	int iTypeValue;
};

class FormVisitor
{
public:
	virtual void V00();
	virtual void Visit(TESForm* apForm);
};

class VisitorOwner
{
public:
	char pad00[0x58];
	FormVisitor Visitor;
};

template <class T> struct BSTArray
{
	typedef T* iterator;
	iterator begin() { return !size ? 0 : data; }
	iterator end() { return !size ? 0 : data + size; }

	T* data;
	unsigned int capacity;
	unsigned int pad0c;
	unsigned int size;
};

// The lambda from Actor.cpp: visits each form whose value matches the wanted one (10 matches all) unless flagged.
struct ActorFormLambda
{
	void operator()(TESForm* apForm) const
	{
		if (apForm && (*piWanted == 10 || apForm->iTypeValue == *piWanted) && !apForm->IsExcluded())
			(*ppOwner)->Visitor.Visit(apForm);
	}

	const int* piWanted;
	VisitorOwner** ppOwner;
};

class TESDataHandler
{
public:
	template <class F> void ForEachFormOfType(ENUM_FORM_ID aeType, const F& arFunc)
	{
		for (auto& pForm : pFormArrayA[aeType])
			arFunc(pForm);
	}

	char pad00[0x68];
	BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x140dd8c50 (Game/AI/Actor.cpp)
template void TESDataHandler::ForEachFormOfType<ActorFormLambda>(ENUM_FORM_ID aeType, const ActorFormLambda& arFunc);
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_90a2a01d

// @f4 0x140dd8cf0
namespace ns_TESDataHandler_ForEachFormOfType_lambda_a1e9fbd1 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int lambda_e91425d5_operator_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_lambda_a1e9fbd1(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (lambda_e91425d5_operator_call(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_a1e9fbd1

// @f4 0x140dd8d90
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f5c7c855 {
// BSTScatterTableBase_ForEachImpl_lambda_f5c7c855: hands every entry of a scatter table (a 32-bit key and a reference handle) to the visitor
// (lambda_f5c7c855_operator_call), stopping early when it answers anything but 1 (go on). The handle goes by value, so the call gets
// a copy. The table, its iterator and the handle are private stand-ins in own words (BSTScatterTable in CommonLibF4
// BSTHashMap.h, the handle after CommonLibF4 BSPointerHandle.h) until include/ has them.

// A reference handle, copied through its copy constructor.
class ReferenceHandle
{
public:
    ReferenceHandle(const ReferenceHandle& other) : _handle(other._handle) {}

    uint32_t _handle;
};

// True while an iterator is inside the entry array on an unused entry.
template <class Entry>
inline bool IsEmptySlot(const Entry* entry, const Entry* end)
{
    return entry < end && entry->next == 0;
}

class EntryVisitor
{
public:
    uint32_t lambda_f5c7c855_operator_call(uint32_t key, ReferenceHandle value) const;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        ReferenceHandle value;
        Entry* next;
    };

    struct Iterator
    {
        Iterator& operator++()
        {
            do
                ++entry;
            while (entry < last && !entry->next);
            return *this;
        }

        Entry* entry;
        Entry* last;
    };

    Iterator begin() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries;
            it.last = entries + capacity;
            while (IsEmptySlot(it.entry, it.last))
                ++it.entry;
        }
        return it;
    }

    Iterator end() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries + capacity;
            it.last = entries + capacity;
        }
        return it;
    }

    void BSTScatterTableBase_ForEachImpl_lambda_f5c7c855(const EntryVisitor& visitor) const;

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint8_t unknown008[0x18];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_ForEachImpl_lambda_f5c7c855(const EntryVisitor& visitor) const
{
    Iterator it = begin();
    Iterator last = end();
    uint32_t result = 1;
    for (; it.entry != last.entry && result == 1; ++it)
        result = visitor.lambda_f5c7c855_operator_call(it.entry->key, it.entry->value);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f5c7c855

// @f4 0x140dd8e40
namespace ns_BSTScatterTableBase_ForEachImpl_ProcessDamageImpactsVisitor {
extern "C" uint32_t ProcessDamageImpactsVisitor_operator_call(void* visitor, uint64_t key, uint64_t val);

struct _140dd8e40_Entry {
    uint64_t key;
    uint64_t val;
    _140dd8e40_Entry* next;
};

struct _140dd8e40_Iter {
    _140dd8e40_Entry* cur;
    _140dd8e40_Entry* end;

    _140dd8e40_Iter(_140dd8e40_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140dd8e40_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140dd8e40_Entry* entries;

    _140dd8e40_Iter Begin() const {
        return _140dd8e40_Iter(entries, cap);
    }

    _140dd8e40_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void _140dd8e40_TraverseEntries(_140dd8e40_Table* table, void* visitor) {
    _140dd8e40_Iter it = table->Begin();
    _140dd8e40_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = ProcessDamageImpactsVisitor_operator_call(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_ProcessDamageImpactsVisitor

// @f4 0x140dd8f50
namespace ns_TESObjectREFR_ForEachInteraction_lambda_21e7ff94 {
void* TESObjectREFR_GetInteractionExtra(void* self);
void ExtraInteraction_ForEach_lambda_21e7ff94(void* object, void* argument);

void TESObjectREFR_ForEachInteraction_lambda_21e7ff94(void* self, void* argument)
{
    void* object = TESObjectREFR_GetInteractionExtra(self);
    if (object)
        ExtraInteraction_ForEach_lambda_21e7ff94(object, argument);
}
}   // namespace ns_TESObjectREFR_ForEachInteraction_lambda_21e7ff94

// @f4 0x140dd8f80
namespace ns_TESObjectREFR_ForEachInteraction_lambda_8fcb0e5b {
void* TESObjectREFR_GetInteractionExtra(void* self);
void ExtraInteraction_ForEach_lambda_8fcb0e5b(void* target, void* arg);

void TESObjectREFR_ForEachInteraction_lambda_8fcb0e5b(void* self, void* arg)
{
    void* target = TESObjectREFR_GetInteractionExtra(self);
    if (target)
        ExtraInteraction_ForEach_lambda_8fcb0e5b(target, arg);
}
}   // namespace ns_TESObjectREFR_ForEachInteraction_lambda_8fcb0e5b

// @f4 0x140dd9570
#pragma push_macro("BGSListForm_140dd9570")
#pragma push_macro("TESForm_140dd9570")
namespace ns_BGSKeywordForm_ForEachKeyword_lambda_3c5f421d {
// addr: 0x140dd9570
// src: reasoned, PC_PDB_2019 0x140dd9570
// BGSKeywordForm::ForEachKeyword with the race keyword list lambda: records whether a keyword of the form is in
// the list, stops at the first hit, then also checks the default keyword.

#define BGSListForm_140dd9570 BGSListForm
#define TESForm_140dd9570 TESForm

class TESForm_140dd9570;

class BGSKeyword;

class BGSListForm_140dd9570
{
public:
    int GetItemIndex(const TESForm_140dd9570* apForm) const;
};

struct ActorRace
{
    uint8_t pad[0xc8];
    BGSListForm_140dd9570* pList;
};

struct Actor
{
    uint8_t pad[0x330];
    ActorRace* pRace;

    BGSListForm_140dd9570* GetList() const { return pRace->pList; }
};

struct KeywordFunc
{
    bool* pResult;
    Actor* pActor;

    int operator()(const BGSKeyword* apKeyword) const
    {
        *pResult = apKeyword && pActor->GetList()->GetItemIndex((const TESForm_140dd9570*)apKeyword) >= 0;
        return *pResult ? 0 : 1;
    }
};

class BGSKeywordForm_140dd9570
{
public:
    virtual ~BGSKeywordForm_140dd9570();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual BGSKeyword* GetDefaultKeyword() const;

    void* pad08;
    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;

    void BGSKeywordForm_ForEachKeyword_lambda_3c5f421d(const KeywordFunc& arFunc) const;
};

void BGSKeywordForm_140dd9570::BGSKeywordForm_ForEachKeyword_lambda_3c5f421d(const KeywordFunc& arFunc) const
{
    for (unsigned int i = 0; i < uiNumKeywords; ++i)
    {
        if (arFunc(pKeywordsA[i]) == 0)
            i = uiNumKeywords;
    }
    BGSKeyword* pDefault = GetDefaultKeyword();
    if (pDefault)
        arFunc(pDefault);
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword_lambda_3c5f421d
#pragma pop_macro("BGSListForm_140dd9570")
#pragma pop_macro("TESForm_140dd9570")

// @f4 0x140dd9640
namespace ns_BGSKeywordForm_ForEachKeyword_lambda_d9bb3bad {
extern "C" void AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(void* a, void** b);

struct Cls {
    void* vtable;
    uint8_t unk08[8];
    void** data;
    uint32_t count;
};

extern "C" void BGSKeywordForm_ForEachKeyword_lambda_d9bb3bad(Cls* self, void** out)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* item = self->data[i];
            void* local = item;
            if (item != nullptr) {
                AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(*out, &local);
            }
            ++i;
        } while (i < self->count);
    }
    void** vtbl = static_cast<void**>(self->vtable);
    void* result = reinterpret_cast<void*(*)(Cls*)>(vtbl[7])(self);
    if (result != nullptr) {
        void* local = result;
        AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(*out, &local);
    }
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword_lambda_d9bb3bad

// @f4 0x140dd96c0
namespace ns_Actor_ForEachMagicCaster_ClearMagicNodeVisitor {
struct Subsystem {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
};

struct SubsystemHost {
    char pad000[0x3c8];
    Subsystem* subsystems[4];
};

void Actor_ForEachMagicCaster_ClearMagicNodeVisitor(SubsystemHost* host)
{
    Subsystem** slot = host->subsystems;
    uint64_t remaining = 4;
    do {
        Subsystem* subsystem = *slot;
        if (subsystem != 0) {
            subsystem->unk80();
        }
        ++slot;
        --remaining;
    } while (remaining != 0);
}
}   // namespace ns_Actor_ForEachMagicCaster_ClearMagicNodeVisitor

// @f4 0x140dd9700
namespace ns_Actor_ForEachMagicCaster_FinishLoadGameMagicCasterVisitor {
class Handler;

class Handler
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8(void* event);
};

struct HandlerSet
{
    uint8_t unk000[0x3c8];
    Handler* handlers[4];
};

void Actor_ForEachMagicCaster_FinishLoadGameMagicCasterVisitor(HandlerSet* self, void** event)
{
    for (int i = 0; i < 4; ++i)
    {
        Handler* handler = self->handlers[i];
        if (handler != 0)
            handler->unkd8(*event);
    }
}
}   // namespace ns_Actor_ForEachMagicCaster_FinishLoadGameMagicCasterVisitor

// @f4 0x140dd9880
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_3c472706 {
struct Target
{
    uint8_t unk00[0xb1];
    uint8_t flag;
    uint8_t unkb2[0x16];
    void* argument;
};

struct Level
{
    uint8_t unk00[0x330];
    Target* target;
};

struct Context
{
    Level* level;
    uint8_t* result;
};

struct Object
{
    uint8_t unk00[0x1a];
    uint8_t kind;
};

struct Element
{
    Object* object;
    uint64_t unk08;
};

struct Object2
{
    Element* data;
    uint8_t unk08[8];
    uint32_t count;
};

int BGSListForm_GetItemIndex(void* argument, Object* object);

void BGSTypedFormValuePair_ForEachPair_lambda_3c472706(Context* context, Object2* array)
{
    if (array == 0)
        return;

    uint32_t count = array->count;
    Element* end = 0;
    Element* begin = 0;
    if (count != 0) {
        begin = array->data;
        end = begin + count;
    }

    for (Element* element = begin; element != end; ++element) {
        Object* object = element->object;
        if (object != 0 && object->kind == 8) {
            if (BGSListForm_GetItemIndex(context->level->target->argument, object) >= 0) {
                Target* target = context->level->target;
                uint8_t* out = context->result;
                *out = (target->flag == 0);
                return;
            }
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_3c472706

// @f4 0x140dd9930
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_ca9b9bcf {
extern float real_3f800000;
extern float real_bf800000;

struct Item
{
    char pad[0x1a];
    uint8_t type;           // 0x1a
};

class Sink
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void Apply(uint32_t flag, Item* item, float value);
};

struct Target
{
    char pad[0x58];
    Sink sink;    // 0x58
};

struct Entry
{
    Item* item;   // 0x00
    uint32_t count;         // 0x08
    uint32_t pad0c;
};

struct EntryArray
{
    Entry* data;  // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

struct Owner
{
    Target* target;   // 0x00
    bool* useFirst;             // 0x08

    void BGSTypedFormValuePair_ForEachPair_lambda_ca9b9bcf(EntryArray* entries);
};

void Owner::BGSTypedFormValuePair_ForEachPair_lambda_ca9b9bcf(EntryArray* entries)
{
    if (!entries)
        return;
    Entry* it = entries->begin();
    Entry* last = entries->end();
    if (it != last)
    {
        float scaleA = real_3f800000;
        float scaleB = real_bf800000;
        for (; it != last; ++it)
        {
        Item* item = it->item;
        uint32_t count = it->count;
        if (item && item->type == 0x62 && count)
        {
            float scale = *useFirst ? scaleA : scaleB;
            target->sink.Apply(1, item, (float)count * scale);
        }
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_ca9b9bcf

// @f4 0x140dd99f0
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_f97533fe {
// BGSTypedFormValuePair::ForEachPair<<lambda_a2a3701dddf765035b85d4cc8f7f87d3> > (src: PC_PDB_2019 0x140ca8dd0)
class TESForm
{
public:
    char pad[0x1a];
    unsigned char formType;   // +0x1a
};

class ActorValueOwner
{
public:
    virtual void Fn00();
    virtual void Fn01();
    virtual void Fn02();
    virtual void Fn03();
    virtual void Fn04();
    virtual void Fn05();
    virtual void ModActorValue(int aeModifier, TESForm* apActorValue, float afDelta); // slot 6
};

struct Owner
{
    char pad[0x58];
    ActorValueOwner kValues;  // +0x58
};

struct SharedVal
{
    TESForm* pForm;           // +0x00
    unsigned int uiValue;     // +0x08
    unsigned int pad0c;
};

template <class T> class PairArray
{
public:
    T* begin() const { return size == 0 ? NULL : (T*)data; }
    T* end() const { return size == 0 ? NULL : (T*)data + size; }
    void* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};


struct Lambda
{
    Owner* pOwner;
    const bool* pbAdd;
    void operator()(TESForm* apForm, unsigned int auiValue) const
    {
        pOwner->kValues.ModActorValue(1, apForm, (float)auiValue * (*pbAdd ? 1.0f : -1.0f));
    }
};

void BGSTypedFormValuePair_ForEachPair_lambda_f97533fe(const Lambda& arFunc, const PairArray<SharedVal>* apArray)
{
    if (apArray)
    {
        for (SharedVal* it = apArray->begin(), *last = apArray->end(); it != last; ++it)
        {
            TESForm* pForm = it->pForm;
            unsigned int uiValue = it->uiValue;
            if (pForm && pForm->formType == 0x62 && uiValue)
                arFunc(pForm, uiValue);
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_f97533fe

// @f4 0x140dd9ab0
namespace ns_BGSBodyPartData_ForEachPart_lambda_af75cfe1 {
uint64_t BGSBodyPart_RemoveOnCrippleArtObject(uint64_t, uint64_t);

void BGSBodyPartData_ForEachPart_lambda_af75cfe1(uint64_t arg1, uint64_t arg2)
{
    uint64_t loopValue1 = arg1 + 0x58;
    uint64_t loopValue2 = static_cast<uint64_t>(0x1a);
    for (;;) {
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(loopValue1);
        if (!(value321 == 0)) {
            const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg2);
            BGSBodyPart_RemoveOnCrippleArtObject(value321, value401);
        }
        loopValue1 = (loopValue1 + 8);
        loopValue2 = (loopValue2 - 1);
        if (!(loopValue2 != 0)) {
            break;
        }
    }
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_af75cfe1

// @f4 0x140dd9b00
namespace ns_BGSBodyPartData_ForEachPart_lambda_bc9255b1 {
class Actor;
class HitData;
class BGSObjectInstance;

class BGSBodyPart {
public:
    unsigned char pad0[0x100];
    void* m100;
    unsigned char pad104[0xc];
    unsigned char m114;
    unsigned char m115;
};

class Block {
public:
    uint32_t values[0x20];
    Block* next;
};

class LimbSet {
public:
    unsigned char pad0[8];
    Block* m8;
    unsigned char pad10[8];
    Block* m18;
    unsigned char pad20[8];
    uint32_t* m28;
    uint32_t* m30;
};

class Visitor {
public:
    LimbSet* m0;
    unsigned char* m8;
    bool* m10;
    bool* m18;
    bool* m20;
    Actor* m28;
    const HitData* m30;
    const BGSObjectInstance* m38;
    bool* m40;
    Actor* m48;
};

class BGSBodyPartData {
public:
    unsigned char pad0[0x58];
    BGSBodyPart* pPartArray[26];

    void ForEachPart(const Visitor& arFunctor);
};

void CheckLimbExplodeOrDismember(Actor*, const BGSBodyPart*, const HitData&, const BGSObjectInstance&, bool, bool&, bool&);
extern "C" void lambda_7773402c_operator_call(Actor*, BGSBodyPart*, bool, bool, bool, bool);

struct Range {
    uint32_t* begin;
    Block* block;
    Range(uint32_t* b, Block* p) : begin(b), block(p) {}
};

static inline uint32_t* AdjustEnd(Block* pBlock, uint32_t* pEnd) {
    if (pBlock != 0 && (char*)pEnd >= (char*)pBlock + 0x80) {
        if (pBlock->next != 0) pEnd = (uint32_t*)pBlock->next;
    }
    return pEnd;
}

// src: PC_PDB_2019 0x140dd9b00
void BGSBodyPartData::ForEachPart(const Visitor& arFunctor) {
    void* zero = 0;
    BGSBodyPart** pPart = pPartArray;
    uint64_t count = 26;
    do {
        BGSBodyPart* part = *pPart;
        if (part != zero && part->m115 != 0 && part->m100 != zero) {
            LimbSet* set = arFunctor.m0;
            uint32_t value = part->m115;
            const Range& range = (set->m30 == set->m28)
                ? Range(AdjustEnd(set->m18, set->m28), (Block*)zero)
                : Range(set->m8 != zero ? set->m30 : (uint32_t*)zero, set->m8);
            uint32_t* end = AdjustEnd(set->m18, set->m28);
            uint32_t* it = range.begin;
            Block* block = range.block;
            bool found;
            for (;;) {
                if (it == end) {
                    found = false;
                    break;
                }
                if (*it == value) {
                    found = true;
                    break;
                }
                ++it;
                if ((char*)it < (char*)block + 0x80) continue;
                block = block->next;
                if (block != zero) it = (uint32_t*)block;
            }
            bool enabled = *arFunctor.m8 == 0 || (part->m114 & 0x10) != 0;
            if (!found && enabled) {
                *arFunctor.m10 = false;
                *arFunctor.m18 = *arFunctor.m20;
                CheckLimbExplodeOrDismember(arFunctor.m28, part, *arFunctor.m30, *arFunctor.m38,
                                            *arFunctor.m40, *arFunctor.m18, *arFunctor.m10);
                lambda_7773402c_operator_call(arFunctor.m48, part, *arFunctor.m18, *arFunctor.m10,
                              *arFunctor.m20, *arFunctor.m40);
            }
        }
        ++pPart;
        --count;
    } while (count != 0);
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_bc9255b1

// @f4 0x140dd9cd0
namespace ns_Projectile_Manager_ForEachProjectile_lambda_efdc1428 {
// src: PC_PDB_2019 (projectile array element type)
class Projectile;
class HandleManager;
class TESObjectREFR;

template <class Object, class Manager>
class BSPointerHandleManagerInterface;

template <class HandleInterface>
class BSPointerHandleSmartPointer {
public:
    TESObjectREFR* const& GetReference() const { return reference; }

private:
    TESObjectREFR* reference;
};

// src: PC_PDB_2019 (iterator type returned by array removal)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}

    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

private:
    T* item;
};

// src: PC_PDB_2019 (collector result type, continuation value inferred from traversal)
enum class ForEachResult { Continue = 1 };

// src: PC_PDB_2019 (projectile array layout and ForEach member)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size)
            first = static_cast<T*>(this->data);
        return BSTArrayIterator<T>(first);
    }

    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(!size ? nullptr : static_cast<T*>(this->data) + size);
    }

    template <class Functor>
    ForEachResult ForEach(Functor& visit)
    {
        // Q14: Bind the starting iterator to its temporary for the duration of the traversal.
        auto&& current = begin();
        const auto last = end();
        for (; current != last; ++current) {
            const auto result = visit(*current);
            if (result != ForEachResult::Continue)
                return result;
        }
        return ForEachResult::Continue;
    }
};

// src: PC_PDB_2019 (manager base)
template <class T>
struct BSTSingletonSDM {
    uint8_t singletonBasePad;
};

// Q14: the functor is a lambda in the original (its type name cannot be spelled); this stand-in calls its
// operator() at 0x140dcc830 by the placeholder name.
class Lambda {
public:
    ForEachResult lambda_efdc1428_operator_call(TESObjectREFR* const& reference) const throw(); // Q14: The lambda has no unwind path.
    ForEachResult operator()(TESObjectREFR* const& reference) const throw() { return lambda_efdc1428_operator_call(reference); }
};

class Projectile {
public:
    class Manager;
};

// src: PC_PDB_2019 (manager fields)
class Projectile::Manager : public BSTSingletonSDM<Projectile::Manager> {
public:
    template <class Functor>
    void ForEachProjectile(
        const Functor& arFunctor, bool abIncludeUnlimited, bool abIncludeLimited, bool abIncludePending);

    typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePointer;

    static bool IsProjectileCellAttached(const ProjectilePointer& projectile) throw(); // Q14: The attachment check has no unwind path.

private:

    BSTArray<ProjectilePointer> UnlimitedA;
    BSTArray<ProjectilePointer> LimitedA;
    BSTArray<ProjectilePointer> PendingA;
    BSSpinLock ProjectileLock;
};

// src: PC_PDB_2019 0x140dd9cd0
template <>
void Projectile::Manager::ForEachProjectile(
    const Lambda& arFunctor, bool abIncludeUnlimited, bool abIncludeLimited, bool abIncludePending)
{
    BSAutoLock<BSSpinLock> lock(ProjectileLock);

    const auto visitAttached = [&arFunctor](const ProjectilePointer& projectile) throw() {
        if (IsProjectileCellAttached(projectile))
            return arFunctor(projectile.GetReference());
        return ForEachResult::Continue;
    };

    if (abIncludeUnlimited)
        UnlimitedA.ForEach(visitAttached);
    if (abIncludeLimited)
        LimitedA.ForEach(visitAttached);
    if (abIncludePending)
        PendingA.ForEach(visitAttached);
}
}   // namespace ns_Projectile_Manager_ForEachProjectile_lambda_efdc1428

// @f4 0x140dd9e70
namespace ns_BGSInventoryItem_ForEachStack_lambda_c0ccfbcf {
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
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::GetInstanceData  // src: modding community (Buffout 4 PDB)
    TBO_InstanceData* GetInstanceData();
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

// An object with its instance data.  src: modding community (CommonLibF4, name); layout src: reasoned
struct BGSObjectInstance {
    TESForm* object;
    TBO_InstanceData* instanceData;
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        uint32_t count;        // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (flags & 0x20) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_c0ccfbcf04b1d915306451c507f63e47_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_c0ccfbcf(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// _lambda_c0ccfbcf04b1d915306451c507f63e47_: finds the stack with one instance (its type has no name in C++).
struct FindInstanceC0ccfbcf {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        TBO_InstanceData* wanted = instance.instanceData;
        if (wanted == stack.extra->GetInstanceData()) {
            found = &stack;
            return BSContainer::kStop;
        }
        ++index;
        return BSContainer::kContinue;
    }

    const BGSObjectInstance& instance;
    BGSInventoryItem::Stack*& found;
    uint32_t& index;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack_lambda_c0ccfbcf<FindInstanceC0ccfbcf>(FindInstanceC0ccfbcf& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_c0ccfbcf

// @f4 0x140dda020
namespace ns_CombatGroup_ForEachTargetT_lambda_ffaa2836 {
class HandleManager;
class TESObjectCELL;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    void* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>

    // src: reasoned name (bit 26 of the actor flags: the actor is a teammate of the player)
    bool IsPlayerTeammate() const { return (m_uFlags >> 26) & 1; }
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by ActorRefHolder below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (CombatTarget, the element of CombatGroup::TargetArray)
// src: reasoned layout (0xd0 bytes by the stride of the array, the target's actor handle first)
class CombatTarget
{
public:
    BSPointerHandle<Actor> hTarget;         // 00
    uint32_t unk04;                         // 04
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    uint64_t unk18;                         // 18
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    uint64_t unk30;                         // 30
    uint64_t unk38;                         // 38
    uint64_t unk40;                         // 40
    uint64_t unk48;                         // 48
    uint64_t unk50;                         // 50
    uint64_t unk58;                         // 58
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    uint64_t unkb8;                         // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatGroup; the members after TargetArray are not used here)
class CombatGroup
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachTargetT(const F& arFunctor, Actor* apIgnoreTarget) const;

    uint32_t uiGroupID;                     // 00
    uint32_t uiGroupNum;                    // 04
    BSTArray<CombatTarget> TargetArray;     // 08
};

// The player as a reference.
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

// src: reasoned name (whether the actor is the player or one of the player's teammates)
// Q14: the test is a bool helper that the closure turns into its answer; written straight into the closure's
// conditional, the compiler folds the bool away and the answer is set without the separate yes/no value.
inline bool IsPlayerOrTeammate(const Actor* apActor)
{
    return apActor == TESObjectREFR_pPlayerRefr || apActor->IsPlayerTeammate();
}

// src: reasoned name (holds a looked-up actor: the lookup's own pointer, then the owning copy that drops the
// reference when the holder goes out of scope)
// Q14: the lookup's pointer and the owning copy are two members of one holder in memory; with the owning copy kept
// apart from the lookup (an inline lookup returning the pointer, then a scoped owner), the copy lives in a register
// and the stack frame comes out smaller.
class ActorRefHolder
{
public:
    explicit ActorRefHolder(BSPointerHandle<Actor> ahandle)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahandle, spref);
        pObject = spref.m_pObject;
    }
    ~ActorRefHolder()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator Actor*() const { return pObject; }

    NiPointer<Actor> spref;
    Actor* pObject;
};

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/Actor.cpp: nothing captured)
struct lambda_ffaa28360c355760ed27f166aba0242c
{
    // Stop at the first target that is the player or one of the player's teammates.
    BSContainer::ForEachResult operator()(Actor* apTarget) const
    {
        return IsPlayerOrTeammate(apTarget) ? BSContainer::kStop : BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140dda020
template <>
BSContainer::ForEachResult CombatGroup::ForEachTargetT<const lambda_ffaa28360c355760ed27f166aba0242c>(
    const lambda_ffaa28360c355760ed27f166aba0242c& arFunctor, Actor* apIgnoreTarget) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < TargetArray.GetSize() && eResult == BSContainer::kContinue; ++i) {
        ActorRefHolder sptarget(TargetArray[i].hTarget);
        if (sptarget && sptarget != apIgnoreTarget)
            eResult = arFunctor(sptarget);
    }
    return eResult;
}
}   // namespace ns_CombatGroup_ForEachTargetT_lambda_ffaa2836

// @f4 0x140dda100
namespace ns_MovementMessageWarpToMultiple_ForEachWarpMessage_OnWarpToMultipleAdapter {
int Actor_OnWarpActor(void* owner, void* item);

struct Rec {
    char data[80];
};

class Container {
public:
    void* unk00;
    void* unk08;
    Rec* items;  // +0x10: array of 80-byte records
    void* unk18;
    unsigned int count;   // +0x20

    void MovementMessageWarpToMultiple_ForEachWarpMessage_OnWarpToMultipleAdapter(void** arg);
};

void Container::MovementMessageWarpToMultiple_ForEachWarpMessage_OnWarpToMultipleAdapter(void** arg)
{
    int ret = 1;
    for (unsigned int i = 0; i < count; i++) {
        if (ret != 1)
            break;
        ret = Actor_OnWarpActor(*arg, &items[i]);
    }
}
}   // namespace ns_MovementMessageWarpToMultiple_ForEachWarpMessage_OnWarpToMultipleAdapter

// @f4 0x140dda530
namespace ns_BSTScatterTableKernel_GetAt_Actor {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_Actor(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Actor

// @f4 0x140dda5a0
namespace ns_BSTScatterTableKernel_GetAt_Actor_2 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_Actor_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Actor_2

// @f4 0x140dda610
namespace ns_BSTScatterTableKernel_GetAt_Actor_3 {
// A chain entry of the bucket map: the key, the value and the next entry.
struct MapNode {
    uint64_t key;      // 0x00
    void* value;       // 0x08
    MapNode* next;     // 0x10
};

// The part of the map the lookup reads: the bucket count and the chain terminator.
struct MapTable {
    char pad00[4];
    uint32_t capacity;  // 0x04
    char pad08[8];
    MapNode* end;       // 0x10
};

// A reference-counted object; the count sits at +8, behind the vtable.
// src: reasoned name
class RefCountedObject {
public:
    virtual void DeleteThis(uint32_t flags) = 0;
    volatile long refCount;  // 0x08
};

// The owning slot the found value is copied into.
struct RefPointer {
    RefCountedObject* object;  // 0x00
};

// Copies a reference into the slot, keeping the reference counts right.  src: reasoned name
static inline void AssignRef(RefPointer* slot, RefCountedObject* object)
{
    RefCountedObject* old = slot->object;
    if (object != old) {
        if (object != NULL)
            _InterlockedIncrement(&object->refCount);
        slot->object = object;
        if (old != NULL && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis(1);
    }
}

// Looks a key up in the bucket chain and copies the stored reference out.  src: reasoned name
bool BSTScatterTableKernel_GetAt_Actor_3(MapTable* self, MapNode* buckets, uint32_t hash, const uint64_t* key, RefPointer* out)
{
    MapNode* result = 0;
    if (buckets != NULL) {
        uint64_t index = (uint64_t)(self->capacity - 1) & hash;
        MapNode* node = &buckets[index];
        if (node != 0 && node->next != 0) {
            uint64_t wanted = *key;
            do {
                if (node->key == wanted) {
                    result = node;
                    break;
                }
                node = node->next;
                if (!node)
                    break;
            } while (node != self->end);
        }
    }

    bool found = result != 0;
    if (found)
        AssignRef(out, (RefCountedObject*)result->value);
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Actor_3

// @f4 0x140dda6b0
namespace ns_BSTScatterTableKernel_GetAt_Actor_4 {
// BSTScatterTableKernel_GetAt_Actor_4: looks a 64-bit key up in the chain of the bucket of the given hash in a scatter table; when it is
// there, assigns its value (a reference-counted pointer) to the caller's. Returns whether it was found.
// The table is a private stand-in of BSTScatterTable (field names after CommonLibF4 BSTHashMap.h); the counted object
// and its pointer are private stand-ins (BSTSmartPointer-style: the last release deletes the object).

class RefCounted
{
public:
    virtual ~RefCounted();

    long refCount;
};

template <class T>
class CountedPointer
{
public:
    CountedPointer& operator=(T* ptr)
    {
        T* old = _ptr;
        if (ptr != old)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    CountedPointer& operator=(const CountedPointer& other) { return *this = other._ptr; }

    T* _ptr;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        CountedPointer<RefCounted> value;
        Entry* next;
    };

    bool BSTScatterTableKernel_GetAt_Actor_4(Entry* table, uint32_t hash, const uint64_t& key, CountedPointer<RefCounted>& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
};

bool ScatterTable::BSTScatterTableKernel_GetAt_Actor_4(Entry* table, uint32_t hash, const uint64_t& key,
                                 CountedPointer<RefCounted>& value) const
{
    Entry* result = 0;
    if (table)
    {
        Entry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Actor_4

// @f4 0x140dda860
namespace ns_IsInArray_Actor {
struct BSTEventSinkBSMovementDataChangedEvent;  // BSTEventSink<BSMovementDataChangedEvent>

// BSTArray<BSTEventSink<BSMovementDataChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMovementDataChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSMovementDataChangedEvent>*, BSTEventSink<BSMovementDataChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSMovementDataChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkBSMovementDataChangedEvent* a, const BSTEventSinkBSMovementDataChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSMovementDataChangedEventPtrArray& array, BSTEventSinkBSMovementDataChangedEvent*& key, BSTEventSinkBSMovementDataChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSMovementDataChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor

// @f4 0x140dda8c0
namespace ns_IsInArray_Actor_2 {
struct BSTEventSinkBSMovementDataChangedEvent;  // BSTEventSink<BSMovementDataChangedEvent>

// BSTArray<BSTEventSink<BSMovementDataChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMovementDataChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSMovementDataChangedEventPtrArray& array, BSTEventSinkBSMovementDataChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSMovementDataChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_2

// @f4 0x140dda920
namespace ns_IsInArray_Actor_3 {
struct BSTEventSinkBSSubGraphActivationUpdate;  // BSTEventSink<BSSubGraphActivationUpdate>

// BSTArray<BSTEventSink<BSSubGraphActivationUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSubGraphActivationUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSSubGraphActivationUpdate>*, BSTEventSink<BSSubGraphActivationUpdate>*>: tells whether two items are the same.
struct BSTEventSinkBSSubGraphActivationUpdateEqualFunctor {
    bool operator()(const BSTEventSinkBSSubGraphActivationUpdate* a, const BSTEventSinkBSSubGraphActivationUpdate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSSubGraphActivationUpdatePtrArray& array, BSTEventSinkBSSubGraphActivationUpdate*& key, BSTEventSinkBSSubGraphActivationUpdateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSSubGraphActivationUpdate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_3

// @f4 0x140dda980
namespace ns_IsInArray_Actor_4 {
struct BSTEventSinkBSSubGraphActivationUpdate;  // BSTEventSink<BSSubGraphActivationUpdate>

// BSTArray<BSTEventSink<BSSubGraphActivationUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSubGraphActivationUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSSubGraphActivationUpdatePtrArray& array, BSTEventSinkBSSubGraphActivationUpdate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSSubGraphActivationUpdate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_4

// @f4 0x140dda9e0
namespace ns_IsInArray_Actor_5 {
struct BSTEventSinkActorItemEquipped_Event;  // BSTEventSink<ActorItemEquipped::Event>

// BSTArray<BSTEventSink<ActorItemEquipped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorItemEquipped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorItemEquipped::Event>*, BSTEventSink<ActorItemEquipped::Event>*>: tells whether two items are the same.
struct BSTEventSinkActorItemEquipped_EventEqualFunctor {
    bool operator()(const BSTEventSinkActorItemEquipped_Event* a, const BSTEventSinkActorItemEquipped_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkActorItemEquipped_EventPtrArray& array, BSTEventSinkActorItemEquipped_Event*& key, BSTEventSinkActorItemEquipped_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkActorItemEquipped_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_5

// @f4 0x140ddaa40
namespace ns_IsInArray_Actor_6 {
struct BSTEventSinkActorItemEquipped_Event;  // BSTEventSink<ActorItemEquipped::Event>

// BSTArray<BSTEventSink<ActorItemEquipped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorItemEquipped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkActorItemEquipped_EventPtrArray& array, BSTEventSinkActorItemEquipped_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorItemEquipped_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_6

// @f4 0x140ddaaa0
namespace ns_IsInArray_Actor_7 {
struct BSTEventSinkActorKill_Event;  // BSTEventSink<ActorKill::Event>

// BSTArray<BSTEventSink<ActorKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorKill::Event>*, BSTEventSink<ActorKill::Event>*>: tells whether two items are the same.
struct BSTEventSinkActorKill_EventEqualFunctor {
    bool operator()(const BSTEventSinkActorKill_Event* a, const BSTEventSinkActorKill_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkActorKill_EventPtrArray& array, BSTEventSinkActorKill_Event*& key, BSTEventSinkActorKill_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkActorKill_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_7

// @f4 0x140ddab00
namespace ns_IsInArray_Actor_8 {
struct BSTEventSinkActorKill_Event;  // BSTEventSink<ActorKill::Event>

// BSTArray<BSTEventSink<ActorKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkActorKill_EventPtrArray& array, BSTEventSinkActorKill_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorKill_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_8

// @f4 0x140ddab60
namespace ns_IsInArray_Actor_9 {
struct BSTEventSinkAssaultCrime_Event;  // BSTEventSink<AssaultCrime::Event>

// BSTArray<BSTEventSink<AssaultCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAssaultCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<AssaultCrime::Event>*, BSTEventSink<AssaultCrime::Event>*>: tells whether two items are the same.
struct BSTEventSinkAssaultCrime_EventEqualFunctor {
    bool operator()(const BSTEventSinkAssaultCrime_Event* a, const BSTEventSinkAssaultCrime_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkAssaultCrime_EventPtrArray& array, BSTEventSinkAssaultCrime_Event*& key, BSTEventSinkAssaultCrime_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkAssaultCrime_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_9

// @f4 0x140ddabc0
namespace ns_IsInArray_Actor_10 {
struct BSTEventSinkAssaultCrime_Event;  // BSTEventSink<AssaultCrime::Event>

// BSTArray<BSTEventSink<AssaultCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAssaultCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkAssaultCrime_EventPtrArray& array, BSTEventSinkAssaultCrime_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAssaultCrime_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_10

// @f4 0x140ddac20
namespace ns_IsInArray_Actor_11 {
struct BSTEventSinkAttachReference_Event;  // BSTEventSink<AttachReference::Event>

// BSTArray<BSTEventSink<AttachReference::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAttachReference_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<AttachReference::Event>*, BSTEventSink<AttachReference::Event>*>: tells whether two items are the same.
struct BSTEventSinkAttachReference_EventEqualFunctor {
    bool operator()(const BSTEventSinkAttachReference_Event* a, const BSTEventSinkAttachReference_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkAttachReference_EventPtrArray& array, BSTEventSinkAttachReference_Event*& key, BSTEventSinkAttachReference_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkAttachReference_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_11

// @f4 0x140ddac80
namespace ns_IsInArray_Actor_12 {
struct BSTEventSinkAttachReference_Event;  // BSTEventSink<AttachReference::Event>

// BSTArray<BSTEventSink<AttachReference::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAttachReference_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkAttachReference_EventPtrArray& array, BSTEventSinkAttachReference_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAttachReference_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_12

// @f4 0x140ddace0
namespace ns_IsInArray_Actor_13 {
struct BSTEventSinkDisarmedEvent_Event;  // BSTEventSink<DisarmedEvent::Event>

// BSTArray<BSTEventSink<DisarmedEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisarmedEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DisarmedEvent::Event>*, BSTEventSink<DisarmedEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkDisarmedEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkDisarmedEvent_Event* a, const BSTEventSinkDisarmedEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkDisarmedEvent_EventPtrArray& array, BSTEventSinkDisarmedEvent_Event*& key, BSTEventSinkDisarmedEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDisarmedEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_13

// @f4 0x140ddad40
namespace ns_IsInArray_Actor_14 {
struct BSTEventSinkDisarmedEvent_Event;  // BSTEventSink<DisarmedEvent::Event>

// BSTArray<BSTEventSink<DisarmedEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisarmedEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkDisarmedEvent_EventPtrArray& array, BSTEventSinkDisarmedEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDisarmedEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_14

// @f4 0x140ddada0
namespace ns_IsInArray_Actor_15 {
struct BSTEventSinkFactionRankChange_Event;  // BSTEventSink<FactionRankChange::Event>

// BSTArray<BSTEventSink<FactionRankChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFactionRankChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FactionRankChange::Event>*, BSTEventSink<FactionRankChange::Event>*>: tells whether two items are the same.
struct BSTEventSinkFactionRankChange_EventEqualFunctor {
    bool operator()(const BSTEventSinkFactionRankChange_Event* a, const BSTEventSinkFactionRankChange_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFactionRankChange_EventPtrArray& array, BSTEventSinkFactionRankChange_Event*& key, BSTEventSinkFactionRankChange_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkFactionRankChange_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_15

// @f4 0x140ddae00
namespace ns_IsInArray_Actor_16 {
struct BSTEventSinkFactionRankChange_Event;  // BSTEventSink<FactionRankChange::Event>

// BSTArray<BSTEventSink<FactionRankChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFactionRankChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkFactionRankChange_EventPtrArray& array, BSTEventSinkFactionRankChange_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkFactionRankChange_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_16

// @f4 0x140ddae60
namespace ns_IsInArray_Actor_17 {
struct BSTEventSinkGrandTheftHorse_Event;  // BSTEventSink<GrandTheftHorse::Event>

// BSTArray<BSTEventSink<GrandTheftHorse::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkGrandTheftHorse_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<GrandTheftHorse::Event>*, BSTEventSink<GrandTheftHorse::Event>*>: tells whether two items are the same.
struct BSTEventSinkGrandTheftHorse_EventEqualFunctor {
    bool operator()(const BSTEventSinkGrandTheftHorse_Event* a, const BSTEventSinkGrandTheftHorse_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkGrandTheftHorse_EventPtrArray& array, BSTEventSinkGrandTheftHorse_Event*& key, BSTEventSinkGrandTheftHorse_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkGrandTheftHorse_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_17

// @f4 0x140ddaec0
namespace ns_IsInArray_Actor_18 {
struct BSTEventSinkGrandTheftHorse_Event;  // BSTEventSink<GrandTheftHorse::Event>

// BSTArray<BSTEventSink<GrandTheftHorse::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkGrandTheftHorse_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkGrandTheftHorse_EventPtrArray& array, BSTEventSinkGrandTheftHorse_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkGrandTheftHorse_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_18

// @f4 0x140ddaf20
namespace ns_IsInArray_Actor_19 {
// BSTArray of pointers: heap block at offset 0, element count at 0x10.
struct PointerArray {
    void* data;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t size;
};

// src: reasoned from loop semantics - linear search of a pointer array for a value
bool PointerArrayContains(const PointerArray* array, void* const* value)
{
    uint32_t count = array->size;
    uint32_t i = 0;
    int index = -1;
    while (i < count && index == -1) {
        if (static_cast<void* const*>(array->data)[i] == *value) {
            index = static_cast<int>(i);
        }
        ++i;
    }
    return index != -1;
}
}   // namespace ns_IsInArray_Actor_19

// @f4 0x140ddaf80
namespace ns_IsInArray_Actor_20 {
struct BSTEventSinkMurderCrime_Event;  // BSTEventSink<MurderCrime::Event>

// BSTArray<BSTEventSink<MurderCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMurderCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMurderCrime_EventPtrArray& array, BSTEventSinkMurderCrime_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMurderCrime_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_20

// @f4 0x140ddafe0
namespace ns_IsInArray_Actor_21 {
struct BSTEventSinkBhkCharacterMoveFinishEvent;  // BSTEventSink<bhkCharacterMoveFinishEvent>

// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterMoveFinishEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTEventSink<bhkCharacterMoveFinishEvent>*>: tells whether two items are the same.
struct BSTEventSinkBhkCharacterMoveFinishEventEqualFunctor {
    bool operator()(const BSTEventSinkBhkCharacterMoveFinishEvent* a, const BSTEventSinkBhkCharacterMoveFinishEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBhkCharacterMoveFinishEventPtrArray& array, BSTEventSinkBhkCharacterMoveFinishEvent*& key, BSTEventSinkBhkCharacterMoveFinishEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBhkCharacterMoveFinishEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_21

// @f4 0x140ddb040
namespace ns_IsInArray_Actor_22 {
struct BSTEventSinkBhkCharacterMoveFinishEvent;  // BSTEventSink<bhkCharacterMoveFinishEvent>

// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterMoveFinishEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBhkCharacterMoveFinishEventPtrArray& array, BSTEventSinkBhkCharacterMoveFinishEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBhkCharacterMoveFinishEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_22

// @f4 0x140ddb0a0
namespace ns_IsInArray_Actor_23 {
struct BSTEventSinkBhkCharacterStateChangeEvent;  // BSTEventSink<bhkCharacterStateChangeEvent>

// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTEventSink<bhkCharacterStateChangeEvent>*>: tells whether two items are the same.
struct BSTEventSinkBhkCharacterStateChangeEventEqualFunctor {
    bool operator()(const BSTEventSinkBhkCharacterStateChangeEvent* a, const BSTEventSinkBhkCharacterStateChangeEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBhkCharacterStateChangeEventPtrArray& array, BSTEventSinkBhkCharacterStateChangeEvent*& key, BSTEventSinkBhkCharacterStateChangeEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBhkCharacterStateChangeEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_23

// @f4 0x140ddb100
namespace ns_IsInArray_Actor_24 {
struct BSTEventSinkBhkCharacterStateChangeEvent;  // BSTEventSink<bhkCharacterStateChangeEvent>

// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBhkCharacterStateChangeEventPtrArray& array, BSTEventSinkBhkCharacterStateChangeEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBhkCharacterStateChangeEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_24

// @f4 0x140ddb160
namespace ns_IsInArray_Actor_25 {
// Returns whether the owner's pointer array holds the given pointer.

struct PointerArray
{
	uint32_t IndexOf(void* const& a_item) const
	{
		uint32_t found = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && found == 0xFFFFFFFF; ++i) {
			if (static_cast<void**>(allocator.data)[i] == a_item)
				found = i;
		}
		return found;
	}

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

struct PointerArrayOwner
{
	bool IsInArray_Actor(void* const& a_item);

	uint64_t unk00;        // 00
	PointerArray items;    // 08
};

bool PointerArrayOwner::IsInArray_Actor(void* const& a_item)
{
	return items.IndexOf(a_item) != 0xFFFFFFFF;
}
}   // namespace ns_IsInArray_Actor_25

// @f4 0x140ddb1c0
namespace ns_IsInArray_TESBoundObject_BSScrapArrayAllocator_TESBoundObject {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool IsInArray_TESBoundObject_BSScrapArrayAllocator_TESBoundObject(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder::IsInArray_TESBoundObject_BSScrapArrayAllocator_TESBoundObject(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_TESBoundObject_BSScrapArrayAllocator_TESBoundObject

// @f4 0x140ddb220
namespace ns_IsInArray_Actor_26 {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool IsInArray_Actor_2(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder::IsInArray_Actor_2(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_Actor_26

// @f4 0x140ddb280
namespace ns_IsInArray_Actor_27 {
struct TESPackage;  // TESPackage

// BSTArray<TESPackage*, BSTArrayHeapAllocator>
struct TESPackagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESPackage*, TESPackage*>: tells whether two items are the same.
struct TESPackageEqualFunctor {
    bool operator()(const TESPackage* a, const TESPackage* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(TESPackagePtrArray& array, TESPackage*& key, TESPackageEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<TESPackage**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Actor_27

// @f4 0x140ddb2e0
namespace ns_IsInArray_TESPackage_BSScrapArrayAllocator_TESPackage {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool IsInArray_TESPackage_BSScrapArrayAllocator_TESPackage(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder::IsInArray_TESPackage_BSScrapArrayAllocator_TESPackage(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_TESPackage_BSScrapArrayAllocator_TESPackage

// @f4 0x140ddb340
namespace ns_IsInArray_TESPackage_BSTArrayHeapAllocator_TESPackage {
struct TESPackage;  // TESPackage

// BSTArray<TESPackage*, BSTArrayHeapAllocator>
struct TESPackagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(TESPackagePtrArray& array, TESPackage*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESPackage**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESPackage_BSTArrayHeapAllocator_TESPackage

// @f4 0x140ddb3a0
namespace ns_IsInObjectArena_Actor {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock {
    void* items[32];
    PointerBlock* next;
};

struct SegmentIterator {
    void** current;
    PointerBlock* block;

    SegmentIterator(void** position, PointerBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray {
    void* unk00;
    PointerBlock* readBlock;
    void* unk10;
    PointerBlock* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (true when an element equal to *value is in the array)
bool SegmentedPointerArray_Contains(SegmentedPointerArray* array, void* const* value)
{
    SegmentIterator it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *value)
            return true;
        ++current;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return false;
}
}   // namespace ns_IsInObjectArena_Actor

// @f4 0x140ddb480
namespace ns_IsInObjectArena_Actor_2 {
// Segmented dword array: blocks of 32 dwords, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct DwordBlock {
    uint32_t items[32];
    DwordBlock* next;
};

struct SegmentIterator {
    uint32_t* current;
    DwordBlock* block;

    SegmentIterator(uint32_t* position, DwordBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedDwordArray {
    void* unk00;
    DwordBlock* readBlock;
    void* unk10;
    DwordBlock* lastBlock;
    void* unk20;
    uint32_t* writeCursor;
    uint32_t* readCursor;

    inline uint32_t* Normalize(uint32_t* position) const
    {
        DwordBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (uint32_t*)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (true when an element equal to *value is in the array)
bool SegmentedDwordArray_Contains(SegmentedDwordArray* array, const uint32_t* value)
{
    SegmentIterator it = array->Begin();
    uint32_t* end = array->Normalize(array->writeCursor);
    uint32_t* current = it.current;
    DwordBlock* block = it.block;
    while (current != end) {
        if (*current == *value)
            return true;
        ++current;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (uint32_t*)block;
        }
    }
    return false;
}
}   // namespace ns_IsInObjectArena_Actor_2

// @f4 0x140ddb910
namespace ns_BSTScatterTableBase_KillTable_Actor {
struct MapEntry {
    void* key;
    void* value;
    MapEntry* next;
};

struct HashMapWithCallbacks {
    uint8_t unk0000[0x198];
    MapEntry* buckets;
};

struct ExtendedMap {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18[0x180];
    MapEntry* buckets;
};

typedef void (*EntryCallback)(MapEntry* entry, void** value);

void BSTScatterTableBase_KillTable_Actor(ExtendedMap* map, EntryCallback callback, bool freeBuckets)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_Actor

// @f4 0x140ddb9e0
namespace ns_BSTGlobalEvent_Notify_PlayerCommandTypeEvent {
struct Singleton
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Descriptor
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Singleton* BSTSingletonSDMBase_pinstanceS_244;
extern Descriptor* BSTSingletonSDMBase_pinstanceS_8;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_142[];

Singleton* BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_ctor(void* source, void* descriptor);
void* BSTEventSource_PlayerCommandTypeEvent_Notify(void* object, void* context);

void* BSTGlobalEvent_Notify_PlayerCommandTypeEvent(void* context)
{
    Singleton* singleton = BSTSingletonSDMBase_pinstanceS_244;
    if (singleton == NULL)
    {
        singleton = BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_142, &BSTSingletonSDMBase_pinstanceS_8->unknown010);
        BSTSingletonSDMBase_pinstanceS_244 = singleton;
    }
    return BSTEventSource_PlayerCommandTypeEvent_Notify(&singleton->unknown010, context);
}
}   // namespace ns_BSTGlobalEvent_Notify_PlayerCommandTypeEvent

// @f4 0x140ddc1f0
namespace ns_CombatController_QueueNotify_CombatAnimationEvent {
// src: PC_PDB_2019 0x140ddc1f0

class Actor;
class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;

class CombatQueuedEvent {
public:
    uint8_t pad00[8];
};

template <int Bits, int Generation>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : value(other.value) {}
    uint32_t value;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
class CombatEventT {
};

class CombatAnimationEvent : public CombatEventT<CombatAnimationEvent> {
public:
    Actor& rActor;
    BSFixedString Event;
    BSFixedString Payload;
};

template <class T>
class CombatQueuedEventT : public CombatQueuedEvent {
public:
    __declspec(nothrow) CombatQueuedEventT(const T& event);
};

class CombatController;

class MemoryManager {
public:
    void* Allocate(uint64_t size, unsigned int alignment, bool clear);
protected:
    friend class CombatController;
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

class TaskQueueInterface {
public:
    void QueueCombatEvent(ActorHandle hAttacker, CombatQueuedEvent* pEvent);
};

extern "C" __declspec(dllimport) uint32_t GetCurrentThreadId(void);

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern uint32_t CombatEventT_CombatAnimationEvent_uiEventID;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

class CombatEventSource {
protected:
    template <class T>
    bool NotifyInternal(T& event);

    uint8_t pad0[0x30];
    BSSpinLock eventLock;
    uint32_t eventFlags;
    uint8_t pad1[4];
};

class CombatController : public CombatEventSource {
public:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    ActorHandle hAttacker;

    template <class T>
    void QueueNotify(const T& arEvent);
};

template <>
void CombatController::QueueNotify<CombatAnimationEvent>(const CombatAnimationEvent& arEvent)
{
    uint32_t one = 1;
    uint32_t mask = one << CombatEventT_CombatAnimationEvent_uiEventID;

    if ((eventFlags & mask) > 0) {
        uint32_t threadId = GetCurrentThreadId();
        if (eventLock.owningThread == threadId) {
            _InterlockedIncrement((long *)&eventLock.lockCount);
        } else {
            bool acquired = (_InterlockedCompareExchange((long *)&eventLock.lockCount, (long)one, 0) == 0);
            if (acquired) {
                eventLock.owningThread = threadId;
                _mm_mfence();
            } else {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                void *storage = reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
                CombatQueuedEvent* pEvent = static_cast<CombatQueuedEvent*>(storage);
                if (storage != 0)
                    pEvent = static_cast<CombatQueuedEvent*>(
                        new (storage) CombatQueuedEventT<CombatAnimationEvent>(arEvent));
                else
                    pEvent = 0;
                TaskQueueInterface_pInstance->QueueCombatEvent(hAttacker, pEvent);
                return;
            }
        }
        NotifyInternal(arEvent);
        eventLock.Unlock();
    }
}
}   // namespace ns_CombatController_QueueNotify_CombatAnimationEvent

// @f4 0x140ddc310
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_BSContainer_ForEachResult_Actor_CombatPathMovementMessage {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_14[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_Actor(void*, Object*);
void* BSTScatterTableBase_Rehash_Actor(Object5*);
class CombatObjectBase
{
public:
    static unsigned int GenerateClassType(const char* apName);
};

extern unsigned int CombatPathMovementMessage_GetClassType_local_static_guard;
extern unsigned int CombatPathMovementMessage_GetClassType_uiclassType;
extern "C" void* BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_BSContainer_ForEachResult_Actor_CombatPathMovementMessage(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_Actor(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_14;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              if (!(CombatPathMovementMessage_GetClassType_local_static_guard & 1))
              {
                  CombatPathMovementMessage_GetClassType_local_static_guard |= 1;
                  CombatPathMovementMessage_GetClassType_uiclassType = CombatObjectBase::GenerateClassType("CombatPathMovementMessage");
              }
              int result2 = CombatPathMovementMessage_GetClassType_uiclassType;
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_Actor(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_BSContainer_ForEachResult_Actor_CombatPathMovementMessage

// @f4 0x140ddc470
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_BSContainer_ForEachResult_Actor_MovementMessageActivateDoor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_2[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_Actor_2(void*, Object*);
void* BSTScatterTableBase_Rehash_Actor(Object5*);
int MovementMessageActivateDoor_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_BSContainer_ForEachResult_Actor_MovementMessageActivateDoor(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_Actor_2(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_2;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessageActivateDoor_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_Actor(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_BSContainer_ForEachResult_Actor_MovementMessageActivateDoor

// @f4 0x140ddc5a0
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_Actor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_5[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_Actor_3(void*, Object*);
void* BSTScatterTableBase_Rehash_Actor(Object5*);
int MovementMessageActorCollision_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_Actor(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_Actor_3(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_5;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessageActorCollision_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_Actor(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_Actor

// @f4 0x140ddc6d0
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_Actor_2 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_12[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_Actor_4(void*, Object*);
void* BSTScatterTableBase_Rehash_Actor(Object5*);
int MovementMessageApproachingDoor_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_Actor_2(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_Actor_4(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_12;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessageApproachingDoor_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_Actor(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_Actor_2

// @f4 0x140ddc800
namespace ns_ActorMovementMessageMap_16_RegisterMessageHandler_MovementMessageBlocked {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_3[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_Actor_5(void*, Object*);
void* BSTScatterTableBase_Rehash_Actor(Object5*);
int MovementMessageBlocked_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_16_RegisterMessageHandler_MovementMessageBlocked(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_Actor_5(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_3;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessageBlocked_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_Actor(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_16_RegisterMessageHandler_MovementMessageBlocked

// @f4 0x140ddc930
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_Actor_3 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_9[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_Actor_6(void*, Object*);
void* BSTScatterTableBase_Rehash_Actor(Object5*);
int MovementMessageFreezeDirection_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_Actor_3(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_Actor_6(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_9;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessageFreezeDirection_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_Actor(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_Actor_3

// @f4 0x140ddca60
namespace ns_ActorMovementMessageMap_16_RegisterMessageHandler_MovementMessageJump {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_11[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_16_UnregisterMessageHandler_MovementMessageJump(void*, Object*);
void* BSTScatterTableBase_Rehash_Actor(Object5*);
int MovementMessageJump_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_16_RegisterMessageHandler_MovementMessageJump(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_16_UnregisterMessageHandler_MovementMessageJump(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_11;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessageJump_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_Actor(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_16_RegisterMessageHandler_MovementMessageJump

// @f4 0x140ddcb90
namespace ns_ActorMovementMessageMap_16_RegisterMessageHandler_MovementMessageNewPath {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_6[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_Actor_7(void*, Object*);
void* BSTScatterTableBase_Rehash_Actor(Object5*);
namespace BSCRC32
{
    enum ForceCaseMode
    {
        kForceCaseNone = 0
    };
    unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
}

extern unsigned int MovementMessageNewPath_GetClassType_icrc;
extern "C" void* BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_16_RegisterMessageHandler_MovementMessageNewPath(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_Actor_7(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_6;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              if (MovementMessageNewPath_GetClassType_icrc == 0)
                  BSCRC32::GenerateCRC(MovementMessageNewPath_GetClassType_icrc, "MovementMessageNewPath", BSCRC32::kForceCaseNone, 0);
              int result2 = MovementMessageNewPath_GetClassType_icrc;
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_Actor(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_16_RegisterMessageHandler_MovementMessageNewPath

// @f4 0x140ddcce0
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_BSContainer_ForEachResult_Actor_MovementMessagePathComplete {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_7[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_Actor_8(void*, Object*);
void* BSTScatterTableBase_Rehash_Actor(Object5*);
namespace BSCRC32
{
    enum ForceCaseMode
    {
        kForceCaseNone = 0
    };
    unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
}

extern unsigned int MovementMessagePathComplete_GetClassType_icrc;
extern "C" void* BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_BSContainer_ForEachResult_Actor_MovementMessagePathComplete(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_Actor_8(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_7;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              if (MovementMessagePathComplete_GetClassType_icrc == 0)
                  BSCRC32::GenerateCRC(MovementMessagePathComplete_GetClassType_icrc, "MovementMessagePathComplete", BSCRC32::kForceCaseNone, 0);
              int result2 = MovementMessagePathComplete_GetClassType_icrc;
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_Actor(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_BSContainer_ForEachResult_Actor_MovementMessagePathComplete

// @f4 0x140ddce30
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_BSContainer_ForEachResult_Actor_MovementMessagePathFailed {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_8[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_Actor_9(void*, Object*);
void* BSTScatterTableBase_Rehash_Actor(Object5*);
namespace BSCRC32
{
    enum ForceCaseMode
    {
        kForceCaseNone = 0
    };
    unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
}

extern unsigned int MovementMessagePathFailed_GetClassType_icrc;
extern "C" void* BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_BSContainer_ForEachResult_Actor_MovementMessagePathFailed(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_Actor_9(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_8;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              if (MovementMessagePathFailed_GetClassType_icrc == 0)
                  BSCRC32::GenerateCRC(MovementMessagePathFailed_GetClassType_icrc, "MovementMessagePathFailed", BSCRC32::kForceCaseNone, 0);
              int result2 = MovementMessagePathFailed_GetClassType_icrc;
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_Actor(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_BSContainer_ForEachResult_Actor_MovementMessagePathFailed

// @f4 0x140ddcf80
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_BSContainer_ForEachResult_Actor_MovementMessagePlayIdle {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_4[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_Actor_10(void*, Object*);
void* BSTScatterTableBase_Rehash_Actor(Object5*);
int MovementMessagePlayIdle_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_BSContainer_ForEachResult_Actor_MovementMessagePlayIdle(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_Actor_10(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_4;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessagePlayIdle_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_Actor(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_BSContainer_ForEachResult_Actor_MovementMessagePlayIdle

// @f4 0x140ddd0b0
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_BSContainer_ForEachResult_Actor_MovementMessageSetStaticPath {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_10[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_Actor_11(void*, Object*);
void* BSTScatterTableBase_Rehash_Actor(Object5*);
int MovementMessageSetStaticPath_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_BSContainer_ForEachResult_Actor_MovementMessageSetStaticPath(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_Actor_11(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_10;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessageSetStaticPath_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_Actor(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_BSContainer_ForEachResult_Actor_MovementMessageSetStaticPath

// @f4 0x140ddd1e0
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_Actor_4 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_15[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_Actor_12(void*, Object*);
void* BSTScatterTableBase_Rehash_Actor(Object5*);
namespace BSCRC32
{
    enum ForceCaseMode
    {
        kForceCaseNone = 0
    };
    unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
}

extern unsigned int MovementMessageUpdateRequestImmediate_GetClassType_icrc;
extern "C" void* BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_Actor_4(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_Actor_12(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_15;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              if (MovementMessageUpdateRequestImmediate_GetClassType_icrc == 0)
                  BSCRC32::GenerateCRC(MovementMessageUpdateRequestImmediate_GetClassType_icrc, "MovementMessageNewPathImmediate", BSCRC32::kForceCaseNone, 0);
              int result2 = MovementMessageUpdateRequestImmediate_GetClassType_icrc;
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_Actor(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_Actor_4

// @f4 0x140ddd330
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_Actor_5 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_Actor_13(void*, Object*);
void* BSTScatterTableBase_Rehash_Actor(Object5*);
int MovementMessageWarpToLocation_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_Actor_5(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_Actor_13(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessageWarpToLocation_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_Actor(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_Actor_5

// @f4 0x140ddd460
namespace ns_ActorMovementMessageMap_RegisterMessageHandler_Actor_6 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    __forceinline Object(const Object& rhs_) : m0((&rhs_.m0)[0]) {  }
    Object() {}
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
    uint8_t pad18[0x208];
    unsigned char m220;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int8_t pad0[0x198];
    void* m198;
    __forceinline Object5(const Object5& rhs_) { m198 = (&rhs_.m198)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Object5() {}
};

struct NoOpFunctor
{
    uint8_t dummy;
};

extern unsigned char ActorMovementMessageMap_MessageHandlerWrapper_vftable_13[];
__declspec(noalias) char BSTScatterTableKernel_SetAt_Actor(Object5*, void*, int, void*, void*, void*);
void* ActorMovementMessageMap_UnregisterMessageHandler_Actor_14(void*, Object*);
void* BSTScatterTableBase_Rehash_Actor(Object5*);
int MovementMessageWarpToMultiple_GetClassType();
extern "C" void* BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

inline void Help_1(unsigned char& result6, Object5*& sub, int32_t& value10, int& tmp3, Object4*& tmp, NoOpFunctor& tmp4)
{
    result6 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], value10, &tmp3, &tmp, &tmp4);
}

static inline bool Pop(Object2* apArg1, Object4*& pfreeElem)
{
    while (_InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 1, 0) != 0)
    {
    }
    _mm_mfence();
    Object3* head = (&apArg1->m10)[0];
    bool bResult;

    if (head != 0)
    {
        void* __restrict value2 = (&head->m18)[0];
        pfreeElem = (Object4*)head;
        (&apArg1->m10)[0] = (Object3*)value2;
        (&head->m18)[0] = 0;
        bResult = true;
    }
    else
    {
        bResult = false;
        pfreeElem = 0;
    }
    _mm_mfence();
    _InterlockedCompareExchange((long*)((uint8_t*)apArg1 + 8), 0, 1);
    return bResult;
}
static __forceinline bool Cond_1(Object4* elem)
{
    return elem != 0;
}

unsigned char ActorMovementMessageMap_RegisterMessageHandler_Actor_6(Object2* apArg1, Object* apArg2)
{
    {
      Object4* tmp;

      __declspec(align(16)) int tmp3;
      if ((&apArg2->m0)[0] != 0)
      {
          NoOpFunctor tmp4;
          ActorMovementMessageMap_UnregisterMessageHandler_Actor_14(apArg1, apArg2);
          int tmp2;
          if (Pop(apArg1, tmp))
          {
              Object4* elem = tmp;
              if (elem != 0)
              {
                  auto t2 = (float*)apArg2;
                  __m128 xmm0;
                  xmm0 = _mm_loadu_ps(t2);
                  (&elem->m0)[0] = ActorMovementMessageMap_MessageHandlerWrapper_vftable_13;
                  _mm_storeu_ps((float*)((uint8_t*)elem + 8), xmm0);
              }
              int result2 = MovementMessageWarpToMultiple_GetClassType();
              tmp3 = result2;
              Object5* sub = (Object5*)&apArg1->m220;
              BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp2, result2, 0);
              int value10 = tmp2;
              unsigned char result4 = BSTScatterTableKernel_SetAt_Actor(sub, (&sub->m198)[0], tmp2, &tmp3, &tmp, &tmp4);
              if (result4 != 0)
              {
                  return result4;
              } else {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_Actor(sub);
                    Help_1(result6, sub, value10, tmp3, tmp, tmp4);
                } while (result6 == 0);
                return result6;
              }
          }
      }
    }
    return 0;
}
}   // namespace ns_ActorMovementMessageMap_RegisterMessageHandler_Actor_6

// @f4 0x140ddd680
namespace ns_BSTScatterTableKernel_SetAt_Actor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_Actor(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_Actor(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Actor(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_Actor

// @f4 0x140ddd7f0
namespace ns_BSTScatterTableKernel_SetAt_Actor_2 {
struct FixedStr {
    const void* pData;
};

extern "C" void BSFixedString_ctor_BSFixedString(FixedStr* dst, const FixedStr* src);

struct RefObj {
    virtual ~RefObj();
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;

    __forceinline void InitFrom(const SmartPtr& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }

    __forceinline void Assign(const SmartPtr& o) {
        RefObj* old = ptr;
        RefObj* np = o.ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                delete old;
            }
        }
    }
};

struct ScatterEntry;
struct ScatterTable;

extern "C" void BSTScatterTableKernel_ConstructEntry_Actor(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const SmartPtr* value);
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_Actor_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry {
    FixedStr key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const SmartPtr& newValue) {
        BSFixedString_ctor_BSFixedString(&key, &newKey);
        value.InitFrom(newValue);
        next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x140ddd7f0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Actor_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_Actor(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_Actor(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_Actor_2

// @f4 0x140ddd9a0
namespace ns_BSTScatterTableBase_SetAtImpl_Actor {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* outSlot, unsigned int, unsigned int);
unsigned char BSTScatterTableKernel_SetAt_Actor(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_Actor(void* self);
}

struct EntryOwner
{
    char pad_0[0x198];
    void* entryList_198;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke(EntryOwner* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC_u_int_u_int_u_int(&slot, *(unsigned int*)item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_Actor(self, self->entryList_198, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_Actor(self);
        result = BSTScatterTableKernel_SetAt_Actor(self, self->entryList_198, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_Actor

// @f4 0x140ddda40
namespace ns_BSTScatterTableBase_SetAtImpl_Actor_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_Actor_2(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_Actor_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_Actor(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_Actor_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_Actor_2(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_Actor_2

// @f4 0x140dddb00
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_64299df6 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_64299df6_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_64299df6(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_64299df6_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_64299df6(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_64299df6

// @f4 0x140dddbd0
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_7144bcd0 {
struct NiRTTI;
class NiNode;

// What the walk looks for; BSClothExtraData_ReleaseInstances is applied to every object of this kind.
class WalkedKind {
public:
    void BSClothExtraData_ReleaseInstances();
};

// The run-time type record of the kind.
extern const NiRTTI BSClothExtraData_ExtraDataStr;

// A scene object.  src: Gamebryo naming
class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* IsNode();

    // The object as the type the record stands for, or null.
    void* NiObjectNET_GetExtraData(const NiRTTI* type);
};

// Counted pointer.  src: Gamebryo naming
template <class T>
class NiPointer {
public:
    operator T*() const { return object; }

    T* object;
};

// A scene node: an object with children.  src: Gamebryo naming
class NiNode : public NiAVObject {
public:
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    NiAVObject* GetAt(uint32_t index) const { return children[index]; }

    NiPointer<NiAVObject>* children;
    uint16_t childCapacity;
    uint16_t childCount;
};

// Applies BSClothExtraData_ReleaseInstances to an object when it is of the walked kind.
struct ApplyToKind {
    uint32_t operator()(NiAVObject* object) const
    {
        WalkedKind* kind = static_cast<WalkedKind*>(object->NiObjectNET_GetExtraData(&BSClothExtraData_ExtraDataStr));
        if (kind) {
            kind->BSClothExtraData_ReleaseInstances();
        }
        return 0;
    }
};

// Walks an object and everything below it, showing each to the functor; stops going through a node's children
// once a subtree answers 1.
uint32_t BSVisit_TraverseScenegraphAVObjects_lambda_7144bcd0(NiAVObject* object, ApplyToKind& functor)
{
    uint32_t result = 0;
    if (object) {
        result = functor(object);
        NiNode* node = object->IsNode();
        if (node) {
            uint32_t count = node->childCount;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1) {
                    break;
                }
                result = BSVisit_TraverseScenegraphAVObjects_lambda_7144bcd0(node->GetAt(i), functor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_7144bcd0

// @f4 0x140dddca0
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_b5b5fd7d {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_b5b5fd7d_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_b5b5fd7d(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_b5b5fd7d_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_b5b5fd7d(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_b5b5fd7d

// @f4 0x140dddd70
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_ff58aef5 {
extern uint8_t BSClothExtraData_ExtraDataStr;
void* NiObjectNET_GetExtraData(void* obj, void* rtti);
void BSClothExtraData_SetWorld(void* casted, void* target);

struct Obj;

struct NiPointer {
    Obj* ptr;
    operator Obj*() const { return ptr; }
};

struct NiTArray {
    void* vtbl;
    NiPointer* data;
    uint16_t size;
    uint16_t esize;
};

struct Node {
    uint64_t pad[0x24];
    NiTArray children;
};

struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Node* v4();
};

int BSVisit_TraverseScenegraphAVObjects_lambda_ff58aef5(Obj* obj, void** arg)
{
    int result = 0;
    if (obj) {
        void* casted = NiObjectNET_GetExtraData(obj, &BSClothExtraData_ExtraDataStr);
        if (casted) {
            BSClothExtraData_SetWorld(casted, *arg);
        }
        Node* node = obj->v4();
        if (node) {
            uint32_t count = node->children.esize;
            for (uint32_t i = 0; i < count && result != 1; ++i) {
                result = BSVisit_TraverseScenegraphAVObjects_lambda_ff58aef5(node->children.data[i], arg);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_ff58aef5

// @f4 0x140ddde30
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_770c739d {
struct Node;
struct Leaf;

class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Leaf* unk40();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;
    uint16_t capacity;
    uint16_t count;
};

extern uint8_t BSDismember_BSShaderDismembermentExtraData_sTag;

void NiObjectNET_RemoveExtraData(Leaf* leaf, uint8_t* data);

int BSVisit_TraverseScenegraphGeometries_lambda_770c739d(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->unk40()) {
            NiObjectNET_RemoveExtraData(leaf, &BSDismember_BSShaderDismembermentExtraData_sTag);
        } else if (Node* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_770c739d(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_770c739d

// @f4 0x140dddf00
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_dd887424 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_dd887424_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_dd887424(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->AsLeaf()) {
            result = lambda_dd887424_operator_call(visitor, leaf);
        } else if (Node* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_dd887424(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_dd887424

// @f4 0x140dddfc0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_670f62c2 {
class NiNode;
class CollisionTraversalState;

class CFilter {
public:
    uint32_t value;
};

class bhkNPCollisionObject {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void vA0();
    virtual void vA8();
    virtual void vB0();
    virtual void vB8();
    virtual void vC0();
    virtual void* GetBody();
    virtual void vD0();
    virtual void vD8();
    virtual void vE0();
    virtual void vE8();
    virtual void vF0();
    virtual void vF8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void v120();
    virtual void v128();
    virtual void v130();
    virtual void v138();
    virtual void v140();
    virtual void v148();
    virtual void v150();
    virtual void v158();
    virtual void v160();
    virtual void v168();
    virtual void v170();
    virtual void v178();
    virtual void SetFilterInfo(uint32_t filterInfo);

    CFilter GetCollisionFilterInfo() const;
};

class NiAVObject {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual NiNode* IsNode();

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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    bhkNPCollisionObject* collisionObject;
};

struct CollisionNodeChildren {
    NiAVObject** entries;
    uint16_t capacity;
    uint16_t extent;
};

class NiNode : public NiAVObject {
public:
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    CollisionNodeChildren children;
};

// src: reasoned name from setting collision filter bit 14 on the scene object and its descendants.
uint32_t SetSceneCollisionFilterBit14(NiAVObject* object, CollisionTraversalState* traversal)
{
    uint32_t index = 0;
    uint32_t result = 0;
    if (object) {
        bhkNPCollisionObject* collision = object->collisionObject;
        if (collision) {
            if (collision->GetBody()) {
                CFilter filterInfo = collision->GetCollisionFilterInfo();
                filterInfo.value |= (1u << 14);
                collision->SetFilterInfo(filterInfo.value);
            }
        }

        NiNode* node = object->IsNode();
        if (node) {
            const uint32_t count = node->children.extent;
            if (count != 0) {
                do {
                    if (result == 1) {
                        break;
                    }
                    NiAVObject* child = node->children.entries[index];
                    result = SetSceneCollisionFilterBit14(child, traversal);
                    ++index;
                } while (index < count);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_670f62c2

// @f4 0x140dde0a0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_0b9c2137 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_0b9c2137_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_0b9c2137(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_0b9c2137_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_0b9c2137(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_0b9c2137

// @f4 0x140dde180
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4a732a31 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_4a732a31_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_4a732a31(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_4a732a31_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_4a732a31(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4a732a31

// @f4 0x140dde260
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4f954974 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_4f954974_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_4f954974(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_4f954974_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_4f954974(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4f954974

// @f4 0x140dde340
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_547add61 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_547add61_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_547add61(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_547add61_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_547add61(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_547add61

// @f4 0x140dde420
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_71c87d0d {
// src: PC_PDB_2019 0x140dde420
// BSVisit::TraverseScenegraphNPCollision<lambda> (Game/AI/Actor.cpp): depth-first walk over a scene graph, handing each
// object's Havok NP collision object to the visitor, until the visitor asks to stop.

class NiNode;
class hkVector4f;

// src: PC_PDB_2019 (bhkNPCollisionObject::SetVelocity); slot 25 tells whether the object is in a physics world
class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void* GetWorld();
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    bool SetVelocity(const hkVector4f& arLinear, const hkVector4f& arAngular);
};

// src: RTTI / vtable layout; fields from PC_PDB_2019 (NiAVObject; slot 4 IsNode returns this in NiNode)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    char pad08[0x100 - 0x08];                     // NiObjectNET data, transforms, bounds: not used here
    bhkNPCollisionObject* m_spCollisionObject;    // 100 NiPointer<NiCollisionObject>
};

class NiNode : public NiAVObject
{
public:
    char pad108[0x128 - sizeof(NiAVObject)];   // NiAVObject tail and NiNode data before the children, not used here
    NiAVObject** m_children;                   // 128 NiTObjectArray<NiPointer<NiAVObject>>
    uint16_t m_childrenCapacity;               // 130
    uint16_t m_childrenSize;                   // 132
};

extern const hkVector4f g_vectorfConstants_2_m128_f32_0;   // the zero vector

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    // The Actor.cpp lambda this traversal was instantiated with: stops every collision object that is in a world.
    struct StopCollisionVelocityFunctor
    {
        BSVisitControl operator()(bhkNPCollisionObject* collision) const
        {
            if (collision->GetWorld())
                collision->SetVelocity(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_2_m128_f32_0);
            return kContinue;
        }
    };

    template <class Functor>
    BSVisitControl TraverseScenegraphNPCollision(NiAVObject* apAVObject, const Functor& visitor)
    {
        uint32_t i = 0;
        BSVisitControl result = kContinue;
        if (apAVObject) {
            bhkNPCollisionObject* collision = apAVObject->m_spCollisionObject;
            if (collision)
                visitor(collision);
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->m_childrenSize;
                for (; i < count; ++i) {
                    if (result == kStop)
                        break;
                    NiAVObject* child = node->m_children[i];
                    result = TraverseScenegraphNPCollision(child, visitor);
                }
            }
        }
        return result;
    }

    template BSVisitControl TraverseScenegraphNPCollision<StopCollisionVelocityFunctor>(NiAVObject* apAVObject, const StopCollisionVelocityFunctor& visitor);
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_71c87d0d

// @f4 0x140dde4f0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_9e0ce77e {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_9e0ce77e_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_9e0ce77e(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_9e0ce77e_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_9e0ce77e(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_9e0ce77e

// @f4 0x140dde5d0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_9f4591ff {
struct Arg;

class Node;

class Child
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24();
    virtual void* GetTarget();      // 0xc8
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44();
    virtual void Notify(Arg* arg);    // 0x168
};

class Node;
struct List
{
    void* data;
    inline Node* operator[](uint32_t i) const;
};

class Node
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual Node* GetNode();  // 0x20

    int BSVisit_TraverseScenegraphNPCollision_lambda_9f4591ff(Arg** arg);

    char pad08[0xf8];
    Child* child;             // 0x100
    char pad108[0x20];
    List children;            // 0x128
    char pad130[2];
    uint16_t childCount;                // 0x132
};

inline Node* List::operator[](uint32_t i) const { return ((Node**)data)[i]; }

int Node::BSVisit_TraverseScenegraphNPCollision_lambda_9f4591ff(Arg** arg)
{
    uint32_t i = 0;
    int result = i;
    if (this)
    {
        Child* c = child;
        if (c)
        {
            if (c->GetTarget())
                c->Notify(*arg);
        }
        Node* node = GetNode();
        if (node)
        {
            uint32_t count = node->childCount;
            for (; i < count && result != 1; ++i)
                result = node->children[i]->BSVisit_TraverseScenegraphNPCollision_lambda_9f4591ff(arg);
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_9f4591ff

// @f4 0x140dde6a0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_bfcd35c4 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_bfcd35c4_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_bfcd35c4(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_bfcd35c4_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_bfcd35c4(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_bfcd35c4

// @f4 0x140dde780
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_c16cb036 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_c16cb036_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_c16cb036(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_c16cb036_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_c16cb036(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_c16cb036

// @f4 0x140ddea40
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor {
extern "C" {
extern uint32_t CombatPathMovementMessage_GetClassType_local_static_guard;
extern uint32_t CombatPathMovementMessage_GetClassType_uiclassType;
extern const char string_824[];
unsigned int __fastcall CombatObjectBase_GenerateClassType(const char* str);
void __fastcall BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t val, uint32_t seed);
}

struct Handler {
    uint8_t pad00[0x18];
    Handler* pNext;
};

struct Entry {
    uint32_t key;
    uint32_t pad04;
    Handler* val;
    Entry* next;
};

struct Table {
    uint8_t pad00[0x08];
    volatile long kLock;
    uint32_t pad0c;
    Handler* pDeferredHead;
    uint8_t pad18[0x224 - 0x18];
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t pad22c;
    Entry* pSentinel;
    uint8_t pad238[0x3b8 - 0x238];
    Entry* pEntries;

    __forceinline bool EraseBucket(Entry* cur, uint32_t key, Handler** outVal) {
        Entry* prev = 0;
        do {
            if (cur->key == key) {
                if (outVal) {
                    *outVal = cur->val;
                }
                Entry* next = cur->next;
                if (next == pSentinel) {
                    if (prev) {
                        prev->next = pSentinel;
                    }
                    cur->next = 0;
                } else {
                    cur->next = 0;
                    memcpy_s(cur, sizeof(Entry), next, sizeof(Entry));
                    next->next = 0;
                }
                ++uiFreeCount;
                return true;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != pSentinel);
        return false;
    }

    bool UnregisterMessageHandler();
};

// Removes the registered message handler from the scatter table and queues it for deferred cleanup.
// src: PC_PDB_2019 0x140ddea40
bool Table::UnregisterMessageHandler() {
    if ((CombatPathMovementMessage_GetClassType_local_static_guard & 1) == 0) {
        CombatPathMovementMessage_GetClassType_local_static_guard |= 1;
        CombatPathMovementMessage_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_824);
    }
    uint32_t key = CombatPathMovementMessage_GetClassType_uiclassType;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    if (pEntries) {
        Entry* cur = &pEntries[hash & (uiCapacity - 1)];
        if (cur->next) {
            Handler* handler;
            if (EraseBucket(cur, key, &handler)) {
                while (_InterlockedCompareExchange(&kLock, 1, 0) != 0) {}
                _mm_mfence();
                handler->pNext = pDeferredHead;
                pDeferredHead = handler;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock, 0, 1);
                return true;
            }
            return false;
        }
    }
    return false;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor

// @f4 0x140ddeb90
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_2 {
class MovementMessageActivateDoor;

extern uint32_t MovementMessageActivateDoor_GetClassType();    // MovementMessageActivateDoor::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddeb90
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageActivateDoor>()
{
    uint32_t key = MovementMessageActivateDoor_GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_2

// @f4 0x140ddecb0
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_3 {
class MovementMessageActorCollision {
public:
    static uint32_t GetClassType();
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddecb0
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageActorCollision>()
{
    uint32_t key = MovementMessageActorCollision::GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_3

// @f4 0x140ddedd0
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_4 {
class MovementMessageApproachingDoor;

extern uint32_t MovementMessageApproachingDoor_GetClassType();    // MovementMessageApproachingDoor::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddedd0
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageApproachingDoor>()
{
    uint32_t key = MovementMessageApproachingDoor_GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_4

// @f4 0x140ddeef0
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_5 {
class MovementMessageBlocked;

extern uint32_t MovementMessageBlocked_GetClassType();    // MovementMessageBlocked::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddeef0
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageBlocked>()
{
    uint32_t key = MovementMessageBlocked_GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_5

// @f4 0x140ddf010
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_6 {
class MovementMessageFreezeDirection;

extern uint32_t MovementMessageFreezeDirection_GetClassType();    // MovementMessageFreezeDirection::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddf010
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageFreezeDirection>()
{
    uint32_t key = MovementMessageFreezeDirection_GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_6

// @f4 0x140ddf130
namespace ns_ActorMovementMessageMap_16_UnregisterMessageHandler_MovementMessageJump {
class MovementMessageJump {
public:
    static uint32_t GetClassType();
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddf130
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageJump>()
{
    uint32_t key = MovementMessageJump::GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_16_UnregisterMessageHandler_MovementMessageJump

// @f4 0x140ddf250
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_7 {
extern "C" {
extern uint32_t MovementMessageNewPath_GetClassType_icrc;
extern const char string_825[];
void __fastcall BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* outHash, const char* str, uint32_t len, uint32_t seed);
void __fastcall BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t val, uint32_t seed);
}

struct Handler {
    uint8_t pad00[0x18];
    Handler* pNext;
};

struct Entry {
    uint32_t key;
    uint32_t pad04;
    Handler* val;
    Entry* next;
};

struct Table {
    uint8_t pad00[0x08];
    volatile long kLock;
    uint32_t pad0c;
    Handler* pDeferredHead;
    uint8_t pad18[0x224 - 0x18];
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t pad22c;
    Entry* pSentinel;
    uint8_t pad238[0x3b8 - 0x238];
    Entry* pEntries;

    __forceinline bool EraseBucket(Entry* cur, uint32_t key, Handler** outVal) {
        Entry* prev = 0;
        do {
            if (cur->key == key) {
                if (outVal) {
                    *outVal = cur->val;
                }
                Entry* next = cur->next;
                if (next == pSentinel) {
                    if (prev) {
                        prev->next = pSentinel;
                    }
                    cur->next = 0;
                } else {
                    cur->next = 0;
                    memcpy_s(cur, sizeof(Entry), next, sizeof(Entry));
                    next->next = 0;
                }
                ++uiFreeCount;
                return true;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != pSentinel);
        return false;
    }

    bool UnregisterMessageHandler();
};

// Removes the registered message handler from the scatter table and queues it for deferred cleanup.
// src: PC_PDB_2019 0x140ddf250
bool Table::UnregisterMessageHandler() {
    if (MovementMessageNewPath_GetClassType_icrc == 0) {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&MovementMessageNewPath_GetClassType_icrc, string_825, 0, 0);
    }
    uint32_t key = MovementMessageNewPath_GetClassType_icrc;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    if (pEntries) {
        Entry* cur = &pEntries[hash & (uiCapacity - 1)];
        if (cur->next) {
            Handler* handler;
            if (EraseBucket(cur, key, &handler)) {
                while (_InterlockedCompareExchange(&kLock, 1, 0) != 0) {}
                _mm_mfence();
                handler->pNext = pDeferredHead;
                pDeferredHead = handler;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock, 0, 1);
                return true;
            }
            return false;
        }
    }
    return false;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_7

// @f4 0x140ddf390
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_8 {
extern "C" {
extern uint32_t MovementMessagePathComplete_GetClassType_icrc;
extern const char string_827[];
void __fastcall BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* outHash, const char* str, uint32_t len, uint32_t seed);
void __fastcall BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t val, uint32_t seed);
}

struct Handler {
    uint8_t pad00[0x18];
    Handler* pNext;
};

struct Entry {
    uint32_t key;
    uint32_t pad04;
    Handler* val;
    Entry* next;
};

struct Table {
    uint8_t pad00[0x08];
    volatile long kLock;
    uint32_t pad0c;
    Handler* pDeferredHead;
    uint8_t pad18[0x224 - 0x18];
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t pad22c;
    Entry* pSentinel;
    uint8_t pad238[0x3b8 - 0x238];
    Entry* pEntries;

    __forceinline bool EraseBucket(Entry* cur, uint32_t key, Handler** outVal) {
        Entry* prev = 0;
        do {
            if (cur->key == key) {
                if (outVal) {
                    *outVal = cur->val;
                }
                Entry* next = cur->next;
                if (next == pSentinel) {
                    if (prev) {
                        prev->next = pSentinel;
                    }
                    cur->next = 0;
                } else {
                    cur->next = 0;
                    memcpy_s(cur, sizeof(Entry), next, sizeof(Entry));
                    next->next = 0;
                }
                ++uiFreeCount;
                return true;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != pSentinel);
        return false;
    }

    bool UnregisterMessageHandler();
};

// Removes the registered message handler from the scatter table and queues it for deferred cleanup.
// src: PC_PDB_2019 0x140ddf390
bool Table::UnregisterMessageHandler() {
    if (MovementMessagePathComplete_GetClassType_icrc == 0) {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&MovementMessagePathComplete_GetClassType_icrc, string_827, 0, 0);
    }
    uint32_t key = MovementMessagePathComplete_GetClassType_icrc;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    if (pEntries) {
        Entry* cur = &pEntries[hash & (uiCapacity - 1)];
        if (cur->next) {
            Handler* handler;
            if (EraseBucket(cur, key, &handler)) {
                while (_InterlockedCompareExchange(&kLock, 1, 0) != 0) {}
                _mm_mfence();
                handler->pNext = pDeferredHead;
                pDeferredHead = handler;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock, 0, 1);
                return true;
            }
            return false;
        }
    }
    return false;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_8

// @f4 0x140ddf4d0
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_9 {
extern "C" {
extern uint32_t MovementMessagePathFailed_GetClassType_icrc;
extern const char string_828[];
void __fastcall BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* outHash, const char* str, uint32_t len, uint32_t seed);
void __fastcall BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t val, uint32_t seed);
}

struct Handler {
    uint8_t pad00[0x18];
    Handler* pNext;
};

struct Entry {
    uint32_t key;
    uint32_t pad04;
    Handler* val;
    Entry* next;
};

struct Table {
    uint8_t pad00[0x08];
    volatile long kLock;
    uint32_t pad0c;
    Handler* pDeferredHead;
    uint8_t pad18[0x224 - 0x18];
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t pad22c;
    Entry* pSentinel;
    uint8_t pad238[0x3b8 - 0x238];
    Entry* pEntries;

    __forceinline bool EraseBucket(Entry* cur, uint32_t key, Handler** outVal) {
        Entry* prev = 0;
        do {
            if (cur->key == key) {
                if (outVal) {
                    *outVal = cur->val;
                }
                Entry* next = cur->next;
                if (next == pSentinel) {
                    if (prev) {
                        prev->next = pSentinel;
                    }
                    cur->next = 0;
                } else {
                    cur->next = 0;
                    memcpy_s(cur, sizeof(Entry), next, sizeof(Entry));
                    next->next = 0;
                }
                ++uiFreeCount;
                return true;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != pSentinel);
        return false;
    }

    bool UnregisterMessageHandler();
};

// Removes the registered message handler from the scatter table and queues it for deferred cleanup.
// src: PC_PDB_2019 0x140ddf4d0
bool Table::UnregisterMessageHandler() {
    if (MovementMessagePathFailed_GetClassType_icrc == 0) {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&MovementMessagePathFailed_GetClassType_icrc, string_828, 0, 0);
    }
    uint32_t key = MovementMessagePathFailed_GetClassType_icrc;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    if (pEntries) {
        Entry* cur = &pEntries[hash & (uiCapacity - 1)];
        if (cur->next) {
            Handler* handler;
            if (EraseBucket(cur, key, &handler)) {
                while (_InterlockedCompareExchange(&kLock, 1, 0) != 0) {}
                _mm_mfence();
                handler->pNext = pDeferredHead;
                pDeferredHead = handler;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock, 0, 1);
                return true;
            }
            return false;
        }
    }
    return false;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_9

// @f4 0x140ddf610
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_10 {
class MovementMessagePlayIdle;

extern uint32_t MovementMessagePlayIdle_GetClassType();    // MovementMessagePlayIdle::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddf610
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessagePlayIdle>()
{
    uint32_t key = MovementMessagePlayIdle_GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_10

// @f4 0x140ddf730
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_11 {
class MovementMessageSetStaticPath;

extern uint32_t MovementMessageSetStaticPath_GetClassType();    // MovementMessageSetStaticPath::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddf730
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageSetStaticPath>()
{
    uint32_t key = MovementMessageSetStaticPath_GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_11

// @f4 0x140ddf850
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_12 {
extern "C" {
extern uint32_t MovementMessageUpdateRequestImmediate_GetClassType_icrc;
extern const char string_826[];
void __fastcall BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* outHash, const char* str, uint32_t len, uint32_t seed);
void __fastcall BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t val, uint32_t seed);
}

struct Handler {
    uint8_t pad00[0x18];
    Handler* pNext;
};

struct Entry {
    uint32_t key;
    uint32_t pad04;
    Handler* val;
    Entry* next;
};

struct Table {
    uint8_t pad00[0x08];
    volatile long kLock;
    uint32_t pad0c;
    Handler* pDeferredHead;
    uint8_t pad18[0x224 - 0x18];
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t pad22c;
    Entry* pSentinel;
    uint8_t pad238[0x3b8 - 0x238];
    Entry* pEntries;

    __forceinline bool EraseBucket(Entry* cur, uint32_t key, Handler** outVal) {
        Entry* prev = 0;
        do {
            if (cur->key == key) {
                if (outVal) {
                    *outVal = cur->val;
                }
                Entry* next = cur->next;
                if (next == pSentinel) {
                    if (prev) {
                        prev->next = pSentinel;
                    }
                    cur->next = 0;
                } else {
                    cur->next = 0;
                    memcpy_s(cur, sizeof(Entry), next, sizeof(Entry));
                    next->next = 0;
                }
                ++uiFreeCount;
                return true;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != pSentinel);
        return false;
    }

    bool UnregisterMessageHandler();
};

// Removes the registered message handler from the scatter table and queues it for deferred cleanup.
// src: PC_PDB_2019 0x140ddf850
bool Table::UnregisterMessageHandler() {
    if (MovementMessageUpdateRequestImmediate_GetClassType_icrc == 0) {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&MovementMessageUpdateRequestImmediate_GetClassType_icrc, string_826, 0, 0);
    }
    uint32_t key = MovementMessageUpdateRequestImmediate_GetClassType_icrc;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    if (pEntries) {
        Entry* cur = &pEntries[hash & (uiCapacity - 1)];
        if (cur->next) {
            Handler* handler;
            if (EraseBucket(cur, key, &handler)) {
                while (_InterlockedCompareExchange(&kLock, 1, 0) != 0) {}
                _mm_mfence();
                handler->pNext = pDeferredHead;
                pDeferredHead = handler;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock, 0, 1);
                return true;
            }
            return false;
        }
    }
    return false;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_12

// @f4 0x140ddf990
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_13 {
class MovementMessageWarpToLocation;

extern uint32_t MovementMessageWarpToLocation_GetClassType();    // MovementMessageWarpToLocation::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddf990
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageWarpToLocation>()
{
    uint32_t key = MovementMessageWarpToLocation_GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_13

// @f4 0x140ddfab0
namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_14 {
class MovementMessageWarpToMultiple;

extern uint32_t MovementMessageWarpToMultiple_GetClassType();    // MovementMessageWarpToMultiple::GetClassType

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);
}

template <int N>
class ActorMovementMessageMap {
public:
    struct FreeListElem {
        uint8_t RawElem[24];
        FreeListElem* pNext;
    };

    struct ScatterEntry {
        uint32_t key;
        FreeListElem* value;
        ScatterEntry* next;
    };

    struct AlwaysMatchExtractValueFunctor {
        FreeListElem** pValueStore;
        AlwaysMatchExtractValueFunctor(FreeListElem** p) : pValueStore(p) {}
        void operator()(FreeListElem* v) const
        {
            if (pValueStore) {
                *pValueStore = v;
            }
        }
    };

    void* vftable;                  // +0x000
    volatile long uiLock;           // +0x008
    uint32_t unk00c;                // +0x00c
    FreeListElem* pFree;            // +0x010
    uint8_t Elems[0x208];           // +0x018
    uint32_t tableUnk;              // +0x220
    uint32_t uiSize;                // +0x224
    uint32_t uiFree;                // +0x228
    uint32_t uiLastFree;            // +0x22c
    ScatterEntry* pTerminator;      // +0x230
    uint8_t staticBuf[0x180];       // +0x238
    ScatterEntry* pTable;           // +0x3b8

    template <class Functor>
    __forceinline bool ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t& arKey, Functor& arFunctor)
    {
        if (apTable) {
            ScatterEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
            if (entry->next) {
                ScatterEntry* pprevElem = 0;
                do {
                    if (entry->key == arKey) {
                        arFunctor(entry->value);
                        ScatterEntry* next = entry->next;
                        if (next == pTerminator) {
                            if (pprevElem) {
                                pprevElem->next = pTerminator;
                            }
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                            next->next = 0;
                        }
                        ++uiFree;
                        return true;
                    }
                    pprevElem = entry;
                    entry = entry->next;
                } while (entry != pTerminator);
                return false;
            }
        }
        return false;
    }

    template <class T>
    bool UnregisterMessageHandler();
};

// src: PC_PDB_2019 0x140ddfab0
template <>
template <>
bool ActorMovementMessageMap<16>::UnregisterMessageHandler<MovementMessageWarpToMultiple>()
{
    uint32_t key = MovementMessageWarpToMultiple_GetClassType();
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    FreeListElem* removed;
    AlwaysMatchExtractValueFunctor fn(&removed);
    bool result = ConditionalRemoveAt(pTable, hash, key, fn);
    if (result) {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
        }
        _mm_mfence();
        removed->pNext = pFree;
        pFree = removed;
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }
    return result;
}
}   // namespace ns_ActorMovementMessageMap_UnregisterMessageHandler_Actor_14

// @f4 0x140ddfd70
namespace ns_ActorMovementMessageMap_16_ctor {
extern const uint32_t BSTScatterTableKernel_deadbeef_238;

// The fixed free list of handler wrappers at the start of the map.
struct HandlerFreeList {
	void* vtable;
	uint32_t lock;
	uint32_t pad0C;
	void* freeHead;
	uint8_t storage[0x200];

	HandlerFreeList* BSTStaticFreeList_ctor();
};

// Hash map of message handlers with inline storage for sixteen entries.
struct HandlerTable {
	uint64_t unk00;
	uint32_t unk08;
	uint32_t capacity;  // 0x0C
	uint32_t free;      // 0x10
	uint32_t good;      // 0x14
	const void* sentinel;  // 0x18
	uint8_t storage[0x180];
	void* entries;  // 0x1A0
};

struct ActorMovementMessageMap16 {
	HandlerFreeList freeList;
	HandlerTable handlers;  // 0x218

	ActorMovementMessageMap16* ActorMovementMessageMap_16_ctor();
};

// Builds the free list, then an empty handler table.
ActorMovementMessageMap16* ActorMovementMessageMap16::ActorMovementMessageMap_16_ctor()
{
	freeList.BSTStaticFreeList_ctor();
	handlers.capacity = 0;
	handlers.free = 0;
	handlers.good = 0;
	handlers.sentinel = &BSTScatterTableKernel_deadbeef_238;
	handlers.entries = 0;
	return this;
}
}   // namespace ns_ActorMovementMessageMap_16_ctor

// @f4 0x140ddfdb0
namespace ns_BSScrapArray_Actor_ctor_u_int {
class Actor;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<Actor*>: a BSTArray<Actor*, BSScrapArrayAllocator>.
class ActorPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    ActorPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ActorPtrScrapArray* ActorPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(Actor*));
    return this;
}
}   // namespace ns_BSScrapArray_Actor_ctor_u_int

// @f4 0x140ddfe20
namespace ns_BSScrapArray_TESBoundObject_ctor_u_int_u_int {
void BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_u_int_u_int(void* apThis);

void* BSScrapArray_TESBoundObject_ctor_u_int_u_int(void* apThis)
{
	BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_u_int_u_int(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_TESBoundObject_ctor_u_int_u_int

// @f4 0x140ddfe40
namespace ns_BSScrapArray_TESPackage_ctor {
// Object whose fields are anonymous in the game's type information.
struct UnkObject {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject* BSScrapArray_TESPackage_ctor(UnkObject* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace ns_BSScrapArray_TESPackage_ctor

// @f4 0x140ddfe70
namespace ns_BSScrapArray_BSTTuple_unsigned_int_unsigned_int_ctor_void {
// Object whose fields are anonymous in the game's type information.
struct UnkObject {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject* BSScrapArray_BSTTuple_unsigned_int_unsigned_int_ctor(UnkObject* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace ns_BSScrapArray_BSTTuple_unsigned_int_unsigned_int_ctor_void

// @f4 0x140ddfea0
namespace ns_BSScrapArray_InteractionUtils_InteractionData_ctor_void {
// Object whose fields are anonymous in the game's type information.
struct UnkObject {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject* BSScrapArray_InteractionUtils_InteractionData_ctor_void(UnkObject* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace ns_BSScrapArray_InteractionUtils_InteractionData_ctor_void

// @f4 0x140ddfed0
namespace ns_BSScrapArray_AnimationSpeedInformationTypes_RequestedSpeed_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed>: a BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>.
class AnimationSpeedInformationTypes_RequestedSpeedScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    AnimationSpeedInformationTypes_RequestedSpeedScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
AnimationSpeedInformationTypes_RequestedSpeedScrapArray* AnimationSpeedInformationTypes_RequestedSpeedScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 4  /* sizeof(AnimationSpeedInformationTypes::RequestedSpeed) */);
    return this;
}
}   // namespace ns_BSScrapArray_AnimationSpeedInformationTypes_RequestedSpeed_ctor

// @f4 0x140ddff40
namespace ns_BSScrapArray_BGSObjectInstance_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BGSObjectInstance>: a BSTArray<BGSObjectInstance, BSScrapArrayAllocator>.
class BGSObjectInstanceScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSObjectInstanceScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSObjectInstanceScrapArray* BGSObjectInstanceScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BGSObjectInstance) */);
    return this;
}
}   // namespace ns_BSScrapArray_BGSObjectInstance_ctor

// @f4 0x140ddffb0
namespace ns_BSScrapArray_EquippedWeapon_ctor {
// Object whose fields are anonymous in the game's type information.
struct UnkObject {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject* BSScrapArray_EquippedWeapon_ctor(UnkObject* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace ns_BSScrapArray_EquippedWeapon_ctor

// @f4 0x140ddffe0
namespace ns_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_ctor {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorWantBlockChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, int, ActorWantBlockChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const int& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_ctor

// @f4 0x140de0040
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorCCNormDotUpChannel_ctor {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorCCNormDotUpChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorCCNormDotUpChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorCCNormDotUpChannel_ctor

// @f4 0x140de00a0
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ctor {
// src: Bethesda's BSFixedString (copy constructor is an import)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other) throw();
    void* data;
};

// src: Bethesda's intrusive reference count base
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

void ActorDirectionChannel_Actor_float_ctor(void* member) throw(); // constructor of the member at 0x20

struct BSAnimationGraphChannel_Member
{
    BSAnimationGraphChannel_Member() throw() { ActorDirectionChannel_Actor_float_ctor(this); }
    uint64_t data;
};

// src: RTTI
class BSAnimationGraphChannel : public BSIntrusiveRefCounted
{
public:
    BSAnimationGraphChannel(const BSFixedString& name) throw() : channelName(name), value(0) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString                  channelName; // 0x10
    uint32_t                       value;       // 0x18
    BSAnimationGraphChannel_Member unk20;       // 0x20
};

class Actor;
class ActorDirectionChannel;

// src: RTTI
template <class T, class V, class C>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel
{
public:
    BSTAnimationGraphDataChannel(const BSFixedString& name, T* object, const uint32_t& initial) throw()
        : BSAnimationGraphChannel(name), object(object)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    BSTAnimationGraphDataChannel* BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ctor(const BSFixedString& name, T* object, const uint32_t& initial);

    T* object; // 0x28
};

typedef BSTAnimationGraphDataChannel<Actor, float, ActorDirectionChannel> ActorDirectionDataChannel;

// Constructor of the actor direction channel.
template <>
ActorDirectionDataChannel* ActorDirectionDataChannel::BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ctor(const BSFixedString& name, Actor* object, const uint32_t& initial)
{
    this->ActorDirectionDataChannel::BSTAnimationGraphDataChannel(name, object, initial);
    return this;
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ctor

// @f4 0x140de0180
namespace ns_BSTAnimationGraphDataChannel_ctor_Actor_2 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorLeftWeaponSpeedChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorLeftWeaponSpeedChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_Actor_2

// @f4 0x140de01e0
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorPitchChannel_ctor {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorPitchChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorPitchChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorPitchChannel_ctor

// @f4 0x140de0240
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorPitchDeltaChannel_ctor {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorPitchDeltaChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorPitchDeltaChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorPitchDeltaChannel_ctor

// @f4 0x140de02a0
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorRollChannel_ctor {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorRollChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorRollChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorRollChannel_ctor

// @f4 0x140de0370
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorSpeedSmoothedChannel_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    uint8_t pad28[0x20];
    void* m48; // +0x48
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char BSAnimationGraphChannel_vftable[];
extern unsigned char BSTAnimationGraphDataChannel_vftable_3[];
extern unsigned char BSTAnimationGraphDataChannel_vftable_4[];
void ActorSpeedSmoothedChannel_Actor_float_ctor(void*);
void BSFixedString_ctor_BSFixedString(void*, void*, void*, void*);

void* BSTAnimationGraphDataChannel_Actor_float_ActorSpeedSmoothedChannel_ctor(Object* arChannelName, void* arObject, void* arInitialVal, Object2* apArg1)
{
    arChannelName->m8 = 0;
    (&arChannelName->m0)[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_ctor_BSFixedString(&arChannelName->m10, arObject, arInitialVal, apArg1);
    arChannelName->m18 = 0;
    ActorSpeedSmoothedChannel_Actor_float_ctor(&arChannelName->m20);
    arChannelName->m48 = arInitialVal;
    arChannelName->m0 = BSTAnimationGraphDataChannel_vftable_3;
    arChannelName->m20 = BSTAnimationGraphDataChannel_vftable_4;
    arChannelName->m18 = apArg1->m0;
    return arChannelName;
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorSpeedSmoothedChannel_ctor

// @f4 0x140de03f0
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTimeDeltaChannel_ctor {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorTimeDeltaChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorTimeDeltaChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTimeDeltaChannel_ctor

// @f4 0x140de0450
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTurnDeltaChannel_ctor {
// src: modding community; interned animation channel name.
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    const char* data;
};

// src: reasoned name; initialization of the channel synchronization state.
extern void ActorTurnDeltaChannel_Actor_float_ctor(void* state);

// src: reasoned name; shared reference count initialized before channel construction.
class AnimationChannelReferenceCount {
public:
    AnimationChannelReferenceCount() : referenceCount(0) {}

    uint32_t referenceCount;
};

// src: RTTI.
class BSAnimationGraphChannel : public AnimationChannelReferenceCount {
public:
    BSAnimationGraphChannel(const BSFixedString& channelName)
        : name(channelName), channelIndex(0) {
        ActorTurnDeltaChannel_Actor_float_ctor(&state);
    }
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
    uint32_t channelIndex;
    void* state;
};

// src: RTTI.
class Actor;
// src: RTTI.
class ActorTurnDeltaChannel;

// src: RTTI.
template <class Owner, class Value, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    BSTAnimationGraphDataChannel(const BSFixedString& channelName, Owner* channelOwner,
                                const uint32_t& index);
    virtual ~BSTAnimationGraphDataChannel();

    Owner* owner;
};

// src: RTTI; constructs the actor turn delta animation channel.
template <>
BSTAnimationGraphDataChannel<Actor, float, ActorTurnDeltaChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& channelName, Actor* channelOwner, const uint32_t& index)
    : BSAnimationGraphChannel(channelName), owner(channelOwner) {
    channelIndex = index;
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTurnDeltaChannel_ctor

// @f4 0x140de04c0
namespace ns_BSTAnimationGraphDataChannel_ctor_Actor_3 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    uint8_t pad28[0x18];
    void* m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char BSAnimationGraphChannel_vftable[];
extern unsigned char BSTAnimationGraphDataChannel_vftable[];
extern unsigned char BSTAnimationGraphDataChannel_vftable_2[];
void ActorTurnDeltaSmoothedChannel_Actor_float_ctor(void*);
void BSFixedString_ctor_BSFixedString(void*, void*, void*, void*);

void* BSTAnimationGraphDataChannel_ctor_Actor(Object* arChannelName, void* arObject, void* arInitialVal, Object2* apArg1)
{
    arChannelName->m8 = 0;
    (&arChannelName->m0)[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_ctor_BSFixedString(&arChannelName->m10, arObject, arInitialVal, apArg1);
    arChannelName->m18 = 0;
    ActorTurnDeltaSmoothedChannel_Actor_float_ctor(&arChannelName->m20);
    arChannelName->m40 = arInitialVal;
    arChannelName->m0 = BSTAnimationGraphDataChannel_vftable;
    arChannelName->m20 = BSTAnimationGraphDataChannel_vftable_2;
    arChannelName->m18 = apArg1->m0;
    return arChannelName;
}
}   // namespace ns_BSTAnimationGraphDataChannel_ctor_Actor_3

// @f4 0x140de0540
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorWeaponSpeedChannel_ctor {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorWeaponSpeedChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorWeaponSpeedChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorWeaponSpeedChannel_ctor

// @f4 0x140de05a0
namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCOnStairsChannel_ctor {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    // members
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorCCOnStairsChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // members
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // members
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    uint32_t value;  // a bool channel keeps its value in 32 bits
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, bool, ActorCCOnStairsChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const bool& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCOnStairsChannel_ctor

// @f4 0x140de0600
namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCSuportChannel_ctor {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    // members
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorCCSuportChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // members
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // members
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    uint32_t value;  // a bool channel keeps its value in 32 bits
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, bool, ActorCCSuportChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const bool& initial);
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCSuportChannel_ctor

// @f4 0x140de0660
namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140de0680
namespace ns_BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140de06a0
namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140de06c0
namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140de06e0
namespace ns_BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140de0700
namespace ns_BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140de0720
namespace ns_BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140de0740
namespace ns_BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140de0760
namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140de0780
namespace ns_BSTArray_ctor_Actor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_Actor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_Actor

// @f4 0x140de07a0
namespace ns_BSTArray_ctor_Actor_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_Actor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_Actor_2

// @f4 0x140de07c0
namespace ns_BSTArray_ctor_Actor_3 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_Actor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_Actor_3

// @f4 0x140de07e0
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_ctor_u_int {
// An allocator object: its vtable, a pointer to the object it serves and a scratch slot.
class BSScrapArrayAllocator {
public:
    const void* vtable;    // +0x00
    void* owner;           // +0x08
    uint32_t scratch;      // +0x10
};

// A dynamic array of pointers whose storage comes from the thread's scrap heap.
struct BSScrapArray {
    BSScrapArrayAllocator allocator;  // +0x00
    uint32_t size;                    // +0x18
    uint32_t capacity;                // +0x1c
};

// Zeroes the element count of an array base.
void BSTArrayBase_ctor(void* arrayBase);
// Copies the array's elements into the block the functor allocates.
void BSTArrayBase_InitialReserve(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

// Builds a copy of the array on this array's own storage.  src: reasoned name (copies a BSScrapArray)
void* BSTArray_Actor_BSScrapArrayAllocator_ctor_u_int(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    BSTArrayBase_ctor(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    BSTArrayBase_InitialReserve(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_ctor_u_int

// @f4 0x140de0850
namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_ctor

// @f4 0x140de0880
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_u_int_u_int {
void BSTArrayBase_ctor(void* self) throw();

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

class ScrapArray : public BSScrapArrayAllocator
{
public:
    ScrapArray* BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_u_int_u_int(uint32_t minCount, uint32_t count);

    BSTArrayBase base;      // 0x18
};

ScrapArray* ScrapArray::BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_u_int_u_int(uint32_t minCount, uint32_t count)
{
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t reserve = count;
    if (minCount > count)
        reserve = minCount;
    if (BSTArrayBase_InitialReserve(&base, functor, reserve, 8) && count)
        base.size = count;
    return this;
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_u_int_u_int

// @f4 0x140de0910
namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_ctor {
// Object whose leading fields are anonymous in the game's type information;
// its last member is the element-count block of a dynamic array.
struct UnkObject {
    void* unk00;             // +0x00
    void* unk08;             // +0x08
    uint32_t unk10;          // +0x10
    uint32_t unk14;          // +0x14
    BSTArrayBase unk18;      // +0x18
};

void* BSTArrayBase_ctor(BSTArrayBase*);

UnkObject* BSTArray_TESPackage_BSScrapArrayAllocator_ctor(UnkObject* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_ctor

// @f4 0x140de0940
namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSScrapArrayAllocator_ctor_void {
// Object whose leading fields are anonymous in the game's type information;
// its last member is the element-count block of a dynamic array.
struct UnkObject {
    void* unk00;             // +0x00
    void* unk08;             // +0x08
    uint32_t unk10;          // +0x10
    uint32_t unk14;          // +0x14
    BSTArrayBase unk18;      // +0x18
};

void* BSTArrayBase_ctor(BSTArrayBase*);

UnkObject* BSTArray_BSTTuple_unsigned_int_unsigned_int_BSScrapArrayAllocator_ctor_void(UnkObject* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSScrapArrayAllocator_ctor_void

// @f4 0x140de0970
namespace ns_BSTArray_ctor_Actor_4 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor_Actor_4(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_Actor_4

// @f4 0x140de09a0
namespace ns_BSTArray_ctor_Actor_5 {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    void* first;
    void* second;
    uint32_t count;
    uint32_t unknown014;
    Member member;

    Holder* BSTArray_ctor_Actor_5();
};

void BSTArrayBase_ctor(Member* member);

// Starts empty and constructs the member.
Holder* Holder::BSTArray_ctor_Actor_5()
{
    first = 0;
    second = 0;
    count = 0;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSTArray_ctor_Actor_5

// @f4 0x140de09d0
namespace ns_BSTArray_ctor_Actor_6 {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_ctor_Actor_6(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_ctor_Actor_6

// @f4 0x140de0a00
namespace ns_BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_ctor_void {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_ctor_void(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_ctor_void

// @f4 0x140de0a30
namespace ns_BSTArray_ctor_u_int_Actor {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t count, uint32_t itemSize);

// An array of 32-bit items taken from a scrap heap.
class UintScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for count items and returns it.
UintScrapBSTArray* BSTArray_ctor_u_int_Actor(UintScrapBSTArray* array, uint32_t count)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(static_cast<BSTArrayBase*>(array));
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(static_cast<BSTArrayBase*>(array), &functor, count, sizeof(uint32_t));
    return array;
}
}   // namespace ns_BSTArray_ctor_u_int_Actor

// @f4 0x140de0aa0
namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BGSObjectInstance, BSScrapArrayAllocator>
class BGSObjectInstanceScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSObjectInstanceScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSObjectInstanceScrapBSTArray* BGSObjectInstanceScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BGSObjectInstance) */);
    return this;
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_ctor

// @f4 0x140de0b10
namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_ctor {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_EquippedWeapon_BSScrapArrayAllocator_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_ctor

// @f4 0x140de0d90
namespace ns_BSTEventSource_ActorCPMEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE0D90 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE0D90();
};

// Starts unlocked with empty lists.
LockedLists140DE0D90::LockedLists140DE0D90() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ActorCPMEvent_ctor

// @f4 0x140de0e00
namespace ns_BSTEventSource_ActorItemEquipped_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE0E00 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE0E00();
};

// Starts unlocked with empty lists.
LockedLists140DE0E00::LockedLists140DE0E00() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ActorItemEquipped_Event_ctor

// @f4 0x140de0e70
namespace ns_BSTEventSource_ActorKill_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE0E70 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE0E70();
};

// Starts unlocked with empty lists.
LockedLists140DE0E70::LockedLists140DE0E70() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ActorKill_Event_ctor

// @f4 0x140de0ee0
namespace ns_BSTEventSource_AssaultCrime_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE0EE0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE0EE0();
};

// Starts unlocked with empty lists.
LockedLists140DE0EE0::LockedLists140DE0EE0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_AssaultCrime_Event_ctor

// @f4 0x140de0f50
namespace ns_BSTEventSource_AttachReference_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE0F50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE0F50();
};

// Starts unlocked with empty lists.
LockedLists140DE0F50::LockedLists140DE0F50() : flag(false)
{
}
}   // namespace ns_BSTEventSource_AttachReference_Event_ctor

// @f4 0x140de0fc0
namespace ns_BSTEventSource_DisarmedEvent_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140DE0FC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140DE0FC0();
};

// Starts unlocked with empty lists.
LockedLists140DE0FC0::LockedLists140DE0FC0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_DisarmedEvent_Event_ctor

// @f4 0x140de3050
namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkActorCPMEvent;  // BSTEventSink<ActorCPMEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ActorCPMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorCPMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkActorCPMEventPtrArray::BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140de3090
namespace ns_BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkActorItemEquipped_Event;  // BSTEventSink<ActorItemEquipped::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ActorItemEquipped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorItemEquipped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkActorItemEquipped_EventPtrArray::BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140de30d0
namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkActorKill_Event;  // BSTEventSink<ActorKill::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ActorKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkActorKill_EventPtrArray::BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140de3110
namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkAssaultCrime_Event;  // BSTEventSink<AssaultCrime::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<AssaultCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAssaultCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkAssaultCrime_EventPtrArray::BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140de3150
namespace ns_BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkAttachReference_Event;  // BSTEventSink<AttachReference::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<AttachReference::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAttachReference_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkAttachReference_EventPtrArray::BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140de3190
namespace ns_BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkDisarmedEvent_Event;  // BSTEventSink<DisarmedEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DisarmedEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisarmedEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDisarmedEvent_EventPtrArray::BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140de31d0
namespace ns_BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkFactionRankChange_Event;  // BSTEventSink<FactionRankChange::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<FactionRankChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFactionRankChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkFactionRankChange_EventPtrArray::BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140de3210
namespace ns_BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkGrandTheftHorse_Event;  // BSTEventSink<GrandTheftHorse::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<GrandTheftHorse::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkGrandTheftHorse_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkGrandTheftHorse_EventPtrArray::BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140de3250
namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkMurderCrime_Event;  // BSTEventSink<MurderCrime::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MurderCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMurderCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMurderCrime_EventPtrArray::BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140de3290
namespace ns_BSTArray_dtor_Actor {
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEvent;  // BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Actor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray::BSTArray_dtor_Actor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Actor

// @f4 0x140de32d0
namespace ns_BSTArray_dtor_Actor_2 {
struct BSTEventSinkPerkValueEvents_PerkValueChangedEvent;  // BSTEventSink<PerkValueEvents::PerkValueChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Actor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray::BSTArray_dtor_Actor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Actor_2

// @f4 0x140de3310
namespace ns_BSTArray_dtor_Actor_3 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Actor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray::BSTArray_dtor_Actor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Actor_3

// @f4 0x140de3350
namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_dtor {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_dtor

// @f4 0x140de3390
namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_dtor {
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

    void BSTArray_TESPackage_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESPackage_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_dtor

// @f4 0x140de33c0
namespace ns_BSTArray_dtor_Actor_4 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000(int value);
    long refCount;
};

struct Entry
{
    uint8_t unknown000[8];
    RefCounted* ref;
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_dtor_Actor_4(Object* object)
{
    Entry* entries = object->entries;
    if (entries != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                RefCounted* ref = entries->ref;
                if (ref != NULL && _InterlockedDecrement(&ref->refCount) == 0)
                    ref->unknown000(1);
                ++entries;
            } while (--remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSTArray_dtor_Actor_4

// @f4 0x140de3430
namespace ns_BSTArray_dtor_Actor_5 {
void BSTArray_Clear_Actor_3(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_Actor_5(void* apArg1)
{
    BSTArray_Clear_Actor_3(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSTArray_dtor_Actor_5

// @f4 0x140de3450
namespace ns_BSTArray_dtor_Actor_6 {
typedef uint64_t (*Callback1R)(uint64_t);
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_dtor_Actor_6(int64_t argument1)
{
  int64_t *value1;
  int value2;
  uint64_t value3;
  int64_t *value4;

  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value4 = (int64_t *)(*(int64_t *)(argument1 + 8) + 8);
      value3 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        value1 = (int64_t *)*value4;
        if ((value1 != (int64_t *)0x0) &&
           (value2 = (int32_t)(((Callback1R)(*(uint64_t *)(*value1 + 0x18))))((uint64_t)(value1)), value2 == 0)) {
          ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
        }
        value4 = value4 + 2;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x18));
  return;
}
}   // namespace ns_BSTArray_dtor_Actor_6

// @f4 0x140de34e0
namespace ns_BSTArray_dtor_Actor_7 {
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

    void BSTArray_dtor_Actor_7();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_Actor_7()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_Actor_7

// @f4 0x140de3510
namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_dtor {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000(int value);
    long refCount;
};

struct Entry
{
    uint8_t unknown000[8];
    RefCounted* ref;
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_BGSObjectInstance_BSScrapArrayAllocator_dtor(Object* object)
{
    Entry* entries = object->entries;
    if (entries != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                RefCounted* ref = entries->ref;
                if (ref != NULL && _InterlockedDecrement(&ref->refCount) == 0)
                    ref->unknown000(1);
                ++entries;
            } while (--remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_dtor

// @f4 0x140de3580
namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    Object5* m0; // +0x0
    uint8_t pad8[0x10];
    Object4* m18; // +0x18
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0(int);
    int m8; // +0x8
};


void BSTArrayBase_dtor(void*);
void BSScrapArrayAllocator_Deallocate(Object*);

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_dtor(Object* apArg1)
{
    Object3* value8 = (Object3*)apArg1->m8;
    if (apArg1->m8 != 0)
    {
        Object3* value7 = (Object3*)apArg1->m8;
        if (apArg1->m18 != 0)
        {
            void* value = &apArg1->m8->m8;
            int value2 = apArg1->m18;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m18 != 0)
                {
                    Object4* value5 = cur->m18;
                    long count0 = _InterlockedDecrement((long*)&cur->m18->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                if (cur->m0 != 0)
                {
                    Object5* value6 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                    {
                        value6->vf0(1);
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x28);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        BSScrapArrayAllocator_Deallocate(apArg1);
        apArg1->m18 = 0;
        value8 = value7;
    }
    BSTArrayBase_dtor(&apArg1->m18);
}
}   // namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_dtor

// @f4 0x140de3840
namespace ns_BSTEventSource_ActorCPMEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ActorCPMEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_ActorCPMEvent_dtor

// @f4 0x140de38e0
namespace ns_BSTEventSource_ActorItemEquipped_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ActorItemEquipped_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_ActorItemEquipped_Event_dtor

// @f4 0x140de3980
namespace ns_BSTEventSource_ActorKill_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ActorKill_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_ActorKill_Event_dtor

// @f4 0x140de3a20
namespace ns_BSTEventSource_AssaultCrime_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_AssaultCrime_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_AssaultCrime_Event_dtor

// @f4 0x140de3ac0
namespace ns_BSTEventSource_AttachReference_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_AttachReference_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_AttachReference_Event_dtor

// @f4 0x140de3b60
namespace ns_BSTEventSource_DisarmedEvent_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_DisarmedEvent_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_DisarmedEvent_Event_dtor

// @f4 0x140de3c00
namespace ns_BSTEventSource_FactionRankChange_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_FactionRankChange_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_FactionRankChange_Event_dtor

// @f4 0x140de3ca0
namespace ns_BSTEventSource_GrandTheftHorse_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_GrandTheftHorse_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_GrandTheftHorse_Event_dtor

// @f4 0x140de3d40
namespace ns_BSTEventSource_MurderCrime_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_MurderCrime_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_MurderCrime_Event_dtor

// @f4 0x140de3de0
namespace ns_BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_dtor

// @f4 0x140de3e80
namespace ns_BSTEventSource_PerkValueEvents_PerkValueChangedEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PerkValueEvents_PerkValueChangedEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PerkValueEvents_PerkValueChangedEvent_dtor

// @f4 0x140de3f20
namespace ns_BSTEventSource_MovementMessageUpdateRequestImmediate_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_MovementMessageUpdateRequestImmediate_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_MovementMessageUpdateRequestImmediate_dtor

// @f4 0x140de4000
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140de4120
namespace ns_BSTObjectArena_dtor_Actor {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    void* str;
    uint64_t val;
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_Actor

// @f4 0x140de4240
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct RefBase {
    virtual ~RefBase();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj {
    uint8_t pad[0x20];
    RefBase ref;
};

struct Item {
    TargetObj* ptr;

    ~Item() {
        TargetObj* p = ptr;
        if (p) {
            p->ref.DecRef();
        }
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Releases remaining handle-ref items and frees active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140de4380
namespace ns_BSTObjectArena_dtor_Actor_2 {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Page {
    uint32_t items[32];
    Page* next;
};

struct ChunkQueue {
    void* alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        ScrapHeap_Deallocate(alloc, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Drains remaining uint32 items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        ScrapHeap_Deallocate(alloc, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_Actor_2

// @f4 0x140de44b0
namespace ns_BSTPathingSmartPointerMap_dtor {
void BSTArray_Clear_Actor_3(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTPathingSmartPointerMap_dtor(void* apArg1)
{
    BSTArray_Clear_Actor_3(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSTPathingSmartPointerMap_dtor

// @f4 0x140de44f0
namespace ns_BSTScatterTableBase_dtor_Actor {
// Destroys a hash table with sixteen inline entries: each used entry's key and value go to a do-nothing functor and the
// entry is marked free, then the counters are reset and the table pointer cleared.
// Names from the PDB (src: PDB 1.10.155): the counters, the table pointer, the value type and the do-nothing functor.
// The table and its entry are private stand-ins (the game's are instances of the BSTScatterTableBase and
// BSTScatterTableEntry templates, src: PDB 1.10.155), with offset names for what this function does not touch.

template <class T> struct BSTFreeListElem;   // src: PDB 1.10.155
struct RawMessageHandlerWrapperType;         // src: PDB 1.10.155

typedef BSTFreeListElem<RawMessageHandlerWrapperType>* HandlerNode;

struct ScatterTableEntry
{
    uint32_t           key;
    HandlerNode        value;
    ScatterTableEntry* next;
};

class StaticScatterTable
{
public:
    ~StaticScatterTable();

    // NoOpFunctor (src: PDB 1.10.155)
    static void BSTScatterTableKernel_NoOpFunctor_Actor(const uint32_t& key, HandlerNode const& value);

    uint8_t            unknown000[0x4];
    uint32_t           uiSize;       // 04
    uint32_t           uiFree;       // 08
    uint32_t           uiLastFree;   // 0C
    uint8_t            unknown010[0x188];
    ScatterTableEntry* pTable;       // 198
};

StaticScatterTable::~StaticScatterTable()
{
    if (pTable)
    {
        ScatterTableEntry* entry = pTable;
        for (uint32_t count = uiSize; count; )
        {
            --count;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_Actor(entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        uiSize = 0;
        uiFree = 0;
        pTable = 0;
        uiLastFree = 0;
    }
    else
    {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_Actor

// @f4 0x140de4580
namespace ns_BSTScatterTableDefaultKVStorage_dtor_Actor {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x8.  src: reasoned name
struct Holder {
    char unknown000[0x8];
    RefObject* object;

    void BSTScatterTableDefaultKVStorage_dtor_Actor();
};

void BSFixedString_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::BSTScatterTableDefaultKVStorage_dtor_Actor()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    BSFixedString_dtor(this);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_Actor

// @f4 0x140de4600
namespace ns_BSTSmallArray_SpellItem_1_dtor {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTSmallArray_SpellItem_1_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTSmallArray_SpellItem_1_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_SpellItem_1_dtor

// @f4 0x140de46a0
namespace ns_BSTSmartPointer_dtor_Actor {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor_Actor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        uint32_t result3 = (*reinterpret_cast<uint32_t (***)(char*)>(value1))[3](value1);
        if (result3 == 0) {
            char* value4 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
        return;
    }
}
}   // namespace ns_BSTSmartPointer_dtor_Actor

// @f4 0x140de4720
namespace ns_BSTTuple_dtor_Actor {
struct MemoryManager;

struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

extern "C" long _InterlockedDecrement(long* addend);

void BSPathingSolution_dtor(RefCounted* object);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTTuple_dtor_Actor(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            BSPathingSolution_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }
}
}   // namespace ns_BSTTuple_dtor_Actor

// @f4 0x140de4780
namespace ns_BSTTuple_dtor_Actor_2 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTTuple_dtor_Actor_2(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        uint32_t result3 = (*reinterpret_cast<uint32_t (***)(char*)>(value1))[3](value1);
        if (result3 == 0) {
            char* value4 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
        return;
    }
}
}   // namespace ns_BSTTuple_dtor_Actor_2

// @f4 0x140de47e0
namespace ns_CombatQueuedEventT_CombatAnimationEvent_dtor {
void BSFixedString_dtor(char*);
extern char CombatQueuedEvent_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void CombatQueuedEventT_CombatAnimationEvent_dtor(char* p0)
{
    BSFixedString_dtor((p0 + 0x18));
    BSFixedString_dtor((p0 + 0x10));
    *reinterpret_cast<char**>(p0) = CombatQueuedEvent_vftable;
}
}   // namespace ns_CombatQueuedEventT_CombatAnimationEvent_dtor

// @f4 0x140de4960
namespace ns_ActorUtils_ArmorRatingVisitor_dtor {
extern "C" void BSScrapArrayAllocator_Deallocate(void* sub);
extern "C" void BSTArrayBase_dtor(void* field);

// src: reasoned name
struct Sub
{
    uint8_t  m_auGap00[8];
    void*    m_pField8;    // 0x08
    uint8_t  m_auGap10[8];
    uint32_t m_uField18;   // 0x18
};

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x20];
    Sub     m_kSub;  // 0x20
};

// src: reasoned name
void ActorUtils_ArmorRatingVisitor_dtor(Self* self)
{
    Sub* sub = &self->m_kSub;
    if (sub->m_pField8)
    {
        BSScrapArrayAllocator_Deallocate(sub);
        sub->m_uField18 = 0;
    }
    BSTArrayBase_dtor(&sub->m_uField18);
}
}   // namespace ns_ActorUtils_ArmorRatingVisitor_dtor

// @f4 0x140de49a0
namespace ns_CombatAnimationEvent_dtor {
// Reference slot released by the shared ref-counted release routine.
struct RefSlot
{
    void* pointer;   // +0x00
};

// Object holding two released slots at +0x08 and +0x10.
struct RefSlotHolder
{
    void*   unk00;    // +0x00
    RefSlot first;    // +0x08
    RefSlot second;   // +0x10
};

void BSFixedString_dtor(RefSlot* slot);

// Releases both held references, the second one in tail position.
void CombatAnimationEvent_dtor(RefSlotHolder* self)
{
    BSFixedString_dtor(&self->second);
    return BSFixedString_dtor(&self->first);
}
}   // namespace ns_CombatAnimationEvent_dtor

// @f4 0x140de4a50
namespace ns_CombatPathStartedEvent_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSPathingSolution_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void CombatPathStartedEvent_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            BSPathingSolution_dtor(value1);
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_CombatPathStartedEvent_dtor

// @f4 0x140de4ae0
namespace ns_DefaultMessageMap_dtor {
void BSTScatterTableBase_dtor_Actor(char*);
extern char BSTFreeList_vftable[];
extern char* BSTSingletonSDMBase_pinstanceS_295;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void DefaultMessageMap_dtor(char* p0)
{
    BSTSingletonSDMBase_pinstanceS_295 = 0;
    BSTScatterTableBase_dtor_Actor((p0 + 0x220));
    *reinterpret_cast<char**>(p0) = BSTFreeList_vftable;
}
}   // namespace ns_DefaultMessageMap_dtor

// @f4 0x140de4b20
namespace ns_EquipActorOutfitItemsFunctor_dtor {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void EquipActorOutfitItemsFunctor_dtor(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	BSTArrayBase_dtor(&pArray->kBase);
	BSTArrayHeapAllocator_dtor(&pArray->kAlloc);
}
}   // namespace ns_EquipActorOutfitItemsFunctor_dtor

// @f4 0x140de4b60
namespace ns_FindActorsToRespondToCrimeinHighListVisitor_dtor {
class Counted
{
public:
    virtual void unknown000();
    virtual void unknown008();

    long refCount;
};

struct CountedHolder
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct Object
{
    uint8_t unknown000[8];
    CountedHolder* second;
    CountedHolder* first;
};

static inline void DecRefCount(Counted* counted)
{
    if ((_InterlockedDecrement(&counted->refCount) & 0x3ff) == 0)
        counted->unknown008();
}

void FindActorsToRespondToCrimeinHighListVisitor_dtor(Object* object)
{
    CountedHolder* first = object->first;
    if (first != NULL)
        DecRefCount(&first->counted);
    CountedHolder* second = object->second;
    if (second != NULL)
        DecRefCount(&second->counted);
}
}   // namespace ns_FindActorsToRespondToCrimeinHighListVisitor_dtor

// @f4 0x140de4c10
namespace ns_MovementHandlerOutputDataLargeDelta_dtor {
extern void BSFixedString_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void MovementHandlerOutputDataLargeDelta_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedString_dtor(data);
                data += 0x8;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_MovementHandlerOutputDataLargeDelta_dtor

// @f4 0x140de4df0
namespace ns_bhkCharProxyController_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* bhkCharProxyController_operator_new(size_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 16, true);
}
}   // namespace ns_bhkCharProxyController_operator_new

// @f4 0x140de4e40
namespace ns_bhkCharRigidBodyController_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* bhkCharRigidBodyController_operator_new(size_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 16, true);
}
}   // namespace ns_bhkCharRigidBodyController_operator_new

// @f4 0x140de4e90
namespace ns_bhkRagdollPenetrationUtil_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* bhkRagdollPenetrationUtil_operator_new(size_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 16, true);
}
}   // namespace ns_bhkRagdollPenetrationUtil_operator_new

// @f4 0x140de4ef0
namespace ns_BSTSmartPointer_operator_assign_Actor {
class RefCounted
{
public:
    virtual void* Destroy(uint32_t flags);
    uint32_t refCount;              // 0x08
};

struct SmartPtr_BSTSmartPointer_operator_assign_Actor
{
    SmartPtr_BSTSmartPointer_operator_assign_Actor* BSTSmartPointer_operator_assign_Actor(SmartPtr_BSTSmartPointer_operator_assign_Actor* other);

    RefCounted* object;
};

SmartPtr_BSTSmartPointer_operator_assign_Actor* SmartPtr_BSTSmartPointer_operator_assign_Actor::BSTSmartPointer_operator_assign_Actor(SmartPtr_BSTSmartPointer_operator_assign_Actor* other)
{
    RefCounted* newObj = other->object;
    RefCounted* old = object;
    if (newObj != old)
    {
        if (newObj)
            _InterlockedIncrement((long*)&newObj->refCount);
        object = newObj;
        if (old && _InterlockedDecrement((long*)&old->refCount) == 0)
            old->Destroy(1);
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_Actor

// @f4 0x140de4f30
namespace ns_BSTSmartPointer_operator_assign_Actor_2 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* object;

    SmartPointer* BSTSmartPointer_operator_assign_Actor_2(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_Actor_2(const SmartPointer& other)
{
    RefCounted* newObject = other.object;
    RefCounted* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_Actor_2

// @f4 0x140de4f70
namespace ns_BSTSmartPointer_operator_assign_IMovementParameters {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_IMovementParameters(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_IMovementParameters(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_IMovementParameters

// @f4 0x140de4fb0
namespace ns_BSTSmartPointer_operator_assign_MovementControllerNPC {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_MovementControllerNPC(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_MovementControllerNPC(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_MovementControllerNPC

// @f4 0x140de4ff0
namespace ns_BSTSmartPointer_operator_assign_PathingRequestClosePoint {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_PathingRequestClosePoint(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_PathingRequestClosePoint(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PathingRequestClosePoint

// @f4 0x140de5030
namespace ns_BSTSmartPointer_operator_assign_bhkRagdollPenetrationUtil {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_bhkRagdollPenetrationUtil(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_bhkRagdollPenetrationUtil(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_bhkRagdollPenetrationUtil

// @f4 0x140de5070
namespace ns_NiPointer_BSShaderTextureSet_operator_assign_BSShaderTextureSet {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSShaderTextureSet_operator_assign_BSShaderTextureSet(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSShaderTextureSet_operator_assign_BSShaderTextureSet

// @f4 0x140de5890
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor

// @f4 0x140de58b0
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_2 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_2(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_2

// @f4 0x140de58d0
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_3 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_3(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_3

// @f4 0x140de58f0
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_4 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_4(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_4

// @f4 0x140de5910
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_5 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_5(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_5

// @f4 0x140de5930
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_6 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_6(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_6

// @f4 0x140de5950
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_7 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_7(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_7

// @f4 0x140de5970
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_8 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_8(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_8

// @f4 0x140de5990
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_9 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_9(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_9

// @f4 0x140de59b0
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_10 {
class MovementMessagePathFailed;
class MovementMessageHandler;

template <int N>
struct ActorMovementMessageMap
{
    template <class Msg>
    struct MessageHandlerWrapper
    {
        virtual ~MessageHandlerWrapper() {}
        virtual void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_10(MovementMessageHandler* target, void* msg);

        void (MovementMessageHandler::*handler)(void*);
    };
};

class MovementBaseA { public: virtual void a0(); };
class MovementBaseB { public: virtual void b0(); };
class MovementMessageHandler : public MovementBaseA, public MovementBaseB
{
public:
    virtual void v0();
};

template <int N>
template <class Msg>
void ActorMovementMessageMap<N>::MessageHandlerWrapper<Msg>::ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_10(MovementMessageHandler* target, void* msg)
{
    (target->*handler)(msg);
}

template struct ActorMovementMessageMap<16>::MessageHandlerWrapper<MovementMessagePathFailed>;
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_10

// @f4 0x140de59d0
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_11 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_11(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_11

// @f4 0x140de59f0
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_12 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_12(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_12

// @f4 0x140de5a10
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_13 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_13(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_13

// @f4 0x140de5a30
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_14 {
struct Obj {
    char m_pad_0[0x8];
    void (*m_fn)(unsigned __int64, void*);
    int m_off;
};

void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_14(Obj* self, unsigned __int64 a, void* v) { self->m_fn(self->m_off + a, v); }
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_14

// @f4 0x140de5a50
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_15 {
// A bound callback: a function and the offset of the object it is called on, from a base address.
struct OffsetCallback
{
	void* m_unk00;
	void (*m_function)(void* a_object, void* a_argument);
	int32_t m_offset;

	void ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_15(char* a_base, void* a_argument);
};

// Calls the function on the object at the stored offset from the base.
void OffsetCallback::ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_15(char* a_base, void* a_argument)
{
	m_function(a_base + m_offset, a_argument);
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_operator_call_Actor_15

// @f4 0x140de5a70
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_Actor {
struct UnkTyped
{
    void* type;  // 00
};

struct UnkOwner
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int AnimationSystemUtils_GetAnimCharacterFunctor_operator_call(void* handler, void* object, UnkTyped* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_Actor(UnkOwner* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = AnimationSystemUtils_GetAnimCharacterFunctor_operator_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_Actor

// @f4 0x140de5ad0
namespace ns_AddPackagesToListFunc_operator_call {
struct Container
{
    uint8_t unknown000[8];
    void* unknown008;
};

void AddUnique_TESPackage_BSScrapArrayAllocator(void* object, void** value);

int AddPackagesToListFunc_operator_call(Container* object, void* value)
{
    if (value != nullptr)
    {
        AddUnique_TESPackage_BSScrapArrayAllocator(object->unknown008, &value);
    }
    return 1;
}
}   // namespace ns_AddPackagesToListFunc_operator_call

// @f4 0x140de5b00
namespace ns_AliasAddPackagesToListFunc_operator_call {
class TESPackage;
class BGSRefAlias;
class BSScrapArrayAllocator;
template<class T, class Allocator> class BSTArray;

template<class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() const { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() const { return size == 0 ? 0 : static_cast<T*>(data) + size; }
};

template<class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

typedef BSTArray<TESPackage*, BSTArrayHeapAllocator> PackageArray;
typedef BSTArray<TESPackage*, BSScrapArrayAllocator> ScrapPackages;
template<class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};
template<class Key, class Value, template<class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};
typedef BSTScatterTableEntry<const BGSRefAlias*, PackageArray*, BSTScatterTableDefaultKVStorage> AliasEntry;

extern AliasEntry* BGSRefAlias_AllPackageArraysMap_pTable;
extern uint32_t BGSRefAlias_AllPackageArraysMap_uiSize;
extern AliasEntry* BGSRefAlias_AllPackageArraysMap_pTerminator;
PackageArray* BGSRefAlias_QAliasPackageArray(const BGSRefAlias* apAlias);

// Lookup in the alias-to-package table.
inline AliasEntry* FindEntry(const BGSRefAlias* alias)
{
    AliasEntry* found = 0;
    if (BGSRefAlias_AllPackageArraysMap_pTable) {
        uint32_t hash = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(alias) >> 3);
        AliasEntry* entry = &BGSRefAlias_AllPackageArraysMap_pTable[static_cast<size_t>(hash) & (BGSRefAlias_AllPackageArraysMap_uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == alias) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != BGSRefAlias_AllPackageArraysMap_pTerminator);
        }
    }
    return found;
}

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

namespace {
class AliasAddPackagesToListFunc
{
public:
    virtual ~AliasAddPackagesToListFunc();
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arRefAlias);
    // Field names inferred from use.
    ScrapPackages& destination;
    TESPackage* wanted;
    bool found;
};

// src: PC_PDB_2019 0x140de5b00
BSContainer::ForEachResult AliasAddPackagesToListFunc::operator()(const BGSRefAlias& arRefAlias)
{
    const BGSRefAlias* alias = &arRefAlias;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    AliasEntry* entry = FindEntry(alias);
    PackageArray* array = entry ? entry->Value : 0;
    if (array) {
        PackageArray& packages = *array;
        TESPackage* requested = wanted;
        uint32_t index = UINT32_MAX;
        for (uint32_t i = 0; i < packages.size && index == UINT32_MAX; ++i) {
            if (static_cast<TESPackage**>(packages.data)[i] == requested)
                index = i;
        }
        if (index != UINT32_MAX) {
            found = true;
            ScrapPackages& output = destination;
            PackageArray& source = *BGSRefAlias_QAliasPackageArray(alias);
            for (TESPackage* package : source) {
                if (package)
                    AddUnique(output, package);
            }
            result = BSContainer::kStop;
        }
    }
    return result;
}
}
}   // namespace ns_AliasAddPackagesToListFunc_operator_call

// @f4 0x140de5c60
namespace ns_CalcEquippedWeightFunctor_operator_call {
namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

class TBO_InstanceData
{
public:
	virtual ~TBO_InstanceData();

	void DecRefCount()
	{
		if (!_InterlockedDecrement(&refCount))
		{
			delete this;
		}
	}

	volatile long refCount;
};

class TESBoundObject : public TESForm
{
};

class Actor;

template <class T>
class BSTSmartPointer
{
public:
	~BSTSmartPointer()
	{
		T* pObj = pObject;
		if (pObj && _InterlockedDecrement(&pObj->refCount) == 0)
		{
			delete pObj;
		}
	}

	T* pObject;
};

class BGSObjectInstance
{
public:
	BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData) throw();

	TESForm* pObject;
	BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class BGSInventoryItem
{
public:
	TBO_InstanceData* GetInstanceData(unsigned auiStackIndex) const throw();
	unsigned GetEquippedCount() const throw();

	TESBoundObject* pObject;
	void* spStackData;
};

class TESWeightForm
{
public:
	static float GetFormWeight(const TESForm* apForm, const TBO_InstanceData* apInstanceData) throw();
};

class BGSEntryPoint
{
public:
	enum ENTRY_POINT
	{
		ENTRY_POINT_MOD_ARMOR_WEIGHT = 0x20
	};

	static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...) throw();
};

enum FormType
{
	FORM_TYPE_ARMO = 0x1D,
	FORM_TYPE_WEAP = 0x2B,
	FORM_TYPE_AMMO = 0x2C
};

class CalcEquippedWeightFunctor
{
public:
	BSContainer::ForEachResult operator()(const BGSInventoryItem& arEquippedItem);

	Actor* pOwner;
	float fTotal;
};

// src: PC_PDB_2019 0x140de5c60
BSContainer::ForEachResult CalcEquippedWeightFunctor::operator()(const BGSInventoryItem& arEquippedItem)
{
	const TESBoundObject* pItemObject = arEquippedItem.pObject;
	float fweight = TESWeightForm::GetFormWeight(pItemObject, arEquippedItem.GetInstanceData(0));
	TESBoundObject* pObject = arEquippedItem.pObject;
	unsigned count = 1;
	switch (pObject->cFormType)
	{
	case FORM_TYPE_ARMO:
		{
			BGSObjectInstance instance(pObject, arEquippedItem.GetInstanceData(0));
			BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_MOD_ARMOR_WEIGHT, pOwner, &instance, &fweight);
		}
		break;
	case FORM_TYPE_WEAP:
		count = arEquippedItem.GetEquippedCount();
		break;
	case FORM_TYPE_AMMO:
		count = 0;
		break;
	}
	fTotal += (float)count * fweight;
	return BSContainer::kContinue;
}
}   // namespace ns_CalcEquippedWeightFunctor_operator_call

// @f4 0x140de5d50
namespace ns_CalculateFactionFightReactionFunctor_operator_call {
struct Context;
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[0x18];
    uint32_t kind;
};

void ActorKnowledge_CalculateFightReaction(Object* object);

// Handles objects of kind 4; always continues.
int CalculateFactionFightReactionFunctor_operator_call(Context* context, Arg* arg, Object** slot)
{
    Object* object = *slot;
    if (object->kind == 4)
        ActorKnowledge_CalculateFightReaction(object);
    return 1;
}
}   // namespace ns_CalculateFactionFightReactionFunctor_operator_call

// @f4 0x140de5d70
namespace ns_ClearActorCachedFightReactionFunctor_operator_call {
struct RefCounted {
    void** vtbl;
    long refCount;
};

struct Entry {
    uint8_t pad00[0x18];
    uint32_t type;              // 0x18
    uint32_t bits;              // 0x1c
};

struct Manager;

struct Form {
    uint8_t pad00[0x20];
    RefCounted refObj;
    uint8_t pad30[0x300 - 0x30];
    Manager* manager; // 0x300
};

struct SmartRef {
    Form* ptr;
};

struct Handle {
    uint32_t handle;
};

extern "C" void __fastcall BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(Handle* handle, SmartRef* out);
Entry* AIProcess_GetActorKnowledge(Manager* manager, uint64_t key);
void AIProcess_ForceDetectionUpdate(Manager* manager);
extern const float real_ff7fffff;

union FloatBits {
    float f;
    uint32_t u;
};

struct Source {
    uint64_t key;               // 0x00

    bool ClearActorCachedFightReactionFunctor_operator_call(Handle* handle);
};

bool Source::ClearActorCachedFightReactionFunctor_operator_call(Handle* handle)
{
    SmartRef ref;
    ref.ptr = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, &ref);
    Form* form = ref.ptr;
    if (form) {
        if (form->manager) {
            Entry* entry = AIProcess_GetActorKnowledge(form->manager, key);
            if (entry) {
                FloatBits v;
                v.f = real_ff7fffff;
                entry->type = 4;
                entry->bits = v.u;
                AIProcess_ForceDetectionUpdate(form->manager);
            }
        }
        RefCounted* rc = &form->refObj;
        if ((_InterlockedExchangeAdd(&rc->refCount, -1) - 1 & 0x3ff) == 0) {
            typedef void (__fastcall *Fn)(void*);
            (*(Fn**)rc)[1](rc);
        }
    }
    return true;
}
}   // namespace ns_ClearActorCachedFightReactionFunctor_operator_call

// @f4 0x140de5e40
namespace ns_ClearMagicNodeVisitor_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ClearMagicNodeVisitor_operator_call(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg1);
        (*reinterpret_cast<void (***)(char*)>(arg1))[16](arg1);
    }
    return true;
}
}   // namespace ns_ClearMagicNodeVisitor_operator_call

// @f4 0x140de5e60
namespace ns_DeathItemAdder_operator_call {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned char u10;
};

unsigned __int64 BGSRefAlias_GetDeathItem(unsigned __int64);
unsigned char AddLevItemToActor_TESLevItem_Actor(unsigned __int64, unsigned __int64);

unsigned int DeathItemAdder_operator_call(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = BGSRefAlias_GetDeathItem(auiArg1);
	unsigned __int64 v0 = r0;
	unsigned char r1 = AddLevItemToActor_TESLevItem_Actor(v0, apThis->u8);
	apThis->u10 = apThis->u10 | (unsigned char)r1;
	return 1;
}
}   // namespace ns_DeathItemAdder_operator_call

// @f4 0x140de5e90
namespace ns_EnsureAliasCanBePickpocketedFunc_operator_call {
struct Source { char unknown000[0x1c]; uint32_t flags; };
struct Result { char unknown000[8]; bool enabled; };

// Enabled unless bit 21 is set; returns the result.
int EnsureAliasCanBePickpocketedFunc_operator_call(Result* out, const Source* source) { out->enabled = !((source->flags >> 21) & 1); return out->enabled ? 1 : 0; }
}   // namespace ns_EnsureAliasCanBePickpocketedFunc_operator_call

// @f4 0x140de5eb0
namespace ns_EquipActorOutfitItemsFunctor_operator_call_Actor {
// Forward declarations
struct Actor;

// BSTTuple<TESBoundObject*, SecondData> // src: PDB 1.10.155
struct BSTTuple_TESBoundObject_SecondData
{
	TESBoundObject* First;
	union SecondData
	{
		void* pExtra;
		unsigned int uiStackID;
	} Second;
};

// BGSObjectInstance // src: PDB 1.10.155
struct BGSObjectInstance
{
	void* pObject;
	void* spInstanceData; // BSTSmartPointer<TBO_InstanceData>, just the raw pointer
};

// TBO_InstanceData (minimal) // src: PDB 1.10.155
struct TBO_InstanceData
{
	void** __vftable;
	long refCount; // +0x08, BSIntrusiveRefCounted
};

// HandleOutfitItemsFunctor (base) // src: PDB 1.10.155
// Disassembly: [rbx+0x30] = rInventoryOwner pointer, [rbx+0x40] = bQueueItem byte
struct HandleOutfitItemsFunctor
{
	void* __vftable; // +0x00
	char pad8[0x28]; // OutfitObjectCollectionA
	TESObjectREFR* rInventoryOwner; // +0x30
	char pad38[0x8]; // uiStackIndex + uiOutfitID
};

// EquipActorOutfitItemsFunctor // src: PDB 1.10.155
struct EquipActorOutfitItemsFunctor : HandleOutfitItemsFunctor
{
	bool bQueueItem; // +0x40
};

// Extern declarations for callees
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(BGSObjectInstance* instance, TESBoundObject* object, void* extraData); // BGSObjectInstance ctor
void ActorEquipManager_EquipObject( // ActorEquipManager::EquipObject
	void* pActorEquipManager,
	Actor* pInventoryOwner,
	BGSObjectInstance* pObject,
	unsigned int uiStackID,
	unsigned int count,
	void* a6,
	bool bQueueItem,
	bool a8,
	bool a9,
	bool a10,
	bool a11);

extern void* BSTSingletonSDMBase_pinstanceS_71; // ActorEquipManager singleton pointer

// EquipActorOutfitItemsFunctor::operator() // src: PDB 1.10.155
__int64 __fastcall EquipActorOutfitItemsFunctor_operator_call_Actor(
	EquipActorOutfitItemsFunctor* const thisPtr,
	const BSTTuple_TESBoundObject_SecondData* arTuple)
{
	BGSObjectInstance arObject;
	Actor* pInventoryOwner;

	BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&arObject, arTuple->First, nullptr);
	pInventoryOwner = nullptr;
	if (thisPtr->rInventoryOwner->cFormType == 65)
		pInventoryOwner = (Actor*)thisPtr->rInventoryOwner;

	ActorEquipManager_EquipObject(
		BSTSingletonSDMBase_pinstanceS_71,
		pInventoryOwner,
		&arObject,
		arTuple->Second.uiStackID,
		1u,
		nullptr,
		thisPtr->bQueueItem,
		false,
		false,
		false,
		false);

	TBO_InstanceData* pPtr = (TBO_InstanceData*)arObject.spInstanceData;
	if (pPtr != nullptr && _InterlockedDecrement(&pPtr->refCount) == 0)
	{
		((void(__fastcall*)(TBO_InstanceData*, __int64))pPtr->__vftable[0])(pPtr, 1);
	}
	return 1;
}
}   // namespace ns_EquipActorOutfitItemsFunctor_operator_call_Actor

// @f4 0x140de5f50
namespace ns_EquipActorOutfitItemsFunctor_operator_call_BGSInventoryItem {
void TESObjectREFR_HandleOutfitItemsFunctor_operator_call();

void EquipActorOutfitItemsFunctor_operator_call_BGSInventoryItem(void)
{
    TESObjectREFR_HandleOutfitItemsFunctor_operator_call();
    return;
}
}   // namespace ns_EquipActorOutfitItemsFunctor_operator_call_BGSInventoryItem

// @f4 0x140de5f60
namespace ns_FindActorsToRespondToCrimeinHighListVisitor_operator_call {
// src: PC_PDB_2019 0x140de5f60
// `anonymous namespace'::FindActorsToRespondToCrimeinHighListVisitor::operator() (Game/AI/Actor.cpp): for each
// high-process actor, an awake bystander that is not the criminal, not commanded and not otherwise excluded is told
// to detect the criminal (and the victim, when the victim is an actor) and is collected as a crime responder.

// src: PC_PDB_2019 (BSUntypedPointerHandle<21, 5>, BSPointerHandle<T>)
template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class Actor;

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the null handle

// src: modding community (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;     // 08
};

// src: PC_PDB_2019 (BSHandleRefObject: the low 10 bits of the count are references)
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    // Takes over a reference the caller already holds.
    struct Adopted {
        explicit Adopted(T* apObject) : pObject(apObject) {}
        T* pObject;
    };
    NiPointer(Adopted aObject) : m_pObject(aObject.pObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm {
public:
    virtual ~TESForm();
    virtual void DeleteThis();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual bool IsInFaction192(bool abCheck);     // slot 192 (reasoned: an exclusion test taking a flag)

    Actor* AsActor() { return cFormType == 0x41 ? (Actor*)this : 0; }
    bool IsDisabled() const { return ((uiFormFlags >> 11) & 1) != 0; }

    char unk08[0x10 - 0x08];
    uint32_t uiFormFlags;       // 10
    uint32_t uiFormID;          // 14
    uint16_t usInGameFormFlags; // 18
    uint8_t cFormType;          // 1a
};

enum DETECTION_PRIORITY {
    kDetectionPriority5 = 5
};

class AIProcess {
public:
    BSPointerHandle<Actor> GetCommandingActor() const;
};

// src: modding community (ActorState flags)
struct ActorStateFlags {
    uint32_t moveMode : 14;
    uint32_t flyState : 3;
    uint32_t lifeState : 4;
    uint32_t knockState : 4;
    uint32_t meleeAttackState : 3;
    uint32_t talkingToPlayer : 1;
    uint32_t forceRun : 1;
    uint32_t forceSneak : 1;
    uint32_t headTracking : 1;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
public:
    bool IsBeingRidden() const;
    int RequestDetectionLevel(Actor* apTarget, DETECTION_PRIORITY ePriority);

    bool GetBoolBit26() const { return ((uiBoolBits >> 26) & 1) != 0; }
    bool GetBoolBit31() const { return ((uiBoolBits >> 31) & 1) != 0; }

    char unk030[0x130 - 0x30];
    ActorStateFlags kStateFlags;    // 130
    char unk134[0x2d0 - 0x134];
    uint32_t uiBoolBits;            // 2d0
    char unk2d4[0x300 - 0x2d4];
    AIProcess* currentProcess;      // 300
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer: the out pointer receives a reference.
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle<Actor>& arHandle, Actor*& arpActor) throw();

inline NiPointer<Actor>::Adopted LookupActor(const BSPointerHandle<Actor>& arHandle)
{
    Actor* pActor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arHandle, pActor);
    return NiPointer<Actor>::Adopted(pActor);
}

// BSTArray<BSPointerHandle<Actor>, BSScrapArrayAllocator>::Add
struct ActorHandleScrapArray;
unsigned int BSTArray_Add_TESScriptFunctions_Console_3(ActorHandleScrapArray* apArray, const BSPointerHandle<Actor>& arHandle);

inline bool HasNoCommander(const AIProcess* apProcess)
{
    BSPointerHandle<Actor> hCommander = apProcess->GetCommandingActor();
    return hCommander == BSUntypedPointerHandle_21_5_hNull;
}

namespace {

struct FindActorsToRespondToCrimeinHighListVisitor {
    bool operator()(const BSPointerHandle<Actor>& hActor) throw();

    ActorHandleScrapArray* pResponders;    // 00
    Actor* pCriminal;                       // 08
    TESForm* pVictim;                       // 10
};

bool FindActorsToRespondToCrimeinHighListVisitor::operator()(const BSPointerHandle<Actor>& hActor) throw()
{
    NiPointer<Actor> spActor(LookupActor(hActor));
    Actor* pActor = spActor.m_pObject;
    if (pActor) {
        if (!pActor->IsBeingRidden() && pActor->kStateFlags.lifeState != 3 && !pActor->GetBoolBit31() &&
            pActor != pCriminal && !pActor->IsInFaction192(false) && !pActor->IsDisabled() &&
            (!pActor->currentProcess || HasNoCommander(pActor->currentProcess)) &&
            !pActor->GetBoolBit26()) {
            pActor->RequestDetectionLevel(pCriminal, kDetectionPriority5);
            if (pVictim->AsActor())
                pActor->RequestDetectionLevel(pVictim->AsActor(), kDetectionPriority5);
            BSTArray_Add_TESScriptFunctions_Console_3(pResponders, hActor);
        }
    }
    return true;
}

}
}   // namespace ns_FindActorsToRespondToCrimeinHighListVisitor_operator_call

// @f4 0x140de61a0
namespace ns_FindNPCActorInFactionFunctor_operator_call {
// addr: 0x140de61a0
// src: reasoned, PC_PDB_2019 0x140de61a0
// FindNPCActorInFactionFunctor::operator(), records the first NPC in the faction and stops on a unique actor in it

class TESFaction;
class TESNPC;

class TESActorBaseData {
public:
    bool TESActorBaseData_IsInFaction(const TESFaction* apFaction) const;
};

class Actor {
public:
    virtual void Pad000();
    virtual void Pad001();
    virtual void Pad002();
    virtual void Pad003();
    virtual void Pad004();
    virtual void Pad005();
    virtual void Pad006();
    virtual void Pad007();
    virtual void Pad008();
    virtual void Pad009();
    virtual void Pad00a();
    virtual void Pad00b();
    virtual void Pad00c();
    virtual void Pad00d();
    virtual void Pad00e();
    virtual void Pad00f();
    virtual void Pad010();
    virtual void Pad011();
    virtual void Pad012();
    virtual void Pad013();
    virtual void Pad014();
    virtual void Pad015();
    virtual void Pad016();
    virtual void Pad017();
    virtual void Pad018();
    virtual void Pad019();
    virtual void Pad01a();
    virtual void Pad01b();
    virtual void Pad01c();
    virtual void Pad01d();
    virtual void Pad01e();
    virtual void Pad01f();
    virtual void Pad020();
    virtual void Pad021();
    virtual void Pad022();
    virtual void Pad023();
    virtual void Pad024();
    virtual void Pad025();
    virtual void Pad026();
    virtual void Pad027();
    virtual void Pad028();
    virtual void Pad029();
    virtual void Pad02a();
    virtual void Pad02b();
    virtual void Pad02c();
    virtual void Pad02d();
    virtual void Pad02e();
    virtual void Pad02f();
    virtual void Pad030();
    virtual void Pad031();
    virtual void Pad032();
    virtual void Pad033();
    virtual void Pad034();
    virtual void Pad035();
    virtual void Pad036();
    virtual void Pad037();
    virtual void Pad038();
    virtual void Pad039();
    virtual void Pad03a();
    virtual void Pad03b();
    virtual void Pad03c();
    virtual void Pad03d();
    virtual void Pad03e();
    virtual void Pad03f();
    virtual void Pad040();
    virtual void Pad041();
    virtual void Pad042();
    virtual void Pad043();
    virtual void Pad044();
    virtual void Pad045();
    virtual void Pad046();
    virtual void Pad047();
    virtual void Pad048();
    virtual void Pad049();
    virtual void Pad04a();
    virtual void Pad04b();
    virtual void Pad04c();
    virtual void Pad04d();
    virtual void Pad04e();
    virtual void Pad04f();
    virtual void Pad050();
    virtual void Pad051();
    virtual void Pad052();
    virtual void Pad053();
    virtual void Pad054();
    virtual void Pad055();
    virtual void Pad056();
    virtual void Pad057();
    virtual void Pad058();
    virtual void Pad059();
    virtual void Pad05a();
    virtual void Pad05b();
    virtual void Pad05c();
    virtual void Pad05d();
    virtual void Pad05e();
    virtual void Pad05f();
    virtual void Pad060();
    virtual void Pad061();
    virtual void Pad062();
    virtual void Pad063();
    virtual void Pad064();
    virtual void Pad065();
    virtual void Pad066();
    virtual void Pad067();
    virtual void Pad068();
    virtual void Pad069();
    virtual void Pad06a();
    virtual void Pad06b();
    virtual void Pad06c();
    virtual void Pad06d();
    virtual void Pad06e();
    virtual void Pad06f();
    virtual void Pad070();
    virtual void Pad071();
    virtual void Pad072();
    virtual void Pad073();
    virtual void Pad074();
    virtual void Pad075();
    virtual void Pad076();
    virtual void Pad077();
    virtual void Pad078();
    virtual void Pad079();
    virtual void Pad07a();
    virtual void Pad07b();
    virtual void Pad07c();
    virtual void Pad07d();
    virtual void Pad07e();
    virtual void Pad07f();
    virtual void Pad080();
    virtual void Pad081();
    virtual void Pad082();
    virtual void Pad083();
    virtual void Pad084();
    virtual void Pad085();
    virtual void Pad086();
    virtual void Pad087();
    virtual void Pad088();
    virtual void Pad089();
    virtual void Pad08a();
    virtual void Pad08b();
    virtual void Pad08c();
    virtual void Pad08d();
    virtual void Pad08e();
    virtual void Pad08f();
    virtual void Pad090();
    virtual void Pad091();
    virtual void Pad092();
    virtual void Pad093();
    virtual void Pad094();
    virtual void Pad095();
    virtual void Pad096();
    virtual void Pad097();
    virtual void Pad098();
    virtual void Pad099();
    virtual void Pad09a();
    virtual void Pad09b();
    virtual void Pad09c();
    virtual void Pad09d();
    virtual void Pad09e();
    virtual void Pad09f();
    virtual void Pad0a0();
    virtual void Pad0a1();
    virtual void Pad0a2();
    virtual void Pad0a3();
    virtual void Pad0a4();
    virtual void Pad0a5();
    virtual void Pad0a6();
    virtual void Pad0a7();
    virtual void Pad0a8();
    virtual void Pad0a9();
    virtual void Pad0aa();
    virtual void Pad0ab();
    virtual void Pad0ac();
    virtual void Pad0ad();
    virtual void Pad0ae();
    virtual void Pad0af();
    virtual void Pad0b0();
    virtual void Pad0b1();
    virtual void Pad0b2();
    virtual void Pad0b3();
    virtual void Pad0b4();
    virtual void Pad0b5();
    virtual void Pad0b6();
    virtual void Pad0b7();
    virtual void Pad0b8();
    virtual void Pad0b9();
    virtual void Pad0ba();
    virtual void Pad0bb();
    virtual void Pad0bc();
    virtual void Pad0bd();
    virtual void Pad0be();
    virtual void Pad0bf();
    virtual void Pad0c0();
    virtual void Pad0c1();
    virtual void Pad0c2();
    virtual void Pad0c3();
    virtual void Pad0c4();
    virtual void Pad0c5();
    virtual void Pad0c6();
    virtual void Pad0c7();
    virtual void Pad0c8();
    virtual void Pad0c9();
    virtual void Pad0ca();
    virtual void Pad0cb();
    virtual void Pad0cc();
    virtual void Pad0cd();
    virtual void Pad0ce();
    virtual void Pad0cf();
    virtual void Pad0d0();
    virtual void Pad0d1();
    virtual void Pad0d2();
    virtual void Pad0d3();
    virtual void Pad0d4();
    virtual void Pad0d5();
    virtual void Pad0d6();
    virtual void Pad0d7();
    virtual void Pad0d8();
    virtual void Pad0d9();
    virtual void Pad0da();
    virtual void Pad0db();
    virtual void Pad0dc();
    virtual void Pad0dd();
    virtual void Pad0de();
    virtual void Pad0df();
    virtual void Pad0e0();
    virtual void Pad0e1();
    virtual void Pad0e2();
    virtual void Pad0e3();
    virtual void Pad0e4();
    virtual void Pad0e5();
    virtual void Pad0e6();
    virtual void Pad0e7();
    virtual void Pad0e8();
    virtual void Pad0e9();
    virtual void Pad0ea();
    virtual void Pad0eb();
    virtual void Pad0ec();
    virtual void Pad0ed();
    virtual void Pad0ee();
    virtual void Pad0ef();
    virtual void Pad0f0();
    virtual void Pad0f1();
    virtual void Pad0f2();
    virtual void Pad0f3();
    virtual void Pad0f4();
    virtual void Pad0f5();
    virtual void Pad0f6();
    virtual void Pad0f7();
    virtual void Pad0f8();
    virtual void Pad0f9();
    virtual void Pad0fa();
    virtual void Pad0fb();
    virtual void Pad0fc();
    virtual void Pad0fd();
    virtual void Pad0fe();
    virtual void Pad0ff();
    virtual void Pad100();
    virtual void Pad101();
    virtual void Pad102();
    virtual void Pad103();
    virtual void Pad104();
    virtual void Pad105();
    virtual void Pad106();
    virtual void Pad107();
    virtual void Pad108();
    virtual void Pad109();
    virtual bool IsInFaction(TESFaction* apFaction);
};

class TESNPC {
public:
    char pad00[0x1a];
    unsigned char cFormType;
    char pad1b[0x68 - 0x1b];
    TESActorBaseData kActorBaseData;
    char pad69[0x70 - 0x69];
    unsigned int uiFlags;

    bool GetUniqueFlag() const { return (uiFlags >> 5) & 1; }
    static Actor* TESNPC_GetUniqueActor(TESNPC* apNPC);
};

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct FindNPCActorInFactionFunctor_140de61a0 {
    TESNPC* pNPC;
    Actor* pActor;
    TESFaction* pFaction;

    ForEachResult operator()(TESNPC* apForm);
};

ForEachResult FindNPCActorInFactionFunctor_140de61a0::operator()(TESNPC* apForm) {
    TESNPC* pForm = apForm->cFormType == 0x2d ? apForm : 0;
    if (pForm && pForm->GetUniqueFlag()) {
        if (!pNPC && pForm->kActorBaseData.TESActorBaseData_IsInFaction(pFaction)) {
            pNPC = pForm;
        }
        pActor = TESNPC::TESNPC_GetUniqueActor(pForm);
        if (pActor) {
            if (pActor->IsInFaction(pFaction)) {
                pNPC = pForm;
                return kStop;
            }
        }
        pActor = 0;
    }
    return kContinue;
}
}   // namespace ns_FindNPCActorInFactionFunctor_operator_call

// @f4 0x140de6230
namespace ns_FindObjRefIDFunctor_operator_call_BGSInventoryItem {
extern "C" void BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor(void* self, void* other);

struct FindObjRefIDFunctor_operator_call_BGSInventoryItem_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
};

extern "C" bool FindObjRefIDFunctor_operator_call_BGSInventoryItem(FindObjRefIDFunctor_operator_call_BGSInventoryItem_Struct* self, FindObjRefIDFunctor_operator_call_BGSInventoryItem_Struct* other)
{
    if (other->unk00 == self->unk00) {
        if (self->unk08 != 0) {
            BGSInventoryItem_ForEachExtraList_FindObjRefIDFunctor(other, self);
        } else {
            self->unk0c = 1;
        }
    }
    return self->unk0c == 0;
}
}   // namespace ns_FindObjRefIDFunctor_operator_call_BGSInventoryItem

// @f4 0x140de6280
namespace ns_FindObjRefIDFunctor_operator_call_ExtraDataList {
struct ExtraDataList;

struct NiRefObject
{
    void *__vftable;
    volatile long m_uiRefCount;
};

void __fastcall NiRefObject_DeleteThis(NiRefObject *pThis);

struct TESObjectREFR
{
    void *__vftable;          // +0x00 (TESForm vtable)
    char pad_08[0x0C];        // +0x08
    unsigned int iFormID;     // +0x14 (from TESForm)
    char pad_18[0x08];        // +0x18
    NiRefObject BSHandleRefObject;  // +0x20
};
struct BSUntypedPointerHandle_21_5
{
    unsigned int iBits;
};
struct BSPointerHandle_TESObjectREFR : BSUntypedPointerHandle_21_5
{
};
struct BSPointerHandleSmartPointer_TESObjectREFR
{
    TESObjectREFR *m_pObject;
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;

void __fastcall ExtraDataList_GetOriginalReferenceHandle(const ExtraDataList *arExtra, BSPointerHandle_TESObjectREFR *href);
void __fastcall BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(
    const BSPointerHandle_TESObjectREFR *handle,
    BSPointerHandleSmartPointer_TESObjectREFR *spref);

struct FindObjRefIDFunctor
{
    void *pObject;
    unsigned int iID;
    bool bFound;
    unsigned int __fastcall FindObjRefIDFunctor_operator_call_ExtraDataList(const ExtraDataList *arExtra);
};

unsigned int __fastcall FindObjRefIDFunctor::FindObjRefIDFunctor_operator_call_ExtraDataList(
    const ExtraDataList *arExtra)
{
    BSPointerHandle_TESObjectREFR href;
    ExtraDataList_GetOriginalReferenceHandle(arExtra, &href);
    unsigned int result = 0;
    if (href.iBits != BSUntypedPointerHandle_21_5_hNull)
    {
        BSPointerHandleSmartPointer_TESObjectREFR spref;
        spref.m_pObject = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&href, &spref);
        if (spref.m_pObject != nullptr)
        {
            if (spref.m_pObject->iFormID == this->iID)
                this->bFound = true;
            NiRefObject *refObj = &spref.m_pObject->BSHandleRefObject;
            if ((_InterlockedDecrement(&refObj->m_uiRefCount) & 0x3FF) == 0)
            {
                void **vtable = (void **)refObj->__vftable;
                ((void(__fastcall *)(void *))vtable[1])(refObj);
            }
        }
    }
    result = !this->bFound;
    return result;
}
}   // namespace ns_FindObjRefIDFunctor_operator_call_ExtraDataList

// @f4 0x140de6310
namespace ns_FinishLoadGameMagicCasterVisitor_operator_call {
struct VirtualObject {
  virtual void Unknown00();
  virtual void Unknown08();
  virtual void Unknown10();
  virtual void Unknown18();
  virtual void Unknown20();
  virtual void Unknown28();
  virtual void Unknown30();
  virtual void Unknown38();
  virtual void Unknown40();
  virtual void Unknown48();
  virtual void Unknown50();
  virtual void Unknown58();
  virtual void Unknown60();
  virtual void Unknown68();
  virtual void Unknown70();
  virtual void Unknown78();
  virtual void Unknown80();
  virtual void Unknown88();
  virtual void Unknown90();
  virtual void Unknown98();
  virtual void UnknownA0();
  virtual void UnknownA8();
  virtual void UnknownB0();
  virtual void UnknownB8();
  virtual void UnknownC0();
  virtual void UnknownC8();
  virtual void UnknownD0();
  virtual void SlotD8(void *value);
};

bool FinishLoadGameMagicCasterVisitor_operator_call(void *holder, VirtualObject *object) {
  if (object) {
    void *value = *reinterpret_cast<void **>(holder);
    object->SlotD8(value);
  }
  return true;
}
}   // namespace ns_FinishLoadGameMagicCasterVisitor_operator_call

// @f4 0x140de6340
namespace ns_FlagRestartMagicShaderForActorFunctor_operator_call {
class Object
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual int GetType();      // 0x178
    char pad08[0x118 - 0x8];
    uint32_t flags;             // 0x118
};

void* ReferenceEffect_GetTargetActor(Object* object);

struct Owner
{
    void* key;
};

int FlagRestartMagicShaderForActorFunctor_operator_call(Owner* self, Object* object)
{
    if (object && object->GetType() == 10 && ReferenceEffect_GetTargetActor(object) == self->key)
        object->flags |= 4;
    return 1;
}
}   // namespace ns_FlagRestartMagicShaderForActorFunctor_operator_call

// @f4 0x140de63a0
namespace ns_GetBestFoodItemFunctor_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GetBestFoodItemFunctor_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*)>(value1))[48](value1);
        if (result3 != 0) {
            char* value4 = *reinterpret_cast<char**>(arg1);
            char* value5 = *reinterpret_cast<char**>(value4);
            uint8_t result6 = (*reinterpret_cast<uint8_t (***)(char*)>(value4))[113](value4);
            if (result6 != 0) {
                char* value7 = *reinterpret_cast<char**>(arg1);
                *reinterpret_cast<char**>(arg0) = value7;
                return 0;
            }
            return 1;
        }
    }
    return 1;
}
}   // namespace ns_GetBestFoodItemFunctor_operator_call

// @f4 0x140de64e0
namespace ns_HasObjectsFunctor_operator_call {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

enum PACKAGE_OBJECT_TYPE { PACKAGE_OBJECT_TYPE_NONE = 0 };

class TESForm;
class TESBoundObject;

class TESPackage
{
public:
    static bool FormMatchesPackageObjectType(TESForm* apForm, PACKAGE_OBJECT_TYPE aeType);
    static PACKAGE_OBJECT_TYPE GetObjectTypeFromForm(TESForm* apForm);
};

class AIProcess
{
public:
    void SetItemBeingUsed(TESBoundObject* apObject);
};

class BGSInventoryItem
{
public:
    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;        // 0x00
    void* spStackData;              // 0x08
};

class HasObjectsFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    TESBoundObject* pObj;           // 0x00
    PACKAGE_OBJECT_TYPE eObjectType;    // 0x08
    int iNumber;                    // 0x0c
    AIProcess* pProcess;            // 0x10
    PACKAGE_OBJECT_TYPE eMatchID;   // 0x18
    int iAmount;                    // 0x1c
};

// src: PC_PDB_2019 0x140de64e0
BSContainer::ForEachResult HasObjectsFunctor::operator()(const BGSInventoryItem& arItem)
{
    if ((pObj && pObj == arItem.pObject) || (!pObj && eObjectType && TESPackage::FormMatchesPackageObjectType((TESForm*)arItem.pObject, eObjectType)))
    {
        iAmount += arItem.SumStackCounts();
        if (pProcess)
            pProcess->SetItemBeingUsed(arItem.pObject);
        eMatchID = TESPackage::GetObjectTypeFromForm((TESForm*)arItem.pObject);
    }
    return iAmount < iNumber ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_HasObjectsFunctor_operator_call

// @f4 0x140de6550
namespace ns_LoadGameMagicCasterVisitor_operator_call {
struct Cls {
    uint8_t unk00[8];
    void* obj08;
    uint8_t flags10;
};

extern "C" bool LoadGameMagicCasterVisitor_operator_call(Cls* self, uint32_t bit)
{
    if ((self->flags10 & (1 << bit)) != 0) {
        void* p = self->obj08;
        void** vt = *reinterpret_cast<void***>(p);
        typedef void* (__fastcall *Fn3e0)(void*);
        void* r = reinterpret_cast<Fn3e0>(vt[0x3e0 / 8])(p);
        void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x18);
        void** vt2 = *reinterpret_cast<void***>(r);
        typedef void (__fastcall *Fnd0)(void*, void*);
        reinterpret_cast<Fnd0>(vt2[0xd0 / 8])(r, arg);
    }
    return true;
}
}   // namespace ns_LoadGameMagicCasterVisitor_operator_call

// @f4 0x140de6a20
namespace ns_RemoveSinksVisitor_operator_call {
// The global data passed to the form cleanup.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_287;

extern "C" void BSTEventSource_BSAnimationGraphEvent_UnregisterSink(void* object, void* data);
extern "C" void BSTEventSource_BSMovementDataChangedEvent_UnregisterSink(void* object, void* target);
extern "C" void BSTEventSource_BSSubGraphActivationUpdate_UnregisterSink(void* object, void* target);
extern "C" void BSTEventSource_BSTransformDeltaEvent_UnregisterSink(void* object, void* target);

// The object whose form is registered.  src: reasoned name
struct FormOwner
{
    void* m_pForm;  // 0x00
};

// The object holding the shared reference target.  src: reasoned name
struct TargetOwner
{
    void* m_pTarget;  // 0x00
};

// src: reasoned name — rebinds the form's three target slots to the owned target.
void RemoveSinksVisitor_operator_call(TargetOwner* self, FormOwner* owner)
{
    if (!owner->m_pForm)
        return;

    BSTEventSource_BSAnimationGraphEvent_UnregisterSink((char*)owner->m_pForm + 0x68, BSTSingletonSDMBase_pinstanceS_287);

    BSTEventSource_BSMovementDataChangedEvent_UnregisterSink((char*)owner->m_pForm + 0xc0,
                  self->m_pTarget ? (char*)self->m_pTarget + 0x138 : NULL);
    BSTEventSource_BSSubGraphActivationUpdate_UnregisterSink((char*)owner->m_pForm + 0x118,
                  self->m_pTarget ? (char*)self->m_pTarget + 0x148 : NULL);
    BSTEventSource_BSTransformDeltaEvent_UnregisterSink((char*)owner->m_pForm + 0x170,
                  self->m_pTarget ? (char*)self->m_pTarget + 0x140 : NULL);
}
}   // namespace ns_RemoveSinksVisitor_operator_call

// @f4 0x140de6ad0
namespace ns_RevertSelectedSpellFunctor_operator_call {
void Actor_SetSelectedSpell(char*, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint8_t RevertSelectedSpellFunctor_operator_call(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x8));
    Actor_SetSelectedSpell(v1, p1, 0);
    return 1;
}
}   // namespace ns_RevertSelectedSpellFunctor_operator_call

// @f4 0x140de6af0
namespace ns_SaveGameMagicCasterVisitor_operator_call {
extern "C" void* Actor_GetMagicCasterAt(void* self);

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10;
    uint8_t unk11[7];
    void* unk18;
    uint8_t unk20;
};

extern "C" uint8_t SaveGameMagicCasterVisitor_operator_call(Cls* self, int bit)
{
    if (self->unk20 != 0) {
        void* rax = Actor_GetMagicCasterAt(self->unk08);
        if (rax == nullptr) {
            return 1;
        }
        uint32_t mask = 1U << bit;
        self->unk10 |= static_cast<uint8_t>(mask);
        return 1;
    }
    uint32_t mask = 1U << bit;
    if ((self->unk10 & mask) == 0) {
        return 1;
    }
    void* rax = Actor_GetMagicCasterAt(self->unk08);
    void* rdx = self->unk18;
    void** vtbl = *reinterpret_cast<void***>(rax);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0x19])(rax, rdx);
    return 1;
}
}   // namespace ns_SaveGameMagicCasterVisitor_operator_call

// @f4 0x140de6b70
namespace ns_SetSubGraphFloatVariableFunctor_operator_call {
void BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_SetGraphVariableFunctor_float(void*, void*);

int SetSubGraphFloatVariableFunctor_operator_call(void* apArg1, void* apArg2)
{
    BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils_SetGraphVariableFunctor_float(apArg2, apArg1);
    return 1;
}
}   // namespace ns_SetSubGraphFloatVariableFunctor_operator_call

// @f4 0x140de6b90
namespace ns_UnequipObjectFunctor_operator_call {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_71;
void ActorEquipManager_UnequipObject(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned __int64);

void UnequipObjectFunctor_operator_call(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	ActorEquipManager_UnequipObject(BSTSingletonSDMBase_pinstanceS_71, apThis->u0, auiArg1, 1, auiArg2, 0xffffffff, 0, 0, 1, 0, 0);
}
}   // namespace ns_UnequipObjectFunctor_operator_call

// @f4 0x140de6cb0
namespace ns_BGSObjectInstanceT_TESObjectWEAP_default_ctor_closure {
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void*, int, int);

void BGSObjectInstanceT_TESObjectWEAP_default_ctor_closure(void* apArg1)
{
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(apArg1, 0, 0);
}
}   // namespace ns_BGSObjectInstanceT_TESObjectWEAP_default_ctor_closure

// @f4 0x140de6cc0
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor {
void BSFixedString_dtor(void* member);
extern const void* const BSAnimationGraphChannel_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTAnimationGraphDataChannelOfActor; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTAnimationGraphDataChannelOfActor(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor

// @f4 0x140de6d30
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_2

// @f4 0x140de6da0
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_3 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_2(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_3

// @f4 0x140de6e10
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_4 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_3(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_4

// @f4 0x140de6e80
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_5 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_4(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_5

// @f4 0x140de6ef0
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_6 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_5(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_6

// @f4 0x140de6f60
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_7 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_6(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_7

// @f4 0x140de6fd0
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_8 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_7(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_8

// @f4 0x140de7040
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_9 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_8(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_9

// @f4 0x140de70b0
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_10 {
extern const unsigned char BSAnimationGraphChannel_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern void ActorSpeedSmoothedChannel_Actor_float_dtor(void* subobj);
extern void BSFixedString_dtor(void* str);
extern void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);
extern void MemoryManager_Deallocate(void* buffer, void* object, bool deallocate);

struct ActorSpeedSmoothedChannel {
    char opaque[0x30];
};

// BSTAnimationGraphDataChannel<Actor,float,ActorSpeedSmoothedChannel> // src: PDB 1.10.155
struct GraphDataChannelSpeedSmoothed {
    const void* vftable;
    char gap08[8];
    BSFixedString channelName;
    char gap18[8];
    ActorSpeedSmoothedChannel speedChannel;
};

// Scalar deleting destructor // src: PDB 1.10.155
GraphDataChannelSpeedSmoothed* BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_9(GraphDataChannelSpeedSmoothed* self, int flags)
{
    ActorSpeedSmoothedChannel_Actor_float_dtor(&self->speedChannel);
    self->vftable = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(&self->channelName);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_10

// @f4 0x140de7120
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_11 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_10(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_11

// @f4 0x140de7190
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_12 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_11(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_12

// @f4 0x140de7200
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_13 {
extern "C" void ActorTurnDeltaSmoothedChannel_Actor_float_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSAnimationGraphChannel_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;

struct BSAnimationGraphChannel {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_12(BSAnimationGraphChannel* self, uint32_t flags)
{
    ActorTurnDeltaSmoothedChannel_Actor_float_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_13

// @f4 0x140de7270
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_14 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_13(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_14

// @f4 0x140de72e0
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_15 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_14(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_15

// @f4 0x140de7350
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_16 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_15(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_Actor_16

// @f4 0x140de73c0
namespace ns_BSTEventSink_BSMovementDataChangedEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BSMovementDataChangedEvent;

// src: RTTI (BSTEventSink<BSMovementDataChangedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BSMovementDataChangedEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BSMovementDataChangedEvent>::BSTEventSink_BSMovementDataChangedEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BSMovementDataChangedEvent_scalar_deleting_dtor

// @f4 0x140de7410
namespace ns_BSTEventSink_BSSubGraphActivationUpdate_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BSSubGraphActivationUpdate;

// src: RTTI (BSTEventSink<BSSubGraphActivationUpdate>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BSSubGraphActivationUpdate_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BSSubGraphActivationUpdate>::BSTEventSink_BSSubGraphActivationUpdate_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BSSubGraphActivationUpdate_scalar_deleting_dtor

// @f4 0x140de7460
namespace ns_BSTEventSink_bhkCharacterMoveFinishEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class bhkCharacterMoveFinishEvent;

// src: RTTI (BSTEventSink<bhkCharacterMoveFinishEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_bhkCharacterMoveFinishEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<bhkCharacterMoveFinishEvent>::BSTEventSink_bhkCharacterMoveFinishEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_bhkCharacterMoveFinishEvent_scalar_deleting_dtor

// @f4 0x140de74b0
namespace ns_BSTEventSink_bhkCharacterStateChangeEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class bhkCharacterStateChangeEvent;

// src: RTTI (BSTEventSink<bhkCharacterStateChangeEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_bhkCharacterStateChangeEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<bhkCharacterStateChangeEvent>::BSTEventSink_bhkCharacterStateChangeEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_bhkCharacterStateChangeEvent_scalar_deleting_dtor

// @f4 0x140de7500
namespace ns_BSTEventSink_bhkNonSupportContactEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class bhkNonSupportContactEvent;

// src: RTTI (BSTEventSink<bhkNonSupportContactEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_bhkNonSupportContactEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<bhkNonSupportContactEvent>::BSTEventSink_bhkNonSupportContactEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_bhkNonSupportContactEvent_scalar_deleting_dtor

// @f4 0x140de7550
namespace ns_BSTFreeList_scalar_deleting_dtor_Actor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTFreeList_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTFreeList_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTFreeList_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTFreeList_scalar_deleting_dtor_Actor

// @f4 0x140de75a0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Actor {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_Actor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Actor
