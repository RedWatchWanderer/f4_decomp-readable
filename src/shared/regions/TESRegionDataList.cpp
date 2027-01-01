// Functions of shared/regions/TESRegionDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "shared/ListNode.h"
#include "shared/ValueChainNode.h"
#include "types/TESRegionData.h"

// @f4 0x14028d4e0  shared/regions/TESRegionDataList.cpp:23
// Initializes an object by storing a byte then zeroing two pointers. // src: reasoned name

struct Holder {
    void* m_item;
    void* m_pkNext;
    char bOwnsDataMemory;
};

Holder* InitHolder(Holder* self, char abOwnsDataMemory)
{
    self->bOwnsDataMemory = abOwnsDataMemory;
    self->m_item = 0;
    self->m_pkNext = 0;
    return self;
}

// @f4 0x14028d500  shared/regions/TESRegionDataList.cpp:31
namespace ns_TESRegionDataList_dtor {
void TESRegionDataList_Clear(void*);
void BSSimpleList_TESRegionData_dtor(void*);

void TESRegionDataList_dtor(void* apArg1)
{
    TESRegionDataList_Clear(apArg1);
    BSSimpleList_TESRegionData_dtor(apArg1);
}
}   // namespace ns_TESRegionDataList_dtor

// @f4 0x14028d530  shared/regions/TESRegionDataList.cpp:43
namespace ns_TESRegionDataList_Add {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);

struct TESRegionData
{
    virtual void v00();
    virtual void LoadRegionData();
    virtual void Initialize();
    virtual uint32_t GetID();
};

struct BSSimpleList_TESRegionData_ptr
{
    TESRegionData* m_item;
    BSSimpleList_TESRegionData_ptr* m_pkNext;

    BSSimpleList_TESRegionData_ptr(TESRegionData* i) : m_item(i), m_pkNext(0) {}
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
};

struct TESRegionDataList
{
    TESRegionData* m_item;
    BSSimpleList_TESRegionData_ptr* m_pkNext;
    bool Add(TESRegionData* item);
};

void* TESRegionDataList_Find(TESRegionDataList* self, uint32_t key);

bool TESRegionDataList::Add(TESRegionData* apData)
{
    if (apData)
    {
        uint32_t key = apData->GetID();
        if (!TESRegionDataList_Find(this, key))
        {
            if (m_item)
            {
                BSSimpleList_TESRegionData_ptr* node = new BSSimpleList_TESRegionData_ptr(m_item);
                node->m_pkNext = m_pkNext;
                m_pkNext = node;
            }
            m_item = apData;
            return true;
        }
    }
    return false;
}
}   // namespace ns_TESRegionDataList_Add

