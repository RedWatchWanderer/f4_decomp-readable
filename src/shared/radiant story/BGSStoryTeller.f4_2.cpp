// Functions of shared/radiant story/BGSStoryTeller in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x1407f96d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSStoryTeller_UpdateRunningQuests {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSJobs {
class JobList;
}
class QueuedPromoteQuestTask;
struct QUEST_DATA {
  float fQuestDelayTime;
  unsigned short usFlags;
  unsigned char ucPriority;
  unsigned char ucQuestType;
};

class TESQuest : public TESForm {
public:
  char questState[0xf0 - sizeof(TESForm)];
  QUEST_DATA data;
  char stageData[0x2d0 - 0xf8];
  // Only the pointer inside the task reference is tested here.
  QueuedPromoteQuestTask *spPromoteTask;
  void AddQuestUpdateJob(BSJobs::JobList &);
  void UpdateQuest();
  bool IsSafeToFreeInfos();
  void FreeAllChildData(bool);
  void ClearAliases();
  void RunStartUpStage();
  void StartEnabledScenes();
  bool HasFlag(unsigned bit) const { return (data.usFlags >> bit) & 1; }
  bool IsRunning() const { return HasFlag(0); }
};
extern bool TESQuest_HasHellos(TESQuest *);
extern bool TESQuest_HasGreetings(TESQuest *);
extern void TESObjectREFR_Events_SendQuestInit(unsigned);
extern void TESObjectREFR_Events_SendQuestStartStop(unsigned, bool, bool);
extern BSSpinLock QuestArrayLock_2;
extern __declspec(thread) unsigned etMemContextS_2;
struct QuestMemoryScope {
  unsigned previous;
  QuestMemoryScope() : previous(etMemContextS_2) { etMemContextS_2 = 0x6c; }
  ~QuestMemoryScope() { etMemContextS_2 = previous; }
};
enum VisitAction { Stop, Continue };
struct QuestArray : BSTArrayHeapAllocator, BSTArrayBase {
  TESQuest **items() const { return static_cast<TESQuest **>(data); }
  struct IteratorBase {
    ~IteratorBase() {}
  };
  class Iterator : public IteratorBase {
  public:
    TESQuest **current;
    Iterator(const QuestArray &array, unsigned index) {
      if (!array.size)
        current = 0;
      else
        current = array.items() + index;
    }
    Iterator(TESQuest **p) : current(p) {}
    Iterator(const Iterator &it) : current(it.current) {}

    Iterator &operator++() {
      ++current;
      return *this;
    }
    TESQuest *&operator*() const { return *current; }
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
  };
  Iterator begin() const {
    TESQuest **first;
    if (!size)
      first = 0;
    else
      first = items();
    return Iterator(first);
  }
  Iterator end() const { return Iterator(!size ? 0 : items() + size); }
  __forceinline Iterator erase(Iterator where) {
    unsigned index = static_cast<unsigned>(where.current - items());
    unsigned remaining = size - index - 1;
    unsigned count = remaining < 1 ? remaining : 1;
    MoveItems(data, index, size - count, count, sizeof(TESQuest *));
    --size;
    return Iterator(*this, index);
  }
  __forceinline void push(TESQuest *const &value) {
    unsigned index;
    {
      const unsigned allocSize = capacity;
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      index = AddUninitialized(functor, allocSize, sizeof(value));
    }
    if (index != ~0u) {
      TESQuest **out = items() + index;
      if (out)
        *out = value;
    }
  }
  template <class Visitor>
  __forceinline void ConditionalRemove(const Visitor &visit) {
    VisitAction action = Continue;
    Iterator it = begin();
    while (it != end() && action == Continue) {
      bool remove = false;
      action = visit(*it, remove);
      if (remove)
        it = erase(it);
      else
        ++it;
    }
  }
  void clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
struct StoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {};
class BGSStoryTeller {
public:
  void *eventSink, *singleton;
  StoryEventArray ImmediateEventsA, StoryEventQueueA;
  QuestArray QueuedStartQuestsA, RunningQuestsA, QueuedStopQuestsA,
      InfoClearQuestsA, HelloTopicQuestsA, GreetingTopicQuestsA;
  void UpdateRunningQuests(BSJobs::JobList *apJobList);

