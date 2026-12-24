// Functions of shared/formcomponents/TESReactionForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSSimpleList.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140165180
namespace ns_GROUP_REACTION_LoadFrom {
struct ByteStream {
    uint64_t unk00;
    uint64_t unk08;
    const uint8_t* cursor;
};

struct Quad {
    uint8_t b0, b1, b2, b3;
};

struct Record {
    uint64_t head;
    Quad mid;
    Quad last;
};

static inline void ReadQuad(Quad* dst, ByteStream* stream)
{
    dst->b0 = *stream->cursor++;
    dst->b1 = *stream->cursor++;
    dst->b2 = *stream->cursor++;
    dst->b3 = *stream->cursor++;
}

void GROUP_REACTION_LoadFrom(Record* out, ByteStream* stream)
{
    union {
        uint32_t value;
        Quad quad;
    } head;
    head.value = 0;
    ReadQuad(&head.quad, stream);
    ReadQuad(&out->mid, stream);
    ReadQuad(&out->last, stream);
    out->head = head.value;
}
}   // namespace ns_GROUP_REACTION_LoadFrom

// @f4 0x140165250
namespace ns_TESReactionForm_ctor {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows TESReactionForm: BSSimpleList<GROUP_REACTION*> m_reactionList at +8 here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// TESReactionForm: the two spin locks occupy offsets 8 and 0x10 and the
// reaction type byte sits at 0x18; the vftable is installed by the constructor.
class TESReactionForm {
public:
    TESReactionForm() : lock1(), lock2(), type(14) {}
    virtual void Update();
    PairOfUInt32 lock1;
    PairOfUInt32 lock2;
    uint8_t type;
};

TESReactionForm* TESReactionForm_ctor(TESReactionForm* p)
{
    p->TESReactionForm::TESReactionForm();
    return p;
}
}   // namespace ns_TESReactionForm_ctor

// @f4 0x140165280
namespace ns_TESReactionForm_dtor {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
extern void* TESReactionForm_vftable[];
void TESReactionForm_FreeReactionList(Object* apThis);
void BSSimpleList_GROUP_REACTION_dtor(void* apThis);
extern void* BaseFormComponent_vftable[];

void TESReactionForm_dtor(Object* apThis)
{
	apThis->pVtable = TESReactionForm_vftable;
	TESReactionForm_FreeReactionList(apThis);
	BSSimpleList_GROUP_REACTION_dtor(&apThis->k8);
	apThis->pVtable = BaseFormComponent_vftable;
}
}   // namespace ns_TESReactionForm_dtor

// @f4 0x1401652c0
namespace ns_TESReactionForm_InitializeDataComponent {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void TESReactionForm_InitializeDataComponent(UnkObject* self) {
    self->unk18 = 14;
}
}   // namespace ns_TESReactionForm_InitializeDataComponent

// @f4 0x1401652d0
namespace ns_TESReactionForm_ClearDataComponent {
extern "C" void TESReactionForm_FreeReactionList(void* self);
// src: PC_PDB_2019 0x1401652d0
void TESReactionForm_ClearDataComponent(void* self) { TESReactionForm_FreeReactionList(self); }
}   // namespace ns_TESReactionForm_ClearDataComponent

// @f4 0x1401652e0
namespace ns_TESReactionForm_CopyComponent {
class BaseFormComponent
{
public:
    virtual void Initialize();
};

class TESFaction;
struct MemoryManager;

struct Reaction
{
    TESFaction* faction;
    int32_t modifier;
    uint32_t classification;
};

extern __declspec(thread) int32_t etMemContextS_2;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateReactionMemory(size_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
}

struct ReactionNode
{
    Reaction* reaction;
    ReactionNode* next;

    explicit ReactionNode(Reaction* value) : reaction(value), next(0) {}
};

class TESReactionForm : public BaseFormComponent
{
public:
    void CopyComponent(BaseFormComponent* component);
    void TESReactionForm_FreeReactionList();

    ReactionNode reactions;
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t value)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = value;
    }

    void Leave() { etMemContextS_2 = previous; }
};

