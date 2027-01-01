// Functions of game/script/eventhandlers/BGSGameScriptSoundCallbackMgr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "shared/HashMap.h"
#include "shared/InstancePool.h"
#include "shared/PoolState.h"
#include "BSTArray_inst.h"
#include "shared/ScatterEntry.h"
#include "enums/BSStorageDefs.h"

// @f4 0x141355b00  game/script/eventhandlers/BGSGameScriptSoundCallbackMgr.cpp:151
namespace ns_GameScript_SoundCallbackMgr_ctor {
// Empty scatter table stored in the callback manager. Only its footprint and the
// fields the constructor clears are needed here.
// src: PDB 1.10.155 BSTScatterTable<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,...>,...>
struct BSTDefaultScatterTable
{
    char gapKernel;                 // 0x20
    unsigned int uiSize;            // 0x24
    unsigned int uiFree;            // 0x28
    unsigned int uiLastFree;        // 0x2c
    void* pTerminator;              // 0x30
    char gapAllocator;              // 0x38
    void* pTable;                   // 0x40
};

namespace GameScript
{

// Script sound callback manager singleton. src: PDB 1.10.155 GameScript::SoundCallbackMgr
struct SoundCallbackMgr
{
    const unsigned char* vftable;   // 0x00
    char gap8[4];                   // 0x08
    volatile BSSpinLock kWaitingOnSoundFinishedLock;       // 0x0c
    char gap14[0xc];                // 0x14
    BSTDefaultScatterTable waitingSounds;     // 0x20

    SoundCallbackMgr();             // src: PDB 1.10.155 GameScript::SoundCallbackMgr::SoundCallbackMgr
};

// Singleton instance slot. src: PDB 1.10.155 BSTSingletonSDMBase<...>::QInstancePtr::pinstanceS
extern SoundCallbackMgr* BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr;

// Class vftable. src: PDB 1.10.155 GameScript::SoundCallbackMgr::`vftable'
extern const unsigned char GameScript_SoundCallbackMgr_vftable[];

// Shared empty-table terminator. src: PDB 1.10.155 BSTScatterTableKernel<...>::QTerminatorAddr::deadbeef
extern unsigned char BSTScatterTableKernel_deadbeef_SoundMgrInternal[];

SoundCallbackMgr::SoundCallbackMgr()
{
    unsigned __int64* past = (unsigned __int64*)this + 1;
    if (past != nullptr)
        BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr = (SoundCallbackMgr*)(past - 1);
    else
        BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr = nullptr;
    vftable = GameScript_SoundCallbackMgr_vftable;
    kWaitingOnSoundFinishedLock.owningThread = 0;
    kWaitingOnSoundFinishedLock.lockCount = 0;
    (void)kWaitingOnSoundFinishedLock;
    waitingSounds.uiSize = 0;
    waitingSounds.uiFree = 0;
    waitingSounds.pTerminator = BSTScatterTableKernel_deadbeef_SoundMgrInternal;
    waitingSounds.uiLastFree = 0;
    waitingSounds.pTable = nullptr;
}

} // namespace GameScript
}   // namespace ns_GameScript_SoundCallbackMgr_ctor

// @f4 0x141355b60  game/script/eventhandlers/BGSGameScriptSoundCallbackMgr.cpp:155
namespace ns_GameScript_SoundCallbackMgr_dtor {
// GameScript_SoundCallbackMgr_dtor: GameScript::SoundCallbackMgr destructor body: clears the callback table
// (running BSTScatterTableKernel_NoOpFunctor_SoundMgrInternal on each entry) and drops the global instance pointer.

namespace GameScript
{
    class SoundCallbackMgr;
}

struct SoundCallbackTable
{
    void BSTScatterTableBase_KillTable_SoundMgrInternal(void (*a_callback)(void*), bool a_clear);
};

void BSTScatterTableKernel_NoOpFunctor_SoundMgrInternal(void* a_entry);

extern GameScript::SoundCallbackMgr* BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr;

namespace GameScript
{
    class SoundCallbackMgr
    {
    public:
        virtual ~SoundCallbackMgr() {}

        void GameScript_SoundCallbackMgr_dtor();

        unsigned char pad08[0x18];
        SoundCallbackTable callbacks;
    };
}

void GameScript::SoundCallbackMgr::GameScript_SoundCallbackMgr_dtor()
{
    this->GameScript::SoundCallbackMgr::~SoundCallbackMgr();
    callbacks.BSTScatterTableBase_KillTable_SoundMgrInternal(BSTScatterTableKernel_NoOpFunctor_SoundMgrInternal, true);
    BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr = 0;
}
}   // namespace ns_GameScript_SoundCallbackMgr_dtor

