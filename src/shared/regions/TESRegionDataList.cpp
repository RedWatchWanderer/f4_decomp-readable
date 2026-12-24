// Functions of shared/regions/TESRegionDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x14028d4e0
namespace ns_TESRegionDataList_ctor {
// Initializes an object by storing a byte then zeroing two pointers. // src: reasoned name

struct Holder {
    void* first;
    void* second;
    char marker;
};

Holder* InitHolder(Holder* self, char marker)
{
    self->marker = marker;
    self->first = 0;
    self->second = 0;
    return self;
}
}   // namespace ns_TESRegionDataList_ctor

// @f4 0x14028d500
namespace ns_TESRegionDataList_dtor {
void TESRegionDataList_Clear(void*);
void BSSimpleList_TESRegionData_dtor(void*);

void TESRegionDataList_dtor(void* apArg1)
{
    TESRegionDataList_Clear(apArg1);
    BSSimpleList_TESRegionData_dtor(apArg1);
}
}   // namespace ns_TESRegionDataList_dtor

// @f4 0x14028d530
namespace ns_TESRegionDataList_Add {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);

struct Item
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual uint32_t GetKey();
};

struct Node
{
    Item* item;
    Node* next;

    Node(Item* i) : item(i), next(0) {}
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
};

struct Holder
{
    Item* current;
    Node* history;
};

void* TESRegionDataList_Find(Holder* self, uint32_t key);

bool TESRegionDataList_Add(Holder* self, Item* item)
{
    if (item)
    {
        uint32_t key = item->GetKey();
        if (!TESRegionDataList_Find(self, key))
        {
            if (self->current)
            {
                Node* node = new Node(self->current);
                node->next = self->history;
                self->history = node;
            }
            self->current = item;
            return true;
        }
    }
    return false;
}
}   // namespace ns_TESRegionDataList_Add

// @f4 0x14028d5f0
namespace ns_TESRegionDataList_RemoveRDL_TESRegionData {
struct Object
{
    virtual void unk00(uint32_t flags) = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual uint32_t unk18() = 0;
};

struct Node
{
    Object* object;
    Node* next;
};

struct List : Node
{
    uint8_t flag;
};

extern "C" {

Object* TESRegionDataList_Find(List* list, uint32_t id);
void BSSimpleList_TESRegionData_RemoveAll(Node* node, uint32_t a, uint32_t b);
}
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_Deallocate(void*,void*,bool);
void MemoryManager_UpdateInitState(void*,int*);

bool TESRegionDataList_RemoveRDL(List* list, Object* object)
{
    if (object == 0)
        return false;

    Object* target = object;
    Node* it = list;
    if (list != 0)
    {
        do
        {
            if (it->object == object)
                goto found;
            it = it->next;
        } while (it != 0);
    }
    target = TESRegionDataList_Find(list, object->unk18());
found:
    if (target == 0)
        return false;

    Node* firstNode = list->next;
    if (firstNode != 0 || list->object != 0)
    {
        Node* current = list;
        Node* prev = list;
        while (current != 0)
        {
            if (current->object == target)
            {
                if (current == list)
                {
                    if (firstNode != 0)
                    {
                        list->next = firstNode->next;
                        list->object = firstNode->object;
                        firstNode->next = 0;
                        BSSimpleList_TESRegionData_RemoveAll(firstNode, 0, 0);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState((void*)(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer)), &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate((void*)(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer)), firstNode, 0);
                    }
                    else
                    {
                        list->object = 0;
                    }
                }
                else
                {
                    prev->next = current->next;
                    current->next = 0;
                    BSSimpleList_TESRegionData_RemoveAll(current, 0, 0);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState((void*)(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer)), &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate((void*)(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer)), current, 0);
                }
                break;
            }
            prev = current;
            current = current->next;
        }
    }

    if (list->flag != 0)
        target->unk00(1);
    return true;
}
}   // namespace ns_TESRegionDataList_RemoveRDL_TESRegionData

// @f4 0x14028d760
namespace ns_TESRegionDataList_RemoveRDL_REGION_DATA_ID {
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, uint32_t* initFence);
public:
    static __forceinline MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void* ptr, bool aligned);
};

enum REGION_DATA_ID { RDI_NONE };

class TESRegionData {
public:
    virtual ~TESRegionData();
    virtual void unk08();
    virtual void unk10();
    virtual REGION_DATA_ID GetType() const;
};

void BSSimpleList_TESRegionData_RemoveAll(BSSimpleList<TESRegionData*>* apList, void (*apFunc)(TESRegionData*, void*), void* apArg);

class TESRegionDataList : public BSSimpleList<TESRegionData*> {
public:
    bool bOwnsDataMemory;
    bool RemoveRDL(REGION_DATA_ID aRemove);
    __forceinline TESRegionData* GetRDL(REGION_DATA_ID aId) {
        TESRegionData* pRet = 0;
        for (BSSimpleList<TESRegionData*>* pNode = this; pNode; pNode = pNode->m_pkNext) {
            TESRegionData* pItem = pNode->m_item;
            if (pItem && pItem->GetType() == aId) {
                pRet = pItem;
                break;
            }
        }
        return pRet;
    }};

// src: PC_PDB_2019 0x14028d760
bool TESRegionDataList::RemoveRDL(REGION_DATA_ID aRemove)
{
    TESRegionData* pData = GetRDL(aRemove);
    if (!pData)
        return false;
    BSSimpleList<TESRegionData*>* pNext = m_pkNext;
    if (pNext || m_item) {
        BSSimpleList<TESRegionData*>* pCur = this;
        BSSimpleList<TESRegionData*>* pPrev = this;
        while (pCur) {
            if (pCur->m_item == pData)
                break;
            pPrev = pCur;
            pCur = pCur->m_pkNext;
        }
        if (pCur) {
            if (pCur == this) {
                if (pNext) {
                    m_pkNext = pNext->m_pkNext;
                    m_item = pNext->m_item;
                    pNext->m_pkNext = 0;
                    BSSimpleList_TESRegionData_RemoveAll(pNext, 0, 0);
                    MemoryManager::GetSingleton()->Deallocate(pNext, false);
                } else {
                    m_item = 0;
                }
            } else {
                pPrev->m_pkNext = pCur->m_pkNext;
                pCur->m_pkNext = 0;
                BSSimpleList_TESRegionData_RemoveAll(pCur, 0, 0);
                MemoryManager::GetSingleton()->Deallocate(pCur, false);
            }
        }
    }
    if (bOwnsDataMemory)
        delete pData;
    return true;
}
}   // namespace ns_TESRegionDataList_RemoveRDL_REGION_DATA_ID

// @f4 0x14028d8c0
namespace ns_TESRegionDataList_Clear {
extern "C" int BSSimpleList_TESRegionData_ItemsInList(void* self);
extern "C" void BSSimpleList_TESRegionData_RemoveAll(void* self, void* a, void* b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    void* unk00;
    void* unk08;
    uint8_t unk10;
};

extern "C" void TESRegionDataList_Clear(Cls* self)
{
    if (BSSimpleList_TESRegionData_ItemsInList(self) == 0) {
        return;
    }
    for (;;) {
        void* rdi = self->unk08;
        void* rsi = self->unk00;
        if (rdi != nullptr) {
            void* rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8);
            self->unk08 = rax;
            void* rax2 = *reinterpret_cast<void**>(rdi);
            self->unk00 = rax2;
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8) = nullptr;
            BSSimpleList_TESRegionData_RemoveAll(rdi, nullptr, nullptr);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
        } else {
            self->unk00 = nullptr;
        }
        if (self->unk10 != 0 && rsi != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(rsi);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rsi, 1);
        }
        if (BSSimpleList_TESRegionData_ItemsInList(self) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESRegionDataList_Clear

// @f4 0x14028d9a0
namespace ns_TESRegionDataList_Copy {
struct TESRegionDataList;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct TESRegionDataList
{
    Object4* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Object5* vf4();
};

struct Object5
{
    virtual unsigned char vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
unsigned char TESRegionDataList_Add(void*, void*);
Object2* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* TESRegionDataList_Copy(TESRegionDataList* apThis, void* apCopyIntoList)
{
    Object3* value6;
    void* result;
    Object2* result2;
    int value3;
    TESRegionDataList* cur;
    Object5* result3;
    unsigned char result4;
    unsigned char result5;
    unsigned char result6;
    value6 = (Object3*)apCopyIntoList;
    if (apCopyIntoList == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            result = MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        result2 = (Object2*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x18, 0, 0));
        Object2* value5;
        if (result2 != 0)
        {
            value3 = apThis->m10;
            result2->m0 = 0;
            result2->m8 = 0;
            result2->m10 = value3;
            value5 = result2;
        }
        else
        {
            value5 = 0;
        }
        value6 = (Object3*)value5;
    }
    cur = (TESRegionDataList*)apThis;
    while (cur != 0)
    {
        unsigned char value12;
        if (value6->m10 != 0)
        {
            result3 = (Object5*)cur->m0->vf4();
            result4 = TESRegionDataList_Add(value6, result3);
            if (!(result4 == 0 && result3 != 0))
            {
                goto L_b3;
            }
            result5 = result3->vf0(1);
            value12 = result5;
        }
        else
        {
            result6 = TESRegionDataList_Add(value6, cur->m0);
            value12 = result6;
        }
        L_b3: ;
        cur = (TESRegionDataList*)cur->m8;
    }
    return value6;
}
}   // namespace ns_TESRegionDataList_Copy

// @f4 0x14028da80
namespace ns_TESRegionDataList_Find {
struct Node
{
    virtual void unknown000();
    virtual void unknown008();
    virtual uint32_t unknown010();
    virtual uint32_t unknown018();
    Node* next;
};

struct Entry
{
    Node* node;
    Entry* next;
};

Node* TESRegionDataList_Find(Entry* object, uint32_t count)
{
    Entry* current = object;
    while (current != nullptr)
    {
        Node* node = current->node;
        if (node != nullptr)
        {
            if (node->unknown018() == count)
                return node;
        }
        current = current->next;
    }
    return nullptr;
}
}   // namespace ns_TESRegionDataList_Find

// @f4 0x14028daf0
namespace ns_TESRegionDataList_Validate {
class Node
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual bool unk38();
};

struct Container
{
    Node* node;
};

bool TESRegionDataList_Validate(Container* container)
{
    if (container == 0)
        return true;

    bool again = true;
    do
    {
        if (container->node == 0)
            return true;
        again = container->node->unk38();
    } while (again);

    return false;
}
}   // namespace ns_TESRegionDataList_Validate