void TESReactionForm::CopyComponent(BaseFormComponent* component)
{
    AllocationContextScope allocation;
    allocation.Enter(0x62);

    TESReactionForm* source = dynamic_cast<TESReactionForm*>(component);
    if (source)
    {
        TESReactionForm_FreeReactionList();
        ReactionNode* destination = &reactions;
        ReactionNode* current = &source->reactions;
        while (current)
        {
            Reaction* original = current->reaction;
            if (!original)
                break;
            Reaction* copied = static_cast<Reaction*>(AllocateReactionMemory(sizeof(Reaction)));
            copied->faction = original->faction;
            copied->modifier = original->modifier;
            copied->classification = original->classification;

            ReactionNode* tail = destination;
            while (tail->next)
                tail = tail->next;
            if (tail->reaction)
            {
                void* memory = AllocateReactionMemory(sizeof(ReactionNode));
                tail->next = memory ? new (memory) ReactionNode(copied) : 0;
            }
            else
            {
                tail->reaction = copied;
            }
            if (destination->next)
                destination = destination->next;
            current = current->next;
        }
    }
    allocation.Leave();
}
}   // namespace ns_TESReactionForm_CopyComponent

// @f4 0x140165490
namespace ns_TESReactionForm_InitComponent {
// src: PC_PDB_2019 0x140165490

class TESForm;
class TESFile;

struct GROUP_REACTION
{
    TESForm* form;
    int reaction;
    int unk0C;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESReactionForm : public BaseFormComponent
{
public:
    virtual void InitComponent(TESForm* apOwner);

private:
    BSSimpleList<GROUP_REACTION*> m_reactionList;
    unsigned char m_cGroupFormType;
};

extern "C"
{
    TESFile* TESForm_GetFile(TESForm* apForm, int aiIndex);
    void TESForm_AddCompileIndex(unsigned int* apID, TESFile* apFile);
    TESForm* TESForm_GetFormByNumericID(unsigned int auiID);
    void BSSimpleList_GROUP_REACTION_RemoveAll(BSSimpleList<GROUP_REACTION*>* apNode,
                       void* apCallback, void* apParam);
    void MemoryManager_Deallocate(char* apManager, void* apMemory, bool abUnknown);
    void MemoryManager_UpdateInitState(char* apManager, unsigned int* apInitState);
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS_2)
    {
        etMemContextS_2 = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS_2 = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

inline void FreeMemory(void* apMemory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apMemory, false);
}

void TESReactionForm::InitComponent(TESForm* apOwner)
{
    BSMemoryContext context(0x62);
    BSSimpleList<GROUP_REACTION*>* pNode = &m_reactionList;
    TESFile* pFile = apOwner ? TESForm_GetFile(apOwner, -1) : 0;
    while (pNode)
    {
        GROUP_REACTION* pReaction = pNode->m_item;
        if (!pReaction)
            break;

        uint32_t tempID = (uint32_t)(uintptr_t)pReaction->form;
        TESForm_AddCompileIndex(&tempID, pFile);
        pReaction->form = TESForm_GetFormByNumericID(tempID);
        if (pReaction->form)
        {
            pNode = pNode->m_pkNext;
            continue;
        }

        BSSimpleList<GROUP_REACTION*>* pNext = pNode->m_pkNext;
        if (pNext)
        {
            pNode->m_pkNext = pNext->m_pkNext;
            pNode->m_item = pNext->m_item;
            pNext->m_pkNext = 0;
            BSSimpleList_GROUP_REACTION_RemoveAll(pNext, 0, 0);
            FreeMemory(pNext);
        }
        else
        {
            pNode->m_item = 0;
        }
        FreeMemory(pReaction);
    }
}
}   // namespace ns_TESReactionForm_InitComponent

// @f4 0x140165710
namespace ns_TESReactionForm_GetLowestReaction {
struct RankedItem
{
    void*   object;
    int32_t rank;
};

// A node of the engine's singly linked list; the head node is stored in the owner.
struct RankedItemNode
{
    RankedItem*     item;
    RankedItemNode* next;
};

struct RankedItemOwner
{
    int32_t TESReactionForm_GetLowestReaction(void** bestObject, bool (*filter)(void* object, void* context), void* context);