  struct StartQueued {
    BGSStoryTeller *owner;
    bool &bqueststatechange;
    __forceinline VisitAction operator()(TESQuest *&quest, bool &remove) const {
      remove = !quest->IsRunning();
      if (remove) {
        owner->ShutDownQuestHelper(*quest);
      } else {
        if (!quest->HasFlag(7) && !quest->spPromoteTask) {
          TESObjectREFR_Events_SendQuestInit(quest->GetFormID());
          quest->data.usFlags |= 0x80;
          quest->RunStartUpStage();
        }
        if (quest->HasFlag(7) && !owner->IsQuestWaitingOnStage(*quest)) {
          remove = bqueststatechange = true;
          quest->data.usFlags &= ~0x80;
          quest->StartEnabledScenes();
          owner->RunningQuestsA.push(quest);
          TESObjectREFR_Events_SendQuestStartStop(quest->GetFormID(), true, false);
        }
      }
      return Continue;
    }
  };

protected:
  void ShutDownQuestHelper(TESQuest &);
  bool IsQuestWaitingOnStage(const TESQuest &) const;
};
// The stop visitor receives a single capture, the owning story teller.
struct StopQuestVisitor {
  BGSStoryTeller *owner;
};
extern void BSTArray_ConditionalRemove_lambda_b6de64c6_bool(QuestArray &, const StopQuestVisitor &, bool);
typedef int QuestComparison(TESQuest *const &, TESQuest *const &);
extern int TESQuest_SortOnQuestPriority(TESQuest *const &, TESQuest *const &);
extern void ArrayBuildHeap_BGSStoryTeller(QuestArray &, unsigned, unsigned, QuestComparison &);

static __forceinline void SortQuests(QuestArray &quests) {
  if (quests.size > 1) {
    for (int i = static_cast<int>(quests.size / 2) - 1; i >= 0; --i)
      ArrayBuildHeap_BGSStoryTeller(quests, i, quests.size, TESQuest_SortOnQuestPriority);
    for (int i = static_cast<int>(quests.size) - 1; i > 0; --i) {
      TESQuest *&front = quests.items()[0];
      TESQuest *&back = quests.items()[i];
      TESQuest *value = front;
      front = back;
      back = value;
      ArrayBuildHeap_BGSStoryTeller(quests, 0, i, TESQuest_SortOnQuestPriority);
    }
  }
}

// src: PC_PDB_2019 0x1407f96d0
void BGSStoryTeller::UpdateRunningQuests(BSJobs::JobList *apJobList) {
  QuestMemoryScope context;
  BSAutoLock<BSSpinLock> lock(QuestArrayLock_2);
  bool bqueststatechange = false;
  RunningQuestsA.ConditionalRemove(
      [this, &bqueststatechange](TESQuest *&quest,
                                 bool &remove) -> VisitAction {
        remove = !quest->IsRunning();
        if (remove) {
          ShutDownQuestHelper(*quest);
          bqueststatechange = true;
        }
        return Continue;
      });
  for (TESQuest *&quest : RunningQuestsA) {
    if (quest->IsRunning() && quest->HasFlag(15)) {
      if (apJobList)
        quest->AddQuestUpdateJob(*apJobList);
      else
        quest->UpdateQuest();
    }
  }
  InfoClearQuestsA.ConditionalRemove(
      [](TESQuest *&quest, bool &remove) -> VisitAction {
        if (quest->IsSafeToFreeInfos()) {
          quest->FreeAllChildData(false);
          if (!quest->IsRunning())
            quest->ClearAliases();
          remove = true;
        } else {
          remove = quest->IsRunning() && !quest->HasFlag(14);
        }
        return Continue;
      });
  {
    StopQuestVisitor visit = {this};
    BSTArray_ConditionalRemove_lambda_b6de64c6_bool(QueuedStopQuestsA, visit, true);
  }
  StartQueued visitStartQueued = {this, bqueststatechange};
  QueuedStartQuestsA.ConditionalRemove(visitStartQueued);
  if (bqueststatechange) {
    SortQuests(RunningQuestsA);
    HelloTopicQuestsA.clear();
    GreetingTopicQuestsA.clear();
    for (TESQuest *&quest : RunningQuestsA) {
      if (TESQuest_HasHellos(quest))
        HelloTopicQuestsA.push(quest);
      if (TESQuest_HasGreetings(quest))
        GreetingTopicQuestsA.push(quest);
    }
  }
}
}   // namespace ns_BGSStoryTeller_UpdateRunningQuests
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1407fa000
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSStoryTeller_LoadGame {
#define BSTARRAY_SPECIAL_MEMBERS
class TESQuest;
extern bool TESQuest_HasHellos(TESQuest *);
extern bool TESQuest_HasGreetings(TESQuest *);

extern __declspec(thread) unsigned etMemContextS_2;
struct QuestArray : BSTArrayHeapAllocator, BSTArrayBase {
  TESQuest **items() const { return static_cast<TESQuest **>(data); }
  class Iterator {
  public:
    TESQuest **current;
    Iterator(TESQuest **p) : current(p) {}
    Iterator(const Iterator &it) : current(it.current) {}

    Iterator &operator++() {
      ++current;
      return *this;
    }
    TESQuest *&operator*() const { return *current; }
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
  };
  bool empty() const { return size == 0; }
  Iterator begin() const { return Iterator(empty() ? 0 : items()); }
  Iterator end() const { return Iterator(empty() ? 0 : items() + size); }
  __forceinline void push(TESQuest *const &value) {
    unsigned index;
    {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      index = AddUninitialized(functor, capacity, sizeof(value));
    }
    if (index != ~0u) {
      TESQuest **out = items() + index;
      if (out)
        *out = value;
    }
  }
};
class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *, unsigned, unsigned);
  unsigned LoadVariableSizedValue();
  bool LoadFormID(unsigned &);
};
class BGSStoryEvent {
  char eventData[56];

public:
  void LoadGame(BGSLoadGameBuffer *);
};
class BGSStoryEventArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  bool SetSize(unsigned);
};
struct StageItem {
  unsigned stage, item;
};
struct StageArray : BSTArrayHeapAllocator, BSTArrayBase {
  void clear() {
    if (data)
      size = 0;
  }
  void resize(unsigned count) {
    if (!count)
      clear();
    else if (count != size && count > capacity) {
      bool success;
      if (!capacity)
        success = Allocate(count, sizeof(StageItem));
      else
        success = Reallocate(count, size, 0, 0, sizeof(StageItem));
      if (!success)
        return;
    }
    size = count;
  }
};
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned &, unsigned, unsigned);
extern void BSTScatterTableBase_Rehash_BGSLocation(void *);
struct StageTable {
  struct Entry {
    unsigned key;
    StageArray *value;
    Entry *next;
    void init(const unsigned &id, StageArray *stages, Entry *link) {
      key = id;
      value = stages;
      next = link;
    }
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned hash(unsigned key) {
    unsigned result;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(result, key, 0);
    return result;
  }
  size_t bucket(unsigned hashValue) const {
    return (capacity - 1) & size_t(hashValue);
  }
  __forceinline Entry *lookup(unsigned h, const unsigned &key) const {
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + bucket(h);
      if (e && e->next)
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
    }
    return found;
  }
  bool find(const unsigned &key, StageArray *&stages) const {
    Entry *found = lookup(hash(key), key);
    bool ok = found != 0;
    if (ok)
      stages = found->value;
    return ok;
  }
  __forceinline bool setAt(Entry *storage, unsigned h, const unsigned &key,
                           StageArray *value) {
    if (storage) {
      unsigned mask = capacity - 1;
      Entry *slot = storage + (size_t(h) & mask);
      if (!slot->next) {
        slot->init(key, value, sentinel);
        --freeCount;
        return true;
      }
      Entry *match = slot;
      do {
        if (match->key == key) {
          match->value = value;
          return true;
        }
        match = match->next;
      } while (match != sentinel);
      Entry *empty = 0;
      const unsigned remaining = freeCount;
      if (remaining) {
        do {
          lastFree = (lastFree - 1) & mask;
          Entry *candidate = storage + lastFree;
          if (!candidate->next)
            empty = candidate;
        } while (!empty);
        freeCount = remaining - 1;
        Entry *home = storage + bucket(hash(slot->key));
        if (slot == home) {
          empty->init(key, value, slot->next);
          slot->next = empty;
        } else {
          while (home->next != slot)
            home = home->next;
          memcpy_s(empty, sizeof(Entry), slot, sizeof(Entry));
          home->next = empty;
          slot->init(key, value, sentinel);
        }
        return true;
      }
    }
    return false;
  }
  __forceinline void set(unsigned const &key, StageArray *value) {
    unsigned h = hash(key);
    while (!setAt(entries, h, key, value))
      BSTScatterTableBase_Rehash_BGSLocation(this);
  }
};
struct ScopedMemoryContext {
  unsigned saved;
  ScopedMemoryContext(unsigned tag) : saved(etMemContextS_2) {
    etMemContextS_2 = tag;
  }
  ~ScopedMemoryContext() { etMemContextS_2 = saved; }
};