// @f4 0x141355e40  game/script/eventhandlers/BGSGameScriptSoundCallbackMgr.cpp:169
namespace ns_GameScript_SoundCallbackMgr_SaveGame {
enum StorageError { Written, NoSpace };
typedef unsigned __int64 StorageSize;
struct MemoryManager_AutoScrapBuffer {
  char *pPtr;
  char *data() const { return pPtr; }
};
struct StreamBuffer {
  StorageSize Capacity;
  MemoryManager_AutoScrapBuffer Buffer;
  char *pHead;
  StorageSize used() const { return pHead - Buffer.data(); }
  StorageSize remaining() const { return Capacity - used(); }
  void rewind() { pHead = Buffer.data(); }
};
struct BSStorage;
extern StorageError BSStorage_PrepareStreamBuffer(BSStorage *, StorageSize);
struct BSStorage {
  virtual ~BSStorage();
  virtual StorageSize getSize() const = 0;
  virtual StorageSize getPosition() const = 0;
  virtual StorageError seek(StorageSize, unsigned) const = 0;
  virtual StorageError read(StorageSize, void *) const = 0;
  virtual StorageError write(StorageSize, const void *) = 0;
  unsigned refs, flags;
  StreamBuffer *buffer;
  bool buffered;
  template <class T> StorageError put(T value) {
    StorageError error;
    if (buffered && buffer) {
      error = BSStorage_PrepareStreamBuffer(this, sizeof(T));
      if (error == Written) {
        StreamBuffer *active = buffer;
        *reinterpret_cast<T *>(active->pHead) = value;
        active->pHead += sizeof(T);
      }
    } else {
      error = write(sizeof(T), &value);
    }
    return error;
  }
};

struct StoredValue {
  void *header;
  void *payload;
};
struct Entry {
  unsigned key;
  StoredValue *value;
  Entry *next;
};
struct SoundCallbackMgr;
struct Iterator {
  enum Position { First, End };
  Iterator(const SoundCallbackMgr &table, Position position);
  Entry *entry;
  Entry *limit;
  ~Iterator() {}
  bool atOccupiedOrEnd() const { return entry >= limit || entry->next != 0; }
  void skip() {
    while (!atOccupiedOrEnd()) {
      ++entry;
    }
  }
  Iterator &operator++() {
    do {
      ++entry;
    } while (entry < limit && !entry->next);
    return *this;
  }
  Entry *operator->() const { return entry; }
  bool operator!=(const Iterator &other) const { return entry != other.entry; }
};

struct SoundCallbackMgr {
  void *methods;
  unsigned refs;
  BSSpinLock lock;
  unsigned state;
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
    bool SaveGame(BSStorage& output);
};
inline Iterator::Iterator(const SoundCallbackMgr &t, Position position)
    : entry(0), limit(0) {
  if (position == First) {
    if (t.entries) {
      limit = t.entries + t.capacity;
      entry = t.entries;
      skip();
    }
  } else {
    entry = t.entries ? t.entries + t.capacity : 0;
    limit = entry;
  }
}

extern void BSSpinLock_Lock(BSSpinLock *, const char *);
struct ScopedLock {
  BSSpinLock *lock;
  ScopedLock(BSSpinLock &object) : lock(&object) { BSSpinLock_Lock(lock, 0); }
  void release() {
    if (lock) {
      long n = lock->lockCount;
      long left = n - 1;
      if (!left) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long *)&lock->lockCount, left, n);
      } else
        _InterlockedDecrement((long *)&lock->lockCount);
    }
  }
};
inline StorageError flush(BSStorage *output) {
  StorageError error = Written;
  if (output->buffer->used()) {
    output->buffered = false;
    error =
        output->write(output->buffer->used(), output->buffer->Buffer.data());
    output->buffered = true;
    output->buffer->rewind();
  }
  return error;
}
extern bool GameScript_SaveSuspendedScriptArray(BSStorage *, void *const *);
bool SoundCallbackMgr::SaveGame(BSStorage& output) {
  ScopedLock locker(lock);
  bool success = output.put(capacity - freeCount) == Written;
  if (success) {
    bool completed = true;
    Iterator current(*this, Iterator::First);
    Iterator end(*this, Iterator::End);
    enum VisitResult { Stop, Continue };
    VisitResult action = Continue;
    auto reserve = [&output](StorageSize count) -> StorageError {
      StorageError error = Written;
      if (output.buffer->remaining() < count) {
        error = flush(&output);
        if (error == Written && output.buffer->remaining() < count)
          error = NoSpace;
      }
      return error;
    };
    while (current != end && action == Continue) {

      bool entryWritten;
      if (completed) {
        unsigned value = current->key;
        StorageError error = Written;
        if (output.buffered && output.buffer) {
          error = reserve(sizeof(value));
          if (error == Written) {
            StreamBuffer *active = output.buffer;
            *reinterpret_cast<unsigned *>(active->pHead) = value;
            active->pHead += sizeof(value);
          }
        } else
          error = output.write(sizeof(value), &value);
        entryWritten = error == Written && current->value &&
                       GameScript_SaveSuspendedScriptArray(&output, &current->value->payload);
      } else
        entryWritten = false;
      completed = entryWritten;
      action = completed ? Continue : Stop;
      ++current;
    }
    success = completed;
  }
  locker.release();
  return success;
}
}   // namespace ns_GameScript_SoundCallbackMgr_SaveGame