    uint64_t       unk00;
    RankedItemNode items; // 0x08
};

// Finds the lowest rank among the items the filter accepts (all of them without a filter), optionally returning
// the object that has it. Returns 0 when nothing qualifies.
int32_t RankedItemOwner::TESReactionForm_GetLowestReaction(void** bestObject, bool (*filter)(void* object, void* context), void* context)
{
    int32_t best = 0x7FFFFFFF;
    for (RankedItemNode* node = &items; node; node = node->next)
    {
        RankedItem* item = node->item;
        if (!item)
            break;
        if (!filter || filter(item->object, context))
        {
            if (item->rank < best)
            {
                best = item->rank;
                if (bestObject)
                    *bestObject = item->object;
            }
        }
    }
    if (best == 0x7FFFFFFF)
        return 0;
    return best;
}
}   // namespace ns_TESReactionForm_GetLowestReaction

// @f4 0x1401657b0
namespace ns_TESReactionForm_GetHighestReaction {
struct PriorityEntry {
    void* object;
    int32_t priority;
};

struct PriorityNode {
    PriorityEntry* entry;
    PriorityNode* next;
};

typedef bool (*PriorityFilter)(void* object, void* context);

struct PriorityList {
    int32_t TESReactionForm_GetHighestReaction(void** best, PriorityFilter filter, void* context);

    uint64_t unk00;
    PriorityNode head;
};

// Returns the highest priority accepted by the filter (0 when none) and its object.
int32_t PriorityList::TESReactionForm_GetHighestReaction(void** best, PriorityFilter filter, void* context) {
    int32_t highest = static_cast<int32_t>(0x80000000);
    for (PriorityNode* node = &head; node; node = node->next) {
        PriorityEntry* entry = node->entry;
        if (!entry) {
            break;
        }
        if (!filter || filter(entry->object, context)) {
            if (entry->priority > highest) {
                highest = entry->priority;
                if (best) {
                    *best = entry->object;
                }
            }
        }
    }
    if (highest != static_cast<int32_t>(0x80000000)) {
        return highest;
    }
    return 0;
}
}   // namespace ns_TESReactionForm_GetHighestReaction

// @f4 0x1401659e0
namespace ns_TESReactionForm_GetReaction {
struct Node
{
    void* key;
    uint32_t value;
};

struct Link
{
    Node* node;
    Link* next;
};

struct Object
{
    uint8_t unknown000[8];
    Link link;
};

uint32_t TESReactionForm_GetReaction(Object* object, void* key)
{
    if (key == nullptr)
        return 0;
    Link* link = &object->link;
    while (link != nullptr)
    {
        Node* node = link->node;
        if (node == nullptr)
            return 0;
        if (node->key == key)
            return node->value;
        link = link->next;
    }
    return 0;
}
}   // namespace ns_TESReactionForm_GetReaction

// @f4 0x140165a20
namespace ns_TESReactionForm_ModReaction {
// src: PC_PDB_2019 0x140165a20

class TESForm;

struct GROUP_REACTION
{
    TESForm* form;
    int reaction;
    int unk0C;
};

class BaseFormComponent
{
public:
    uint64_t m_unk00;
};

class TESReactionForm : public BaseFormComponent
{
public:
    void ModReaction(TESForm* apForm, int aiReaction);

private:
    BSSimpleList<GROUP_REACTION*> m_reactionList;
    unsigned char m_cGroupFormType;
};

extern "C"
{
    void operator_delete_void(void* apMemory);
    void BSSimpleList_GROUP_REACTION_Remove(BSSimpleList<GROUP_REACTION*>* apList,
                       GROUP_REACTION* const& arReaction,
                       void* apUnused1, void* apUnused2);
    void* MemoryManager_Allocate(char* apManager, uint64_t auiSize, unsigned int auiAlign,
                        bool abUnknown);
    void MemoryManager_UpdateInitState(char* apManager, unsigned int* apInitState);
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS_2)
    {
        etMemContextS_2 = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS_2 = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

inline void* AllocateMemory(uint64_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, auiSize, 0, false);
}

inline BSSimpleList<GROUP_REACTION*>* NewListNode(GROUP_REACTION* apReaction)
{
    BSSimpleList<GROUP_REACTION*>* pNew =
        (BSSimpleList<GROUP_REACTION*>*)AllocateMemory(0x10);
    if (pNew)
    {
        pNew->m_item = apReaction;
        pNew->m_pkNext = 0;
    }
    else
    {
        return 0;
    }
    return pNew;
}

void TESReactionForm::ModReaction(TESForm* apForm, int aiReaction)
{
    BSMemoryContext context(0x62);
    if (!apForm || !aiReaction)
        return;
    BSSimpleList<GROUP_REACTION*>* pList = &m_reactionList;
    for (BSSimpleList<GROUP_REACTION*>* pNode = pList; pNode;
         pNode = pNode->m_pkNext)
    {
        GROUP_REACTION* pItem = pNode->m_item;
        if (!pItem)
            break;
        GROUP_REACTION* fr = pItem;
        if (pItem->form == apForm)
        {
            pItem->reaction += aiReaction;
            if (!pItem->reaction)
            {
                BSSimpleList_GROUP_REACTION_Remove(pList, fr, 0, 0);
                operator_delete_void(pItem);
            }
            return;
        }
    }

    GROUP_REACTION* pReaction = (GROUP_REACTION*)AllocateMemory(0x10);
    pReaction->form = apForm;
    pReaction->reaction = aiReaction;

    BSSimpleList<GROUP_REACTION*>* pTail = pList;
    while (pTail->m_pkNext)
        pTail = pTail->m_pkNext;

    if (pTail->m_item)
        pTail->m_pkNext = NewListNode(pReaction);
    else
        pTail->m_item = pReaction;

}
}   // namespace ns_TESReactionForm_ModReaction

// @f4 0x140165ba0
namespace ns_TESReactionForm_GetFactionCombatRelation {
struct Entry
{
    void* unknown000;
    uint8_t unknown008[4];
    uint32_t unknown00c;
};

struct Node
{
    Entry* unknown000;
    Node* unknown008;
};

struct Object
{
    uint8_t unknown000[8];
    Node unknown008;
};

uint32_t TESReactionForm_GetFactionCombatRelation(Object* object, void* key)
{
    if (key == nullptr)
        return 0;
    Node* node = &object->unknown008;
    while (node != nullptr)
    {
        Entry* entry = node->unknown000;
        if (entry == nullptr)
            return 0;
        if (entry->unknown000 == key)
            return entry->unknown00c;
        node = node->unknown008;
    }
    return 0;
}
}   // namespace ns_TESReactionForm_GetFactionCombatRelation

// @f4 0x140165d30
namespace ns_TESReactionForm_SaveGame {
class TESForm;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

struct GROUP_REACTION {
    TESForm* pGroup;
    int32_t iModifier;
    int32_t iGroupCombatReaction;
};

#pragma pack(push, 1)
struct BGSSaveLoadFormHeader {
    uint8_t cFormID[3];
    uint32_t iChangeFlags;