class BGSStoryTeller {
  void *eventSink, *singleton;
  BGSStoryEventArray ImmediateEventsA, StoryEventQueueA;
  QuestArray QueuedStartQuestsA, RunningQuestsA, QueuedStopQuestsA,
      InfoClearQuestsA, HelloTopicQuestsA, GreetingTopicQuestsA;
  bool bStartUpQuestsInitted;
  struct {
    void *traits;
    StageTable table;
  } QuestStageWaitMap;

public:
  void LoadGame(BGSLoadGameBuffer *);
};
extern void LoadQuestArrayHelper(BGSLoadGameBuffer *, QuestArray &);
extern void TESQuest_LoadAllChildDataForAllQuests();
typedef int QuestComparison(TESQuest *const &, TESQuest *const &);
extern int TESQuest_SortOnQuestPriority(TESQuest *const &, TESQuest *const &);
extern void ArrayBuildHeap_BGSStoryTeller(QuestArray &, unsigned, unsigned, QuestComparison &);

static __forceinline void SortQuests(QuestArray &quests) {
  if (quests.size > 1) {
    for (int i = static_cast<int>(quests.size / 2) - 1; i >= 0; --i)
      ArrayBuildHeap_BGSStoryTeller(quests, i, quests.size, TESQuest_SortOnQuestPriority);
    for (int i = static_cast<int>(quests.size) - 1; i > 0; --i) {
      TESQuest *&front = quests.items()[0];
      TESQuest *&back = quests.items()[i];
      TESQuest *value = front;
      front = back;
      back = value;
      ArrayBuildHeap_BGSStoryTeller(quests, 0, i, TESQuest_SortOnQuestPriority);
    }
  }
}

