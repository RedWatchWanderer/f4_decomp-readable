// Functions of game/interface/BuildABot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1409e6d70
namespace ns_lambda_3917b636_operator_call_BuildABot {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_4;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_operator_call_BuildABot(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BuildABot

// @f4 0x1409e6dc0
namespace ns_lambda_4b841932_operator_call_BuildABot {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_operator_call_BuildABot(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BuildABot

// @f4 0x1409e6e10
namespace ns_BuildABot_QEnabled {
extern uint8_t BuildABot_bEnabled;

uint32_t BuildABot_QEnabled()
{
    return BuildABot_bEnabled;
}
}   // namespace ns_BuildABot_QEnabled

// @f4 0x1409eb0d0
namespace ns_lambda_7f379cf0_operator_call {
struct Node
{
    char pad00[0x14];
    uint32_t value;
    char pad18[2];
    uint8_t type;
};

struct Holder
{
    Node** node;
};

struct Pair
{
    uint32_t first;
    uint32_t second;
};

struct Slot
{
    Node** target;
};

extern BSTArrayHeapAllocator BuildABot_ModExclusionA;
extern BSTArrayBase BuildABot_ModExclusionA_iSize;

void BGSListForm_ForEachInList_lambda_64928907(Node* node, Slot* slot);

int lambda_7f379cf0_operator_call(Holder* self, Node* other)
{
    if (other && other->type == 0x90)
    {
        Node* node = *self->node;
        if (node->type == 0x90)
        {
            uint32_t otherValue = other->value;
            uint32_t nodeValue = node->value;
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&BuildABot_ModExclusionA);
            uint32_t capacity = BuildABot_ModExclusionA.capacity;
            uint32_t index = BuildABot_ModExclusionA_iSize.AddUninitialized(functor, capacity, sizeof(Pair));
            Pair* element = &((Pair*)BuildABot_ModExclusionA.data)[index];
            if (element)
            {
                element->first = otherValue;
                element->second = nodeValue;
            }
        }
        else
        {
            Slot slot = { &other };
            BGSListForm_ForEachInList_lambda_64928907(node, &slot);
        }
    }
    return 1;
}
}   // namespace ns_lambda_7f379cf0_operator_call

// @f4 0x1409eb1a0
namespace ns_lambda_d2a1c1bd_operator_call {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

struct ModEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t uiFormID;
    uint16_t unk18;
    uint8_t cFormType;
};

struct FormPair {
    uint32_t uiFirst;
    uint32_t uiSecond;

    FormPair(uint32_t a, uint32_t b) : uiFirst(a), uiSecond(b) {}
};

template <typename T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <typename T1, typename T2>
    void Add(T1 aFirst, T2 aSecond) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = AddUninitialized(functor, capacity, sizeof(T));
        new (static_cast<T*>(data) + idx) T(aFirst, aSecond);
    }
};

extern BSTArray<FormPair> BuildABot_ModExclusionA;

struct BuildABotVisitor {
    ModEntry** ppOwnerMod;