    bool GetChangeFlag(unsigned int auiBit) const { return ((iChangeFlags >> auiBit) & 1) != 0; }
};
#pragma pack(pop)

class BGSSaveGameBuffer {
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
    unsigned int StartVariableSizedValue();
    void SaveVariableSizedValue(unsigned int auiValue, unsigned int auiStart);

    template <class T>
    void SaveData(T aValue) {
        unsigned int uiNewPos = uiPosition + sizeof(T);
        if (uiNewPos > uiBufferSize) {
            ExpandBuffer(uiNewPos);
        }
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPos;
    }

protected:
    void ExpandBuffer(unsigned int auiNewSize);

    void* pUnknown;
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveLoadFormHeader Header;
};

class TESReactionForm : public BaseFormComponent {
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    BSSimpleList<GROUP_REACTION*> m_reactionList;
    unsigned char m_cGroupFormType;
};

// src: PC_PDB_2019 0x140165d30
void TESReactionForm::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    if (apSaveGameBuffer->Header.GetChangeFlag(2)) {
        unsigned int uiCount = 0;
        unsigned int uiStart = apSaveGameBuffer->StartVariableSizedValue();
        for (BSSimpleList<GROUP_REACTION*>* pNode = &m_reactionList; pNode; pNode = pNode->m_pkNext) {
            GROUP_REACTION* pReaction = pNode->m_item;
            if (pReaction) {
                apSaveGameBuffer->SaveFormID(pReaction->pGroup, 0);
                apSaveGameBuffer->SaveData(pReaction->iModifier);
                apSaveGameBuffer->SaveData(pReaction->iGroupCombatReaction);
                ++uiCount;
            }
        }
        apSaveGameBuffer->SaveVariableSizedValue(uiCount, uiStart);
    }
}
}   // namespace ns_TESReactionForm_SaveGame

