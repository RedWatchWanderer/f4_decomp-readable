// Functions of shared/regions/TESRegionGrassObjectList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <string.h>
#include "shared/ListNode.h"
#include "types/TESRegionGrassObject.h"

// @f4 0x140291550  shared/regions/TESRegionGrassObjectList.cpp:23
struct SimpleListHead { SimpleListHead() : head(0), tail(0) {} void* head; void* tail; };
class TESRegionGrassObjectList : public SimpleListHead { public: TESRegionGrassObjectList(bool abOwnsTESRegionGrassObjectMemory); virtual ~TESRegionGrassObjectList(); bool bOwnsTESRegionGrassObjectMemory; uint32_t iCount; };
TESRegionGrassObjectList::TESRegionGrassObjectList(bool abOwnsTESRegionGrassObjectMemory) : bOwnsTESRegionGrassObjectMemory(abOwnsTESRegionGrassObjectMemory), iCount(0) {}

// @f4 0x140291580  shared/regions/TESRegionGrassObjectList.cpp:31
namespace ns_TESRegionGrassObjectList_dtor {
// Fallout4.exe 1.10.163 x64: TESRegionGrassObjectList::~TESRegionGrassObjectList (src: PDB 1.10.155)
// Located at 0x140291580, 38 bytes.
extern const unsigned char TESRegionGrassObjectList_vftable[];

extern void TESRegionGrassObjectList_Clear(void* this_);
extern void BSSimpleList_TESRegionGrassObject_dtor(void* this_);

void TESRegionGrassObjectList_dtor(void* this_) {
    // this->__vftable = (TESRegionGrassObjectList_vtbl *)&TESRegionGrassObjectList::`vftable';
    *(void**)this_ = (void*)TESRegionGrassObjectList_vftable;
    // TESRegionGrassObjectList::Clear(this);
    TESRegionGrassObjectList_Clear(this_);
    // BSSimpleList<TESRegionGrassObject *>::~BSSimpleList(&this->BSSimpleList<TESRegionGrassObject *>);
    // tail call: jumps directly to the base destructor
    BSSimpleList_TESRegionGrassObject_dtor((char*)this_ + 8);
}
}   // namespace ns_TESRegionGrassObjectList_dtor

// @f4 0x1402915b0  shared/regions/TESRegionGrassObjectList.cpp:43
void TESRegionGrassObjectList_AddTailSimple();

uint8_t TESRegionGrassObjectList_Add(int64_t self,int64_t apObject)
{
  int64_t *destination1;

  if (apObject != 0) {
    destination1 = (int64_t *)(self + 8);
    while( true ) {
      if (destination1 == nullptr) {
        TESRegionGrassObjectList_AddTailSimple();
        return static_cast<uint8_t>(1);
      }
      if (*destination1 == apObject) break;
      destination1 = (int64_t *)destination1[1];
    }
  }
  return static_cast<uint8_t>(0);
}

// @f4 0x1402915f0  shared/regions/TESRegionGrassObjectList.cpp:59
namespace ns_TESRegionGrassObjectList_AddTailSimple {
class TESRegionGrassObject;
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct BSSimpleList_TESRegionGrassObject_ptr {void* m_item;BSSimpleList_TESRegionGrassObject_ptr* m_pkNext;BSSimpleList_TESRegionGrassObject_ptr(void* value):m_item(value),m_pkNext(0){}};
struct TESRegionGrassObjectList {void* field0;BSSimpleList_TESRegionGrassObject_ptr head;int field18;unsigned int iCount;void TESRegionGrassObjectList_AddTailSimple(void*);};
void TESRegionGrassObjectList::TESRegionGrassObjectList_AddTailSimple(void* apObject){if(apObject){BSSimpleList_TESRegionGrassObject_ptr* tail=&head;while(tail->m_pkNext)tail=tail->m_pkNext;if(tail->m_item){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);void* storage=MemoryManager_Instance_cbuffer.Allocate(sizeof(BSSimpleList_TESRegionGrassObject_ptr),0,false);BSSimpleList_TESRegionGrassObject_ptr* node=storage?new(storage)BSSimpleList_TESRegionGrassObject_ptr(apObject):0;tail->m_pkNext=node;}else tail->m_item=apObject;}++iCount;}
}   // namespace ns_TESRegionGrassObjectList_AddTailSimple

// @f4 0x1402916c0  shared/regions/TESRegionGrassObjectList.cpp:70
namespace ns_TESRegionGrassObjectList_RemoveTOL_TESRegionGrassObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
  static MemoryManager &GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
      UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
  }
  void Deallocate(void *mem, bool alignmentRequired) throw();

protected:
  static void UpdateInitState(char *storage, unsigned *state) throw();
};

class TESForm {
public:
  virtual ~TESForm();
  char formFields[0xc];
  unsigned formID;
};

class TESRegionGrassObject {
public:
  virtual ~TESRegionGrassObject();
  virtual void GetID();
  virtual TESForm *GetObjectA() const;
  virtual TESForm *GetParentTexture() const;
};

template <> class BSSimpleList<TESRegionGrassObject *> {
public:
  TESRegionGrassObject *m_item;
  BSSimpleList<TESRegionGrassObject *> *m_pkNext;
  ~BSSimpleList() throw() { RemoveAll(0, 0); }
  static void operator delete(void *mem) {
    MemoryManager::GetSingleton().Deallocate(mem, false);
  }
  void RemoveAll(void (*apDeallocateFn)(BSSimpleList<TESRegionGrassObject *> *, void *),
                 void *apArg) throw();
  __forceinline void Remove(TESRegionGrassObject *const &item) {
    if (!m_pkNext && !m_item)
      return;
    BSSimpleList *node = this;
    BSSimpleList *prev = this;
    for (; node; node = node->m_pkNext) {
      if (node->m_item == item) {
        if (node == this) {
          if (m_pkNext) {
            BSSimpleList *next = m_pkNext;
            m_pkNext = next->m_pkNext;
            m_item = next->m_item;
            next->m_pkNext = 0;
            delete next;
          } else
            m_item = 0;
        } else {
          prev->m_pkNext = node->m_pkNext;
          node->m_pkNext = 0;
          delete node;
        }
        return;
      }
      prev = node;
    }
  }
};

class TESRegionGrassObjectList : public BSSimpleList<TESRegionGrassObject *> {
public:
  virtual ~TESRegionGrassObjectList();
  bool bOwnsTESRegionGrassObjectMemory;
  unsigned iCount;
  TESRegionGrassObject *Find(unsigned aiFind, int aiParentFind) throw();
  bool RemoveTOL(TESRegionGrassObject *apObject);
};

// src: PC_PDB_2019 0x1402916c0
bool TESRegionGrassObjectList::RemoveTOL(TESRegionGrassObject *apObject) {
  if (!apObject)
    return false;
  if (apObject->GetObjectA()) {
    TESRegionGrassObject *premove =
        Find(apObject->GetObjectA()->formID,
             apObject->GetParentTexture() ? apObject->GetParentTexture()->formID : -1);
    if (premove) {
      Remove(premove);
      --iCount;
      if (bOwnsTESRegionGrassObjectMemory)
        delete premove;
      return true;
    }
  }
  return false;
}
}   // namespace ns_TESRegionGrassObjectList_RemoveTOL_TESRegionGrassObject

// @f4 0x140291870  shared/regions/TESRegionGrassObjectList.cpp:96
namespace ns_TESRegionGrassObjectList_RemoveTOL_uint {
extern "C" void* TESRegionGrassObjectList_Find(void* param, unsigned int, int);
extern "C" void TESRegionGrassObjectList_RemoveTOL_TESRegionGrassObject(void* param, void* param2);

void TESRegionGrassObjectList_RemoveTOL_uint(void* param, unsigned int aiFind, int aiParentFind)
{
    void* result = TESRegionGrassObjectList_Find(param, aiFind, aiParentFind);
    TESRegionGrassObjectList_RemoveTOL_TESRegionGrassObject(param, result);
}
}   // namespace ns_TESRegionGrassObjectList_RemoveTOL_uint

// @f4 0x1402918a0  shared/regions/TESRegionGrassObjectList.cpp:103
namespace ns_TESRegionGrassObjectList_Clear {
// TESRegionGrassObjectList_Clear: empties a queue: pops each item in turn (the next node's item becomes the front, the node is handed
// to BSSimpleList_TESRegionGrassObject_RemoveAll and given back to the heap) and deletes the popped item when the queue owns its items; the count
// is 0 afterwards. The queue, its nodes and items are private stand-ins in own words; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;   // the main heap
extern int32_t MemoryManager_Instance_uiinitFence;         // its initialization state
void MemoryManager_UpdateInitState(MemoryManager* heap, int32_t* state);   // initializes the heap

inline void FreeMemory(void* pointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(pointer, false);
}


struct BSSimpleList_TESRegionGrassObject_ptr
{
    void BSSimpleList_TESRegionGrassObject_RemoveAll(void* first, void* second);

    TESRegionGrassObject* m_item;
    BSSimpleList_TESRegionGrassObject_ptr* m_pkNext;
};

struct TESRegionGrassObjectList
{
    void TESRegionGrassObjectList_Clear();

    // Moves the next node's item to the front and lets go of the node.
    void PopFront()
    {
        BSSimpleList_TESRegionGrassObject_ptr* node = m_pkNext;
        if (node)
        {
            m_pkNext = node->m_pkNext;
            m_item = node->m_item;
            node->m_pkNext = 0;
            node->BSSimpleList_TESRegionGrassObject_RemoveAll(0, 0);
            FreeMemory(node);
        }
        else
        {
            m_item = 0;
        }
    }

    uint8_t unknown00[0x8];
    TESRegionGrassObject* m_item;
    BSSimpleList_TESRegionGrassObject_ptr* m_pkNext;
    bool bOwnsTESRegionGrassObjectMemory;
    uint8_t unknown19[0x3];
    uint32_t iCount;
};

void TESRegionGrassObjectList::TESRegionGrassObjectList_Clear()
{
    TESRegionGrassObject* premove = m_item;
    while (premove)
    {
        PopFront();
        if (bOwnsTESRegionGrassObjectMemory)
            delete premove;
        premove = m_item;
    }
    iCount = 0;
}
}   // namespace ns_TESRegionGrassObjectList_Clear

// @f4 0x140291990  shared/regions/TESRegionGrassObjectList.cpp:132
namespace ns_TESRegionGrassObjectList_Find {
// Reference: saved FNV tesregiongrassobjectlist.cpp required/optional ID lookup. Target node/object class identities unknown; x64 layouts inferred from saved assembly.
struct Identified {void* field0;void* field8;unsigned field10;int id;};
struct TESRegionGrassObject {virtual void slot0();virtual void GetID();virtual Identified* First();virtual Identified* Second();};
struct BSSimpleList_TESRegionGrassObject_ptr {TESRegionGrassObject* m_item;BSSimpleList_TESRegionGrassObject_ptr* m_pkNext;TESRegionGrassObject*& Get(){return m_item;}BSSimpleList_TESRegionGrassObject_ptr* Next(){return m_pkNext;}};
struct TESRegionGrassObjectList {void* field0;BSSimpleList_TESRegionGrassObject_ptr head;TESRegionGrassObject* TESRegionGrassObjectList_Find(int,int);};
TESRegionGrassObject* TESRegionGrassObjectList::TESRegionGrassObjectList_Find(int aiFind,int aiParentFind){BSSimpleList_TESRegionGrassObject_ptr* pcurrent=this!=0?&head:0;TESRegionGrassObject* pobj=0;while(pcurrent!=0 && pcurrent->Get()!=0){TESRegionGrassObject* object=pcurrent->Get();if(object->First()->id==aiFind && ((aiParentFind>=0 && object->Second()!=0 && object->Second()->id==aiParentFind)||(aiParentFind<0 && object->Second()==0))){pobj=object;break;}pcurrent=pcurrent->Next();}return pobj;}
}   // namespace ns_TESRegionGrassObjectList_Find