    BSContainer::ForEachResult lambda_d2a1c1bd_operator_call(ModEntry* apRemovalMod) const;
};

// src: PC_PDB_2019 0x1409eb5e0
BSContainer::ForEachResult BuildABotVisitor::lambda_d2a1c1bd_operator_call(ModEntry* apRemovalMod) const {
    if (apRemovalMod && apRemovalMod->cFormType == 0x90) {
        uint32_t ownerID = (*ppOwnerMod)->uiFormID;
        uint32_t removalID = apRemovalMod->uiFormID;
        BuildABot_ModExclusionA.Add(ownerID, removalID);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_d2a1c1bd_operator_call

// @f4 0x1409eb240
namespace ns_lambda_a986462d_operator_call {
// src: reasoned name. A pair of 32-bit ids.
struct IdPair {
    IdPair(const IdPair& other) : first(other.first), second(other.second) {}

    uint32_t first;   // 00
    uint32_t second;  // 04
};

// A BSTArray of id pairs on the engine heap.
struct IdPairArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

extern IdPairArray BuildABot_ModExclusionA;  // the pairs already known (stored mirrored)
extern IdPairArray BuildABot_DirectionalExclusionA;  // the pairs queued for adding

// src: reasoned name (a visitor callback). Queues the pair unless its mirror is already known; always asks
// for the next item.
uint32_t lambda_a986462d_operator_call(void* visitor, const IdPair* pair)
{
    uint32_t count = BuildABot_ModExclusionA.size;
    uint32_t second = pair->second;
    uint32_t first = pair->first;
    uint32_t index = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        const IdPair& known = static_cast<IdPair*>(BuildABot_ModExclusionA.data)[i];
        if (known.first == second && known.second == first) {
            index = i;
        }
    }
    if (index == static_cast<uint32_t>(-1)) {
        uint32_t capacity = BuildABot_DirectionalExclusionA.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&BuildABot_DirectionalExclusionA);
        uint32_t slot = BuildABot_DirectionalExclusionA.AddUninitialized(allocator, capacity, sizeof(IdPair));
        if (slot != static_cast<uint32_t>(-1)) {
            new (&static_cast<IdPair*>(BuildABot_DirectionalExclusionA.data)[slot]) IdPair(*pair);
        }
    }
    return 1;
}
}   // namespace ns_lambda_a986462d_operator_call

// @f4 0x1409eb300
namespace ns_lambda_a986462d_helper_func_cdecl {
// src: reasoned name. A pair of 32-bit values.
struct ValuePair300 {
    uint32_t first;
    uint32_t second;
};

void lambda_a986462d_operator_call(void* owner, ValuePair300* pair);  // the call

// src: reasoned name. Passes a copy of the pair to 0x1409eb240 with no owner.
void lambda_a986462d_helper_func_cdecl(const ValuePair300* pair)
{
    ValuePair300 copy;
    copy.first = pair->first;
    copy.second = pair->second;
    lambda_a986462d_operator_call(0, &copy);
}
}   // namespace ns_lambda_a986462d_helper_func_cdecl

// @f4 0x1409eb350
namespace ns_lambda_f060e465_operator_call {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    uint8_t pad18[0x2];
    unsigned char m1a; // +0x1a
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

extern unsigned char BuildABot_AssignedModToIndexMap_at_8[];
extern void* BuildABot_AssignedModToIndexMap_pTable;
unsigned char BSTScatterTableKernel_SetAt_BuildABot(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_BuildABot(void*);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

int lambda_f060e465_operator_call(Object2* apArg1, Object* apArg2)
{
    int tmp;
    unsigned char tmp2;
    int tmp3;
    char tmp4;
    if (apArg2 != 0 && apArg2->m1a == 0x90)
    {
        int value2 = apArg1->m0->m0;
        tmp = apArg2->m14;
        int value3 = apArg2->m14;
        tmp2 = value2;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp3, value3, 0);
        int value4 = tmp3;
        if ((BSTScatterTableKernel_SetAt_BuildABot(BuildABot_AssignedModToIndexMap_at_8, BuildABot_AssignedModToIndexMap_pTable, tmp3, &tmp, &tmp2, &tmp4)) == 0)
        {
            do
            {
                BSTScatterTableBase_Rehash_BuildABot(BuildABot_AssignedModToIndexMap_at_8);
            } while ((BSTScatterTableKernel_SetAt_BuildABot(BuildABot_AssignedModToIndexMap_at_8, BuildABot_AssignedModToIndexMap_pTable, value4, &tmp, &tmp2, &tmp4)) == 0);
        }
    }
    return 1;
}
}   // namespace ns_lambda_f060e465_operator_call

// @f4 0x1409eb420
namespace ns_lambda_c21c5f34_operator_call {
struct Entry
{
    void* key;
    Entry* next;
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t type;
};

extern uint32_t BuildABot_EquipWeapFirstKeywords_uiSize;
extern uint32_t BuildABot_EquipWeapFirstKeywords_uiFree;
extern uint32_t BuildABot_EquipWeapFirstKeywords_uiLastFree;
extern uint8_t BuildABot_EquipWeapFirstKeywords_at_8;
extern Entry* BuildABot_EquipWeapFirstKeywords_pTerminator;
extern Entry* BuildABot_EquipWeapFirstKeywords_pTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableBase_Rehash_BuildABot_2(uint8_t* table);

int lambda_c21c5f34_operator_call(void* context, Object* object)
{
    if (object == 0 || object->type != 4)
        return true;

    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, object, 0);
    uint32_t h = hash;