// @f4 0x140165e20
namespace ns_TESReactionForm_LoadGame {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context
extern char MemoryManager_Instance_cbuffer;                          // the memory manager
extern int MemoryManager_Instance_uiinitFence;                           // its initialization state (2 = ready)

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
    void Deallocate(void* memory, bool aligned) throw();
};

static inline void* Allocate_140165e20(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}

static inline void Free(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
}

struct TESFile
{
    uint8_t pad00[0x40];
    uint32_t flags;             // 0x40

    bool IsFlag2() const { return (flags >> 2) & 1; }
};

struct TESForm;

uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(TESFile* file) throw();
bool BGSLoadGameBuffer_LoadFormID(TESFile* file, uint32_t* formID) throw();
void BGSLoadGameBuffer_LoadDataEndian(TESFile* file, void* data, uint32_t size, uint32_t count) throw();
TESForm* TESForm_GetFormByNumericID(uint32_t formID) throw();

struct Item
{
    TESForm* form;              // 0x00
    uint32_t value08;           // 0x08
    uint32_t value0C;           // 0x0C
};

struct ListNode
{
    ListNode(Item* i) : item(i), next(0) {}

    Item* item;
    ListNode* next;
};

struct ItemList
{
    void TESReactionForm_FreeReactionList() throw();
    void TESReactionForm_LoadGame(TESFile* file);

    void* vtable;
    ListNode head;    // 0x08
};

void ItemList::TESReactionForm_LoadGame(TESFile* file)
{
    ScopedMemoryContext scope(0x62);
    if (file->IsFlag2())
    {
        TESReactionForm_FreeReactionList();
        uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(file);
        if (count)
        {
            uint64_t i = count;
            do
            {
                Item* item = (Item*)Allocate_140165e20(sizeof(Item));
                uint32_t formID = 0;
                BGSLoadGameBuffer_LoadFormID(file, &formID);
                item->form = TESForm_GetFormByNumericID(formID);
                BGSLoadGameBuffer_LoadDataEndian(file, &item->value08, 4, 4);
                BGSLoadGameBuffer_LoadDataEndian(file, &item->value0C, 4, 4);
                if (item->form)
                {
                    if (head.item)
                    {
                        void* memory = Allocate_140165e20(sizeof(ListNode));
                        ListNode* node = memory ? new (memory) ListNode(head.item) : 0;
                        node->next = head.next;
                        head.next = node;
                    }
                    head.item = item;
                }
                else
                    Free(item);
            } while (--i);
        }
    }
}
}   // namespace ns_TESReactionForm_LoadGame

// @f4 0x140165fd0
namespace ns_TESReactionForm_RemoveReactionItem {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void Deallocate(void* p, bool aligned) throw();
};

struct Node
{
    void* item;                 // 0x00
    Node* next;       // 0x08
};

void BSSimpleList_GROUP_REACTION_RemoveAll(Node* node, int a, int b) throw();

struct List
{
    char pad00[8];
    Node first;       // 0x08

    void TESReactionForm_RemoveReactionItem(void* key);
};

void List::TESReactionForm_RemoveReactionItem(void* key)
{
    ScopedMemoryContext scope(0x62);
    for (Node* node = &first; node; node = node->next)
    {
        if (node->item == key)
        {
            Node* next = node->next;
            if (next)
            {
                node->next = next->next;
                node->item = next->item;
                next->next = 0;
                BSSimpleList_GROUP_REACTION_RemoveAll(next, 0, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(next, false);
            }
            else
            {
                node->item = 0;
            }
            return;
        }
    }
}
}   // namespace ns_TESReactionForm_RemoveReactionItem