// @f4 0x1413565c0  game/script/eventhandlers/BGSGameScriptSoundCallbackMgr.cpp:162
namespace ns_GameScript_SoundCallbackMgr_SoundCompletionCallback {
void GameScript_SoundCallbackMgr_SoundCompletionCallback(void* soundId, bool completed);

namespace GameScript {
class SoundCallbackMgr
{
    friend void ns_GameScript_SoundCallbackMgr_SoundCompletionCallback::GameScript_SoundCallbackMgr_SoundCompletionCallback(void* soundId, bool completed);
private:
    void HandleSoundCompletion(unsigned int soundId, bool completed);
};
}
extern GameScript::SoundCallbackMgr* BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr;     // the sound callback manager

// Completion callback given to BSSoundHandle: the user data is the id of the sound.
void GameScript_SoundCallbackMgr_SoundCompletionCallback(void* apContext, bool abSucceeded)
{
    BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr->HandleSoundCompletion(static_cast<unsigned int>(reinterpret_cast<uintptr_t>(apContext)), abSucceeded);
}
}   // namespace ns_GameScript_SoundCallbackMgr_SoundCompletionCallback

// @f4 0x1413565e0  game/script/eventhandlers/BGSGameScriptSoundCallbackMgr.cpp:52
namespace ns_GameScript_SoundMgrInternal_WaitingOnSoundScripts_ResumeAllScripts {
struct WaitingOnSoundScripts;
struct Object2;
struct IVirtualMachine;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct WaitingOnSoundScripts
{
    uint8_t pad0[0x8];
    Object5* kScripts_pBuffer;
    uint8_t pad10[0x8];
    unsigned int kScripts_iSize;
    void ResumeAllScripts(void* apArg2);
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    IVirtualMachine* m8;
};

struct IVirtualMachine
{
    virtual void unk0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void unkb0();
    virtual void unkb8();
    virtual void CreateStruct();
    virtual void unkc8();
    virtual void unkd0();
    virtual void BindNativeMethod();
    virtual void unke0();
    virtual void unke8();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void unk128();
    virtual void unk130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void unk168();
    virtual void unk170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent(int, void*);
};

struct Object4
{
    uint8_t pad0[0x10];
    int m10;
};

struct Object5
{
    uint8_t pad0[0x8];
    void* pVM;
};

struct Object6
{
    Object7* m0;
};

struct Object7
{
    virtual void unk0(int);
    int uiRefCount;
};


void BSTArrayHeapAllocator_Deallocate(Object4*);

void WaitingOnSoundScripts::ResumeAllScripts(void* akRetVal)
{
    for (unsigned int uicurScript = 0; uicurScript < kScripts_iSize; ++uicurScript)
    {
        Object2* pscript = (Object2*)((uint8_t*)kScripts_pBuffer + (((unsigned __int64)uicurScript) << 4));
        pscript->m8->ReturnFromLatent(pscript->m0, akRetVal);
    }
    Object6* value12 = (Object6*)kScripts_pBuffer;
    Object4* value13 = (Object4*)&kScripts_pBuffer;
    unsigned __int64 value14 = (unsigned __int64)this;
    if (kScripts_pBuffer != 0)
    {
        Object4* sub2 = (Object4*)&kScripts_pBuffer;
        Object6* value10 = (Object6*)kScripts_pBuffer;
        unsigned __int64 value11 = (unsigned __int64)this;
        if (sub2->m10 != 0)
        {
            void* value5 = &kScripts_pBuffer->pVM;
            int value6 = sub2->m10;
            Object6* cur2 = (Object6*)value5;
            unsigned __int64 cur3 = (unsigned int)value6;
            do
            {
                if (cur2->m0 != 0)
                {
                    Object7* value9 = cur2->m0;
                    if (_InterlockedDecrement((long*)&cur2->m0->uiRefCount) == 0)
                    {
                        value9->unk0(1);
                    }
                }
                cur2 = (Object6*)((uint8_t*)cur2 + 0x10);
                cur3 = cur3 - 1;
            } while ((cur3) != 0);
            value10 = cur2;
            value11 = cur3;
        }
        BSTArrayHeapAllocator_Deallocate(sub2);
        sub2->m10 = 0;
        value12 = value10;
        value13 = sub2;
        value14 = value11;
    }
}
}   // namespace ns_GameScript_SoundMgrInternal_WaitingOnSoundScripts_ResumeAllScripts