    Entry* freeSlot = 0;
    for (;;)
    {
        Entry* table = BuildABot_EquipWeapFirstKeywords_pTable;
        if (table == 0)
            goto grow;

        uint32_t mask = BuildABot_EquipWeapFirstKeywords_uiSize - 1;
        uint32_t index = h & mask;
        Entry* head = &table[index];

        if (head->next == 0)
        {
            Entry* sentinel = BuildABot_EquipWeapFirstKeywords_pTerminator;
            head->key = object;
            head->next = sentinel;
            --BuildABot_EquipWeapFirstKeywords_uiFree;
            return true;
        }

        Entry* current = head;
        do
        {
            if (current->key == object)
                return true;
            current = current->next;
        } while (current != BuildABot_EquipWeapFirstKeywords_pTerminator);

        if (BuildABot_EquipWeapFirstKeywords_uiFree != 0)
            goto insert;

    grow:
        BSTScatterTableBase_Rehash_BuildABot_2(&BuildABot_EquipWeapFirstKeywords_at_8);
        continue;

    insert:
        uint32_t hint = BuildABot_EquipWeapFirstKeywords_uiLastFree;
        do
        {
            hint = (hint - 1) & mask;
            BuildABot_EquipWeapFirstKeywords_uiLastFree = hint;
            Entry* slot = &table[hint];
            if (slot->next == 0)
                freeSlot = slot;
        } while (freeSlot == 0);

        --BuildABot_EquipWeapFirstKeywords_uiFree;

        uint32_t rehash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&rehash, head->key, 0);
        uint32_t newIndex = rehash & (BuildABot_EquipWeapFirstKeywords_uiSize - 1);
        Entry* target = &table[newIndex];

        if (head == target)
        {
            Entry* next = head->next;
            freeSlot->key = object;
            freeSlot->next = next;
            head->next = freeSlot;
        }
        else
        {
            Entry* previous = target;
            while (previous->next != head)
            {
                Entry** field = &previous->next;
                previous = *field;
            }
            memcpy_s(freeSlot, sizeof(Entry), head, sizeof(Entry));
            previous->next = freeSlot;
            head->next = BuildABot_EquipWeapFirstKeywords_pTerminator;
            head->key = object;
        }
        return true;
    }
}
}   // namespace ns_lambda_c21c5f34_operator_call

// @f4 0x1409eb5e0
namespace ns_lambda_64928907_operator_call {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

struct ModEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t uiFormID;
    uint16_t unk18;
    uint8_t cFormType;
};

struct FormPair {
    uint32_t uiFirst;
    uint32_t uiSecond;

    FormPair(uint32_t a, uint32_t b) : uiFirst(a), uiSecond(b) {}
};

template <typename T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <typename T1, typename T2>
    void Add(T1 aFirst, T2 aSecond) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = AddUninitialized(functor, capacity, sizeof(T));
        new (static_cast<T*>(data) + idx) T(aFirst, aSecond);
    }
};

extern BSTArray<FormPair> BuildABot_ModExclusionA;

struct BuildABotVisitor {
    ModEntry** ppOwnerMod;

    BSContainer::ForEachResult lambda_64928907_operator_call(ModEntry* apRemovalMod) const;
};