// @f4 0x1401660f0
namespace ns_BSSimpleList_GROUP_REACTION_dtor {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_GROUP_REACTION_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_GROUP_REACTION_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_GROUP_REACTION_dtor

// @f4 0x140166190
namespace ns_BSSimpleList_GROUP_REACTION_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_GROUP_REACTION_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_GROUP_REACTION_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_GROUP_REACTION_scalar_deleting_dtor(int flags)
{
    BSSimpleList_GROUP_REACTION_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_GROUP_REACTION_scalar_deleting_dtor

// @f4 0x1401661f0
namespace ns_TESReactionForm_scalar_deleting_dtor {
// TESReactionForm_scalar_deleting_dtor: TESReactionForm, virtual function slot 0 (the deleting destructor). Clears
// the reactions, destroys the reaction list, unwinds to BaseFormComponent, then returns the
// object to its pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct ReactionList;

void BSSimpleList_GROUP_REACTION_dtor(ReactionList* a_list) throw();

struct ReactionList
{
    ~ReactionList() throw()
    {
        BSSimpleList_GROUP_REACTION_dtor(this);
    }

    void* head;
    void* next;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() throw() {}
};

class TESReactionForm : public BaseFormComponent
{
public:
    virtual ~TESReactionForm() throw()
    {
        FreeReactionList();
    }

    void FreeReactionList() throw();

    TESReactionForm* TESReactionForm_scalar_deleting_dtor(unsigned int a_flags);

    ReactionList reactions;
};

TESReactionForm* TESReactionForm::TESReactionForm_scalar_deleting_dtor(unsigned int a_flags)
{
    this->TESReactionForm::~TESReactionForm();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_TESReactionForm_scalar_deleting_dtor

// @f4 0x140166270
namespace ns_BSSimpleList_GROUP_REACTION_AddHead {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_GROUP_REACTION_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace ns_BSSimpleList_GROUP_REACTION_AddHead

// @f4 0x140166310
namespace ns_BSSimpleList_GROUP_REACTION_AddTail {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAlloc(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Singly linked list whose head node is stored inline (BSSimpleList).
struct ListNode
{
    void* item;
    ListNode* next;  // 0x08

    ListNode(void* newItem) : item(newItem), next(0) {}
};

typedef ListNode* (*NodeFactory)(void* item, void* context);

// Appends item at the end of the list; the factory, when given, makes the new node.
void BSSimpleList_GROUP_REACTION_AddTail(ListNode* list, void* const* item, NodeFactory factory, void* context)
{
    if (*item)
    {
        ListNode* node = list;
        while (node->next)
            node = node->next;

        if (node->item)
        {
            if (factory)
            {
                node->next = factory(*item, context);
            }
            else
            {
                void* memory = GameHeapAlloc(sizeof(ListNode));
                node->next = memory ? new (memory) ListNode(*item) : 0;
            }
        }
        else
        {
            node->item = *item;
        }
    }
}
}   // namespace ns_BSSimpleList_GROUP_REACTION_AddTail

// @f4 0x140166430
namespace ns_BSSimpleList_GROUP_REACTION_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_GROUP_REACTION_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_GROUP_REACTION_Remove(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                BSSimpleList_GROUP_REACTION_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            BSSimpleList_GROUP_REACTION_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_GROUP_REACTION_Remove

// @f4 0x140166560
namespace ns_BSSimpleList_GROUP_REACTION_RemoveAll {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Singly linked list node; the list head is a node too.
struct ListNode
{
    typedef void (*RemoveCallback)(ListNode* node, void* context);

    void* item;      // 0x00
    ListNode* next;  // 0x08

    ~ListNode() { BSSimpleList_GROUP_REACTION_RemoveAll(0, 0); }
    static void operator delete(void* memory) { GameHeapFree(memory); }

    void BSSimpleList_GROUP_REACTION_RemoveAll(RemoveCallback callback, void* context);
};

// Unlinks every node after this one, handing each to the callback or freeing it (with its own tail), then clears the item.
void ListNode::BSSimpleList_GROUP_REACTION_RemoveAll(RemoveCallback callback, void* context)
{
    while (next)
    {
        ListNode* following = next->next;
        next->next = 0;
        if (callback)
        {
            callback(next, context);
        }
        else
        {
            delete next;
        }
        next = following;
    }
    item = 0;
}
}   // namespace ns_BSSimpleList_GROUP_REACTION_RemoveAll

// @f4 0x140166630
namespace ns_BSSimpleList_GROUP_REACTION_RemoveHead {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_GROUP_REACTION_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_GROUP_REACTION_RemoveHead(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            BSSimpleList_GROUP_REACTION_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace ns_BSSimpleList_GROUP_REACTION_RemoveHead