// @f4 0x140291a40  shared/regions/TESRegionGrassObjectList.cpp:161
namespace ns_TESRegionGrassObjectList_Copy {

// src: Reasoned name for the list's node type.
typedef BSSimpleList<TESRegionGrassObject*> GrassObjectNode;

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;


// src: PC_PDB_2019 class layout and members.
class TESRegionGrassObjectList : public GrassObjectNode {
public:
    explicit TESRegionGrassObjectList(bool ownsObjectMemory)
        : GrassObjectNode([]() -> GrassObjectNode {
              GrassObjectNode head = {nullptr, nullptr};
              return head;
          }()),
          iCount(0)
    {
        bOwnsTESRegionGrassObjectMemory = ownsObjectMemory;
    }

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);

    virtual ~TESRegionGrassObjectList();
    void AddTailSimple(TESRegionGrassObject* grassObject);
    TESRegionGrassObjectList* Copy(TESRegionGrassObjectList* apCopyInto);

private:
    // src: Reasoned name for locating the node that holds an object.
    const GrassObjectNode* FindNode(TESRegionGrassObject* grassObject) const
    {
        const GrassObjectNode* node = this;
        while (node && node->m_item != grassObject) {
            node = node->m_pkNext;
        }
        return node;
    }

    bool bOwnsTESRegionGrassObjectMemory;
    unsigned int iCount;
};

// src: PC_PDB_2019 0x140291a40
TESRegionGrassObjectList* TESRegionGrassObjectList::Copy(TESRegionGrassObjectList* apCopyInto)
{
    GrassObjectNode* pcurrent = this;
    TESRegionGrassObjectList* destination =
        apCopyInto ? apCopyInto : new TESRegionGrassObjectList(bOwnsTESRegionGrassObjectMemory);

    for (; pcurrent; pcurrent = pcurrent->m_pkNext) {
        TESRegionGrassObject* const& grassObject = pcurrent->m_item;
        if (!grassObject) {
            break;
        }

        if (destination->bOwnsTESRegionGrassObjectMemory) {
            TESRegionGrassObject* pobjCopy = grassObject->Copy(nullptr);
            if (pobjCopy && !destination->FindNode(pobjCopy)) {
                destination->AddTailSimple(pobjCopy);
            } else {
                delete pobjCopy;
            }
        } else if (!destination->FindNode(grassObject)) {
            destination->AddTailSimple(grassObject);
        }
    }
    return destination;
}
}   // namespace ns_TESRegionGrassObjectList_Copy

// @f4 0x140291b70  shared/regions/TESRegionGrassObjectList.cpp:189
namespace ns_TESRegionGrassObjectList_MergeLists {
struct Sample;
struct SampleData;

struct TESRegionGrassObject
{
    virtual void Destroy(uint32_t flags);
    virtual void Reset();
    virtual SampleData* GetObjectA();
    virtual bool IsReady() const;
    virtual uint32_t GetSampleCount() const;
    virtual Sample* GetSample(uint32_t index);
};

template <class T>
struct ListNode
{
    T* value;
    ListNode* next;
};

struct SampleSources
{
    uint64_t listState;
    ListNode<TESRegionGrassObject> providers;
};

struct TESRegionGrassObjectList
{
    uint64_t listState;
    ListNode<Sample> samples;