// @f4 0x1413566c0  bscore/BSTScatterTable.h:606
// src: PDB 1.10.155 name BSTScatterTableKernel::ConditionalRemoveAt.
struct HandleMapEntry
{
    uint32_t Key;
    uint32_t pad04;
    void* Value;
    HandleMapEntry* pNext;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_dtor_SoundMgrInternal(HandleMapEntry* entry, int flags);

// description (ours): (removes the entry with the given key from a chained hash map)
bool BSTScatterTableKernel_ConditionalRemoveAt_AlwaysMatchFunctor(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* pentry = &entries[hash & (map->capacity - 1)];
        if (pentry->pNext) {
            HandleMapEntry* previous = 0;
            do {
                if (pentry->Key == *key) {
                    removed = true;
                    HandleMapEntry* pfree = pentry->pNext;
                    if (pfree == map->sentinel) {
                        if (previous)
                            previous->pNext = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_dtor_SoundMgrInternal(pentry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_dtor_SoundMgrInternal(pentry, 0);
                        memcpy_s(pentry, sizeof(HandleMapEntry), pfree, sizeof(HandleMapEntry));
                        pfree->pNext = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != map->sentinel);
        }
    }
    return removed;
}

// @f4 0x1413567c0  bscore/BSTScatterTable.h:1520
int GameScript_SoundMgrInternal_SaveSoundCallbacksFunctor_operator_call(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
void BSTScatterTableBase_ForEachImpl_SoundMgrInternal(EntryTable* table, void* context)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = GameScript_SoundMgrInternal_SaveSoundCallbacksFunctor_operator_call(context, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
}

// @f4 0x141356860  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptSoundCallbackMgr {
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t unk04;
    uint8_t Value[0x8];
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint8_t unk08[0x8];
    BSTScatterTableEntry* pTerminator;
};

struct Result;

void BSTSmartPointer_operator_assign_SoundMgrInternal(Result* result, void* value);

// Finds the key in the hash table and, when present, copies its value into result.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptSoundCallbackMgr(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey,
                   Result* aValue)
{
    BSTScatterTableEntry* found = nullptr;
    if (apTable) {
        BSTScatterTableEntry* entry = &apTable[auiHashValue & (table->uiSize - 1)];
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
        BSTSmartPointer_operator_assign_SoundMgrInternal(aValue, found->Value);
    return present;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptSoundCallbackMgr

// @f4 0x1413568d0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SoundMgrInternal {
extern "C" void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct BSTScatterTableBase {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t unk10[0x10];
    void* pTable;
};

struct Entry {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct Ref {
    volatile long refCount;
};

extern "C" uint32_t BSTScatterTableBase_KillTable_SoundMgrInternal(BSTScatterTableBase* self, void (*aFunctor)(void*, void**), uint8_t abFreeMemory)
{
    void* pentry = self->pTable;
    uint32_t r14 = 0;
    uint8_t r12 = abFreeMemory;
    if (pentry != nullptr) {
        for (uint32_t uisize = self->uiSize; uisize-- != 0;) {
            Entry* entry = reinterpret_cast<Entry*>(pentry);
            if (entry->unk10 != nullptr) {
                aFunctor(entry, &entry->unk08);
                void* rbx = entry->unk08;
                entry->unk10 = nullptr;
                if (rbx != nullptr) {
                    if (_InterlockedDecrement(&reinterpret_cast<Ref*>(rbx)->refCount) == 0) {
                        BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(reinterpret_cast<uint8_t*>(rbx) + 8);
                        if (MemoryManager_Instance_uiinitFence != 2) {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
                    }
                }
            }
            pentry = reinterpret_cast<uint8_t*>(pentry) + 0x18;
        }
        if (r12 != 0) {
            void* rbx = self->pTable;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
            self->uiSize = r14;
            self->pTable = nullptr;
        }
    } else {
        self->uiSize = r14;
    }
    uint32_t eax = self->uiSize;
    self->uiFree = eax;
    self->uiLastFree = eax;
    return eax;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SoundMgrInternal

// @f4 0x1413569e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptSoundCallbackMgr {
struct WaitingOnSoundScripts {
    volatile long uiRefCount;
    uint32_t unk04;
    uint64_t member08;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(uint64_t* m);
}

struct BSTSmartPointer {
    WaitingOnSoundScripts* pPtr;

    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        WaitingOnSoundScripts* old = pPtr;
        WaitingOnSoundScripts* p = other.pPtr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->uiRefCount);
            }
            pPtr = p;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0) {
                BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(&old->member08);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (other.pPtr) {
            _InterlockedIncrement(&other.pPtr->uiRefCount);
        }
    }
};

struct BSTScatterTableEntry {
    uint32_t Key;
    BSTSmartPointer Value;
    BSTScatterTableEntry* pNext;

    BSTScatterTableEntry(const uint32_t& newKey, const BSTSmartPointer& newValue, BSTScatterTableEntry* nextEntry)
        : Key(newKey), Value(newValue), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_SoundMgrInternal(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;

    bool SetAt(BSTScatterTableEntry* entries, uint32_t hash, const uint32_t* key, const BSTSmartPointer* value);
};

// src: PC_PDB_2019 0x1413569e0
bool ScatterTable::SetAt(BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const BSTSmartPointer* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_SoundMgrInternal(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, phead->Key, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, *aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptSoundCallbackMgr

// @f4 0x141356bc0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptSoundCallbackMgr {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptSoundCallbackMgr(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_SoundMgrInternal(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptSoundCallbackMgr(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptSoundCallbackMgr(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_SoundMgrInternal(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptSoundCallbackMgr

// @f4 0x141356e30  game/script/eventhandlers/BGSGameScriptSoundCallbackMgr.cpp:25
// The BSTArray constructors, called by placeholder as BSTArray.h says (not declared there yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_ctor(BSTArrayBase* a_array);

// A BSTArray: its heap block and its count, each built by its own constructor.
struct Array
{
	BSTArrayHeapAllocator m_allocator;  // 00
	BSTArrayBase          m_base;       // 10

	Array* Init()
	{
		BSTArrayHeapAllocator_ctor(&m_allocator);
		BSTArrayBase_ctor(&m_base);
		return this;
	}
};

// A 32-bit value followed by a BSTArray.
struct CountedArray
{
	int32_t         uiRefCount;  // 00
	Array kScripts;  // 08

	CountedArray* GameScript_SoundMgrInternal_WaitingOnSoundScripts_ctor();
};

// Constructor: the value cleared, then the empty array.
CountedArray* CountedArray::GameScript_SoundMgrInternal_WaitingOnSoundScripts_ctor()
{
	uiRefCount = 0;
	kScripts.Init();
	return this;
}

// @f4 0x141356ee0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_SoundMgrInternal {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableDefaultKVStorage_dtor_SoundMgrInternal(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor((value1 + 0x8));
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_SoundMgrInternal

// @f4 0x141356f40  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_SoundMgrInternal {
// BSTScatterTableEntry_dtor_SoundMgrInternal: clears the cached pointer and drops the shared block's reference; the last
// reference tears down the payload and returns the block to the small-block pool.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct SharedPayload
{
    void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor();
};

struct WaitingOnSoundScripts
{
    long uiRefCount;
    unsigned char pad04[0x4];
    SharedPayload payload;
};

struct BSTScatterTableEntry
{
    void BSTScatterTableEntry_dtor_SoundMgrInternal();

    void* unk00;
    WaitingOnSoundScripts* Value;
    void* pNext;
};

void BSTScatterTableEntry::BSTScatterTableEntry_dtor_SoundMgrInternal()
{
    WaitingOnSoundScripts* shared = Value;
    pNext = 0;
    if (shared && _InterlockedDecrement(&shared->uiRefCount) == 0) {
        shared->payload.BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor();
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, shared, 0);
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_SoundMgrInternal

// @f4 0x141356ff0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_SoundMgrInternal {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor_SoundMgrInternal(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor((value1 + 0x8));
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTSmartPointer_dtor_SoundMgrInternal

// @f4 0x141357090  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_SoundMgrInternal {
// BSTSmartPointer_operator_assign_SoundMgrInternal: assigns one counted pointer to another: the new object gains a reference first; when the old one loses
// its last reference it is deleted (its destructor destroys its member at +8 with BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor; the memory goes back
// to the heap). The pointer and the object are private stand-ins (the count at +0); MemoryManager::Deallocate is bound
// by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct ObjectMember
{
    uint8_t unknown000[0x8];
};

void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(ObjectMember* member);   // the member's destructor

struct GameScript_SoundMgrInternal_WaitingOnSoundScripts
{
    ~GameScript_SoundMgrInternal_WaitingOnSoundScripts() { BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(&member); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long uiRefCount;
    uint8_t unknown004[0x4];
    ObjectMember member;
};

class BSTSmartPointer
{
public:
    BSTSmartPointer& BSTSmartPointer_operator_assign_SoundMgrInternal(const BSTSmartPointer& other);

    GameScript_SoundMgrInternal_WaitingOnSoundScripts* pPtr;
};

BSTSmartPointer& BSTSmartPointer::BSTSmartPointer_operator_assign_SoundMgrInternal(const BSTSmartPointer& aRhs)
{
    GameScript_SoundMgrInternal_WaitingOnSoundScripts* ptr = aRhs.pPtr;
    GameScript_SoundMgrInternal_WaitingOnSoundScripts* old = pPtr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->uiRefCount);
        pPtr = ptr;
        if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_SoundMgrInternal

// @f4 0x1413571c0  game/script/eventhandlers/BGSGameScriptSoundCallbackMgr.cpp:92
namespace ns_GameScript_SoundMgrInternal_SaveSoundCallbacksFunctor_operator_call {
// src: PC_PDB_2019 0x1413571c0
// Game/Script/EventHandlers/BGSGameScriptSoundCallbackMgr.cpp

namespace BSStorageDefs
{
    // src: PC_PDB_2019
    enum ErrorCode
    {
        kSuccess = 0
    };

    enum SeekMode
    {
    };
}

namespace BSContainer
{
    // src: PC_PDB_2019
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// src: PC_PDB_2019 (BSStorage, reduced to the stream buffer used by the inline writers)
class BSStorage
{
public:
    struct StreamBuffer
    {
        char* pStart;      // 00
        char* pEnd;        // 08
        char* pCurrent;    // 10
    };

    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(size_t auiOffset, BSStorageDefs::SeekMode aeMode) const;
    virtual BSStorageDefs::ErrorCode Read(size_t auiBytes, char* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(size_t auiBytes, const char* apBuffer);

    template <class T>
    __forceinline bool SaveData(T aData)
    {
        if (bUseStreamBuffer && pStreamBuffer)
        {
            if (PrepareStreamBuffer(sizeof(T)) != ::BSStorageDefs::NONE)
                return false;
            StreamBuffer* pBuffer = pStreamBuffer;
            *(T*)pBuffer->pCurrent = aData;
            pBuffer->pCurrent += sizeof(T);
            return true;
        }
        return Write(sizeof(T), (const char*)&aData) == BSStorageDefs::kSuccess;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t auiBytes);

public:
    uint32_t uiRefCount;            // 08
    StreamBuffer* pStreamBuffer;    // 10
    bool bUseStreamBuffer;          // 18
};


namespace GameScript
{
    struct SuspendedScript;

    bool SaveSuspendedScriptArray(BSStorage& arStorage, const BSTArray<SuspendedScript, BSTArrayHeapAllocator>& arArray);

    namespace SoundMgrInternal
    {
        // src: PC_PDB_2019
        class WaitingOnSoundScripts
        {
        public:
            uint32_t uiRefCount;                                        // 00
            BSTArray<SuspendedScript, BSTArrayHeapAllocator> Scripts;   // 08
        };
    }
}

// src: PC_PDB_2019
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};
struct BSTSmartPointerIntrusiveRefCount;

namespace GameScript
{
    namespace SoundMgrInternal
    {
        // src: PC_PDB_2019
        class SaveSoundCallbacksFunctor
        {
        public:
            BSContainer::ForEachResult operator()(unsigned int auiSoundID, const BSTSmartPointer<WaitingOnSoundScripts, BSTSmartPointerIntrusiveRefCount>& akWaiting);

            bool bSuccess;          // 00
            BSStorage& rkStorage;   // 08
        };

        BSContainer::ForEachResult SaveSoundCallbacksFunctor::operator()(unsigned int auiSoundID, const BSTSmartPointer<WaitingOnSoundScripts, BSTSmartPointerIntrusiveRefCount>& akWaiting)
        {
            bSuccess = bSuccess && rkStorage.SaveData(auiSoundID);
            bSuccess = bSuccess && akWaiting && SaveSuspendedScriptArray(rkStorage, akWaiting->Scripts);
            return bSuccess ? BSContainer::Continue : BSContainer::Stop;
        }
    }
}
}   // namespace ns_GameScript_SoundMgrInternal_SaveSoundCallbacksFunctor_operator_call

// @f4 0x141357280
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SoundMgrInternal {
class MemoryManager;

struct SharedValueArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

struct GameScript_SoundMgrInternal_WaitingOnSoundScripts {
    volatile long uiRefCount;
    SharedValueArray array;
};

struct BSTScatterTableEntry {
    void* unknown00;
    GameScript_SoundMgrInternal_WaitingOnSoundScripts* Value;
    void* pNext;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(SharedValueArray* array);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// Original: BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointer.... src: reasoned name from releasing the shared array before optionally freeing its owner.
BSTScatterTableEntry* DestroySharedValueArrayOwner(BSTScatterTableEntry* owner, uint32_t flags)
{
    GameScript_SoundMgrInternal_WaitingOnSoundScripts* control = owner->Value;
    owner->pNext = nullptr;
    if (control && _InterlockedDecrement(&control->uiRefCount) == 0) {
        BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(&control->array);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, control, false);
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owner, false);
    }
    return owner;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SoundMgrInternal

// @f4 0x141357330
namespace ns_GameScript_SoundCallbackMgr_scalar_deleting_dtor {
struct SoundCallbackMgr;

struct SoundCallbackMgr
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char GameScript_SoundCallbackMgr_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr;
void* BSTScatterTableBase_KillTable_SoundMgrInternal(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_NoOpFunctor_SoundMgrInternal();
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* GameScript_SoundCallbackMgr_scalar_deleting_dtor(SoundCallbackMgr* apArg1, int apArg2)
{
    apArg1->m0 = GameScript_SoundCallbackMgr_vftable;
    BSTScatterTableBase_KillTable_SoundMgrInternal(&apArg1->m20, BSTScatterTableKernel_NoOpFunctor_SoundMgrInternal, 1);
    BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr = 0;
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
}   // namespace ns_GameScript_SoundCallbackMgr_scalar_deleting_dtor

// @f4 0x1413573b0
namespace ns_GameScript_SoundMgrInternal_WaitingOnSoundScripts_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(void*, int);

void* GameScript_SoundMgrInternal_WaitingOnSoundScripts_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_GameScript_SoundMgrInternal_WaitingOnSoundScripts_scalar_deleting_dtor

// @f4 0x141357420  game/script/eventhandlers/BGSGameScriptSoundCallbackMgr.cpp:31
// GameScript_SoundMgrInternal_WaitingOnSoundScripts_AddWaitingScript: appends a (key, counted reference) entry to the array.

struct EntryObject
{
    virtual ~EntryObject();

    long uiRefCount;
};

struct EntryObjectPtr
{
    explicit EntryObjectPtr(EntryObject* a_object) throw() : ptr(a_object)
    {
        if (ptr) {
            _InterlockedIncrement(&ptr->uiRefCount);
        }
    }

    EntryObjectPtr(const EntryObjectPtr& a_other) throw() : ptr(a_other.ptr)
    {
        if (ptr) {
            _InterlockedIncrement(&ptr->uiRefCount);
        }
    }

    ~EntryObjectPtr() throw()
    {
        EntryObject* held = ptr;
        if (held && _InterlockedDecrement(&held->uiRefCount) == 0) {
            delete held;
        }
    }

    EntryObject* ptr;
};

struct KeyedEntry
{
    KeyedEntry(unsigned int a_key, const EntryObjectPtr& a_object) throw() : key(a_key), object(a_object) {}

    unsigned int key;
    EntryObjectPtr object;
};

struct KeyedEntryArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct KeyedEntryList
{
    void GameScript_SoundMgrInternal_WaitingOnSoundScripts_AddWaitingScript(unsigned int a_key, EntryObject* a_object);

    void* unk00;
    KeyedEntryArray entries;
};

void KeyedEntryList::GameScript_SoundMgrInternal_WaitingOnSoundScripts_AddWaitingScript(unsigned int a_key, EntryObject* a_object)
{
    if (a_object) {
        _InterlockedIncrement(&a_object->uiRefCount);
    }
    {
        KeyedEntryArray* list = &entries;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list->allocator);
        uint32_t index = list->base.AddUninitialized(functor, list->allocator.capacity, sizeof(KeyedEntry));
        KeyedEntry* entry = static_cast<KeyedEntry*>(list->allocator.data) + index;
        if (entry) {
            entry->key = a_key;
            entry->object.ptr = a_object;
            if (a_object) {
                _InterlockedIncrement(&a_object->uiRefCount);
            }
        }
    }
    if (a_object && _InterlockedDecrement(&a_object->uiRefCount) == 0) {
        delete a_object;
    }
}

// @f4 0x1413574b0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_SoundMgrInternal {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_SoundMgrInternal(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_SoundMgrInternal

// @f4 0x1413575a0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_SoundMgrInternal {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_SoundMgrInternal(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_SoundMgrInternal

// @f4 0x141357630  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptSoundCallbackMgr_2 {
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry* pTerminator;

    BSTScatterTableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptSoundCallbackMgr_2(BSTScatterTableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptSoundCallbackMgr_2(BSTScatterTableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry* presult = 0;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptSoundCallbackMgr_2

// @f4 0x141357690  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_SoundMgrInternal {
struct BSTScatterTableEntry
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry* pTable;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_SoundMgrInternal(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_SoundMgrInternal(BSTScatterTableBase* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    BSTScatterTableEntry* found = 0;
    if (table->pTable) {
        BSTScatterTableEntry* entry = &table->pTable[size_t(hash) & (table->uiSize - 1)];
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
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_SoundMgrInternal(aValue, &found->Value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_SoundMgrInternal

// @f4 0x141357730  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t Key;
    void* Value;
    UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry* pNext;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry* apTable);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    UintBSTSmartPointerGameScript_SoundMgrInternal_WaitingOnSoundScriptsBSTSmartPointerIntrusiveRefCountEntry* presult = nullptr;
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

// @f4 0x141357820  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_SoundMgrInternal {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SoundMgrInternal()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SoundMgrInternal

// @f4 0x141357830  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_QInstance_SoundCallbackMgr {
extern void* BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr;

void* BSTSingletonSDM_QInstance_SoundCallbackMgr()
{
    return BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr;
}
}   // namespace ns_BSTSingletonSDM_QInstance_SoundCallbackMgr

// @f4 0x141357840  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_SoundCallbackMgr {
extern void* BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr;

void* BSTSingletonSDMBase_QInstance_SoundCallbackMgr()
{
    return BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_SoundCallbackMgr

// @f4 0x141357850  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_SoundCallbackMgr {
extern char BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_SoundCallbackMgr() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_SoundCallbackMgr() const
{
    return &BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_SoundCallbackMgr

// @f4 0x141357860  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_SoundMgrInternal(void* value)
{
    return value;
}

// @f4 0x141357870  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_SoundMgrInternal(void* value)
{
    return value;
}

// @f4 0x141357880  bscore/bsthashmap.h:309
struct Obj {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_SoundMgrInternal(Obj* self) { return self->uiSize - self->uiFree; }

// @f4 0x141357890  bscore/BSTScatterTable.h:1243
struct Record
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTScatterTableBase_QSizeImpl_SoundMgrInternal(const Record* record)
{
    return record->uiSize - record->uiFree;
}

// @f4 0x1413578a0  game/script/eventhandlers/BGSGameScriptSoundCallbackMgr.cpp:85
unsigned char GameScript_SoundMgrInternal_SaveSoundCallbacksFunctor_QSuccess(const unsigned char* value)
{
    return *value;
}

// @f4 0x1413578b0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_SoundMgrInternal {
extern char BSTScatterTableKernel_deadbeef_SoundMgrInternal;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_SoundMgrInternal() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_SoundMgrInternal() const
{
    return &BSTScatterTableKernel_deadbeef_SoundMgrInternal;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_SoundMgrInternal

// @f4 0x1413578c0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_SoundMgrInternal {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_SoundMgrInternal(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_SoundMgrInternal

// @f4 0x1413578d0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_SoundMgrInternal {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableEntry_QValue_SoundMgrInternal(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_SoundMgrInternal

// @f4 0x1413578e0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_SoundMgrInternal {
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
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    BSTScatterTableEntry* pNext;
};

struct Table_BSTScatterTableBase_Rehash_SoundMgrInternal
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptSoundCallbackMgr_2(Table_BSTScatterTableBase_Rehash_SoundMgrInternal* table, BSTScatterTableEntry* entries, unsigned int hash, BSTScatterTableEntry* source);

void BSTScatterTableBase_Rehash_SoundMgrInternal(Table_BSTScatterTableBase_Rehash_SoundMgrInternal* table)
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
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptSoundCallbackMgr_2(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_SoundMgrInternal

// @f4 0x1413579f0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_SoundMgrInternal {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(void* member);

class WaitingOnSoundScripts
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    volatile long uiRefCount;     // 0x00
    char pad04[4];
    char member08[0x10];        // 0x08
};

void BSTSmartPointerIntrusiveRefCount_Release_SoundMgrInternal(WaitingOnSoundScripts* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
    {
        BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(apPtr->member08);
        delete apPtr;
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_SoundMgrInternal

// @f4 0x141357a40  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_SoundMgrInternal {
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
bool BSTScatterTableKernel_ConditionalRemoveAt_AlwaysMatchFunctor(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_SoundMgrInternal(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_AlwaysMatchFunctor(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_SoundMgrInternal

// @f4 0x141357a90  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_SoundMgrInternal {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_AlwaysMatchFunctor(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_SoundMgrInternal(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_AlwaysMatchFunctor(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_SoundMgrInternal

// @f4 0x141357ab0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_SoundMgrInternal {
struct BSTScatterTableBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_AlwaysMatchFunctor(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_SoundMgrInternal(BSTScatterTableBase* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_AlwaysMatchFunctor(map, map->pTable, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_SoundMgrInternal

// @f4 0x141357b10  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptSoundCallbackMgr_2 {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_SoundMgrInternal(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptSoundCallbackMgr_2(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_SoundMgrInternal(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptSoundCallbackMgr_2

// @f4 0x141357c60  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptSoundCallbackMgr_2 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptSoundCallbackMgr(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_SoundMgrInternal(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptSoundCallbackMgr_2(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptSoundCallbackMgr(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_SoundMgrInternal(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptSoundCallbackMgr_2

// @f4 0x142ad46c0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSoundCallbackMgr {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptSoundCallbackMgr;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSoundCallbackMgr();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSoundCallbackMgr()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptSoundCallbackMgr, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSoundCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSoundCallbackMgr

// @f4 0x142ad46f0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSoundCallbackMgr {
extern unsigned char sEmptyStateNameC_BGSGameScriptSoundCallbackMgr[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSoundCallbackMgr();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSoundCallbackMgr()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptSoundCallbackMgr, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSoundCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSoundCallbackMgr

// @f4 0x142ad4720  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptSoundCallbackMgr {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptSoundCallbackMgr;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptSoundCallbackMgr();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptSoundCallbackMgr()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptSoundCallbackMgr, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptSoundCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptSoundCallbackMgr

// @f4 0x142ad4750  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptSoundCallbackMgr {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptSoundCallbackMgr;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptSoundCallbackMgr();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptSoundCallbackMgr()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptSoundCallbackMgr, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptSoundCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptSoundCallbackMgr

// @f4 0x142ad4780  bsscript/bsscriptconstants.h:43
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptSoundCallbackMgr[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSoundCallbackMgr();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSoundCallbackMgr()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptSoundCallbackMgr, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSoundCallbackMgr);
}

// @f4 0x142ad47b0  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptSoundCallbackMgr {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameScriptSoundCallbackMgr;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptSoundCallbackMgr();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameScriptSoundCallbackMgr()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameScriptSoundCallbackMgr, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameScriptSoundCallbackMgr);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptSoundCallbackMgr

// @f4 0x142bf7a80
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSoundCallbackMgr {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptSoundCallbackMgr;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSoundCallbackMgr.
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSoundCallbackMgr()
{
    BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptSoundCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSoundCallbackMgr

// @f4 0x142bf7a90
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSoundCallbackMgr {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_BGSGameScriptSoundCallbackMgr;

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSoundCallbackMgr()
{
    BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptSoundCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSoundCallbackMgr

// @f4 0x142bf7aa0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptSoundCallbackMgr {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptSoundCallbackMgr;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptSoundCallbackMgr.
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptSoundCallbackMgr()
{
    BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptSoundCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptSoundCallbackMgr

// @f4 0x142bf7ab0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptSoundCallbackMgr {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptSoundCallbackMgr;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptSoundCallbackMgr.
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptSoundCallbackMgr()
{
    BSFixedString_dtor(&sStateVarNameC_BGSGameScriptSoundCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptSoundCallbackMgr

// @f4 0x142bf7ac0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSoundCallbackMgr {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_BGSGameScriptSoundCallbackMgr;

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSoundCallbackMgr()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptSoundCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSoundCallbackMgr

// @f4 0x142bf7ad0
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptSoundCallbackMgr {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameScriptSoundCallbackMgr;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "conditional" is the initial value of the static released by atexit_ScriptShared_sUserFlagConditional_BGSGameScriptSoundCallbackMgr.
void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptSoundCallbackMgr()
{
    BSFixedString_dtor(&sUserFlagConditional_BGSGameScriptSoundCallbackMgr);
}
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptSoundCallbackMgr
