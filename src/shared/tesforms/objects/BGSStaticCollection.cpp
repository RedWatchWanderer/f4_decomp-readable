// Functions of shared/tesforms/objects/BGSStaticCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <string.h>
#include <functional>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1402fc770
namespace ns_lambda_3917b636_operator_call_BGSStaticCollection {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_BGSStaticCollection(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSStaticCollection

// @f4 0x1402fc7c0
namespace ns_lambda_4b841932_operator_call_BGSStaticCollection {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSStaticCollection(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BGSStaticCollection

// @f4 0x1402fc810
namespace ns_BGSStaticCollection_ctor {
uint64_t TESBoundObject_ctor();
uint64_t BGSModelMaterialSwap_ctor(uint64_t);

extern unsigned char BGSStaticCollection_vftable[];
extern unsigned char BGSStaticCollection_vftable_2[];

uint64_t BGSStaticCollection_ctor(uint64_t arg1)
{
    TESBoundObject_ctor();
    BGSModelMaterialSwap_ctor(arg1 + 0x68);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BGSStaticCollection_vftable);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x25;
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(BGSStaticCollection_vftable_2);
    *reinterpret_cast<uint64_t*>(arg1 + 0xa8) = 0;
    return arg1;
}
}   // namespace ns_BGSStaticCollection_ctor

// @f4 0x1402fc870
namespace ns_BGSStaticCollection_dtor {
// The static-collection vtable and its BGSModelMaterialSwap sub-vtable.  src: RTTI
extern "C" char BGSStaticCollection_vftable[];
extern "C" char BGSStaticCollection_vftable_2[];

// The engine's per-thread construction mode.  src: reasoned name
extern "C" __declspec(thread) uint32_t etMemContextS_2;

// The static collection being constructed.  src: RTTI
struct StaticCollection {
    void* vtable;       // +0x00
    char pad08[0x08];
    uint32_t flags;     // +0x10
    char pad14[0x54];
    void* vtable68;     // +0x68
};

void BGSStaticCollection_ClearDataMap(StaticCollection* self, int mode);
void TESForm_ClearData(StaticCollection* self);
void BGSModelMaterialSwap_dtor(void* materialSwap);
void TESBoundObject_dtor(StaticCollection* self);

// Saves the thread construction mode and restores it when released.  src: reasoned name
struct ModeGuard {
    uint32_t saved;

    explicit ModeGuard(uint32_t mode)
    {
        saved = etMemContextS_2;
        etMemContextS_2 = mode;
    }

    void Release()
    {
        etMemContextS_2 = saved;
    }
};

// Builds the collection's bases and resets the thread construction mode.  src: reasoned name
void BGSStaticCollection_dtor(StaticCollection* self)
{
    self->vtable = BGSStaticCollection_vftable;
    self->vtable68 = BGSStaticCollection_vftable_2;

    ModeGuard guard(0x62);

    bool alreadyBuilt = ((self->flags >> 14) & 1) != 0;
    if (!alreadyBuilt)
        BGSStaticCollection_ClearDataMap(self, 0);

    TESForm_ClearData(self);

    guard.Release();

    BGSModelMaterialSwap_dtor((char*)self + 0x68);
    TESBoundObject_dtor(self);
}
}   // namespace ns_BGSStaticCollection_dtor

// @f4 0x1402fc910
namespace ns_BGSStaticCollection_ClearData {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct Form
{
    char pad00[0x10];
    uint32_t flags;         // 0x10

    bool IsLoaded() const { return (flags >> 14) & 1; }
};

void BGSStaticCollection_ClearDataMap(Form* form, uint32_t arg) throw();
void TESForm_ClearData(Form* form) throw();

void BGSStaticCollection_ClearData(Form* form)
{
    ScopedMemoryContext scope(0x62);
    if (!form->IsLoaded())
        BGSStaticCollection_ClearDataMap(form, 0);
    TESForm_ClearData(form);
}
}   // namespace ns_BGSStaticCollection_ClearData

// @f4 0x1402fd430
namespace ns_BGSStaticCollection_ClearDataMap {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AnimGraph;
void BSTScatterTableBase_KillTable_BGSStaticCollection_2(AnimGraph* graph, void* result, bool flag);
void BSTScatterTableBase_dtor_BGSStaticCollection(AnimGraph* graph);

struct AnimHolder {
    uint64_t unk00;
    uint8_t graph[8];
};

struct AnimOwner {
    void BGSStaticCollection_ClearDataMap();

    uint8_t unk00[0xa8];
    AnimHolder* holder;
};

// Shuts down and frees the animation holder.
void AnimOwner::BGSStaticCollection_ClearDataMap() {
    if (holder) {
        uint8_t result[8];
        BSTScatterTableBase_KillTable_BGSStaticCollection_2(reinterpret_cast<AnimGraph*>(holder->graph), result, true);
        AnimHolder* old = holder;
        if (old) {
            BSTScatterTableBase_dtor_BGSStaticCollection(reinterpret_cast<AnimGraph*>(old->graph));
            GetMemoryManager()->Deallocate(old, false);
        }
        holder = 0;
    }
}
}   // namespace ns_BGSStaticCollection_ClearDataMap

// @f4 0x1402fd7c0
namespace ns_BGSStaticCollection_RemoveObjectFromDataMap {
class MemoryManager;
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class TESBoundObject;
class BGSStaticCollection {
public:
  struct REF_COL_DATA {
    float location[3], angle[3];
    float scale;
  };
  typedef BSSimpleList<REF_COL_DATA> RefList;
  struct DataMap;
  char boundObjectState[0x68];
  char modelMaterialSwapState[0x40];
  DataMap *pDataMap;
  void RemoveObjectFromDataMap(TESBoundObject *apObject);
};
typedef BGSStaticCollection::RefList RefList;
extern void BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(RefList *self) throw();

static __forceinline void DeleteList(RefList *p) throw() {
  BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(p);
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), p, false);
}

struct BGSStaticCollection::DataMap {
  struct Entry {
    TESBoundObject *key;
    RefList *value;
    Entry *next;
  };
  void *mapState;
  unsigned int traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned int Hash(TESBoundObject *const &key) {
    unsigned int hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, (unsigned __int64)key, 0);
    return hash;
  }
  __forceinline bool find(TESBoundObject *const &key, Entry *&found) const {
    unsigned int hash = Hash(key);
    found = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found != 0;
  }
  __forceinline bool GetAt(TESBoundObject *const &key, RefList *&value) const {
    Entry *entry;
    bool found = find(key, entry);
    if (found)
      value = entry->value;
    return found;
  }
  __forceinline bool RemoveAt(TESBoundObject *const &key) {
    unsigned int hash = Hash(key);
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry->next) {
        Entry *prev = 0;
        do {
          if (entry->key == key) {
            Entry *next = entry->next;
            if (next == sentinel) {
              if (prev)
                prev->next = sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++freeCount;
            return true;
          }
          prev = entry;
          entry = entry->next;
        } while (entry != sentinel);
      }
    }
    return false;
  }
};

// src: PC_PDB_2019 0x1402fd7c0
void BGSStaticCollection::RemoveObjectFromDataMap(TESBoundObject *apObject) {
  if (apObject) {
    RefList *plist;
    if (pDataMap->GetAt(apObject, plist) && plist) {
      DeleteList(plist);
      pDataMap->RemoveAt(apObject);
    }
  }
}
}   // namespace ns_BGSStaticCollection_RemoveObjectFromDataMap

// @f4 0x1402fd960
namespace ns_BGSStaticCollection_ForEach {
struct EntryKey;
struct ObjectEntry;
struct EntryTable
{
    uint32_t liveCount;
    uint32_t capacity;
    void* allocator;
    void* freeEntry;
    void* endOfChain;
    ObjectEntry* entries;
};

struct EntryRegistry
{
    uint64_t generation;
    EntryTable entries;
};

struct EntryOwner
{
    EntryRegistry* Registry() const
    {
        const size_t registryOffset = 0xa8;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<EntryRegistry* const*>(storage + registryOffset);
    }
};

typedef std::function<void(EntryKey*, ObjectEntry*)> EntryVisitor;
void BSTScatterTableBase_ForEachImpl_lambda_49257cc9(EntryTable* entries, EntryVisitor** visitor);

// Visits the registered entries and destroys the consumed callback.
void BGSStaticCollection_ForEach(const EntryOwner* owner, EntryVisitor* visitor)
{
    if (EntryRegistry* registry = owner->Registry())
    {
        EntryVisitor* callback = visitor;
        BSTScatterTableBase_ForEachImpl_lambda_49257cc9(&registry->entries, &callback);
    }
    visitor->~EntryVisitor();
}
}   // namespace ns_BGSStaticCollection_ForEach

// @f4 0x1402fdee0
namespace ns_BGSStaticCollection_GenerateNIFID {
typedef __int64 (*Callback)(__int64);
extern unsigned char string_148[];
void BSsprintf_char_u_int64_char(__int64, int, __int64, __int64);
__int64 BSResource_ID_ctor_char(__int64, __int64);
void BSModelDB_NameContext_ctor(__int64, __int64);
void BSModelDB_NameContext_dtor(__int64);

void BGSStaticCollection_GenerateNIFID(__int64 obj, __int64 obj2, unsigned char flag)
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
        __int64 item35;
        __int64 item36;
    } locals;
    __int64 ptr2;
    __int64 value2;
    __int64 ptr = *(__int64*)((char*)obj + 0x68);
    __int64 value = obj + 104;
    if (flag != 0) {
        BSModelDB_NameContext_ctor((__int64)&locals.third, ((Callback)*(__int64*)((char*)ptr + 0x38))(value));
        ptr2 = BSResource_ID_ctor_char((__int64)&locals, (__int64)locals.item36);
        *(int*)((char*)obj2 + 8) = (unsigned int)*(int*)((char*)ptr2 + 8);
        value2 = ((__int64)(unsigned int)*(int*)((char*)ptr2 + 4) << 32) | (unsigned int)*(int*)ptr2;
        *(int*)obj2 = (unsigned int)value2;
        *(int*)((char*)obj2 + 4) = (unsigned int)(__int64)((unsigned __int64)value2 >> 32);
        BSModelDB_NameContext_dtor((__int64)&locals.third);
        return;
    }
    BSsprintf_char_u_int64_char((__int64)&locals.third, 260, (__int64)string_148, ((Callback)*(__int64*)((char*)ptr + 0x38))(value));
    __int64 ptr3 = BSResource_ID_ctor_char((__int64)&locals, (__int64)&locals.third);
    *(int*)((char*)obj2 + 8) = (unsigned int)*(int*)((char*)ptr3 + 8);
    __int64 value3 = ((__int64)(unsigned int)*(int*)((char*)ptr3 + 4) << 32) | (unsigned int)*(int*)ptr3;
    *(int*)obj2 = (unsigned int)value3;
    *(int*)((char*)obj2 + 4) = (unsigned int)(__int64)((unsigned __int64)value3 >> 32);
}
}   // namespace ns_BGSStaticCollection_GenerateNIFID

// @f4 0x1402fe850
namespace ns_BGSStaticCollection_BuildCreatedNIFName {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int32_t fileType) throw();
};

class BGSStaticCollection : public TESForm
{
public:
    void BuildCreatedNIFName(char* apFilename, unsigned int aiMaxSize);

    uint8_t pad08[0x14];
    uint32_t formId;
};

extern "C" bool TESFile_GetSmallFile(TESFile* file) throw();
extern "C" int BSsprintf_char_u_int64_char(char* dst, size_t maxSize, const char* format, ...);

extern char string_54[];
extern char string_147[];

// src: PC_PDB_2019 0x1402fe850
void BGSStaticCollection::BuildCreatedNIFName(char* apFilename, unsigned int aiMaxSize)
{
    TESFile* file = GetFile(0);
    const char* fileName;
    unsigned int mask;
    if (file) {
        fileName = (const char*)file + 0x70;
        if (TESFile_GetSmallFile(file)) {
            mask = 0xfff;
            goto format;
        }
    }
    else {
        fileName = &string_54[0];
    }
    mask = 0xffffff;
format:
    BSsprintf_char_u_int64_char(apFilename, aiMaxSize, &string_147[0], fileName, formId & mask);
}
}   // namespace ns_BGSStaticCollection_BuildCreatedNIFName

// @f4 0x1402fe8f0
namespace ns_lambda_ecc785d9_operator_call {
// Files one loaded static-collection entry list under its resolved base object;
// lists whose base object no longer exists are destroyed and freed.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uintptr_t>(kKey), 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    template <class> friend class BSTScatterTableKernel;

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Out-of-line template body so same-TU IPA matches the game's BSTHashMap.h header.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex) const;
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class TESBoundObject : public TESForm
{
};

class BGSStaticCollection : public TESBoundObject
{
public:
    struct REF_COL_DATA
    {
        char cPad00[0x1c];
    };

    char cPad008[0xa0];
    BSTHashMap<TESBoundObject*, BSSimpleList<REF_COL_DATA>*>* pDataMap;    // 0xa8
};

class RefColDataList : public BSSimpleList<BGSStaticCollection::REF_COL_DATA>
{
public:
    void BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor();   // ~BSSimpleList<BGSStaticCollection::REF_COL_DATA>
};

// src: reasoned (BGSStaticCollection::InitItem ForEach functor for loaded REF_COL_DATA lists)
struct LoadRefColDataFunctor
{
    BSContainer::ForEachResult operator()(TESBoundObject* apObjectKey, BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apList);