// @f4 0x14028d5f0  shared/regions/TESRegionDataList.cpp:58
namespace ns_TESRegionDataList_RemoveRDL_TESRegionData {
struct TESRegionData
{
    virtual ~TESRegionData();
    virtual void LoadRegionData() = 0;
    virtual void Initialize() = 0;
    virtual uint32_t GetID() = 0;
};

struct BSSimpleList_TESRegionData_ptr
{
    TESRegionData* m_item;
    BSSimpleList_TESRegionData_ptr* m_pkNext;
};

struct TESRegionDataList : BSSimpleList_TESRegionData_ptr
{
    uint8_t bOwnsDataMemory;
    bool RemoveRDL(TESRegionData* object);
};

extern "C" {

TESRegionData* TESRegionDataList_Find(TESRegionDataList* list, uint32_t id);
void BSSimpleList_TESRegionData_RemoveAll(BSSimpleList_TESRegionData_ptr* node, uint32_t a, uint32_t b);
}
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_Deallocate(void*,void*,bool);
void MemoryManager_UpdateInitState(void*,int*);

bool TESRegionDataList::RemoveRDL(TESRegionData* apData)
{
    if (apData == 0)
        return false;

    TESRegionData* pdelete = apData;
    BSSimpleList_TESRegionData_ptr* it = this;
    if (this != 0)
    {
        do
        {
            if (it->m_item == apData)
                goto found;
            it = it->m_pkNext;
        } while (it != 0);
    }
    pdelete = TESRegionDataList_Find(this, apData->GetID());
found:
    if (pdelete == 0)
        return false;

    BSSimpleList_TESRegionData_ptr* firstNode = m_pkNext;
    if (firstNode != 0 || this->m_item != 0)
    {
        BSSimpleList_TESRegionData_ptr* current = this;
        BSSimpleList_TESRegionData_ptr* prev = this;
        while (current != 0)
        {
            if (current->m_item == pdelete)
            {
                if (current == this)
                {
                    if (firstNode != 0)
                    {
                        m_pkNext = firstNode->m_pkNext;
                        this->m_item = firstNode->m_item;
                        firstNode->m_pkNext = 0;
                        BSSimpleList_TESRegionData_RemoveAll(firstNode, 0, 0);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState((void*)(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate((void*)(&MemoryManager_Instance_cbuffer), firstNode, 0);
                    }
                    else
                    {
                        this->m_item = 0;
                    }
                }
                else
                {
                    prev->m_pkNext = current->m_pkNext;
                    current->m_pkNext = 0;
                    BSSimpleList_TESRegionData_RemoveAll(current, 0, 0);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState((void*)(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate((void*)(&MemoryManager_Instance_cbuffer), current, 0);
                }
                break;
            }
            prev = current;
            current = current->m_pkNext;
        }
    }

    if (bOwnsDataMemory != 0)
        delete pdelete;
    return true;
}
}   // namespace ns_TESRegionDataList_RemoveRDL_TESRegionData

// @f4 0x14028d760  shared/regions/TESRegionDataList.cpp:84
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

enum REGION_DATA_ID { REGION_DATA_NONE };

class TESRegionData {
public:
    virtual ~TESRegionData();
    virtual void LoadRegionData();
    virtual void Initialize();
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

// @f4 0x14028d8c0  shared/regions/TESRegionDataList.cpp:101
namespace ns_TESRegionDataList_Clear {
extern "C" int BSSimpleList_TESRegionData_ItemsInList(void* self);
extern "C" void BSSimpleList_TESRegionData_RemoveAll(void* self, void* a, void* b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct TESRegionDataList {
    void* m_item;
    void* m_pkNext;
    uint8_t bOwnsDataMemory;
};

extern "C" void TESRegionDataList_Clear(TESRegionDataList* self)
{
    if (BSSimpleList_TESRegionData_ItemsInList(self) == 0) {
        return;
    }
    for (;;) {
        void* rdi = self->m_pkNext;
        void* pdelete = self->m_item;
        if (rdi != nullptr) {
            void* rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8);
            self->m_pkNext = rax;
            void* rax2 = *reinterpret_cast<void**>(rdi);
            self->m_item = rax2;
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8) = nullptr;
            BSSimpleList_TESRegionData_RemoveAll(rdi, nullptr, nullptr);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
        } else {
            self->m_item = nullptr;
        }
        if (self->bOwnsDataMemory != 0 && pdelete != nullptr) {
            delete reinterpret_cast<TESRegionData*>(pdelete);
        }
        if (BSSimpleList_TESRegionData_ItemsInList(self) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESRegionDataList_Clear

// @f4 0x14028d9a0  shared/regions/TESRegionDataList.cpp:120
namespace ns_TESRegionDataList_Copy {
struct TESRegionDataList;
struct Object2;
struct Object3;
struct TESRegionData;
struct Object5;

struct TESRegionDataList
{
    TESRegionData* m_item; // +0x0
    void* m_pkNext; // +0x8
    unsigned char bOwnsDataMemory; // +0x10
    void* Copy(void* apCopyIntoList);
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

struct TESRegionData
{
    virtual void vf0();
    virtual void LoadRegionData();
    virtual void Initialize();
    virtual void GetID();
    virtual Object5* Copy();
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

void* TESRegionDataList::Copy(void* apCopyIntoList)
{
    Object3* value6;
    void* result;
    Object2* result2;
    int value3;
    TESRegionDataList* pcurrent;
    Object5* pdataCopy;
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
            value3 = bOwnsDataMemory;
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
    pcurrent = this;
    while (pcurrent != 0)
    {
        unsigned char value12;
        if (value6->m10 != 0)
        {
            pdataCopy = pcurrent->m_item->Copy();
            result4 = TESRegionDataList_Add(value6, pdataCopy);
            if (!(result4 == 0 && pdataCopy != 0))
            {
                goto L_b3;
            }
            result5 = pdataCopy->vf0(1);
            value12 = result5;
        }
        else
        {
            result6 = TESRegionDataList_Add(value6, pcurrent->m_item);
            value12 = result6;
        }
        L_b3: ;
        pcurrent = (TESRegionDataList*)pcurrent->m_pkNext;
    }
    return value6;
}
}   // namespace ns_TESRegionDataList_Copy

// @f4 0x14028da80  shared/regions/TESRegionDataList.cpp:147
namespace ns_TESRegionDataList_Find {

struct TESRegionDataList
{
    TESRegionData* m_item;
    TESRegionDataList* m_pkNext;
    TESRegionData* Find(uint32_t count);
};

TESRegionData*TESRegionDataList::Find(uint32_t aFind)
{
    TESRegionDataList* pcurrent = this;
    while (pcurrent != nullptr)
    {
        TESRegionData* pcheck = pcurrent->m_item;
        if (pcheck != nullptr)
        {
            if (pcheck->GetID() == aFind)
                return pcheck;
        }
        pcurrent = pcurrent->m_pkNext;
    }
    return nullptr;
}
}   // namespace ns_TESRegionDataList_Find

// @f4 0x14028daf0  shared/regions/TESRegionDataList.cpp:169

struct TESRegionDataList
{
    TESRegionData* m_item;
    bool Validate();
};

bool TESRegionDataList::Validate()
{
    if (this == 0)
        return true;

    bool again = true;
    do
    {
        if (m_item == 0)
            return true;
        again = m_item->Validate();
    } while (again);

    return false;
}

// @f4 0x14028db30  shared/regions/TESRegionDataList.cpp:183
struct Context;

// A member of the list; its third virtual function detaches it, which makes the next member the first.
class Member {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Initialize(Context* context);
};

// A list that only remembers its first member.
struct MemberList {
    Member* m_item;
};

// Detaches members until the list is empty.
void TESRegionDataList_Initialize(MemberList* list, Context* apRegion)
{
    if (list) {
        Member* member = list->m_item;
        if (member) {
            member->Initialize(apRegion);
            TESRegionDataList_Initialize(list, apRegion);
        }
    }
}

// @f4 0x14028dba0  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_TESRegionData_dtor {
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
    void* m_item;             // +0x00 (unused here; shape-compatible)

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

// @f4 0x14028dca0  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_TESRegionData_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_TESRegionData_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_TESRegionData_AddHead

// @f4 0x14028dd80  bscore/BSSimpleList.inl:218
namespace ns_BSSimpleList_TESRegionData_ItemsInList {
struct BSSimpleList_TESRegionData_ptr {
    uint64_t m_item;
    BSSimpleList_TESRegionData_ptr* m_pkNext;
};

uint32_t BSSimpleList_TESRegionData_ItemsInList(BSSimpleList_TESRegionData_ptr* node)
{
    uint32_t uiItems = 0;
    while (node) {
        if (node->m_item)
            ++uiItems;
        node = node->m_pkNext;
    }
    return uiItems;
}
}   // namespace ns_BSSimpleList_TESRegionData_ItemsInList

// @f4 0x14028dda0  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_TESRegionData_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct BSSimpleList_TESRegionData_ptr
{
    void* m_item;
    BSSimpleList_TESRegionData_ptr* m_pkNext;
};

typedef void (*NodeDeleter)(BSSimpleList_TESRegionData_ptr* node, void* context);

void BSSimpleList_TESRegionData_RemoveAll(BSSimpleList_TESRegionData_ptr* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_TESRegionData_Remove(BSSimpleList_TESRegionData_ptr* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
{
    void* value = *item;
    if (!value)
        return;
    BSSimpleList_TESRegionData_ptr* second = list->m_pkNext;
    if (!second && !list->m_item)
        return;
    BSSimpleList_TESRegionData_ptr* prev = list;
    BSSimpleList_TESRegionData_ptr* pkFirst = list;
    do {
        if (pkFirst->m_item == value)
            break;
        prev = pkFirst;
        pkFirst = pkFirst->m_pkNext;
    } while (pkFirst);
    if (!pkFirst)
        return;
    if (pkFirst == list) {
        if (second) {
            list->m_pkNext = second->m_pkNext;
            list->m_item = second->m_item;
            second->m_pkNext = 0;
            if (apDeallocateFn)
                apDeallocateFn(second, apArg);
            else
            {
                BSSimpleList_TESRegionData_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->m_item = 0;
        }
    } else {
        prev->m_pkNext = pkFirst->m_pkNext;
        pkFirst->m_pkNext = 0;
        if (apDeallocateFn)
            apDeallocateFn(pkFirst, apArg);
        else
        {
            BSSimpleList_TESRegionData_RemoveAll(pkFirst, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkFirst, false);
        }
    }
}
}   // namespace ns_BSSimpleList_TESRegionData_Remove

// @f4 0x14028ded0  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_TESRegionData_RemoveAll {
class TESRegionData;
struct BSSimpleList_TESRegionData_ptr { TESRegionData* m_item; BSSimpleList_TESRegionData_ptr* m_pkNext; };   // the members used here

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

void BSSimpleList_TESRegionData_RemoveAll(BSSimpleList_TESRegionData_ptr* self, void (*fn)(void*, void*), void* ctx) {
    if (self->m_pkNext != nullptr) {
        void* pkSave;
        do {
            BSSimpleList_TESRegionData_ptr* node = self->m_pkNext;
            pkSave = node->m_pkNext;
            node->m_pkNext = nullptr;
            if (fn != nullptr) {
                fn(self->m_pkNext, ctx);
            } else {
                void* p = self->m_pkNext;
                if (p != nullptr) {
                    BSSimpleList_TESRegionData_RemoveAll(reinterpret_cast<BSSimpleList_TESRegionData_ptr*>(static_cast<void**>(p)), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self->m_pkNext = reinterpret_cast<BSSimpleList_TESRegionData_ptr*>(pkSave);
        } while (pkSave != nullptr);
    }
    self->m_item = nullptr;
}
}   // namespace ns_BSSimpleList_TESRegionData_RemoveAll

// @f4 0x14028dfa0  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_TESRegionData_RemoveHead {
struct BSSimpleList_TESRegionData_ptr
{
    void* m_item;
    BSSimpleList_TESRegionData_ptr* m_pkNext;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* m_item;
    BSSimpleList_TESRegionData_ptr* m_pkNext;
};

struct NodePool;

typedef void (*NodeCallback)(BSSimpleList_TESRegionData_ptr* node, void* context);

void BSSimpleList_TESRegionData_RemoveAll(BSSimpleList_TESRegionData_ptr* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_TESRegionData_RemoveHead(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    BSSimpleList_TESRegionData_ptr* pkNext = list->m_pkNext;
    if (pkNext != NULL)
    {
        list->m_pkNext = pkNext->m_pkNext;
        list->m_item = pkNext->m_item;
        pkNext->m_pkNext = NULL;

        if (apDeallocateFn != NULL)
        {
            apDeallocateFn(pkNext, apArg);
        }
        else
        {
            BSSimpleList_TESRegionData_RemoveAll(pkNext, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkNext, 0);
        }
    }
    else
    {
        list->m_item = NULL;
    }
}
}   // namespace ns_BSSimpleList_TESRegionData_RemoveHead