    void TESRegionGrassObjectList_MergeLists(float lower, SampleSources* source, float upper);
};

void TESRegionGrassObjectList_AddTailSimple(TESRegionGrassObjectList* set, Sample* sample);

template <class T>
bool Contains(const ListNode<T>* node, T* value)
{
    while (node)
    {
        if (node->value == value)
            return true;
        node = node->next;
    }
    return false;
}

void TESRegionGrassObjectList::TESRegionGrassObjectList_MergeLists(float afPriority, SampleSources* apOtherList, float afOtherPriority)
{
    if (afPriority > 1.0f)
        afPriority *= 0.01f;
    if (afOtherPriority > 1.0f)
        afOtherPriority *= 0.01f;

    if (!apOtherList || !(afPriority >= 0.0f) || afPriority > 1.0f || !(afOtherPriority >= 0.0f) || afOtherPriority > 1.0f)
        return;

    ListNode<TESRegionGrassObject>* pcurrent = &apOtherList->providers;
    while (pcurrent)
    {
        TESRegionGrassObject* provider = pcurrent->value;
        if (!provider)
            break;
        if (provider->GetObjectA())
        {
            Sample* pobjCopy = pcurrent->value->GetSample(0);
            if (pobjCopy && !Contains(&samples, pobjCopy))
                TESRegionGrassObjectList_AddTailSimple(this, pobjCopy);
        }
        pcurrent = pcurrent->next;
    }
}
}   // namespace ns_TESRegionGrassObjectList_MergeLists

// @f4 0x140291c50  bscore/BSSimpleList.inl:40
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_TESRegionGrassObject_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_TESRegionGrassObject_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->m_item = 0;
}

// @f4 0x140291cf0
namespace ns_BSSimpleList_TESRegionGrassObject_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_TESRegionGrassObject_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* m_item;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_TESRegionGrassObject_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_TESRegionGrassObject_scalar_deleting_dtor(int flags)
{
    BSSimpleList_TESRegionGrassObject_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_TESRegionGrassObject_scalar_deleting_dtor

// @f4 0x140291d50
namespace ns_TESRegionGrassObjectList_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x8];
};

struct TESRegionGrassObjectList
{
	void** pVtable;
	Member8 k8;
};
extern void* TESRegionGrassObjectList_vftable[];
void TESRegionGrassObjectList_Clear(TESRegionGrassObjectList* apThis);
void BSSimpleList_TESRegionGrassObject_dtor(void* apThis);

TESRegionGrassObjectList* TESRegionGrassObjectList_scalar_deleting_dtor(TESRegionGrassObjectList* apThis, unsigned int auiFlags)
{
	apThis->pVtable = TESRegionGrassObjectList_vftable;
	TESRegionGrassObjectList_Clear(apThis);
	BSSimpleList_TESRegionGrassObject_dtor(&apThis->k8);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_TESRegionGrassObjectList_scalar_deleting_dtor

// @f4 0x140291dc0  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_TESRegionGrassObject_AddTail {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct BSSimpleList_TESRegionGrassObject_ptr {
    explicit BSSimpleList_TESRegionGrassObject_ptr(void* const& value)
    {
        void* copy = value;
        m_pkNext = NULL;
        m_item = copy;
    }

    void* m_item;               // 00
    BSSimpleList_TESRegionGrassObject_ptr* m_pkNext;  // 08

    void BSSimpleList_TESRegionGrassObject_AddTail(void* const& value, BSSimpleList_TESRegionGrassObject_ptr* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `item` in the empty head, or append a node (from `createNode` when given).
void BSSimpleList_TESRegionGrassObject_ptr::BSSimpleList_TESRegionGrassObject_AddTail(void* const& item, BSSimpleList_TESRegionGrassObject_ptr* (*apAllocateFn)(void* item, void* apArg), void* apArg)
{
    if (item == NULL)
    {
        return;
    }
    BSSimpleList_TESRegionGrassObject_ptr* pkCur = this;
    while (pkCur->m_pkNext != NULL)
    {
        pkCur = pkCur->m_pkNext;
    }
    if (pkCur->m_item != NULL)
    {
        if (apAllocateFn != NULL)
        {
            pkCur->m_pkNext = apAllocateFn(item, apArg);
            return;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(BSSimpleList_TESRegionGrassObject_ptr), 0, false);
        pkCur->m_pkNext = memory ? new (memory) BSSimpleList_TESRegionGrassObject_ptr(item) : NULL;
        return;
    }
    pkCur->m_item = item;
}
}   // namespace ns_BSSimpleList_TESRegionGrassObject_AddTail

// @f4 0x140291ef0  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_TESRegionGrassObject_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct BSSimpleList_TESRegionGrassObject_ptr
{
    void* m_item;
    BSSimpleList_TESRegionGrassObject_ptr* m_pkNext;
};

typedef void (*NodeDeleter)(BSSimpleList_TESRegionGrassObject_ptr* node, void* context);

void BSSimpleList_TESRegionGrassObject_RemoveAll(BSSimpleList_TESRegionGrassObject_ptr* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_TESRegionGrassObject_Remove(BSSimpleList_TESRegionGrassObject_ptr* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
{
    void* value = *item;
    if (!value)
        return;
    BSSimpleList_TESRegionGrassObject_ptr* second = list->m_pkNext;
    if (!second && !list->m_item)
        return;
    BSSimpleList_TESRegionGrassObject_ptr* prev = list;
    BSSimpleList_TESRegionGrassObject_ptr* pkFirst = list;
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
                BSSimpleList_TESRegionGrassObject_RemoveAll(second, 0);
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
            BSSimpleList_TESRegionGrassObject_RemoveAll(pkFirst, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkFirst, false);
        }
    }
}
}   // namespace ns_BSSimpleList_TESRegionGrassObject_Remove