// src: PC_PDB_2019 0x1409eb5e0
BSContainer::ForEachResult BuildABotVisitor::lambda_64928907_operator_call(ModEntry* apRemovalMod) const {
    if (apRemovalMod && apRemovalMod->cFormType == 0x90) {
        uint32_t ownerID = (*ppOwnerMod)->uiFormID;
        uint32_t removalID = apRemovalMod->uiFormID;
        BuildABot_ModExclusionA.Add(ownerID, removalID);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_64928907_operator_call

// @f4 0x1409eb780
namespace ns_lambda_afbc0fb9_operator_call {
struct SelectableEntry;

struct Form {
    uint8_t unk00[0xc0];
    uint16_t unkC0;
};

struct List {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    void** items;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t count;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t index;
};

struct Context {
    void** unk00;
    void** unk08;
    uint8_t* flag;
};

extern void* BuildABot_pModRootNode;
extern void* BuildABot_pCurrentModNode;

void* BGSKeyword_GetTypedKeywordByIndex(int type, uint16_t formId);
void* BuildABot_FindModTreeNode_BuildABot_ModTreeNode_BGSKeyword_u_char(void* manager, void* form, uint8_t flag);
void BuildABot_ModTreeNode_SetSelectedMod(SelectableEntry*, void*);
void BGSObjectInstanceExtra_AddMod(void* target, Form* form, uint8_t flag, bool a, bool b);

int lambda_afbc0fb9_operator_call(Context* context, Form* form, uint8_t flag)
{
    if (!BGSKeyword_GetTypedKeywordByIndex(2, form->unkC0))
        return 1;

    void* resolved = BGSKeyword_GetTypedKeywordByIndex(2, form->unkC0);
    void* list = BuildABot_FindModTreeNode_BuildABot_ModTreeNode_BGSKeyword_u_char(BuildABot_pModRootNode, resolved, flag);
    if (BuildABot_pCurrentModNode == list || list == 0)
        return 1;

    List* typedList = (List*)list;
    void* entry;
    if (typedList->index < typedList->count)
        entry = typedList->items[typedList->index];
    else
        entry = 0;

    if (entry == form)
        return 1;

    BuildABot_ModTreeNode_SetSelectedMod(reinterpret_cast<SelectableEntry*>(list), form);

    void* current = *context->unk00;
    if (current != *context->unk08 && current != 0)
        BGSObjectInstanceExtra_AddMod(current, form, flag, true, true);

    *context->flag = 1;
    return 1;
}
}   // namespace ns_lambda_afbc0fb9_operator_call

// @f4 0x1409eb870
namespace ns_lambda_bb5ba120_operator_call {
extern "C" {
    void BuildABot_CollectModsUnderNode(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk_field_0;
};

int32_t lambda_bb5ba120_operator_call(TargetObject* self, void* value) {
    if (value != nullptr) {
        BuildABot_CollectModsUnderNode(value, self->unk_field_0);
    }

    return 1;
}
}   // namespace ns_lambda_bb5ba120_operator_call

// @f4 0x1409ebaf0
namespace ns_lambda_0d46497f_operator_call {
// src: PC_PDB_2019 0x1409ebaf0 (declaration types; members are read and written at byte offsets)

extern uint8_t BSConnectPoint_ChildOrigin_TagS[];
uint64_t BSTObjectArena_Add_BSGeometry(uint64_t, uint64_t);
uint8_t* BGSObjectInstanceExtra_GetModFromID(uint32_t);
uint8_t* BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_Reserve(uint8_t*);
uint8_t* NiObjectNET_GetExtraData(uint8_t*, uint8_t*);

uint32_t lambda_0d46497f_operator_call(uint64_t a0, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint64_t r1;
    uint8_t* t2;
    uint8_t* r3;
    uint32_t t4;
    uint8_t* r5;
    uint64_t t6;
    uint64_t r7;
    uint64_t t8;
    uint8_t* r9;
    t0 = *(uint64_t*)(a1);
    r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x40))(a1);
    t2 = *(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x40);
    if ((r1 != (uint64_t)0)) {
        r3 = NiObjectNET_GetExtraData((uint8_t*)r1, BSConnectPoint_ChildOrigin_TagS);
        if (((uint64_t)r3 != (uint64_t)0)) {
            t4 = *(uint32_t*)(r3 + 0x28);
            r5 = BGSObjectInstanceExtra_GetModFromID(t4);
            if (((uint64_t)r5 == *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x8)))) {
                if ((*(uint8_t*)(r3 + 0x2c) == (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x8) + 0x8))) {
                    BSTObjectArena_Add_BSGeometry(*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x10), r1);
                    return 0;
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        t6 = *(uint64_t*)(a1);
        r7 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x30))(a1);
        if ((r7 != (uint64_t)0)) {
            t8 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18);
            r9 = BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_Reserve((uint8_t*)t8);
            if (((uint64_t)r9 != (uint64_t)0)) {
                *(uint64_t*)(r9) = (uint64_t)a1;
                _InterlockedIncrement((long*)(a1 + 0x8));
                v0 = r9;
            } else {
                v0 = 0;
            }
            v1 = v0;
        } else {
            v1 = 0;
        }
        return 0;
    }
}
}   // namespace ns_lambda_0d46497f_operator_call

// @f4 0x1409ebfc0
namespace ns_BuildABot_SwapRace {
struct Context {
    uint8_t unk00[0x1a];
    uint8_t kind;
};

struct Container {
    void* unk00;
    void** items;
    void* unk10;
    uint32_t count;
    uint8_t unk1c[0x24];
    void* selected;
};

extern void* RobotWorkBench_LegsKeyword_pForm;
extern void* BuildABot_pModRootNode;
extern void* BuildABot_pCurrentModNode;

void* BuildABot_FindModTreeNode_BuildABot_ModTreeNode_BGSKeyword_u_char(void* item, void* needle, uint8_t flags);
void BuildABot_ChangeRace(Context* context);

void BuildABot_SwapRace(Context* context)
{
    void* needle = RobotWorkBench_LegsKeyword_pForm;
    if (needle == 0)
        return;

    Container* container = (*reinterpret_cast<Container**>(&BuildABot_pModRootNode));
    if (container == 0)
        return;

    void* found = 0;
    void* saved = BuildABot_pCurrentModNode;

    if (container->selected == needle) {
        found = container;
    } else {
        uint32_t count = container->count;
        uint32_t index = 0;
        if (count != 0) {
            do {
                if (found)
                    break;
                void* item = ((void**)container->items)[index];
                if (item)
                    found = BuildABot_FindModTreeNode_BuildABot_ModTreeNode_BGSKeyword_u_char(item, needle, 0xff);
                ++index;
            } while (index < count);
        }
    }

    if (found == 0)
        return;

    BuildABot_pCurrentModNode = found;
    BuildABot_ChangeRace(context->kind == 0x41 ? context : 0);
    BuildABot_pCurrentModNode = saved;
}
}   // namespace ns_BuildABot_SwapRace