// @f4 0x14028db30
namespace ns_TESRegionDataList_Initialize {
struct Context;

// A member of the list; its third virtual function detaches it, which makes the next member the first.
class Member {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Detach(Context* context);
};

// A list that only remembers its first member.
struct MemberList {
    Member* first;
};

// Detaches members until the list is empty.
void TESRegionDataList_Initialize(MemberList* list, Context* context)
{
    if (list) {
        Member* member = list->first;
        if (member) {
            member->Detach(context);
            TESRegionDataList_Initialize(list, context);
        }
    }
}
}   // namespace ns_TESRegionDataList_Initialize

// @f4 0x14028dba0
namespace ns_BSSimpleList_TESRegionData_dtor {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_TESRegionData_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_TESRegionData_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_TESRegionData_dtor

// @f4 0x14028dc40
namespace ns_BSSimpleList_TESRegionData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_TESRegionData_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_TESRegionData_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_TESRegionData_scalar_deleting_dtor(int flags)
{
    BSSimpleList_TESRegionData_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_TESRegionData_scalar_deleting_dtor

// @f4 0x14028dca0
namespace ns_BSSimpleList_TESRegionData_AddHead {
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
void BSSimpleList_TESRegionData_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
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
}   // namespace ns_BSSimpleList_TESRegionData_AddHead

// @f4 0x14028dd80
namespace ns_BSSimpleList_TESRegionData_ItemsInList {
struct Node {
    uint64_t key;
    Node* next;
};

uint32_t BSSimpleList_TESRegionData_ItemsInList(Node* node)
{
    uint32_t count = 0;
    while (node) {
        if (node->key)
            ++count;
        node = node->next;
    }
    return count;
}
}   // namespace ns_BSSimpleList_TESRegionData_ItemsInList

// @f4 0x14028dda0
namespace ns_BSSimpleList_TESRegionData_Remove {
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

void BSSimpleList_TESRegionData_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_TESRegionData_Remove(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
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
                BSSimpleList_TESRegionData_RemoveAll(second, 0);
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
            BSSimpleList_TESRegionData_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_TESRegionData_Remove

// @f4 0x14028ded0
namespace ns_BSSimpleList_TESRegionData_RemoveAll {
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

void BSSimpleList_TESRegionData_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_TESRegionData_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace ns_BSSimpleList_TESRegionData_RemoveAll

// @f4 0x14028dfa0
namespace ns_BSSimpleList_TESRegionData_RemoveHead {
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

void BSSimpleList_TESRegionData_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_TESRegionData_RemoveHead(ItemList* list, NodeCallback callback, void* context)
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
            BSSimpleList_TESRegionData_RemoveAll(node, 0, 0);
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
}   // namespace ns_BSSimpleList_TESRegionData_RemoveHead