// src: PC_PDB_2019 0x1407fa000
void BGSStoryTeller::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  ScopedMemoryContext context(0x6c);
  unsigned uicount = 0;
  apLoadGameBuffer->LoadDataEndian(&uicount, 4, 4);
  if (uicount) {
    ImmediateEventsA.SetSize(uicount);
    for (unsigned i = 0; i < uicount; ++i)
      static_cast<BGSStoryEvent *>(ImmediateEventsA.data)[i].LoadGame(
          apLoadGameBuffer);
  }
  apLoadGameBuffer->LoadDataEndian(&uicount, 4, 4);
  if (uicount) {
    StoryEventQueueA.SetSize(uicount);
    for (unsigned i = 0; i < uicount; ++i)
      static_cast<BGSStoryEvent *>(StoryEventQueueA.data)[i].LoadGame(
          apLoadGameBuffer);
  }
  LoadQuestArrayHelper(apLoadGameBuffer, QueuedStartQuestsA);
  LoadQuestArrayHelper(apLoadGameBuffer, RunningQuestsA);
  LoadQuestArrayHelper(apLoadGameBuffer, QueuedStopQuestsA);
  unsigned quests = apLoadGameBuffer->LoadVariableSizedValue();
  for (unsigned i = 0; i < quests; ++i) {
    unsigned uiquestID;
    apLoadGameBuffer->LoadFormID(uiquestID);
    StageArray *stages;
    if (QuestStageWaitMap.table.find(uiquestID, stages)) {
      stages->clear();
    } else {
      void *storage =
          MemoryManager::Instance().Allocate(sizeof(StageArray), 0, false);
      stages = new (storage) StageArray;
    }
    const unsigned count = apLoadGameBuffer->LoadVariableSizedValue();
    stages->resize(count);
    for (unsigned j = 0; j < count; ++j) {
      StageItem &item = static_cast<StageItem *>(stages->data)[j];
      apLoadGameBuffer->LoadDataEndian(&item.stage, 4, 4);
      apLoadGameBuffer->LoadDataEndian(&item.item, 4, 4);
    }
    QuestStageWaitMap.table.set(uiquestID, stages);
  }
  apLoadGameBuffer->LoadDataEndian(&bStartUpQuestsInitted, 1, 1);
  TESQuest_LoadAllChildDataForAllQuests();
  SortQuests(RunningQuestsA);
  for (QuestArray::Iterator it = RunningQuestsA.begin(),
                            last = RunningQuestsA.end();
       it != last; ++it) {
    if (TESQuest_HasHellos(*it))
      HelloTopicQuestsA.push(*it);
    if (TESQuest_HasGreetings(*it))
      GreetingTopicQuestsA.push(*it);
  }
}
}   // namespace ns_BGSStoryTeller_LoadGame
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1407faac0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSStoryTeller_AddWaitingStageForQuest {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(uint32_t initialCapacity)
    {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), initialCapacity, sizeof(T));
    }

    static void* operator new(size_t, void* memory) { return memory; }
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140386720
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class First, class Second>
struct BSTTuple {
    BSTTuple(const First& firstValue, const Second& secondValue) : first(firstValue), second(secondValue) {}
    BSTTuple(const BSTTuple& o) : first(o.first), second(o.second) {}

    First first;
    Second second;
};

class BGSStoryTeller {
public:
    typedef BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> StageItemArray;

    void AddWaitingStageForQuest(unsigned int auiQuestID, unsigned int auiStageID, unsigned int auiStageItemID);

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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    BSTHashMap<unsigned int, StageItemArray*, BSTDefaultScatterTable> QuestStageWaitMap;
};

// src: PC_PDB_2019 0x1407faac0
void BGSStoryTeller::AddWaitingStageForQuest(unsigned int auiQuestID, unsigned int auiStageID, unsigned int auiStageItemID)
{
    StageItemArray* pitemarray = 0;
    bool found = QuestStageWaitMap.GetAt(auiQuestID, pitemarray) && pitemarray;
    if (!pitemarray)
        pitemarray = new StageItemArray(1);
    pitemarray->Add(BSTTuple<unsigned int, unsigned int>(auiStageID, auiStageItemID));
    if (!found)
        QuestStageWaitMap.SetAt(auiQuestID, pitemarray);
}
}   // namespace ns_BGSStoryTeller_AddWaitingStageForQuest
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