    BGSStaticCollection* pCollection;
};

BSContainer::ForEachResult LoadRefColDataFunctor::operator()(TESBoundObject* apObjectKey, BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apList)
{
    unsigned int uiFormID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(apObjectKey));
    TESForm::AddCompileIndex(uiFormID, pCollection->GetFile(-1));
    TESBoundObject* pObject = dynamic_cast<TESBoundObject*>(TESForm::GetFormByNumericID(uiFormID));
    if (pObject)
    {
        pCollection->pDataMap->SetAt(pObject, apList);
    }
    else if (apList)
    {
        static_cast<RefColDataList*>(apList)->BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor();
        MemoryManager::Instance().Deallocate(apList, false);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_ecc785d9_operator_call

// @f4 0x1402fea50
namespace ns_lambda_fc72efbd_operator_call {
// A reference-counted object: the count at +0x08, the release slot at +0x08.
// src: reasoned name
class RefObject {
public:
    virtual void slot0();      // +0x00
    virtual void DeleteThis(); // +0x08
    long m_iRefCount;          // +0x08
};

// A raw pointer slot.  src: reasoned name
struct NiPointer {
    RefObject* m_pObject;   // +0x00
};

// The lookup source: the table at +0x00 and two bytes at +0x08/+0x09.
// src: reasoned name
struct LookupSource {
    void* m_pTable0;    // +0x00
    uint8_t m_uc8;      // +0x08
    uint8_t m_uc9;      // +0x09
};

// Looks the object up.  src: traced callee
extern "C" RefObject* BGSStaticCollection_Build3D(void* pTable, uint8_t uc9, uint8_t uc8);

// Stores the looked-up object into the slot, keeping the reference counts.
// src: reasoned name
void lambda_fc72efbd_operator_call(LookupSource* self, NiPointer* pOut)
{
    RefObject* pNew = BGSStaticCollection_Build3D(self->m_pTable0, self->m_uc9, self->m_uc8);

    RefObject* pOld = pOut->m_pObject;
    if (pOld != pNew)
    {
        if (pNew != NULL)
            _InterlockedIncrement(&pNew->m_iRefCount);
        pOut->m_pObject = pNew;

        if (pOld != NULL &&
            _InterlockedDecrement(&pOld->m_iRefCount) == 0)
            pOld->DeleteThis();
    }
}
}   // namespace ns_lambda_fc72efbd_operator_call

// @f4 0x1402fead0
namespace ns_lambda_6d69de54_operator_call {
struct ModelCache;
struct ModelCacheOwner;

class TESBoundObject
{
public:
    virtual ~TESBoundObject();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint64_t reserved20[9];
};

class TESModel
{
public:
    virtual ~TESModel();

    const char* modelPath;
};

// Bound object of form type 0x24, which keeps its model right after the bound-object data.
class ModelledObject : public TESBoundObject
{
public:
    TESModel model;
};

ModelCache** BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_operator_arrow(ModelCacheOwner* owner);
void TESModelDB_TESQueuedHandles_AddRequest_TESModel_BSModelDB_DBTraits_ArgsType(ModelCache* cache, TESModel* model, void* request);

// Visitor that queues the model of every visited object.
struct ModelVisitor
{
    ModelCacheOwner* owner;
    void* request;

    uint32_t lambda_6d69de54_operator_call(TESBoundObject* object);
};

// Returns 1 so that the visit continues.
uint32_t ModelVisitor::lambda_6d69de54_operator_call(TESBoundObject* object)
{
    TESModel* model;
    if (object->formType == 0x24)
    {
        model = &static_cast<ModelledObject*>(object)->model;
    }
    else
    {
        model = dynamic_cast<TESModel*>(object);
    }
    if (model)
    {
        TESModelDB_TESQueuedHandles_AddRequest_TESModel_BSModelDB_DBTraits_ArgsType(*BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_operator_arrow(owner), model, request);
    }
    return 1;
}
}   // namespace ns_lambda_6d69de54_operator_call

// @f4 0x1402ffcc0
namespace ns_lambda_cbeb122f_operator_call {
// src: PC_PDB_2019 0x1402ffcc0 (declaration types; members are read and written at byte offsets)

extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);
void bhkNPCollisionObject_GetCollisionFilterInfo(uint64_t, uint8_t*);

uint32_t lambda_cbeb122f_operator_call(uint64_t a0, uint64_t a1)
{
    uint64_t l18[2];
    uint32_t h10;
    uint64_t t0;
    uint32_t t1;
    uint32_t r2;
    if ((a1 != (uint64_t)0)) {
        bhkNPCollisionObject_GetCollisionFilterInfo(a1, (uint8_t*)&h10);
        if (((h10 & 0x7f) == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0)))) {
            t0 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x8);
            t1 = *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x8);
            *(uint64_t*)((uint8_t*)l18) = (uint64_t)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            *(uint64_t*)((uint8_t*)l18 + 0x8) = t0;
            r2 = BSTArrayBase_AddUninitialized((uint8_t*)(t0 + (uint64_t)0x10), ((uint8_t*)l18), t1, 8);
            if ((r2 != 0xffffffffu)) {
                if (((*(uint64_t*)((uint8_t*)(uint8_t*)t0) + ((uint64_t)r2 * (uint64_t)8)) != (uint64_t)0)) {
                    *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t0) + ((uint64_t)r2 * (uint64_t)8))) = a1;
                    return 1;
                } else {
                    return 1;
                }
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}
}   // namespace ns_lambda_cbeb122f_operator_call

// @f4 0x140300120
namespace ns_lambda_49257cc9_operator_call {
struct VisitContext;

struct ListNode
{
    void* value;
    ListNode* previous;
    uint32_t flags;
    void* owner;
    ListNode* next;
};

struct ListVisitor
{
    const std::function<void(VisitContext*, ListNode&) >* callback;
};

uint32_t lambda_49257cc9_operator_call(const ListVisitor* visitor, VisitContext* context, ListNode* node)
{
    while (node)
    {
        (*visitor->callback)(context, *node);
        node = node->next;
    }
    return 1;
}
}   // namespace ns_lambda_49257cc9_operator_call

// @f4 0x1403001a0
namespace ns_lambda_8d373547_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_8d373547_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_8d373547_operator_call

// @f4 0x140300220
namespace ns_lambda_49af9ff8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_49af9ff8_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_49af9ff8_operator_call

// @f4 0x1403002e0
namespace ns_lambda_719add22_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_719add22_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_719add22_operator_call

// @f4 0x140300330
namespace ns_lambda_719add22_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_719add22_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_719add22_helper_func_cdecl

// @f4 0x1403003b0
namespace ns_lambda_339158d6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_339158d6_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_339158d6_operator_call

// @f4 0x1403003d0
namespace ns_lambda_339158d6_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_339158d6_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_339158d6_helper_func_cdecl

// @f4 0x140300400
namespace ns_lambda_9ad1a97a_operator_call {
class MemoryManager;
class BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor_void(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* lambda_9ad1a97a_operator_call()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor_void(storage);
    }
    return nullptr;
}
}   // namespace ns_lambda_9ad1a97a_operator_call

// @f4 0x140300460
namespace ns_lambda_9ad1a97a_helper_func_cdecl {
class MemoryManager;
class BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor_void(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* lambda_9ad1a97a_helper_func_cdecl()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor_void(storage);
    }
    return nullptr;
}
}   // namespace ns_lambda_9ad1a97a_helper_func_cdecl