// @f4 0x140292020  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_TESRegionGrassObject_RemoveAll {
struct BSSimpleList_TESRegionGrassObject_ptr   // the members used here
{
    TESRegionGrassObject* m_item;   // 0x00
    BSSimpleList_TESRegionGrassObject_ptr* m_pkNext;   // 0x08
};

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

void BSSimpleList_TESRegionGrassObject_RemoveAll(BSSimpleList_TESRegionGrassObject_ptr* self, void (*apDeallocateFn)(void*, void*), void* apArg) {
    if (self->m_pkNext != nullptr) {
        void* pkSave;
        do {
            BSSimpleList_TESRegionGrassObject_ptr* node = self->m_pkNext;
            pkSave = node->m_pkNext;
            node->m_pkNext = nullptr;
            if (apDeallocateFn != nullptr) {
                apDeallocateFn(self->m_pkNext, apArg);
            } else {
                void* p = self->m_pkNext;
                if (p != nullptr) {
                    BSSimpleList_TESRegionGrassObject_RemoveAll(reinterpret_cast<BSSimpleList_TESRegionGrassObject_ptr*>(static_cast<void**>(p)), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self->m_pkNext = reinterpret_cast<BSSimpleList_TESRegionGrassObject_ptr*>(pkSave);
        } while (pkSave != nullptr);
    }
    self->m_item = nullptr;
}
}   // namespace ns_BSSimpleList_TESRegionGrassObject_RemoveAll

// @f4 0x1402920f0  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_TESRegionGrassObject_RemoveHead {
struct BSSimpleList_TESRegionGrassObject_ptr { void* m_item; BSSimpleList_TESRegionGrassObject_ptr* m_pkNext; };
struct List { void* m_item; BSSimpleList_TESRegionGrassObject_ptr* m_pkNext; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSSimpleList_TESRegionGrassObject_RemoveAll(BSSimpleList_TESRegionGrassObject_ptr* node, int a2, int a3);
// Unlinks the head node, invoking the callback or else destroying and caching it.
void BSSimpleList_TESRegionGrassObject_RemoveHead(List* list, void (*apDeallocateFn)(BSSimpleList_TESRegionGrassObject_ptr*, void*), void* apArg)
{
    BSSimpleList_TESRegionGrassObject_ptr* pkNext = list->m_pkNext;
    if (pkNext) {
        list->m_pkNext = pkNext->m_pkNext;
        list->m_item = pkNext->m_item;
        pkNext->m_pkNext = 0;
        if (apDeallocateFn) {
            apDeallocateFn(pkNext, apArg);
            return;
        }
        BSSimpleList_TESRegionGrassObject_RemoveAll(pkNext, 0, 0);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkNext, 0);
    } else {
        list->m_item = 0;
    }
}
}   // namespace ns_BSSimpleList_TESRegionGrassObject_RemoveHead