// @f4 0x1403004d0
namespace ns_BSResource_REntryCache_Acquire_BSResource_ID_lambda_55e06a7d {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor_BSResource_ID(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor_BSResource_ID(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
class NiNode;
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
};
namespace BSModelDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiNode>,
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  void operator()(E &entry) const {
    SDirectory2::Retrieve(*cursor, entry.pStream);
  }
};
extern ResourceEntry BSResource_REntryCache_deadbeef_6;
ResourceEntry **BSResource_REntryCache_Search_BGSGrassManager(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_BGSGrassManager(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_BGSGrassManager(Cache *);

// src: PC_PDB_2019 0x1403004d0
template <>
template <>
ResourceEntry *Cache::Acquire<CursorInitializer<ResourceEntry>>(
    const ID &arID, const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_BGSGrassManager(this, arID, &BSResource_REntryCache_deadbeef_6);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_6;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_BGSGrassManager(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_BGSGrassManager(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &BSResource_REntryCache_deadbeef_6)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_BSResource_ID_lambda_55e06a7d

// @f4 0x140300890
namespace ns_BSCRC32_CRC_TESBoundObject_TESBoundObject_u_int_BGSStaticCollection {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESBoundObject_TESBoundObject_u_int_BGSStaticCollection: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESBoundObject_TESBoundObject_u_int_BGSStaticCollection(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_TESBoundObject_TESBoundObject_u_int_BGSStaticCollection

// @f4 0x1403008b0
namespace ns_BSCRC32_CRC_TESBoundObject_TESBoundObject_u_int_BSIntToType_8_BGSStaticCollection {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_TESBoundObject_TESBoundObject_u_int_BSIntToType_8_BGSStaticCollection(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&handle, *key, flags);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_TESBoundObject_TESBoundObject_u_int_BSIntToType_8_BGSStaticCollection

// @f4 0x140300910
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSStaticCollection {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSStaticCollection

// @f4 0x140300aa0
namespace ns_BSTArray_ForEach_lambda_2e21cd35 {
struct Item;
struct Context;

uint32_t lambda_2e21cd35_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_2e21cd35(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_2e21cd35_operator_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_2e21cd35

// @f4 0x140300ba0
namespace ns_BSTObjectArena_ForEach_lambda_cbeb122f {
class ScrapHeap;

// The collision layer and group bits of a collision object.  src: PC_PDB_2019 (CFilter layout)
class CFilter {
public:
    CFilter() : uiFilter(0) {}

    uint32_t GetLayer() const { return uiFilter & 0x7f; }

    uint32_t uiFilter;
};

// A collision object of the physics system.  src: f4decomp_symbols.json (bhkNPCollisionObject::GetCollisionFilterInfo)
class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};

// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<bhkNPCollisionObject*> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(bhkNPCollisionObject* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(bhkNPCollisionObject*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<bhkNPCollisionObject**>(data) + index) bhkNPCollisionObject*(item);
        }
    }
};

// The lambda visited on every object: collects the objects on one collision layer.
struct Unknown_Lambda {
    BSContainer::ForEachResult operator()(bhkNPCollisionObject* const& apObject) const
    {
        bhkNPCollisionObject* pObject = apObject;
        if (pObject) {
            CFilter filter = pObject->GetCollisionFilterInfo();
            if (filter.GetLayer() == *layer) {
                objects->Add(pObject);
            }
        }
        return BSContainer::kContinue;
    }

    const uint32_t* layer;
    Unknown_Array* objects;
};

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase
class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32>: objects kept in pages of 32.
// src: PC_PDB_2019 0x140300ba0
class Unknown_Arena : public BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 (BSTObjectArena<...>::Page)
    struct Page {
        bhkNPCollisionObject* cBuffer[32];
        Page* pNext;
    };

    // Visits every object from the head on; stops when the functor does not continue.
    BSContainer::ForEachResult BSTObjectArena_ForEach_lambda_cbeb122f(const Unknown_Lambda& aFunctor) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    bhkNPCollisionObject** pCurrAddPos;
    bhkNPCollisionObject** pCurrHeadPos;
    uint32_t Size;
};

BSContainer::ForEachResult Unknown_Arena::BSTObjectArena_ForEach_lambda_cbeb122f(const Unknown_Lambda& aFunctor) const
{
    Page* pPage = pHead;
    uint32_t count = Size;
    bhkNPCollisionObject** pPos = pCurrHeadPos;
    bhkNPCollisionObject** pEnd = pPage->cBuffer + 32;
    while (count) {
        --count;
        aFunctor(*pPos);
        ++pPos;
        if (pPos >= pEnd) {
            pPage = pPage->pNext;
            if (pPage) {
                pPos = pPage->cBuffer;
                pEnd = pPage->cBuffer + 32;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_cbeb122f

// @f4 0x140300ca0
namespace ns_BSTObjectArena_ForEach_lambda_e6d70c67 {
// Pushes one value through the consumer.  src: reasoned name
extern "C" int lambda_e6d70c67_operator_call(void* aDestination, unsigned int aValue);

// One 0x80-byte bucket of values, followed by the next bucket.
// src: reasoned name
struct ValueBucket
{
    unsigned int m_uiValues[0x20];  // +0x00
    ValueBucket* m_pNext;           // +0x80
};

// The cursor the values are read from.
// src: reasoned name
struct ValueCursor
{
    char pad0[0x08];
    ValueBucket* m_pNode;          // +0x08
    char pad10[0x30 - 0x10];
    unsigned int* m_pCurrent;      // +0x30
    unsigned int m_uiCount;        // +0x38
};

// Feeds the pending values to the consumer, stopping on the first failure.
// src: reasoned name
int BSTObjectArena_ForEach_lambda_e6d70c67(ValueCursor* self, void* aDestination)
{
    ValueBucket* node = self->m_pNode;
    unsigned int count = self->m_uiCount;
    unsigned int* current = self->m_pCurrent;
    unsigned int* end = node->m_uiValues + 0x20;

    int result = 1;
    while (count != 0)
    {
        --count;
        if (result != 1)
            break;

        result = lambda_e6d70c67_operator_call(aDestination, *current);
        ++current;

        if (current >= end)
        {
            node = node->m_pNext;
            if (node)
            {
                current = node->m_uiValues;
                end = node->m_uiValues + 0x20;
            }
        }
    }
    return result;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_e6d70c67

// @f4 0x140300d50
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_49257cc9 {
// src: PC_PDB_2019 0x140300d50
// Walks every occupied entry of the static-collection reference table and hands each
// (base object, reference data) pair to a std::function-style callback.

struct TESBoundObject;

struct REF_COL_DATA
{
    uint8_t placement[0x20];
};

struct RefColNode
{
    REF_COL_DATA item;
    RefColNode* next;
};

// Callable implementation object held by the callback (VC++ 2012 std::function layout).
struct CallbackImpl
{
    virtual void Copy() = 0;
    virtual void Move() = 0;
    virtual void Call(TESBoundObject*& object, REF_COL_DATA& data) = 0;
};

struct RefCallback
{
    uint8_t space[0x18];
    CallbackImpl* impl;

    void operator()(TESBoundObject* object, REF_COL_DATA& data) const
    {
        if (!impl)
            std::_Xbad_function_call();
        impl->Call(object, data);
    }
};

struct ForEachRefFunctor
{
    const RefCallback& callback;

    void operator()(TESBoundObject* object, RefColNode* list) const
    {
        for (RefColNode* node = list; node; node = node->next)
            callback(object, node->item);
    }
};

struct RefTableEntry
{
    TESBoundObject* key;
    RefColNode* value;
    RefTableEntry* next;
};

struct RefCollectionTable
{
    uint32_t pad0;
    uint32_t capacity;
    uint32_t free;
    uint32_t pad0c;
    RefTableEntry* sentinel;
    uint64_t pad18;
    RefTableEntry* entries;

    struct Iterator
    {
        RefTableEntry* current;
        RefTableEntry* end;
        Iterator() : current(0), end(0) {}
        void Start(RefTableEntry* a, RefTableEntry* b)
        {
            current = a;
            end = b;
            bool found = false;
            while (!found && current < end)
            {
                if (current->next)
                    found = true;
                else
                    ++current;
            }
        }
        void Advance()
        {
            do
                ++current;
            while (current < end && !current->next);
        }
    };

    void BSTScatterTableBase_ForEachImpl_lambda_49257cc9(const ForEachRefFunctor& functor) const;
};

void RefCollectionTable::BSTScatterTableBase_ForEachImpl_lambda_49257cc9(const ForEachRefFunctor& functor) const
{
    Iterator it;
    if (entries)
        it.Start(entries, entries + capacity);
    RefTableEntry* stop = 0;
    if (entries)
        stop = entries + capacity;
    for (; it.current != stop; it.Advance())
        functor(it.current->key, it.current->value);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_49257cc9

// @f4 0x140300e30
#pragma push_macro("ArgsType_140300e30")
#pragma push_macro("BSModelDB_140300e30")
#pragma push_macro("DBTraits_140300e30")
#pragma push_macro("TESBoundObject_140300e30")
#pragma push_macro("TESForm_140300e30")
#pragma push_macro("TESModelDB_140300e30")
#pragma push_macro("TESModel_140300e30")
#pragma push_macro("TESObjectSTAT_140300e30")
#pragma push_macro("TESQueuedHandles_140300e30")
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6d69de54 {
// addr: 0x140300e30
// src: public symbol PC_PDB_2019 0x140300e30

#define TESForm_140300e30 TESForm
#define TESBoundObject_140300e30 TESBoundObject
#define TESModel_140300e30 TESModel
#define TESObjectSTAT_140300e30 TESObjectSTAT
#define DBTraits_140300e30 DBTraits
#define ArgsType_140300e30 ArgsType
#define TESQueuedHandles_140300e30 TESQueuedHandles
#define BSModelDB_140300e30 BSModelDB
#define TESModelDB_140300e30 TESModelDB

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm_140300e30
{
public:
    virtual ~TESForm_140300e30();
    unsigned char auc08[0x1a - 0x08];
    unsigned char formType;
    unsigned char auc1b[0x20 - 0x1b];
};

// src: PC_PDB_2019 (TESBoundObject, reduced)
class TESBoundObject_140300e30 : public TESForm_140300e30
{
public:
    unsigned char auc20[0x68 - 0x20];
};

// src: PC_PDB_2019 (TESModel, reduced)
class TESModel_140300e30
{
public:
    virtual ~TESModel_140300e30();
};

// src: PC_PDB_2019 (TESObjectSTAT, reduced)
class TESObjectSTAT_140300e30 : public TESBoundObject_140300e30, public TESModel_140300e30
{
};

namespace BSModelDB_140300e30
{
// src: PC_PDB_2019 (BSModelDB::DBTraits)
struct DBTraits_140300e30
{
    struct ArgsType_140300e30;
};
}

namespace TESModelDB_140300e30
{
// src: PC_PDB_2019 (TESModelDB::TESQueuedHandles)
class TESQueuedHandles_140300e30
{
public:
    void AddRequest(TESModel_140300e30* apModel, const BSModelDB_140300e30::DBTraits_140300e30::ArgsType_140300e30& arArgs);
};
}

struct HandlesSource;
struct HandlesOwner
{
    TESModelDB_140300e30::TESQueuedHandles_140300e30* pHandles;
};
extern HandlesOwner& BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_operator_arrow(HandlesSource* apSource);

// src: PC_PDB_2019 (BSTScatterTableEntry)
struct Entry
{
    TESBoundObject_140300e30* pKey;   // 0x00
    void* pValue;                     // 0x08
    Entry* pNext;           // 0x10
};

// src: PC_PDB_2019 (BSTScatterTableBase)
struct Table
{
    unsigned int pad00;               // 0x00
    unsigned int uiSize;              // 0x04
    unsigned char pad08[0x18];        // 0x08
    Entry* pTable;          // 0x20
};

struct Functor
{
    HandlesSource* pSource;
    const BSModelDB_140300e30::DBTraits_140300e30::ArgsType_140300e30* pArgs;
};

static inline bool IsSlotUnused(const Entry* apEntry, const Entry* apEnd) // src: public symbol PC_PDB_2019 0x140300e30
{
    return apEntry < apEnd && !apEntry->pNext;
}

void BSTScatterTableBase_ForEachImpl_lambda_6d69de54(const Table* apTable, const Functor& arFunctor)
{
    const Entry* pEntry = 0;
    const Entry* pEnd = 0;
    if (apTable->pTable)
    {
        pEntry = apTable->pTable;
        pEnd = pEntry + apTable->uiSize;
        while (IsSlotUnused(pEntry, pEnd))
            ++pEntry;
    }
    const Entry* pLast;
    if (apTable->pTable)
        pLast = apTable->pTable + apTable->uiSize;
    else
        pLast = 0;
    while (pEntry != pLast)
    {
        TESBoundObject_140300e30* pObject = pEntry->pKey;
        TESModel_140300e30* pModel;
        if (pObject->formType == 0x24)
            pModel = static_cast<TESObjectSTAT_140300e30*>(pObject);
        else
            pModel = dynamic_cast<TESModel_140300e30*>(pObject);
        if (pModel)
            BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_operator_arrow(arFunctor.pSource).pHandles->AddRequest(pModel, *arFunctor.pArgs);
        do
        {
            ++pEntry;
        } while (IsSlotUnused(pEntry, pEnd));
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6d69de54
#pragma pop_macro("ArgsType_140300e30")
#pragma pop_macro("BSModelDB_140300e30")
#pragma pop_macro("DBTraits_140300e30")
#pragma pop_macro("TESBoundObject_140300e30")
#pragma pop_macro("TESForm_140300e30")
#pragma pop_macro("TESModelDB_140300e30")
#pragma pop_macro("TESModel_140300e30")
#pragma pop_macro("TESObjectSTAT_140300e30")
#pragma pop_macro("TESQueuedHandles_140300e30")

// @f4 0x140300f10
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ecc785d9 {
extern "C" uint32_t lambda_ecc785d9_operator_call(void* visitor, uint64_t key, uint64_t val);

struct _140300f10_Entry {
    uint64_t key;
    uint64_t val;
    _140300f10_Entry* next;
};

struct _140300f10_Iter {
    _140300f10_Entry* cur;
    _140300f10_Entry* end;

    _140300f10_Iter(_140300f10_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _140300f10_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140300f10_Entry* entries;

    _140300f10_Iter Begin() const {
        return _140300f10_Iter(entries, cap);
    }

    _140300f10_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void _140300f10_TraverseEntries(_140300f10_Table* table, void* visitor) {
    _140300f10_Iter it = table->Begin();
    _140300f10_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_ecc785d9_operator_call(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ecc785d9

// @f4 0x140300fb0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f59c794c {
extern "C" uint32_t lambda_f59c794c_operator_call(void* visitor, uint64_t key, uint64_t val);

struct _140300fb0_Entry {
    uint64_t key;
    uint64_t val;
    _140300fb0_Entry* next;
};

struct _140300fb0_Iter {
    _140300fb0_Entry* cur;
    _140300fb0_Entry* end;

    _140300fb0_Iter(_140300fb0_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _140300fb0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140300fb0_Entry* entries;

    _140300fb0_Iter Begin() const {
        return _140300fb0_Iter(entries, cap);
    }

    _140300fb0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void _140300fb0_TraverseEntries(_140300fb0_Table* table, void* visitor) {
    _140300fb0_Iter it = table->Begin();
    _140300fb0_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_f59c794c_operator_call(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f59c794c

// @f4 0x140301050
namespace ns_BSTScatterTableKernel_GetAt_BGSStaticCollection {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BGSStaticCollection(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BGSStaticCollection(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSStaticCollection

// @f4 0x1403010d0
namespace ns_NiExtraDataContainer_GetOrCreate_lambda_9ad1a97a {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAlloc(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Read/write lock taken for writing here.
struct BSReadWriteLock
{
    uint32_t threadID;
    long lockCount;
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock) throw();

// Holds the write lock for the lifetime of the scope.
struct ScopedWriteLock
{
    BSReadWriteLock* lock;

    explicit ScopedWriteLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForWrite(lock); }
    ~ScopedWriteLock()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
};

struct CachedEntry;
struct EntryKey;

CachedEntry* BSXFlags_ctor_void(void* memory) throw();

// Sorted cache of entries guarded by a lock.
struct EntryCache
{
    CachedEntry** entries;  // 0x00
    uint64_t pad08[2];
    BSReadWriteLock lock;   // 0x18

    CachedEntry* NiExtraDataContainer_GetOrCreate_lambda_9ad1a97a(const EntryKey* key);
};

int NiExtraDataContainer_FindIndex(EntryCache* cache, const EntryKey* key) throw();
void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(EntryCache* cache, CachedEntry* entry) throw();
void NiExtraDataContainer_CheckLargeSize(EntryCache* cache) throw();

// Returns the entry for the key, creating and adding a new one (then re-sorting) when it is missing.
CachedEntry* EntryCache::NiExtraDataContainer_GetOrCreate_lambda_9ad1a97a(const EntryKey* key)
{
    ScopedWriteLock locker(&lock);
    CachedEntry* entry;
    int index = NiExtraDataContainer_FindIndex(this, key);
    if (index >= 0)
    {
        entry = entries[(uint32_t)index];
    }
    else
    {
        void* memory = GameHeapAlloc(0x20);
        entry = memory ? BSXFlags_ctor_void(memory) : 0;
        if (entry)
        {
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(this, entry);
            NiExtraDataContainer_CheckLargeSize(this);
        }
    }
    return entry;
}
}   // namespace ns_NiExtraDataContainer_GetOrCreate_lambda_9ad1a97a

// @f4 0x140301190
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_9ad1a97a {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_9ad1a97a(SubMap* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS_2;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) { prev = etMemContextS_2; etMemContextS_2 = v; }
    ~AutoTag() { etMemContextS_2 = prev; }
};

struct Handler {
    uint64_t unk00[4];
    SubMap* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler::Dispatch(void* a2, void* a3) {
    AutoTag tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_9ad1a97a(subMap, a2, a3);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_9ad1a97a

// @f4 0x1403012d0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_BGSStaticCollection {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_BGSStaticCollection(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSStaticCollection
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140301390
namespace ns_BSTScatterTableBase_KillTable_BGSStaticCollection_2 {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(void* object);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_BGSStaticCollection_2(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(data);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSStaticCollection_2

// @f4 0x140301490
namespace ns_BSTScatterTableKernel_SetAt_BGSStaticCollection {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSStaticCollection(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSStaticCollection(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSStaticCollection(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSStaticCollection(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSStaticCollection

// @f4 0x140301600
namespace ns_BSTScatterTableBase_SetAtImpl_BGSStaticCollection {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BGSStaticCollection(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSStaticCollection(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSStaticCollection(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSStaticCollection(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSStaticCollection(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSStaticCollection

// @f4 0x140301690
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_0b16fda2 {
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

int lambda_0b16fda2_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_0b16fda2(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_0b16fda2_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_0b16fda2(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_0b16fda2

// @f4 0x140301790
namespace ns_hkAllocateStack_hknpBodyCinfo {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct ScratchArena
{
    char* slabStart;
    char* previousSlab;
    int32_t maxBumpSize;
    char* cursor;
    char* limit;
};

char* hkLifoAllocator_allocateFromNewSlab(ScratchArena* arena, int32_t bytes);

char* hkAllocateStack_hknpBodyCinfo(int32_t entryCount)
{
    ScratchArena* arena = static_cast<ScratchArena*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t bytes = (entryCount * 96 + 127) & -128;
    char* current = arena->cursor;
    char* next = current + bytes;
    if (bytes > arena->maxBumpSize || next > arena->limit)
    {
        return hkLifoAllocator_allocateFromNewSlab(arena, bytes);
    }
    arena->cursor = next;
    return current;
}
}   // namespace ns_hkAllocateStack_hknpBodyCinfo

// @f4 0x1403017f0
namespace ns_hkDeallocateStack_hknpBodyCinfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// class key unknown (no RTTI)
class hknpBodyCinfo {
    uint8_t data[96];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hknpBodyCinfo>(hknpBodyCinfo* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hknpBodyCinfo)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hknpBodyCinfo

// @f4 0x140301980
namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_ctor

// @f4 0x1403019a0
namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_ctor

// @f4 0x1403019c0
namespace ns_BSTArray_ctor_BGSStaticCollection {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_BGSStaticCollection(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_ctor_BGSStaticCollection

// @f4 0x140301a80
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140301ac0
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140301b00
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140301c30
namespace ns_ConcreteFormFactory_BGSStaticCollection_37_ctor {
class TESForm;
class BGSStaticCollection;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSStaticCollection, 37>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(37, this);
}
}   // namespace ns_ConcreteFormFactory_BGSStaticCollection_37_ctor

// @f4 0x140301ca0
namespace ns_hkLocalArray_hknpBodyCinfo_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hknpBodyCinfo {
    uint8_t data[0x60];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpBodyCinfo>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpBodyCinfo>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hknpBodyCinfo_ctor

// @f4 0x140301d20
namespace ns_BSMeshCombiner_ctor {
// addr: 0x140301d20
// src: reasoned from BSTArray pair layout and callee store widths

extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);

struct ArrayPairMember
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;

    void Init()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct Object
{
    ArrayPairMember first;
    ArrayPairMember second;
    uint8_t                  unk30;

    Object* BSMeshCombiner_ctor();
};

Object* Object::BSMeshCombiner_ctor()
{
    first.Init();
    second.Init();
    unk30 = 0;
    return this;
}
}   // namespace ns_BSMeshCombiner_ctor

// @f4 0x140301d70
namespace ns_BGSStaticCollection_RootFacade_HandleArray_ctor {

// Callees of the handle-array constructor, bound by their addresses.
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* arrayBase);
void BSTArrayBase_InitialReserve(void* arrayBase, void* functor, unsigned int count, unsigned int itemSize);

// The heap allocator and the element-count base of a handle array.  src: PDB 1.10.155
struct HandleArrayData {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase arrayBase;
};

// BGSStaticCollection::RootFacade::HandleArray  // src: PDB 1.10.155
struct BGSStaticCollection {
    struct RootFacade {
        struct HandleArray {
            unsigned int refCount;
            HandleArrayData handles;
            HandleArray(unsigned int handleCount);  // src: PDB 1.10.155
        };
    };
};

typedef BGSStaticCollection::RootFacade::HandleArray HandleArray;

HandleArray::HandleArray(unsigned int handleCount)
{
    HandleArrayData* handleData = &this->handles;
    this->refCount = 0;
    BSTArrayHeapAllocator_ctor(handleData);
    BSTArrayBase_ctor(&handleData->arrayBase);

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&handleData->allocator);
    BSTArrayBase_InitialReserve(&handleData->arrayBase, &functor, handleCount, 8);
}
}   // namespace ns_BGSStaticCollection_RootFacade_HandleArray_ctor

// @f4 0x140301ea0
namespace ns_QueuedBGSStaticCollection_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    uint8_t pad68[0x20];
    unsigned int m88; // +0x88
    uint8_t pad8c[0x34];
    unsigned char mc0; // +0xc0
    uint8_t padc1[0x7];
    unsigned int mc8; // +0xc8
    uint8_t padcc[0x4];
    void* md0; // +0xd0
};

extern unsigned char BSQueuedResourceCollection_vftable[];
extern unsigned char BSQueuedResourceCollection_vftable_2[];
extern unsigned char QueuedBGSStaticCollection_vftable[];
extern unsigned char QueuedBGSStaticCollection_vftable_2[];
void BSTArrayBase_ctor(void*);
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY_QueuedFile_bool(void*, void*, void*, unsigned char);

void* QueuedBGSStaticCollection_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY_QueuedFile_bool(apArg1, apArg2, apArg3, 1);
    apArg1->m0 = BSQueuedResourceCollection_vftable;
    (&apArg1->m60)[0] = BSQueuedResourceCollection_vftable_2;
    apArg1->m88 = 0x80000000;
    BSTArrayBase_ctor(&apArg1->mc0);
    apArg1->mc8 = 0xffffffff;
    apArg1->m0 = QueuedBGSStaticCollection_vftable;
    (&apArg1->m60)[0] = QueuedBGSStaticCollection_vftable_2;
    apArg1->md0 = 0;
    return apArg1;
}
}   // namespace ns_QueuedBGSStaticCollection_ctor

// @f4 0x140303090
namespace ns_hknpMaterial_operator_assign {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned char u10;
	unsigned char u11;
	unsigned short u12;
	unsigned short u14;
	unsigned short u16;
	unsigned char u18;
	unsigned char u19;
	unsigned short u1a;
	unsigned int u1c;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x1];
	unsigned short u26;
	unsigned short u28;
	unsigned short u2a;
	unsigned char u2c;
	char pad2d[0x3];
	unsigned __int64 u30;
	unsigned short u38;
	char pad3a[0x6];
	unsigned __int64 u40;
	unsigned char u48;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned char u10;
	unsigned char u11;
	unsigned short u12;
	unsigned short u14;
	unsigned short u16;
	unsigned char u18;
	unsigned char u19;
	unsigned short u1a;
	unsigned int u1c;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x1];
	unsigned short u26;
	unsigned short u28;
	unsigned short u2a;
	unsigned char u2c;
	char pad2d[0x3];
	unsigned __int64 u30;
	unsigned short u38;
	char pad3a[0x6];
	unsigned __int64 u40;
	unsigned char u48;
};

void hkStringPtr_operator_assign_hkStringPtr();

Object* hknpMaterial_operator_assign(Object* apThis, Arg1* apArg1)
{
	hkStringPtr_operator_assign_hkStringPtr();
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = (unsigned char)apArg1->u10;
	apThis->u11 = (unsigned char)apArg1->u11;
	apThis->u12 = (unsigned short)apArg1->u12;
	apThis->u14 = (unsigned short)apArg1->u14;
	apThis->u16 = (unsigned short)apArg1->u16;
	apThis->u18 = (unsigned char)apArg1->u18;
	apThis->u19 = (unsigned char)apArg1->u19;
	apThis->u1a = (unsigned short)apArg1->u1a;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u24 = (unsigned char)apArg1->u24;
	apThis->u26 = (unsigned short)apArg1->u26;
	apThis->u28 = (unsigned short)apArg1->u28;
	apThis->u2a = (unsigned short)apArg1->u2a;
	apThis->u2c = (unsigned char)apArg1->u2c;
	apThis->u30 = apArg1->u30;
	apThis->u38 = (unsigned short)apArg1->u38;
	apThis->u40 = apArg1->u40;
	apThis->u48 = (unsigned char)apArg1->u48;
	return apThis;
}
}   // namespace ns_hknpMaterial_operator_assign

// @f4 0x140303170
namespace ns_BGSStaticCollection_REF_COL_DATA_operator_eq {
extern "C" {
    int32_t memcmp_2(const void* param1, const void* param2, size_t param3);
}

bool BGSStaticCollection_REF_COL_DATA_operator_eq(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x1c;
    int32_t result = memcmp_2(param_rdi, param_rsi, compare_size);

    return (result == 0);
}
}   // namespace ns_BGSStaticCollection_REF_COL_DATA_operator_eq

// @f4 0x140303190
namespace ns_hkStringPtr_operator_eq {
struct Holder
{
    uint64_t bits;      // low bit is a flag
};

int hkString_strCmp(const char* a, const char* b) throw();

static inline int Compare(const char* a, const char* b)
{
    int order;
    if (a)
    {
        if (b)
            order = hkString_strCmp(a, b);
        else
            order = 1;
    }
    else
        order = b ? -1 : 0;
    return order;
}

int hkStringPtr_operator_eq(Holder* holder, const char* key)
{
    const char* text = (const char*)(holder->bits & ~(uint64_t)1);
    return Compare(text, key) == 0;
}
}   // namespace ns_hkStringPtr_operator_eq

// @f4 0x1403031e0
namespace ns_hknpMaterial_operator_eq {
int32_t hkString_strCmp(void* a_lhs, void* a_rhs);
int32_t hkString_memCmp(const void* a_lhs, const void* a_rhs, uint32_t a_size);

struct TaggedPointer
{
	void* Get() const { return reinterpret_cast<void*>(bits & ~static_cast<uint64_t>(1)); }

	uint64_t bits;  // 00
};

inline int32_t Compare(const TaggedPointer& a_lhs, const TaggedPointer& a_rhs)
{
	void* rhs = a_rhs.Get();
	void* lhs = a_lhs.Get();
	if (lhs) {
		if (rhs)
			return hkString_strCmp(lhs, rhs);
		return 1;
	}
	return rhs ? -1 : 0;
}

struct NamedKey
{
	bool hknpMaterial_operator_eq(const NamedKey& a_rhs) const;

	TaggedPointer name;      // 00
	uint8_t       data[0x40];  // 08
};

bool NamedKey::hknpMaterial_operator_eq(const NamedKey& a_rhs) const
{
	return Compare(name, a_rhs.name) == 0 && hkString_memCmp(data, a_rhs.data, sizeof(data)) == 0;
}
}   // namespace ns_hknpMaterial_operator_eq

// @f4 0x140303270
namespace ns_BGSStaticCollection_REF_COL_DATA_operator_ne {
extern "C" {
    int32_t memcmp_2(const void* param1, const void* param2, size_t param3);
}

extern "C" bool BGSStaticCollection_REF_COL_DATA_operator_ne(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x1c;
    int32_t result = memcmp_2(param_rdi, param_rsi, compare_size);

    return (result != 0);
}
}   // namespace ns_BGSStaticCollection_REF_COL_DATA_operator_ne

// @f4 0x1403032d0
namespace ns_BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_operator_arrow {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xd8 bytes): takes the owner's word at +0x18 and pointer at +0x10.
RefObjectCountAt30* QueuedBGSStaticCollection_ctor(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwner3032d0
{
	void*                         unk00;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<RefObjectCountAt30>& BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_operator_arrow();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<RefObjectCountAt30>& LazyObjectOwner3032d0::BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_operator_arrow()
{
	if (!m_object.m_object) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		void* memory = MemoryManager_Instance_cbuffer.Allocate(0xd8, 0, false);
		RefObjectCountAt30* object = memory ? QueuedBGSStaticCollection_ctor(memory, m_value, m_pointer) : 0;
		RefObjectCountAt30* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace ns_BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_operator_arrow

// @f4 0x140303400
namespace ns_BSContainer_HashMapDeleter_operator_call_TESBoundObject_BSSimpleList_BGSStaticCollection_REF_COL_DATA {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(void*, void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_HashMapDeleter_operator_call_TESBoundObject_BSSimpleList_BGSStaticCollection_REF_COL_DATA(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(apArg3, apArg2, apArg3);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg3, 0);
    }
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_TESBoundObject_BSSimpleList_BGSStaticCollection_REF_COL_DATA

// @f4 0x140303450
namespace ns_std_Func_class_operator_call_TESBoundObject_BGSStaticCollection_REF_COL_DATA {
// addr: 0x140303450
// src: reasoned name
void std_Func_class_operator_call_TESBoundObject_BGSStaticCollection_REF_COL_DATA(void* self, void* arg)
{
    void* impl = *reinterpret_cast<void**>(static_cast<char*>(self) + 0x18);
    if (!impl)
        std::_Xbad_function_call();
    void** vt = *reinterpret_cast<void***>(impl);
    typedef void (*Invoker)(void*, void*);
    (reinterpret_cast<Invoker>(vt[2]))(impl, &arg);
}
}   // namespace ns_std_Func_class_operator_call_TESBoundObject_BGSStaticCollection_REF_COL_DATA

// @f4 0x1403034a0
namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_BGSStaticCollection {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

namespace
{
    class QueuedBGSStaticCollection
    {
    public:
        virtual ~QueuedBGSStaticCollection();

        long& ReferenceCount()
        {
            const size_t referenceCountOffset = 0x30;
            return *reinterpret_cast<long*>(reinterpret_cast<char*>(this) + referenceCountOffset);
        }
    };
}

void QueuedFile_QueueMe(QueuedBGSStaticCollection* collection);

struct StaticCollectionOperations;
extern const StaticCollectionOperations BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_vftable;

struct StaticCollectionRequest
{
    const StaticCollectionOperations* operations;
    QueuedBGSStaticCollection* queued;

    void Destroy()
    {
        operations = &BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_vftable;
        if (queued)
            QueuedFile_QueueMe(queued);

        QueuedBGSStaticCollection* collection = queued;
        if (collection && _InterlockedDecrement(&collection->ReferenceCount()) == 0)
            delete collection;
    }
};

StaticCollectionRequest* BSAutoQueuedResourceCollection_scalar_deleting_dtor_BGSStaticCollection(StaticCollectionRequest* request, unsigned int flags)
{
    request->Destroy();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, request, false);
    }
    return request;
}
}   // namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_BGSStaticCollection

// @f4 0x140303530
namespace ns_BSSimpleList_BGSStaticCollection_REF_COL_DATA_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSSimpleList_BGSStaticCollection_REF_COL_DATA_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSSimpleList_BGSStaticCollection_REF_COL_DATA_scalar_deleting_dtor

// @f4 0x140303590
namespace ns_BSTHashMap_scalar_deleting_dtor_BGSStaticCollection {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_BGSStaticCollection(void*, int);

void* BSTHashMap_scalar_deleting_dtor_BGSStaticCollection(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_BGSStaticCollection((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSTHashMap_scalar_deleting_dtor_BGSStaticCollection

// @f4 0x1403035f0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSStaticCollection {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSStaticCollection(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSStaticCollection

// @f4 0x140303640
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSStaticCollection_37_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSStaticCollection;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSStaticCollection, 37>* ConcreteFormFactory_BGSStaticCollection_37_scalar_deleting_dtor(ConcreteFormFactory<BGSStaticCollection, 37>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSStaticCollection, 37>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSStaticCollection_37_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403036b0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSStaticCollection {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSStaticCollection;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSStaticCollection, 37>* ConcreteObjectFormFactory_scalar_deleting_dtor_BGSStaticCollection(ConcreteFormFactory<BGSStaticCollection, 37>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSStaticCollection, 37>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSStaticCollection
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140303720
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NiPointer_BSTriShape_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_BSTriShape_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiPointer_BSTriShape_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140303790
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NiPointer_NiNode_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_NiNode_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiPointer_NiNode_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140303800
namespace ns_BSResource_RHandleType_scalar_deleting_dtor_BGSStaticCollection {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_4;

struct HandleBucket
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
};

struct HandleRegistry
{
    unsigned char pad[0x88700];
    HandleBucket buckets[512];
    unsigned uiStep;
};

struct HandleList_1401c7e90
{
    void* hHandle;
    HandleList_1401c7e90* pNext;
};

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
void BSResource_EntryQueue_Push_BGSDeferredPathHelper(HandleBucket* bucket, void* entry);
void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
void MemoryManager_Deallocate(void* cbuffer, void* self, bool freeMemory);

// BSModelDB::HandleListHead::HandleList::`scalar deleting destructor'  // src: PC_PDB_2019 0x1401c7e90
// src: PC_PDB_2019 0x140303800 (BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits> > scalar deleting destructor)
void* RHandleType_CArgs_ScalarDeletingDestructor(HandleList_1401c7e90* self, unsigned int flags)
{
    void* entry = self->hHandle;
    if (entry != nullptr)
    {
        HandleRegistry* registry =
            (HandleRegistry*)BSTSingletonSDMBase_pinstanceS_4;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        {
            unsigned current = registry->uiStep;
            const unsigned* pCurrent = &current;
            const unsigned& queueStep = *pCurrent + 0x1ff;
            unsigned index = queueStep & 0x1ff;
            BSResource_EntryQueue_Push_BGSDeferredPathHelper(&registry->buckets[index], entry);
        }
    }
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSResource_RHandleType_scalar_deleting_dtor_BGSStaticCollection

// @f4 0x1403038b0
namespace ns_BGSStaticCollection_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSStaticCollection_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSStaticCollection_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSStaticCollection_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSStaticCollection_scalar_deleting_dtor

// @f4 0x140303910
namespace ns_BSMeshCombiner_DescEntry_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSMeshCombiner_DescEntry_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSMeshCombiner_DescEntry_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSMeshCombiner_DescEntry_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSMeshCombiner_DescEntry_scalar_deleting_dtor

// @f4 0x140303970
namespace ns_BGSStaticCollection_RootFacade_HandleArray_scalar_deleting_dtor {
extern "C" void BSTArray_Clear_BGSStaticCollection(void* self, uint8_t flag);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void* BGSStaticCollection_RootFacade_HandleArray_scalar_deleting_dtor(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTArray_Clear_BGSStaticCollection(p + 8, 1);
    BSTArrayBase_dtor(p + 0x18);
    BSTArrayHeapAllocator_dtor(p + 8);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BGSStaticCollection_RootFacade_HandleArray_scalar_deleting_dtor

// @f4 0x1403039f0
namespace ns_QueuedBGSStaticCollection_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void QueuedBGSStaticCollection_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* QueuedBGSStaticCollection_scalar_deleting_dtor(void* object, uint32_t flags)
{
    QueuedBGSStaticCollection_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_QueuedBGSStaticCollection_scalar_deleting_dtor

// @f4 0x140303a50
namespace ns_BGSStaticCollection_RootFacade_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSStaticCollection_RootFacade_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSStaticCollection_RootFacade_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSStaticCollection_RootFacade_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BGSStaticCollection_RootFacade_scalar_deleting_dtor

// @f4 0x140303ab0
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_BSMeshCombiner_ShapeEntry_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** BSMeshCombiner_ShapeEntry_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSMeshCombiner_ShapeEntry_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140303b40
namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_Add_BGSStaticCollection {
extern void BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_Add_BGSGrassManager(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t BSFixedString_ctor_void(uint64_t);
extern void BSFixedString_dtor(uint64_t);

void BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_Add_BGSStaticCollection(uint64_t argument1,int64_t *argument2)
{
  uint64_t value1;
  bool value2;
  uint8_t buffer10 [8];
  uint32_t kind;

  value2 = false;
  if (*argument2 != 0) {
    kind = *(uint32_t *)(*argument2 + 0xc) & 0x70000000;
    value2 = (kind == 0x10000000 || kind == 0x20000000);
  }
  value1 = BSFixedString_ctor_void((uint64_t)(buffer10));
  BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_Add_BGSGrassManager((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value2), (uint64_t)(value1));
  BSFixedString_dtor((uint64_t)(buffer10));
  return;
}
}   // namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_Add_BGSStaticCollection

// @f4 0x140303bb0
namespace ns_BSTArray_Add_BGSStaticCollection {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_0
{
	unsigned __int64 u0;
};

unsigned int BSTArray_Add_BGSStaticCollection(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 8);
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	apArg1->u0 = 0;
	}
	return r0;
}
}   // namespace ns_BSTArray_Add_BGSStaticCollection

// @f4 0x140303c10
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Add_BGSStaticCollection {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Add_BGSStaticCollection(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Add_BGSStaticCollection

// @f4 0x140303c40
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Add {
struct SourceObject
{
    void* unknown000;
};

struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct ResultObject
{
    void* unknown000;
};

struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

extern "C" long _InterlockedIncrement(long* addend);

extern "C" ResultObject* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve();

uint32_t BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Add(TargetObject* object, SourceObject* source)
{
    ResultObject* result = BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve();
    if (result != NULL)
    {
        result->unknown000 = source->unknown000;
        RefCounted* value = (RefCounted*)source->unknown000;
        if (value != NULL)
            _InterlockedIncrement(&value->refCount);
        result->unknown000 = value;
    }
    return object->unknown038 - 1;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x140303c80
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Add {
struct Obj
{
    long long pad;
    volatile long refCount;   // 0x8
};

struct Ptr
{
    Obj* ptr;
};

struct Array
{
    char pad[0x38];
    uint32_t size;  // 0x38

    uint32_t BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Add(Ptr* src);
};

Ptr* BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Reserve(Array* self);

uint32_t Array::BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Add(Ptr* src)
{
    Ptr* slot = BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Reserve(this);
    if (slot)
    {
        slot->ptr = src->ptr;
        Obj* o = src->ptr;
        if (o)
            _InterlockedIncrement(&o->refCount);
        slot->ptr = o;
    }
    return size - 1;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x140303cc0
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_Add {
void* BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_Reserve(void*, void*);

int BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_Add(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_Reserve(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x140303cf0
namespace ns_BGSStaticCollection_RootFacade_HandleArray_AddHandle {
// BGSStaticCollection_RootFacade_HandleArray_AddHandle: appends an owning pointer to the array at +0x08, taking it over from a_item
// and leaving a_item empty.

class BSTArrayHeapAllocator
{
public:
    void* data;
    unsigned int capacity;
};

class BSTArrayBase
{
public:
    class IAllocatorFunctor
    {
    public:
        virtual bool Allocate(unsigned int a_num, unsigned int a_valueSize);
    };

    unsigned int size;
};

template <class Allocator>
class BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor
{
public:
    BSTArrayAllocatorFunctor(Allocator* a_allocator) : allocator(a_allocator) {}

    virtual bool Allocate(unsigned int a_num, unsigned int a_valueSize);

    Allocator* allocator;
};

unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor* a_functor,
                           unsigned int a_capacity, unsigned int a_valueSize);

struct OwnedPtr
{
    OwnedPtr(OwnedPtr& a_rhs) : ptr(a_rhs.ptr)
    {
        a_rhs.ptr = 0;
    }

    void* ptr;
};

struct OwnedPtrArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ArrayOwner
{
    void* unk00;
    OwnedPtrArray items;
};

void BGSStaticCollection_RootFacade_HandleArray_AddHandle(ArrayOwner* a_owner, OwnedPtr* a_item)
{
    OwnedPtrArray& items = a_owner->items;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&items.allocator);
    unsigned int index = BSTArrayBase_AddUninitialized(&items.base, &functor, items.allocator.capacity, sizeof(OwnedPtr));
    OwnedPtr* slot = static_cast<OwnedPtr*>(items.allocator.data) + index;
    new (slot) OwnedPtr(*a_item);
}
}   // namespace ns_BGSStaticCollection_RootFacade_HandleArray_AddHandle

// @f4 0x140303d50
namespace ns_BGSStaticCollection_RootFacade_AddHandle {
struct ItemArray {
    uint8_t m_pad00[8];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
struct ArrayOwner { uint8_t m_pad000[0x1c0]; ItemArray* m_array; };

void MoveIntoArray(ArrayOwner* self, void** item)
{
    ItemArray* array = self->m_array;
    BSTArrayHeapAllocator* allocator = &array->allocator;
    uint32_t capacity = allocator->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
    BSTArrayBase* base = (BSTArrayBase*)((char*)allocator + 0x10);

    uint32_t index = base->AddUninitialized(functor, capacity, 8);

    void** slot = (void**)allocator->data + index;
    if (slot != NULL) {
        *slot = *item;
        *item = NULL;
    }
}
}   // namespace ns_BGSStaticCollection_RootFacade_AddHandle

// @f4 0x140303fc0
namespace ns_BSTArray_AddUninitialized_BGSStaticCollection {
struct BSResource_RHandleTypeBSResource_EntryNiPointerNiNodeBSResource_EntryDBTraitsBSModelDB_DBTraitsBSResource_EntryDBBSModelDB_DBTraits_CArgsBSResource_EntryDBBSModelDB_DBTraits;  // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits>>

// BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits>>, BSTArrayHeapAllocator>
struct BSResource_RHandleTypeBSResource_EntryNiPointerNiNodeBSResource_EntryDBTraitsBSModelDB_DBTraitsBSResource_EntryDBBSModelDB_DBTraits_CArgsBSResource_EntryDBBSModelDB_DBTraitsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSResource_RHandleTypeBSResource_EntryNiPointerNiNodeBSResource_EntryDBTraitsBSModelDB_DBTraitsBSResource_EntryDBBSModelDB_DBTraits_CArgsBSResource_EntryDBBSModelDB_DBTraitsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSStaticCollection

// @f4 0x140304000
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSStaticCollection {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<TESBoundObject*, BSSimpleList<BGSStaticCollection::REF_COL_DATA>*>: one slot of the hash table.
struct TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry {
    void* key;
    void* value;
    TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject*, BSSimpleList<BGSStaticCollection::REF_COL_DATA>*>>
struct TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSStaticCollection(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSStaticCollection(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSStaticCollection

// @f4 0x140304050
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Begin_void {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Begin_void(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Begin_void

// @f4 0x140304100
namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_Clear {
extern "C" void BSMeshCombiner_DescEntry_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSMeshCombiner_DescEntry_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_Clear

// @f4 0x140304170
namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_Clear {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem16* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_Clear(bool freeMem) {
    Elem16* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_Clear

// @f4 0x1403041f0
namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_Clear {
// Reference-counted render shape: vtable at offset 0, intrusive count at offset 8 // src: PDB 1.10.155
struct BSTriShape
{
    virtual void FirstVirtual() {}
    virtual void ReleaseRef() {}
    long uiRefCount;
};

// BSTArrayHeapAllocator::Deallocate // src: PDB 1.10.155
struct ShapeArray;
void BSTArrayHeapAllocator_Deallocate(ShapeArray* apArray);

// BSTArray<NiPointer<BSTriShape>,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct ShapeArray
{
    BSTriShape** pBuffer;
    unsigned __int64 reserved;
    unsigned int iSize;
};

// BSTArray<NiPointer<BSTriShape>,BSTArrayHeapAllocator>::Clear // src: PDB 1.10.155
void BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_Clear(ShapeArray* this_, bool abFreeMemory)
{
    BSTriShape** pBuffer = this_->pBuffer;
    if (pBuffer != nullptr)
    {
        if (this_->iSize != 0)
        {
            unsigned __int64 i = this_->iSize;
            do
            {
                BSTriShape* pObject = *pBuffer;
                if (pObject != nullptr)
                {
                    long oldCount = _InterlockedDecrement(&pObject->uiRefCount);
                    if (oldCount == 0)
                        pObject->ReleaseRef();
                }
                ++pBuffer;
            } while (--i != 0);
        }
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(this_);
        this_->iSize = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_Clear

// @f4 0x140304270
namespace ns_BSTArray_Clear_BGSStaticCollection {

class NiNode;
template <class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelDB> ModelHandle;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" ModelDB* BSTSingletonSDMBase_pinstanceS_4;

template <>
inline ModelHandle::~RHandleType() {
    ModelEntry* pEntry = this->pEntry;
    if (pEntry) {
        ModelDB* pDB = BSTSingletonSDMBase_pinstanceS_4;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(pEntry);
        }
    }
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x140304270
template <>
void BSTArray<ModelHandle, BSTArrayHeapAllocator>::Clear(bool abFreeMemory) {
    ModelHandle* pData = (ModelHandle*)this->data;
    if (pData) {
        uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize; ++i)
            pData[i].~ModelHandle();
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSStaticCollection

// @f4 0x140304320
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Clear {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 32 pointers, then the link to the next page.
struct PointerQueuePage
{
	NiPointer<NiRefObject>      m_items[32];  // 000
	PointerQueuePage* m_next;       // 100
};

// A queue of reference-counted pointers kept in a chain of pages, with a list of spare pages for reuse.
struct PointerQueue
{
	void*                        unk00;       // 00
	PointerQueuePage*  m_frontPage; // 08
	PointerQueuePage** m_tailLink;  // 10
	PointerQueuePage*  m_backPage;  // 18
	PointerQueuePage*  m_freePages; // 20
	NiPointer<NiRefObject>*      m_back;      // 28
	NiPointer<NiRefObject>*      m_front;     // 30
	unsigned int                 m_count;     // 38

	void BSTObjectArenaScrapAlloc_Deallocate(PointerQueuePage* a_page);

	void RemoveFrontPage(bool a_freeMemory)
	{
		PointerQueuePage* next = m_frontPage->m_next;
		if (m_frontPage == m_backPage) { m_back = 0; m_front = 0; m_tailLink = &m_frontPage; m_backPage = 0; }
		else { m_front = next->m_items; }
		if (a_freeMemory) { BSTObjectArenaScrapAlloc_Deallocate(m_frontPage); }
		else { m_frontPage->m_next = m_freePages; m_freePages = m_frontPage; }
		m_frontPage = next;
	}

	void BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Clear(bool a_freeMemory);
};

// Empties the queue: releases every pointer front to back, returns each emptied page to the spare list (or frees it
// when a_freeMemory is set), then resets the queue and, when a_freeMemory is set, frees the spare pages too.
void PointerQueue::BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Clear(bool a_freeMemory)
{
	while (m_count) {
		m_front->Release();
		++m_front;
		if (m_front >= m_frontPage->m_items + 32) {
			RemoveFrontPage(a_freeMemory);
		}
		--m_count;
	}

	while (m_frontPage) {
		RemoveFrontPage(a_freeMemory);
	}

	m_backPage = 0;
	m_back = 0;
	m_front = 0;
	m_tailLink = &m_frontPage;

	if (a_freeMemory) {
		while (m_freePages) {
			PointerQueuePage* next = m_freePages->m_next;
			BSTObjectArenaScrapAlloc_Deallocate(m_freePages);
			m_freePages = next;
		}
	}
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140304480
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Clear {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 32 pointers, then the link to the next page.
struct PointerQueuePage
{
	NiPointer<NiRefObject>      m_items[32];  // 000
	PointerQueuePage* m_next;       // 100
};

// A queue of reference-counted pointers kept in a chain of pages, with a list of spare pages for reuse.
struct PointerQueue
{
	void*                        unk00;       // 00
	PointerQueuePage*  m_frontPage; // 08
	PointerQueuePage** m_tailLink;  // 10
	PointerQueuePage*  m_backPage;  // 18
	PointerQueuePage*  m_freePages; // 20
	NiPointer<NiRefObject>*      m_back;      // 28
	NiPointer<NiRefObject>*      m_front;     // 30
	unsigned int                 m_count;     // 38

	void BSTObjectArenaScrapAlloc_Deallocate(PointerQueuePage* a_page);

	void RemoveFrontPage(bool a_freeMemory)
	{
		PointerQueuePage* next = m_frontPage->m_next;
		if (m_frontPage == m_backPage) { m_back = 0; m_front = 0; m_tailLink = &m_frontPage; m_backPage = 0; }
		else { m_front = next->m_items; }
		if (a_freeMemory) { BSTObjectArenaScrapAlloc_Deallocate(m_frontPage); }
		else { m_frontPage->m_next = m_freePages; m_freePages = m_frontPage; }
		m_frontPage = next;
	}

	void BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Clear(bool a_freeMemory);
};

// Empties the queue: releases every pointer front to back, returns each emptied page to the spare list (or frees it
// when a_freeMemory is set), then resets the queue and, when a_freeMemory is set, frees the spare pages too.
void PointerQueue::BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Clear(bool a_freeMemory)
{
	while (m_count) {
		m_front->Release();
		++m_front;
		if (m_front >= m_frontPage->m_items + 32) {
			RemoveFrontPage(a_freeMemory);
		}
		--m_count;
	}

	while (m_frontPage) {
		RemoveFrontPage(a_freeMemory);
	}

	m_backPage = 0;
	m_back = 0;
	m_front = 0;
	m_tailLink = &m_frontPage;

	if (a_freeMemory) {
		while (m_freePages) {
			PointerQueuePage* next = m_freePages->m_next;
			BSTObjectArenaScrapAlloc_Deallocate(m_freePages);
			m_freePages = next;
		}
	}
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x1403045e0
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_Clear {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140304730
namespace ns_BSTObjectArena_ClearFront_BGSStaticCollection {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

struct SmartPointerQueue;
void BSTObjectArena_RemoveHeadPage_BGSStaticCollection(SmartPointerQueue* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void BSTObjectArena_ClearFront_BGSStaticCollection(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue::BSTObjectArena_ClearFront_BGSStaticCollection(bool a_flag)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		BSTObjectArena_RemoveHeadPage_BGSStaticCollection(this, a_flag);
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BGSStaticCollection

// @f4 0x140304790
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_ClearFront {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

struct SmartPointerQueue;
void BSTObjectArena_RemoveHeadPage_BGSStaticCollection_2(SmartPointerQueue* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_ClearFront(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue::BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_ClearFront(bool a_flag)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		BSTObjectArena_RemoveHeadPage_BGSStaticCollection_2(this, a_flag);
	--m_count;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x1403047f0
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_ClearFront {
struct Page {
    uint32_t items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;
};

extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

// src: reasoned name
void ChunkQueue_PopFrontItem(ChunkQueue* q, bool freePages)
{
    q->curItem += 1;
    Page* cur = q->head;
    if (q->curItem >= reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(cur) + 0x80)) {
        Page* next = cur->next;
        if (cur == q->tail) {
            q->tailNext = &q->head;
            q->headPtr = 0;
            q->curItem = 0;
            q->tail = 0;
        } else {
            q->curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(q, cur);
        } else {
            cur->next = q->freeList;
            q->freeList = q->head;
        }
        q->head = next;
    }
    --q->count;
}
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x1403048a0
namespace ns_BGSStaticCollection_RootFacade_CopyMembers {
// Stand-in pointee with an atomic refcount at +0x00 (lock-inc'd here).  src: reasoned
class RefCountedThing {
public:
    volatile long refCount;
};

// Stand-in owner of BGSStaticCollection_RootFacade_CopyMembers.  src: reasoned (staging file, no RTTI for it yet)
class Holder {
public:
    uint8_t          unknown_00[0x1C0];
    RefCountedThing* field1C0;   // +0x1C0, refcounted pointer
    uint64_t         field1C8;   // +0x1C8, copied by the tail call

    void BGSStaticCollection_RootFacade_CopyMembers(Holder* other);
};

// Placeholder callees (Q9 debt): bound by address, signatures inferred from this call site.
extern void BSFadeNode_CopyMembers(Holder* holder);
extern void BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection_RootFacade_HandleArray(RefCountedThing* thing);
extern void BSResource_RHandleType_operator_assign_BGSGrassManager(void* destField, void* srcField);

void Holder::BGSStaticCollection_RootFacade_CopyMembers(Holder* other)
{
    BSFadeNode_CopyMembers(this);
    RefCountedThing* src = field1C0;
    RefCountedThing* old = other->field1C0;
    if (src != old) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        other->field1C0 = src;
        BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection_RootFacade_HandleArray(old);
    }
    return BSResource_RHandleType_operator_assign_BGSGrassManager(&other->field1C8, &field1C8);
}
}   // namespace ns_BGSStaticCollection_RootFacade_CopyMembers

// @f4 0x140304900
namespace ns_ConcreteFormFactory_BGSStaticCollection_37_Create {
extern uint8_t BGSStaticCollection_vftable[];
extern uint8_t BGSStaticCollection_vftable_2[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void TESBoundObject_ctor(uint64_t);
void BGSModelMaterialSwap_ctor(uint64_t);

uint64_t * ConcreteFormFactory_BGSStaticCollection_37_Create(void)

{
  uint64_t *destination1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(0xb0),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    TESBoundObject_ctor((uint64_t)(destination1));
    BGSModelMaterialSwap_ctor((uint64_t)(destination1 + 0xd));
    *destination1 = (uint64_t)BGSStaticCollection_vftable;
    *(uint8_t *)((int64_t)destination1 + 0x1a) = 0x25;
    destination1[0xd] = (uint64_t)BGSStaticCollection_vftable_2;
    destination1[0x15] = 0;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_ConcreteFormFactory_BGSStaticCollection_37_Create

// @f4 0x140304990
namespace ns_BGSStaticCollection_RootFacade_CreateClone {
// The derived vtable of the created facade.  src: RTTI
extern "C" char BGSStaticCollection_RootFacade_vftable[];

// The memory manager's one-time construction flag.  src: reasoned name
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// The engine memory manager singleton.  src: reasoned name
extern "C" char MemoryManager_Instance_cbuffer[];

// Builds the memory manager on first use.  src: traced callee
extern "C" void MemoryManager_UpdateInitState(void* manager, void* once);

// Allocates a block through the memory manager.  src: traced callee
extern "C" void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t align, bool flag);

// Initialises the new facade and copies the base from the source.
// src: traced callee
extern "C" void BSFadeNode_ctor_void(void* facade);
extern "C" void BSFadeNode_CopyMembers(void* self, void* facade, void* arg);

// Releases the replaced reference.  src: traced callee
extern "C" void BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection_RootFacade_HandleArray(void* object);

// Copies the second reference member.  src: traced callee
extern "C" void BSResource_RHandleType_operator_assign_BGSGrassManager(void* dest, void* source);

// A reference-counted object: the count leads the object.
// src: reasoned name
struct RefCounted {
    volatile long count;  // 0x00
};

// A facade owning two reference members at 0x1c0 and 0x1c8.  src: reasoned name
struct RootFacade {
    void* vtable;            // 0x000
    uint8_t pad08[0x1b8];    // 0x008
    void* field1c0;          // 0x1c0
    void* field1c8;          // 0x1c8
};

// Creates a copy of the facade and fills it from the source.
// src: reasoned name
RootFacade* RootFacade_Clone(RootFacade* self, void* arg)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    RootFacade* facade = (RootFacade*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1d0, 0x10, true);
    if (facade != NULL) {
        BSFadeNode_ctor_void(facade);
        void*& vtable = facade->vtable;
        vtable = BGSStaticCollection_RootFacade_vftable;
        facade->field1c0 = NULL;
        facade->field1c8 = NULL;
    } else {
        facade = NULL;
    }

    BSFadeNode_CopyMembers(self, facade, arg);

    void* source = self->field1c0;
    void* old = facade->field1c0;
    if (source != old) {
        if (source != NULL)
            _InterlockedIncrement(&((RefCounted*)source)->count);
        facade->field1c0 = source;
        BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection_RootFacade_HandleArray(old);
    }

    BSResource_RHandleType_operator_assign_BGSGrassManager(&facade->field1c8, &self->field1c8);
    return facade;
}
}   // namespace ns_BGSStaticCollection_RootFacade_CreateClone

// @f4 0x140304a70
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSStaticCollection {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSStaticCollection(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSStaticCollection

// @f4 0x140304ac0
namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_DestructItems {
struct Element96 { char bytes[0x60]; };
void BSMeshCombiner_DescEntry_dtor(Element96* e);
struct Element96Array { Element96* data; void DestroyRange(uint32_t index, uint32_t count); };
void Element96Array::DestroyRange(uint32_t index, uint32_t count) { Element96* p = data + index; for (uint32_t i = 0; i < count; i++) BSMeshCombiner_DescEntry_dtor(&p[i]); }
}   // namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_DestructItems

// @f4 0x140304b00
namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_DestructItems {
// BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_DestructItems: destroys a run of entries of an array (from the given position, the given count): each entry's object
// pointer lets go of its reference. NiRefObject and NiPointer are private stand-ins with CommonLibF4's names
// (NiRefObject.h, NiSmartPointer.h); the array and its entries are in own words.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    T* _ptr;
};

struct ObjectEntry
{
    NiPointer<NiRefObject> object;
    uint8_t unknown008[0x8];
};

struct ObjectEntryArray
{
    void BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_DestructItems(uint32_t index, uint32_t count);

    ObjectEntry* data;
};

void ObjectEntryArray::BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_DestructItems(uint32_t index, uint32_t count)
{
    ObjectEntry* first = data + index;
    for (uint32_t i = 0; i < count; ++i)
        first[i].~ObjectEntry();
}
}   // namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_DestructItems

// @f4 0x140304b50
namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_DestructItems {
struct RefCounted  // src: reasoned
{
	virtual ~RefCounted() {}
	virtual void DeleteThis() {}
	long refCount;

	void DecRef()
	{
		if ( _InterlockedDecrement( &refCount ) == 0 )
		{
			DeleteThis();
		}
	}
};

template <typename T>
struct RefPtr  // src: reasoned
{
	T* ptr;

	~RefPtr()
	{
		if ( ptr )
		{
			ptr->DecRef();
		}
	}
};

template <typename T>
struct ArrayView  // src: reasoned
{
	T* data;

	void BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_DestructItems( uint32_t startIndex, uint32_t count );  // src: reasoned
};

template <typename T>
void ArrayView<T>::BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_DestructItems( uint32_t startIndex, uint32_t count )
{
	T* item = &data[startIndex];
	for ( uint32_t i = 0; i < count; ++i )
	{
		item->~T();
		++item;
	}
}

template void ArrayView< RefPtr<RefCounted> >::BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_DestructItems( uint32_t startIndex, uint32_t count );
}   // namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_DestructItems

// @f4 0x140304ba0
namespace ns_BSTArray_DestructItems_BGSStaticCollection {
class NiNode;
template<class T> class NiPointer;
namespace BSModelDB { struct DBTraits; }
namespace BSResource {
template<class Value, class Args> class Entry;
template<class Traits> class EntryDB;
template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
typedef EntryDB<BSModelDB::DBTraits> ModelDB;
typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;
template<class T> class EntryQueue {
    unsigned lock;
    T* head;
    T** tail;
public:
    void Push(T*) throw();
};
template<class T, unsigned Count> struct EntryBucketQueue {
    EntryQueue<T> Buckets[Count];
    volatile unsigned uiStep;
    void PushAbsolute(T* apEntry, unsigned step) {
        Buckets[step % Count].Push(apEntry);
    }
    void Push(T* apEntry, unsigned auiStepDelay) {
        PushAbsolute(apEntry, uiStep + auiStepDelay);
    }
};
template<> class EntryDB<BSModelDB::DBTraits> {
    unsigned char databaseInterface[0x100];
    unsigned char baseState[0x80];
    unsigned char ECache[0x80];
    unsigned char EStreamer[0x88500];
public:
    EntryBucketQueue<ModelEntry, 512> ReleaseQueue;
};
}
extern BSResource::ModelDB* BSTSingletonSDMBase_pinstanceS_4;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::ModelEntry*) throw();

namespace BSResource {
template<class T, class DB> class RHandleType {
    T* pEntry;
public:
    ~RHandleType() {
        T* entry = pEntry;
        if (entry) {
            DB* db = BSTSingletonSDMBase_pinstanceS_4;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
                db->ReleaseQueue.Push(entry, 511);
            }
        }
    }
};
}
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
typedef BSResource::RHandleType<BSResource::ModelEntry, BSResource::ModelDB> ModelHandle;
template<>
// src: PC_PDB_2019 0x140304ba0
void BSTArray<ModelHandle, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    ModelHandle* next = static_cast<ModelHandle*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~ModelHandle();
}
}   // namespace ns_BSTArray_DestructItems_BGSStaticCollection

// @f4 0x140304cc0
namespace ns_BSTScatterTableKernel_GetAt_BGSStaticCollection_2 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSStaticCollection_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSStaticCollection_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSStaticCollection_2

// @f4 0x140304d20
namespace ns_BSTScatterTableBase_GetAtImpl_TESBoundObject_BSSimpleList_BGSStaticCollection_REF_COL_DATA {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_TESBoundObject_BSSimpleList_BGSStaticCollection_REF_COL_DATA(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESBoundObject_BSSimpleList_BGSStaticCollection_REF_COL_DATA

// @f4 0x140304dc0
namespace ns_ConcreteFormFactory_BGSStaticCollection_37_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSStaticCollection factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSStaticCollectionFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x25);
}
}   // namespace ns_ConcreteFormFactory_BGSStaticCollection_37_GetFormID

// @f4 0x140304dd0
namespace ns_ConcreteFormFactory_BGSStaticCollection_37_GetFormName {
struct Object
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteFormFactory_BGSStaticCollection_37_GetFormName(const Object* object)
{
    return object->value;
}
}   // namespace ns_ConcreteFormFactory_BGSStaticCollection_37_GetFormName

// @f4 0x140304de0
namespace ns_BSSimpleList_BGSStaticCollection_REF_COL_DATA_GetItem {
// Returns the object itself.
void* BSSimpleList_BGSStaticCollection_REF_COL_DATA_GetItem(void* self) { return self; }
}   // namespace ns_BSSimpleList_BGSStaticCollection_REF_COL_DATA_GetItem

// @f4 0x140304df0
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSStaticCollection {
// BSTScatterTableEntry<TESBoundObject*, BSSimpleList<BGSStaticCollection::REF_COL_DATA>*>: one slot of the hash table.
struct TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry {
    void* key;
    void* value;
    TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* next;
};

// BSTScatterTableKernel for keys TESBoundObject* and values BSSimpleList<BGSStaticCollection::REF_COL_DATA>*: the counts of a hash table.
struct TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* BSTScatterTableKernel_GetNewEntry_BGSStaticCollection(TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSStaticCollection(TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* entries)
{
    TESBoundObjectBSSimpleListBGSStaticCollection_REF_COL_DATAEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSStaticCollection

// @f4 0x140304e60
namespace ns_ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSStaticCollection factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSStaticCollectionFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x9);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_GetObjectCategory

// @f4 0x140304e70
namespace ns_ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_GetObjectName {
struct Object
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_GetObjectName(const Object* object)
{
    return object->value;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_GetObjectName

// @f4 0x140304e80
namespace ns_ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSStaticCollection factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSStaticCollectionFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x45);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_GetObjectType

// @f4 0x140304e90
namespace ns_BSTScatterTableKernel_GetOccupied_BGSStaticCollection {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BGSStaticCollection(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BGSStaticCollection

// @f4 0x140304eb0
namespace ns_BGSStaticCollection_RootFacade_GetRTTI {
// src: reasoned name

extern unsigned char BGSStaticCollection_RootFacade_ms_RTTI[];

void* BGSStaticCollection_RootFacade_GetRTTI()
{
    return BGSStaticCollection_RootFacade_ms_RTTI;
}
}   // namespace ns_BGSStaticCollection_RootFacade_GetRTTI

// @f4 0x140304ec0
namespace ns_NiAVObject_GetWorldScale {
struct Obj {
    char m_pad_0x0[0xac];
    float m_value;
};

float NiAVObject_GetWorldScale(Obj* self) { return self->m_value; }
}   // namespace ns_NiAVObject_GetWorldScale

// @f4 0x140304ed0
namespace ns_BSTScatterTableDefaultHashPolicy_TESBoundObject_Hash_BGSStaticCollection {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_TESBoundObject_Hash_BGSStaticCollection(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&handle, *key, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESBoundObject_Hash_BGSStaticCollection

// @f4 0x140304f40
namespace ns_BSTArray_InitialReserve_BGSStaticCollection {
struct DispatchView { const void* dispatch; void* receiver; };
extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_BGSStaticCollection(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace ns_BSTArray_InitialReserve_BGSStaticCollection

// @f4 0x140304fa0
namespace ns_BSFadeNode_IsFadeNode {
class BGSStaticCollection
{
public:
    class RootFacade;
};

BGSStaticCollection::RootFacade* BSFadeNode_IsFadeNode(BGSStaticCollection::RootFacade* self)
{
    return self;
}
}   // namespace ns_BSFadeNode_IsFadeNode

// @f4 0x140304fb0
namespace ns_BSFadeNode_IsLeafAnimNode_BGSStaticCollection {
// Virtual slot 68 of BGSStaticCollection::RootFacade: always reports zero.
int BSFadeNode_IsLeafAnimNode_BGSStaticCollection()
{
    return 0;
}
}   // namespace ns_BSFadeNode_IsLeafAnimNode_BGSStaticCollection

// @f4 0x140304fc0
namespace ns_BSFadeNode_IsLeafAnimNode_BGSStaticCollection_2 {
// Virtual slot 69 of BGSStaticCollection::RootFacade: a no-op that returns 0.
int BSFadeNode_IsLeafAnimNode_BGSStaticCollection_2() { return 0; }
}   // namespace ns_BSFadeNode_IsLeafAnimNode_BGSStaticCollection_2

// @f4 0x140304fd0
namespace ns_BSFadeNode_IsTreeNode {
class BGSStaticCollection
{
public:
    class RootFacade;
};

int BSFadeNode_IsTreeNode(const BGSStaticCollection::RootFacade*)
{
    return 0;
}
}   // namespace ns_BSFadeNode_IsTreeNode

// @f4 0x140304fe0
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESBoundObject_BSSimpleList_BGSStaticCollection_REF_COL_DATA {
void BSTScatterTableKernel_NoOpFunctor_TESBoundObject_BSSimpleList_BGSStaticCollection_REF_COL_DATA()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESBoundObject_BSSimpleList_BGSStaticCollection_REF_COL_DATA

// @f4 0x140304ff0
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_PageEnd {
void* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x140305000
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_PageEnd {
void* BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x140305010
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_PageEnd(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x140305020
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_PageEndT {
void* BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x140305030
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_PageEndT {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_PageEndT(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x140305040
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_QEmpty {
class NiAVObject {
public:
    bool BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_QEmpty()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_QEmpty

// @f4 0x140305050
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_QEmpty {
class NiAVObject {
public:
    bool BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_QEmpty()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_QEmpty

// @f4 0x140305060
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_QEmpty {
class NiAVObject {
public:
    bool BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_QEmpty()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_QEmpty

// @f4 0x140305070
namespace ns_NiAVObject_QIsMeshLOD {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t NiAVObject_QIsMeshLOD() const;
};

// The 1-bit field at bit 12.
uint32_t Flags::NiAVObject_QIsMeshLOD() const
{
    return (bits >> 12) & 1;
}
}   // namespace ns_NiAVObject_QIsMeshLOD

// @f4 0x140305080
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSStaticCollection {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_BGSStaticCollection(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSStaticCollection

// @f4 0x140305090
namespace ns_BSTScatterTableEntry_QKey_BGSStaticCollection {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSStaticCollection(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_BGSStaticCollection

// @f4 0x1403050a0
namespace ns_bhkNPCollisionObject_QPhysicsSystem {
struct Object
{
    uint8_t unk00[0x20];
    uint64_t value; // 0x20
};

// Returns the 64-bit field at offset 0x20.
uint64_t bhkNPCollisionObject_QPhysicsSystem(const Object* object)
{
    return object->value;
}
}   // namespace ns_bhkNPCollisionObject_QPhysicsSystem

// @f4 0x1403050b0
namespace ns_NiCloningProcess_QScaleU {
// A record of 32-bit values; only the field at offset 0x68 is read here.
struct ScaledRecord {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    float unk48;
    float unk4C;
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
    float unk60;
    float unk64;
    float unk68;
};

// Returns the record's field at offset 0x68.
float NiCloningProcess_QScaleU(ScaledRecord* record)
{
    return record->unk68;
}
}   // namespace ns_NiCloningProcess_QScaleU

// @f4 0x1403050c0
namespace ns_BSTHashMapBase_QSize_BGSStaticCollection {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_BGSStaticCollection(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace ns_BSTHashMapBase_QSize_BGSStaticCollection

// @f4 0x1403050d0
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_QSize {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_QSize(Owner* p) { return p->value; }
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_QSize

// @f4 0x1403050e0
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_QSize {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_QSize(Owner* p) { return p->value; }
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_QSize

// @f4 0x1403050f0
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_QSize {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_QSize(Owner* p) { return p->value; }
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_QSize

// @f4 0x140305100
namespace ns_BSTScatterTableBase_QSizeImpl_BGSStaticCollection {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSStaticCollection(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSStaticCollection

// @f4 0x140305110
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSStaticCollection {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_72[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSStaticCollection()
{
    return BSTScatterTableKernel_deadbeef_72;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSStaticCollection

// @f4 0x140305120
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSStaticCollection {
struct Object
{
    uint8_t unk00[0x8];
    uint8_t value; // 0x08
};

// Returns the address of the member at offset 0x8.
uint8_t* BSTScatterTableDefaultKVStorage_QValue_BGSStaticCollection(Object* object)
{
    return &object->value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSStaticCollection

// @f4 0x140305130
namespace ns_BSTScatterTableEntry_QValue_BGSStaticCollection {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSStaticCollection(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSStaticCollection

// @f4 0x140305140
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSStaticCollection {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSStaticCollection_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_BGSStaticCollection(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BGSStaticCollection_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSStaticCollection
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140305270
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection_RootFacade_HandleArray {
// BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection_RootFacade_HandleArray: drops one reference to a shared array block. The last reference clears the
// array, tears down its count and allocator, and returns the block to the pool.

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

struct ArrayAllocator
{
    void* data;
    unsigned int capacity;
};

struct ArrayCount
{
    unsigned int size;
};

void BSTArrayHeapAllocator_dtor(ArrayAllocator* a_alloc);
void BSTArrayBase_dtor(ArrayCount* a_count);

struct SharedArray
{
    ArrayAllocator alloc;
    ArrayCount count;
};

void BSTArray_Clear_BGSStaticCollection(SharedArray* a_array, bool a_freeMemory);

struct SharedArrayBlock
{
    volatile long refCount;
    SharedArray array;
};

void BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection_RootFacade_HandleArray(SharedArrayBlock* a_block)
{
    if (a_block && _InterlockedDecrement(&a_block->refCount) == 0) {
        BSTArray_Clear_BGSStaticCollection(&a_block->array, true);
        BSTArrayBase_dtor(&a_block->array.count);
        BSTArrayHeapAllocator_dtor(&a_block->array.alloc);
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, a_block, 0);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection_RootFacade_HandleArray

// @f4 0x1403052e0
namespace ns_BSTHashMapBase_Remove_BGSStaticCollection {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSStaticCollection(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSStaticCollection(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSStaticCollection(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSStaticCollection

// @f4 0x140305330
namespace ns_BSTScatterTableKernel_Remove_BGSStaticCollection {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSStaticCollection(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSStaticCollection(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSStaticCollection(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSStaticCollection

// @f4 0x140305350
namespace ns_BSSimpleList_BGSStaticCollection_REF_COL_DATA_RemoveAll {
// src: PC_PDB_2019 0x140305350

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; return *this; }

    float x;
    float y;
    float z;

};

// NiPoint3::ZERO (built at startup)
extern const NiPoint3 NiPoint3_ZERO_2;

class BGSStaticCollection
{
public:
    struct REF_COL_DATA
    {
        REF_COL_DATA() : kLocation(NiPoint3_ZERO_2), kAngle(NiPoint3_ZERO_2), fScale(-1.0f) {}

        NiPoint3 kLocation;
        NiPoint3 kAngle;
        float    fScale;
    };
};

void BSSimpleList_BGSStaticCollection_REF_COL_DATA_scalar_deleting_dtor(BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apNode, unsigned int auiFlags);

// BSSimpleList<BGSStaticCollection::REF_COL_DATA>::RemoveAll (member of the shared template, written free)
void BSSimpleList_BGSStaticCollection_REF_COL_DATA_RemoveAll(BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apList, void (*apDeallocateFn)(BSSimpleList<BGSStaticCollection::REF_COL_DATA>*, void*), void* apArg)
{
    while (apList->m_pkNext)
    {
        BSSimpleList<BGSStaticCollection::REF_COL_DATA>* pNext = apList->m_pkNext->m_pkNext;
        apList->m_pkNext->m_pkNext = 0;
        if (apDeallocateFn)
            apDeallocateFn(apList->m_pkNext, apArg);
        else if (apList->m_pkNext)
            BSSimpleList_BGSStaticCollection_REF_COL_DATA_scalar_deleting_dtor(apList->m_pkNext, 1);
        apList->m_pkNext = pNext;
    }
    apList->m_item = BGSStaticCollection::REF_COL_DATA();
}
}   // namespace ns_BSSimpleList_BGSStaticCollection_REF_COL_DATA_RemoveAll

// @f4 0x140305410
namespace ns_BSTObjectArena_RemoveHeadPage_BGSStaticCollection {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BGSStaticCollection(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BGSStaticCollection

// @f4 0x140305490
namespace ns_BSTObjectArena_RemoveHeadPage_BGSStaticCollection_2 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BGSStaticCollection_2(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BGSStaticCollection_2

// @f4 0x140305510
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
struct Node
{
    uint8_t unknown000[0x80];
    Node* parent;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    Node* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(Object* object, bool removeNow)
{
    Node** headLink = &object->head;
    Node* head = *headLink;
    Node* parent = head->parent;
    if (head == object->tail)
    {
        object->headLink = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, head);
        *headLink = parent;
    }
    else
    {
        Node* stored = object->unknown020;
        head->parent = stored;
        Node* previousHead = *headLink;
        *headLink = parent;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x140305590
namespace ns_BSTScatterTableBase_RemoveImpl_BGSStaticCollection {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt_BGSStaticCollection(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName(HashedNameTable* table, const char** name)
{
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *name, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSStaticCollection(table, table->buckets, hash, name, &inserted);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSStaticCollection

// @f4 0x1403055e0
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_RequestUserCreate {
struct Resource;
struct ResourceKey;
struct ResourceCache;
struct ResourcePtr
{
    Resource* resource;
};

typedef void (*ResourceInitializer)(Resource* resource);

Resource* BSResource_REntryCache_Acquire_BGSGrassManager(ResourceCache* cache, const ResourceKey& key, ResourceInitializer initialize);
void BSResource_REntryCache_NoOpFunctor_BGSGrassManager(Resource* resource);
ResourcePtr* BSResource_RHandleType_operator_assign_BGSGrassManager_2(ResourcePtr* pointer, Resource* replacement);
uint32_t BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResource_EntryBase(Resource* resource);

struct ResourceManager
{
    ResourceCache* Cache()
    {
        const size_t cacheOffset = 0x180;
        return reinterpret_cast<ResourceCache*>(reinterpret_cast<char*>(this) + cacheOffset);
    }

    uint32_t BSResource_EntryDB_BSModelDB_DBTraits_RequestUserCreate(const ResourceKey& key, ResourcePtr& output);
};

uint32_t ResourceManager::BSResource_EntryDB_BSModelDB_DBTraits_RequestUserCreate(const ResourceKey& key, ResourcePtr& output)
{
    const uint32_t missingResource = 8;
    uint32_t status = missingResource;
    Resource* resource = BSResource_REntryCache_Acquire_BGSGrassManager(Cache(), key, BSResource_REntryCache_NoOpFunctor_BGSGrassManager);
    if (resource)
    {
        if (output.resource == resource)
            BSResource_RHandleType_operator_assign_BGSGrassManager_2(&output, 0);
        status = BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResource_EntryBase(resource);
    }
    BSResource_RHandleType_operator_assign_BGSGrassManager_2(&output, resource);
    return status;
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_RequestUserCreate

// @f4 0x140305650
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve {
struct PoolBlock
{
    void* items[32];
    PoolBlock* next;
};

struct BlockPool
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock** tailLink;
    PoolBlock* current;
    PoolBlock* freeList;
    void** cursor;
    PoolBlock* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x1403056e0
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve {
struct PoolBlock
{
    void* items[32];
    PoolBlock* next;
};

struct BlockPool
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock** tailLink;
    PoolBlock* current;
    PoolBlock* freeList;
    void** cursor;
    PoolBlock* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x140305770
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Reserve {
struct PoolBlock
{
    void* items[32];
    PoolBlock* next;
};

struct BlockPool
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock** tailLink;
    PoolBlock* current;
    PoolBlock* freeList;
    void** cursor;
    PoolBlock* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x140305800
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_Reserve {
// One 32-entry block of a ChunkedQueue.
struct ChunkedQueueBlock {
    uint32_t items[32];
    ChunkedQueueBlock* next;
};

// The block allocator at the start of the queue.
struct ChunkedQueueAllocator {
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    char unknown00[0x10];
};

// A queue of 4-byte entries stored in linked fixed-size blocks, with a free list of recycled blocks.
struct ChunkedQueue {
    ChunkedQueueAllocator allocator;
    ChunkedQueueBlock** tailLink;
    ChunkedQueueBlock* writeBlock;
    ChunkedQueueBlock* freeBlocks;
    uint32_t* writePos;
    ChunkedQueueBlock* headBlock;
    uint32_t count;

    uint32_t* AddEntry();
};

// src: reasoned name (reserves the next entry, starting a new block when the current one is full)
uint32_t* ChunkedQueue::AddEntry()
{
    if (!writeBlock || writePos == writeBlock->items + 32) {
        ChunkedQueueBlock* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<ChunkedQueueBlock*>(allocator.BSTObjectArenaScrapAlloc_Allocate(sizeof(ChunkedQueueBlock)));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        writeBlock = block;
        writePos = block->items;
        if (!headBlock)
            headBlock = block;
    }
    ++count;
    return writePos++;
}
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x1403058a0
namespace ns_BSTScatterTableKernel_SetAt_BGSStaticCollection_2 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSStaticCollection(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSStaticCollection_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSStaticCollection(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSStaticCollection_2

// @f4 0x1403059f0
namespace ns_BSTScatterTableBase_SetAtImpl_TESBoundObject_BSSimpleList_BGSStaticCollection_REF_COL_DATA {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSStaticCollection(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSStaticCollection(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESBoundObject_BSSimpleList_BGSStaticCollection_REF_COL_DATA(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSStaticCollection(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSStaticCollection(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESBoundObject_BSSimpleList_BGSStaticCollection_REF_COL_DATA

// @f4 0x140305ba0
namespace ns_std_Func_class_Tidy_BGSStaticCollection {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BGSStaticCollection(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BGSStaticCollection

// @f4 0x140305bd0
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_begin_BGSStaticCollection {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_begin_BGSStaticCollection(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_begin_BGSStaticCollection

// @f4 0x1429c26b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection

// @f4 0x1429c26c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection_2

// @f4 0x1429c26d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection_3

// @f4 0x1429c26e0
namespace ns_init_BGSStaticCollection_RootFacade_ms_RTTI {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void NiRTTI_ctor(void* object, const char* name, void* data);

extern unsigned char BGSStaticCollection_RootFacade_ms_RTTI[];
extern unsigned char BSFadeNode_ms_RTTI[];

void init_BGSStaticCollection_RootFacade_ms_RTTI()
{
    NiRTTI_ctor(BGSStaticCollection_RootFacade_ms_RTTI, "BSFadeNode", BSFadeNode_ms_RTTI);
}
}   // namespace ns_init_BGSStaticCollection_RootFacade_ms_RTTI

// @f4 0x1429c2700
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSStaticCollection {
extern unsigned char EmptyIdentifierSC_BGSStaticCollection[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSStaticCollection()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSStaticCollection, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSStaticCollection

// @f4 0x1429c2710
namespace ns_init_bCombineStaticCollectionArtOnClone {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bCombineStaticCollectionArtOnClone_2;   // INISetting "bCombineStaticCollectionArtOnClone:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bCombineStaticCollectionArtOnClone();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bCombineStaticCollectionArtOnClone:General": registers it with the INISettingCollection.
// src: STRING "bCombineStaticCollectionArtOnClone:General" (the key of the setting at bCombineStaticCollectionArtOnClone_2)
void InitINISetting_bCombineStaticCollectionArtOnClone_General()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bCombineStaticCollectionArtOnClone_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bCombineStaticCollectionArtOnClone);
}
}   // namespace ns_init_bCombineStaticCollectionArtOnClone

// @f4 0x1429c2770
namespace ns_init_bMergeSCOLHavokShapes {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bMergeSCOLHavokShapes;   // INISetting "bMergeHavokShape:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bMergeSCOLHavokShapes();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bMergeHavokShape:General": registers it with the INISettingCollection.
// src: STRING "bMergeHavokShape:General" (the key of the setting at bMergeSCOLHavokShapes)
void InitINISetting_bMergeHavokShape_General()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bMergeSCOLHavokShapes);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bMergeSCOLHavokShapes);
}
}   // namespace ns_init_bMergeSCOLHavokShapes

// @f4 0x1429c27d0
namespace ns_init_bUsePreCreatedSCOL {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bUsePreCreatedSCOL_2;   // INISetting "bUsePreCreatedSCOL:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUsePreCreatedSCOL();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUsePreCreatedSCOL:General": registers it with the INISettingCollection.
// src: STRING "bUsePreCreatedSCOL:General" (the key of the setting at bUsePreCreatedSCOL_2)
void InitINISetting_bUsePreCreatedSCOL_General()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUsePreCreatedSCOL_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bUsePreCreatedSCOL);
}
}   // namespace ns_init_bUsePreCreatedSCOL

// @f4 0x1429c2830
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSStaticCollection {
extern float fHk2BSScaleSC_BGSStaticCollection;
extern float fBS2HkScaleSC_BGSStaticCollection;

float init_bhkConvert_fBS2HkScaleSC_BGSStaticCollection()
{
    fBS2HkScaleSC_BGSStaticCollection = 1.0f / fHk2BSScaleSC_BGSStaticCollection;
    return 1.0f / fHk2BSScaleSC_BGSStaticCollection;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSStaticCollection

// @f4 0x1429c2850
namespace ns_init_sStaticCollFactory {
extern void* sStaticCollFactory;
extern void* ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sStaticCollFactory();
int atexit_atonexit(void (*apFunc)());

void init_sStaticCollFactory()
{
	IFormFactory_RegisterFormFactory(0x25, &sStaticCollFactory);
	sStaticCollFactory = ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_vftable;
	atexit_atonexit(atexit_sStaticCollFactory);
}
}   // namespace ns_init_sStaticCollFactory

// @f4 0x1429c2880
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSStaticCollection {
extern "C" float fBS2HkScaleSC_BGSStaticCollection;
extern "C" float vBS2HkScaleSC_BGSStaticCollection;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSStaticCollection;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSStaticCollection;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSStaticCollection()
{
    float v = fBS2HkScaleSC_BGSStaticCollection;
    vBS2HkScaleSC_BGSStaticCollection = v;
    vBS2HkScaleSC_m128_f32_1_BGSStaticCollection = v;
    vBS2HkScaleSC_m128_f32_2_BGSStaticCollection = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSStaticCollection

// @f4 0x1429c28b0
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSStaticCollection {
extern "C" float fHk2BSScaleSC_BGSStaticCollection;
extern "C" float vHk2BSScaleSC_BGSStaticCollection;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSStaticCollection;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSStaticCollection;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSStaticCollection()
{
    float v = fHk2BSScaleSC_BGSStaticCollection;
    vHk2BSScaleSC_BGSStaticCollection = v;
    vHk2BSScaleSC_m128_f32_1_BGSStaticCollection = v;
    vHk2BSScaleSC_m128_f32_2_BGSStaticCollection = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSStaticCollection

// @f4 0x142b63610
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection

// @f4 0x142b63620
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection_2

// @f4 0x142b63630
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStaticCollection_3

// @f4 0x142b63640
namespace ns_atexit_bCombineStaticCollectionArtOnClone {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bCombineStaticCollectionArtOnClone:General".
extern SettingT<INISettingCollection> bCombineStaticCollectionArtOnClone_2;

// Exit-time destructor of the INI setting "bCombineStaticCollectionArtOnClone:General".  src: STRING "bCombineStaticCollectionArtOnClone:General" (the setting's key)
void DestroyINISetting_bCombineStaticCollectionArtOnClone_General()
{
    bCombineStaticCollectionArtOnClone_2.~SettingT();
}
}   // namespace ns_atexit_bCombineStaticCollectionArtOnClone

// @f4 0x142b63680
namespace ns_atexit_bMergeSCOLHavokShapes {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bMergeHavokShape:General".
extern SettingT<INISettingCollection> bMergeSCOLHavokShapes;

// Exit-time destructor of the INI setting "bMergeHavokShape:General".  src: STRING "bMergeHavokShape:General" (the setting's key)
void DestroyINISetting_bMergeHavokShape_General()
{
    bMergeSCOLHavokShapes.~SettingT();
}
}   // namespace ns_atexit_bMergeSCOLHavokShapes

// @f4 0x142b636c0
namespace ns_atexit_bUsePreCreatedSCOL {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUsePreCreatedSCOL:General".
extern SettingT<INISettingCollection> bUsePreCreatedSCOL_2;

// Exit-time destructor of the INI setting "bUsePreCreatedSCOL:General".  src: STRING "bUsePreCreatedSCOL:General" (the setting's key)
void DestroyINISetting_bUsePreCreatedSCOL_General()
{
    bUsePreCreatedSCOL_2.~SettingT();
}
}   // namespace ns_atexit_bUsePreCreatedSCOL
