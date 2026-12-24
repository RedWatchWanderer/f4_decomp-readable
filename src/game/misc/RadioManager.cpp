// Functions of game/misc/RadioManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <type_traits>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "Setting.h"
#include <new>
#include "BSScrapArray.h"
#include <string.h>
#include "BSSimpleList.h"
#include "NiPoint3.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include <cstdint>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include <stdlib.h>

// @f4 0x140cc0a60
namespace ns_lambda_3917b636_operator_call_RadioManager {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_operator_call_RadioManager(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper((char*)BSTSingletonSDMBase_pinstanceS_4 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_RadioManager

// @f4 0x140cc0ab0
namespace ns_lambda_4b841932_operator_call_RadioManager {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_RadioManager(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_RadioManager

// @f4 0x140cc0b00
namespace ns_RadioManager_InitSDM {
// Thread-local state word used while the object registrations run.
extern __declspec(thread) int etMemContextS_2;

extern void MainStatus_RegisterForStageEvents(void* object);
extern void TESObjectREFR_Events_RegisterForLoadGame(void* object);

extern char TheInitialLoadListener[];
extern char TheLoadGameListener[];

// RadioManager_InitSDM: registers two static objects with thread-local bookkeeping
// while the thread-local state word is marked busy (0x2f).
void RadioManager_InitSDM()
{
    int saved = etMemContextS_2;
    etMemContextS_2 = 0x2f;
    MainStatus_RegisterForStageEvents(TheInitialLoadListener);
    TESObjectREFR_Events_RegisterForLoadGame(TheLoadGameListener);
    etMemContextS_2 = saved;
}
}   // namespace ns_RadioManager_InitSDM

// @f4 0x140cc0b60
namespace ns_RadioManager_KillSDM {
extern __declspec(thread) int etMemContextS_2;
extern unsigned char TheLoadGameListener[];
extern unsigned char TheWorkshopListener[];
void Workshop_UnregisterForItemDestroyed(void*);
void TESObjectREFR_Events_UnregisterForLoadGame(void*);
void RadioManager_Reset(unsigned char);

void RadioManager_KillSDM()
{
    int value = etMemContextS_2;
    etMemContextS_2 = 0x2f;
    Workshop_UnregisterForItemDestroyed(TheWorkshopListener);
    TESObjectREFR_Events_UnregisterForLoadGame(TheLoadGameListener);
    RadioManager_Reset(1);
    etMemContextS_2 = value;
}
}   // namespace ns_RadioManager_KillSDM

// @f4 0x140cc0e80
namespace ns_RadioManager_SaveGame {
struct Local18;
struct Local10;

struct Local18
{
	void* p0;
};

struct Local10
{
	void* p0;
};

extern unsigned int DiscoveredFreqs_uiSize;
extern unsigned int DiscoveredFreqs_uiFree;
extern char DiscoveredFreqs_at_8[];
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int(unsigned __int64, unsigned int);
void BSTScatterTableBase_ForEachImpl_RadioManager_6(void*, void*);

void RadioManager_SaveGame(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	Local18 kLocal18;
	BGSSaveGameBuffer_SaveVariableSizedValue_u_int(auiArg0, DiscoveredFreqs_uiSize - DiscoveredFreqs_uiFree);
	kLocal10.p0 = &auiArg0;
	kLocal18.p0 = &kLocal10;
	BSTScatterTableBase_ForEachImpl_RadioManager_6(DiscoveredFreqs_at_8, &kLocal18);
}
}   // namespace ns_RadioManager_SaveGame

// @f4 0x140cc2830
namespace ns_RadioManager_StopSceneSounds {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct BSReadWriteLock
{
    void LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Capture
{
    int* value;
};

extern BSReadWriteLock RadioStateLock_2;
extern char TransmitterMap_at_8;
void BSTScatterTableBase_ForEachImpl_lambda_593b10fd(void* table, Capture* capture) throw();

void RadioManager_StopSceneSounds(int value)
{
    ScopedMemoryContext memoryContext(0x2f);
    BSAutoWriteLock guard(&RadioStateLock_2);
    Capture capture = { &value };
    BSTScatterTableBase_ForEachImpl_lambda_593b10fd(&TransmitterMap_at_8, &capture);
}
}   // namespace ns_RadioManager_StopSceneSounds

// @f4 0x140cc28b0
namespace ns_RadioManager_GetIsAnyoneListening {
struct TESObjectREFR; // src: PDB 1.10.155

// The radio manager's shared state lock ('anonymous namespace'::RadioStateLock) // src: PDB 1.10.155
extern unsigned char RadioStateLock_2[];

// BSReadWriteLock::LockForRead // src: PDB 1.10.155
void __fastcall BSReadWriteLock_LockForRead(void *aLock);

// BSReadWriteLock::UnlockRead // src: PDB 1.10.155
void __fastcall BSReadWriteLock_UnlockRead(void *aLock);

// TESObjectREFR::GetHandle: fills the handle slot and returns it // src: PDB 1.10.155
uint32_t *__fastcall TESObjectREFR_GetHandle(TESObjectREFR *arRef, uint32_t *auHandle);

// 'anonymous namespace'::GetFirstActiveReceiver: the first receiver listening to this transmitter handle // src: PDB 1.10.155
void *__fastcall GetFirstActiveReceiver_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(uint32_t *auHandle);

// RadioManager::GetIsAnyoneListening // src: PDB 1.10.155
bool __fastcall RadioManager_GetIsAnyoneListening(TESObjectREFR *arTransmitterRef)
{
    BSReadWriteLock_LockForRead(RadioStateLock_2);

    uint32_t uTransmitterHandle;
    bool bListening = GetFirstActiveReceiver_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(TESObjectREFR_GetHandle(arTransmitterRef, &uTransmitterHandle)) != nullptr;

    BSReadWriteLock_UnlockRead(RadioStateLock_2);
    return bListening;
}
}   // namespace ns_RadioManager_GetIsAnyoneListening

// @f4 0x140cc2900
namespace ns_RadioManager_GetIsSceneSoundPlayingNow {
class BSReadWriteLock;

extern BSReadWriteLock RadioStateLock_2;
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned *, unsigned, unsigned);
struct TESObjectREFR;
struct Handle {
  unsigned value;
};
extern Handle *TESObjectREFR_GetHandle(TESObjectREFR *, Handle *);
struct BSSoundHandle {
  unsigned instance;
  bool assumeSuccess;
  unsigned char state;
  BSSoundHandle() : instance(~0u), assumeSuccess(false), state(0) {}
};
struct SoundPair {
  BSSoundHandle first, second;
};
extern bool BSSoundHandle_IsPlaying(const BSSoundHandle *);
extern bool BSSoundHandle_IsPaused(const BSSoundHandle *);
template <class T> struct SoundMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
    bool matches(const unsigned &value) const { return key == value; }
  };
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool get(const unsigned &key, T &out) const {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(key)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }

  struct Iterator {
    Entry *current, *bound;
    bool ready() const { return current >= bound || current->next != 0; }
    void skip() {
      while (!ready())
        ++current;
    }
    Iterator(const SoundMap &map) : current(0), bound(0) {
      if (map.entries) {
        current = map.entries;
        bound = current + map.capacity;
        skip();
      }
    }
    bool get(T &out) const {
      if (current)
        out = current->value;
      return current != 0;
    }
  };
  unsigned size() const { return capacity - freeCount; }
  bool first(T &out) const {
    if (size() == 0)
      return false;
    Iterator it(*this);
    return it.get(out);
  }
};
struct SoundGroup : SoundMap<SoundPair> {
  unsigned current, result;
};
typedef SoundMap<SoundGroup *> SoundGroups;
extern SoundMap<SoundGroups *> TransmitterMap_2;
namespace RadioManager {
// src: PC_PDB_2019 0x140cc2900
bool GetIsSceneSoundPlayingNow(unsigned auiSceneID, TESObjectREFR &arTransmitterRef) {
  bool result = false;
  BSReadWriteLock_LockForRead(&RadioStateLock_2);
  Handle handle;
  SoundGroups *groups;
  SoundGroup *group;
  if (TransmitterMap_2.get(TESObjectREFR_GetHandle(&arTransmitterRef, &handle)->value, groups) &&
      groups->get(auiSceneID, group) && group->size() != 0) {
    SoundPair handles;
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, group->current, 0);
    SoundGroup::Entry *found = 0;
    if (group->entries) {
      SoundGroup::Entry *e = &group->entries[hash & (group->capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(group->current)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != group->sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      handles = found->value;
    if (!valid)
      group->first(handles);
    result = BSSoundHandle_IsPlaying(&handles.second) || BSSoundHandle_IsPaused(&handles.second);
  }
  BSReadWriteLock_UnlockRead(&RadioStateLock_2);
  return result;
}
}
}   // namespace ns_RadioManager_GetIsSceneSoundPlayingNow

// @f4 0x140cc2b30
namespace ns_RadioManager_GetSceneSoundState {
class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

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

inline unsigned int HashKey(unsigned int key) { return key; }
inline unsigned int HashKey(const BSPointerHandle<TESObjectREFR>& key) { return key.handle; }

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, HashKey(key), 0);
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
                } while (entry && entry != sentinel);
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
    uint32_t GetSize() const { return table.size - table.freeCount; }
    bool IsEmpty() const { return table.size == table.freeCount; }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSSoundHandle {
public:
    BSSoundHandle() : uiSoundID(0xffffffff), bAssumeSuccess(false), sState(0) {}
    bool IsPlaying() const;
    bool IsPaused() const;

    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t sState;
};

struct SceneHandles {
    BSSoundHandle First;
    BSSoundHandle Second;
};

class SceneChannel {
public:
    bool HasHandles() const { return Map.GetSize() != 0; }
    bool HasSound(bool& abPaused);

    void GetBestHandles(SceneHandles& handles); // GetBestHandles

    BSTHashMap<uint64_t, uint64_t, BSTDefaultScatterTable> Map;
    uint64_t unk30;
    uint32_t unk38;
    bool bForceSound;
};

inline bool SceneChannel::HasSound(bool& abPaused)
{
    SceneHandles handles;
    GetBestHandles(handles);
    bool bplaying = handles.Second.IsPlaying();
    bool bpaused = handles.Second.IsPaused();
    abPaused = bpaused;
    return bplaying || bpaused;
}

typedef BSTHashMap<unsigned int, SceneChannel*, BSTDefaultScatterTable> SceneChannelMap;

extern BSReadWriteLock RadioStateLock_2;
extern BSTHashMap<BSPointerHandle<TESObjectREFR>, SceneChannelMap*, BSTDefaultScatterTable> TransmitterMap_2;

namespace RadioManager {
// src: PC_PDB_2019 0x140cc2b30
void GetSceneSoundState(unsigned int auiSceneID, TESObjectREFR& arTransmitterRef, bool& arbHasSoundToPlay, bool& arbPaused)
{
    bool bpaused = false;
    RadioStateLock_2.LockForRead();
    SceneChannelMap* pchannels;
    SceneChannel* pchannel;
    arbHasSoundToPlay = TransmitterMap_2.GetAt(arTransmitterRef.GetHandle(), pchannels) && pchannels->GetAt(auiSceneID, pchannel) && (pchannel->bForceSound || (pchannel->HasHandles() && pchannel->HasSound(bpaused)));
    arbPaused = bpaused;
    RadioStateLock_2.UnlockRead();
}
}
}   // namespace ns_RadioManager_GetSceneSoundState

// @f4 0x140cc2ce0
namespace ns_RadioManager_GetSceneSoundID {
extern BSSpinLock RadioStateLock_2;
extern void BSReadWriteLock_LockForRead(BSSpinLock *);
extern void BSReadWriteLock_UnlockRead(BSSpinLock *);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned *, unsigned, unsigned);
struct Reference;
struct Handle {
  unsigned value;
};
extern Handle *TESObjectREFR_GetHandle(Reference *, Handle *);
struct SoundHandle {
  unsigned instance;
  bool assumeSuccess;
  unsigned char state;
  SoundHandle() : instance(~0u), assumeSuccess(false), state(0) {}
};
struct SoundPair {
  SoundHandle first, second;
};
extern bool BSSoundHandle_IsValid(const SoundHandle *);
template <class T> struct SoundMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
    bool matches(const unsigned &value) const { return key == value; }
  };
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool get(const unsigned &key, T &out) const {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(key)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }

  struct Iterator {
    Entry *current, *bound;
    bool ready() const { return current >= bound || current->next != 0; }
    void skip() {
      while (!ready())
        ++current;
    }
    Iterator(const SoundMap &map) : current(0), bound(0) {
      if (map.entries) {
        current = map.entries;
        bound = current + map.capacity;
        skip();
      }
    }
    bool get(T &out) const {
      if (current)
        out = current->value;
      return current != 0;
    }
  };
  unsigned size() const { return capacity - freeCount; }
  bool first(T &out) const {
    if (size() == 0)
      return false;
    Iterator it(*this);
    return it.get(out);
  }
};
struct SoundGroup : SoundMap<SoundPair> {
  unsigned current, result;
};
typedef SoundMap<SoundGroup *> SoundGroups;
extern SoundMap<SoundGroups *> TransmitterMap_2;
unsigned RadioManager_GetSceneSoundID(unsigned id, Reference *ref) {
  unsigned result = ~0u;
  BSReadWriteLock_LockForRead(&RadioStateLock_2);
  Handle handle;
  SoundGroups *groups;
  SoundGroup *group;
  if (TransmitterMap_2.get(TESObjectREFR_GetHandle(ref, &handle)->value, groups) &&
      groups->get(id, group) && group->size() != 0) {
    SoundPair pair;
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, group->current, 0);
    SoundGroup::Entry *found = 0;
    if (group->entries) {
      SoundGroup::Entry *e = &group->entries[hash & (group->capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(group->current)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != group->sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      pair = found->value;
    if (!valid)
      group->first(pair);
    if (BSSoundHandle_IsValid(&pair.second))
      result = group->result;
  }
  BSReadWriteLock_UnlockRead(&RadioStateLock_2);
  return result;
}
}   // namespace ns_RadioManager_GetSceneSoundID

// @f4 0x140cc2f00
namespace ns_RadioManager_GetSceneSoundDuration {
extern BSSpinLock RadioStateLock_2;
extern void BSReadWriteLock_LockForRead(BSSpinLock *);
extern void BSReadWriteLock_UnlockRead(BSSpinLock *);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned *, unsigned, unsigned);
struct Reference;
struct Handle {
  unsigned value;
};
extern Handle *TESObjectREFR_GetHandle(Reference *, Handle *);
struct SoundHandle {
  unsigned instance;
  bool assumeSuccess;
  unsigned char state;
  SoundHandle() : instance(~0u), assumeSuccess(false), state(0) {}
};
struct SoundPair {
  SoundHandle first, second;
};
extern void *BSSoundHandle_GetDuration(const SoundHandle *);
template <class T> struct SoundMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
    bool matches(const unsigned &value) const { return key == value; }
  };
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool get(const unsigned &key, T &out) const {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(key)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }

  struct Iterator {
    Entry *current, *bound;
    bool ready() const { return current >= bound || current->next != 0; }
    void skip() {
      while (!ready())
        ++current;
    }
    Iterator(const SoundMap &map) : current(0), bound(0) {
      if (map.entries) {
        current = map.entries;
        bound = current + map.capacity;
        skip();
      }
    }
    bool get(T &out) const {
      if (current)
        out = current->value;
      return current != 0;
    }
  };
  unsigned size() const { return capacity - freeCount; }
  bool first(T &out) const {
    if (size() == 0)
      return false;
    Iterator it(*this);
    return it.get(out);
  }
};
struct SoundGroup : SoundMap<SoundPair> {
  unsigned current, result;
};
typedef SoundMap<SoundGroup *> SoundGroups;
extern SoundMap<SoundGroups *> TransmitterMap_2;
void *RadioManager_GetSceneSoundDuration(unsigned id, Reference *ref) {
  void *result = 0;
  BSReadWriteLock_LockForRead(&RadioStateLock_2);
  Handle handle;
  SoundGroups *groups;
  SoundGroup *group;
  if (TransmitterMap_2.get(TESObjectREFR_GetHandle(ref, &handle)->value, groups) &&
      groups->get(id, group) && group->size() != 0) {
    SoundPair pair;
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, group->current, 0);
    SoundGroup::Entry *found = 0;
    if (group->entries) {
      SoundGroup::Entry *e = &group->entries[hash & (group->capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(group->current)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != group->sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      pair = found->value;
    if (!valid)
      group->first(pair);
    result = BSSoundHandle_GetDuration(&pair.second);
  }
  BSReadWriteLock_UnlockRead(&RadioStateLock_2);
  return result;
}
}   // namespace ns_RadioManager_GetSceneSoundDuration

// @f4 0x140cc3580
namespace ns_RadioManager_RegisterPipboyFrequencyDetectionSink {
// src: reasoned name

extern unsigned char PipboyFrequencyDetectionEventSource_2[];
void* BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_RegisterSink(void*, void*);

void* RadioManager_RegisterPipboyFrequencyDetectionSink(char* rcx)
{
    return BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_RegisterSink(PipboyFrequencyDetectionEventSource_2, rcx);
}
}   // namespace ns_RadioManager_RegisterPipboyFrequencyDetectionSink

// @f4 0x140cc35a0
namespace ns_RadioManager_UnregisterPipboyFrequencyDetectionSink {
// src: reasoned name

extern unsigned char PipboyFrequencyDetectionEventSource_2[];
void* BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_UnregisterSink(void*, void*);

void* RadioManager_UnregisterPipboyFrequencyDetectionSink(char* rcx)
{
    return BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_UnregisterSink(PipboyFrequencyDetectionEventSource_2, rcx);
}
}   // namespace ns_RadioManager_UnregisterPipboyFrequencyDetectionSink

// @f4 0x140cc35c0
namespace ns_RadioManager_RegisterPipboyTransmitterDetectionSink {
// src: reasoned name

extern unsigned char PipboyTransmitterDetectionEventSource_2[];
void* BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_RegisterSink(void*, void*);

void* RadioManager_RegisterPipboyTransmitterDetectionSink(char* rcx)
{
    return BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_RegisterSink(PipboyTransmitterDetectionEventSource_2, rcx);
}
}   // namespace ns_RadioManager_RegisterPipboyTransmitterDetectionSink

// @f4 0x140cc35e0
namespace ns_RadioManager_UnregisterPipboyTransmitterDetectionSink {
extern char PipboyTransmitterDetectionEventSource_2;
void BSTEventSource_UnregisterSink_BSTEventSink_RadioManager_PipboyTransmitterDetectionEvent(void *global, void *object);

void RadioManager_UnregisterPipboyTransmitterDetectionSink(void *object) { BSTEventSource_UnregisterSink_BSTEventSink_RadioManager_PipboyTransmitterDetectionEvent(&PipboyTransmitterDetectionEventSource_2, object); }
}   // namespace ns_RadioManager_UnregisterPipboyTransmitterDetectionSink

// @f4 0x140cc3600
namespace ns_RadioManager_RegisterPipboyRadioTuningSink {
// src: reasoned name

extern unsigned char PipboyRadioTuningEventSource[];
void* BSTEventSource_RadioManager_PipboyRadioTuningEvent_RegisterSink(void*, void*);

void* RadioManager_RegisterPipboyRadioTuningSink(char* rcx)
{
    return BSTEventSource_RadioManager_PipboyRadioTuningEvent_RegisterSink(PipboyRadioTuningEventSource, rcx);
}
}   // namespace ns_RadioManager_RegisterPipboyRadioTuningSink

// @f4 0x140cc3620
namespace ns_RadioManager_UnregisterPipboyRadioTuningSink {
// src: reasoned name

extern unsigned char PipboyRadioTuningEventSource[];
void* BSTEventSource_RadioManager_PipboyRadioTuningEvent_UnregisterSink(void*, void*);

void* RadioManager_UnregisterPipboyRadioTuningSink(char* rcx)
{
    return BSTEventSource_RadioManager_PipboyRadioTuningEvent_UnregisterSink(PipboyRadioTuningEventSource, rcx);
}
}   // namespace ns_RadioManager_UnregisterPipboyRadioTuningSink

// @f4 0x140cc3640
namespace ns_SceneChannel_Handles_Stop {
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" void BSSoundHandle_FadeOutAndRelease(void* self, uint32_t value);
extern "C" void BSSoundHandle_Release(void* self, uint32_t value);

struct Cls {
    uint8_t unk00[8];
};

extern "C" void SceneChannel_Handles_Stop(Cls* self, uint16_t value)
{
    if (BSSoundHandle_IsValid(&self->unk00[8])) {
        if (value != 0) {
            BSSoundHandle_FadeOutAndRelease(&self->unk00[8], value);
        } else {
            BSSoundHandle_Release(&self->unk00[8], 0);
        }
    }
    if (BSSoundHandle_IsValid(self)) {
        if (value != 0) {
            BSSoundHandle_FadeOutAndRelease(self, value);
            return;
        }
        BSSoundHandle_Release(self, 0);
    }
}
}   // namespace ns_SceneChannel_Handles_Stop

// @f4 0x140cc36d0
namespace ns_SceneChannel_dtor {
void BSTScatterTableBase_KillTable_lambda_90003d2a_bool(void* list, void* out, bool flag);
void BSTScatterTableBase_dtor_RadioManager_7(void* list);
void FlushList(char* self) { char* list = self + 8; { char tmp[8]; BSTScatterTableBase_KillTable_lambda_90003d2a_bool(list, tmp, true); } BSTScatterTableBase_dtor_RadioManager_7(list); }
}   // namespace ns_SceneChannel_dtor

// @f4 0x140cc3700
namespace ns_SceneChannel_UpdateMusicState {
class BSSoundHandle {
public:
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;

    bool IsPlaying() const;
    unsigned __int64 GetDuration() const;
    void Seek(unsigned __int64);
};

namespace BSAudioUtil {
    unsigned int SecondsToMilliseconds(float);
}

class SceneChannel {
public:
    uint8_t pad0[0x38];
    float fTime;
    bool bFlag;

    void UpdateMusicState(BSSoundHandle& arhMusic);
};

void SceneChannel::UpdateMusicState(BSSoundHandle& arhMusic) {
    if (arhMusic.IsPlaying()) {
        bFlag = false;
        if (fTime > 0.0f) {
            unsigned __int64 ms = BSAudioUtil::SecondsToMilliseconds(fTime);
            __int64 pos = arhMusic.GetDuration() - ms;
            if (pos > 0) {
                arhMusic.Seek(pos);
            }
            fTime = 0.0f;
        }
    }
}
}   // namespace ns_SceneChannel_UpdateMusicState

// @f4 0x140cc3780
namespace ns_SceneChannel_GetBestHandles {
// addr: 0x140cc3780
// src: reasoned from PC_PDB_2019 0x140cc3780 (SceneChannel::GetBestHandles)

struct SceneHandles { unsigned int h[4]; };

struct SceneEntry
{   static bool IsSlotUnused(const SceneEntry* cur, const SceneEntry* end) { return cur < end && cur->next == nullptr; }
    unsigned int key;                    // 0x00
    SceneHandles value;        // 0x04
    char pad14[4];                       // 0x14
    SceneEntry* next;          // 0x18
};  // size 0x20

struct SceneMap
{
    unsigned int pad0;                   // 0x00
    unsigned int capacity;               // 0x04
    unsigned int free;                   // 0x08
    unsigned int pad0c;                  // 0x0c
    char pad10[0x10];                    // 0x10
    SceneEntry* entries;       // 0x20
};

struct SceneChannel_140cc3780
{
    char pad0[8];                        // 0x00
    SceneMap map;              // 0x08
    char pad30[8];                       // 0x30
};

bool BSTScatterTableBase_GetAtImpl_RadioManager_5(SceneMap* map, void* key, SceneHandles* out);

void SceneChannel_GetBestHandles(SceneChannel_140cc3780* self, SceneHandles* arOutHandles)
{
    SceneMap* map = &self->map;
    if (BSTScatterTableBase_GetAtImpl_RadioManager_5(map, self->pad30, arOutHandles)) return;
    if (map->capacity == map->free) return;
    SceneEntry* it = map->entries;
    if (!it) return;
    SceneEntry* end = it + map->capacity;
    while (SceneEntry::IsSlotUnused(it, end))
        ++it;
    if (it) {
        arOutHandles->h[0] = it->value.h[0];
        arOutHandles->h[1] = it->value.h[1];
        arOutHandles->h[2] = it->value.h[2];
        arOutHandles->h[3] = it->value.h[3];
    }
}
}   // namespace ns_SceneChannel_GetBestHandles

// @f4 0x140cc3800
namespace ns_TransmitterData_dtor {
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

namespace
{
    struct SceneChannel;

    template <class T, unsigned Count>
    struct StaticObjectCache {};

    struct TransmitterData;
}

extern StaticObjectCache<SceneChannel, 32> SceneChannelCache_2; // SceneChannelCache
// StaticObjectCache<SceneChannel, 32>::Release
void StaticObjectCache_SceneChannel_32_Release(StaticObjectCache<SceneChannel, 32>* apCache, SceneChannel* apObject);

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Field names are guesses from their use here; offsets are the real ones.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typename Traits::entry_type* pTable;
};

typedef BSTScatterTableEntry<unsigned int, SceneChannel*, BSTScatterTableDefaultKVStorage> SceneChannelEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, SceneChannel*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<SceneChannelEntry>, 8> >
    SceneChannelTable;
void BSTScatterTableBase_dtor_RadioManager(SceneChannelTable* apTable);

namespace
{
    struct TransmitterData
    {
        ~TransmitterData();

        void* pUnknown00; // meaning unknown
        SceneChannelTable channels;
    };

    // src: PC_PDB_2019 0x140cc3800
    TransmitterData::~TransmitterData()
    {
        SceneChannelTable& table = channels;
        SceneChannelEntry* pEntry = table.pTable;
        if (pEntry)
        {
            for (unsigned int uiRemaining = table.uiSize; uiRemaining--; ++pEntry)
            {
                if (pEntry->pNext)
                {
                    StaticObjectCache_SceneChannel_32_Release(&SceneChannelCache_2, pEntry->value);
                    pEntry->pNext = 0;
                }
            }
            void* pMemory = table.pTable;
            MemoryManager::GetSingleton().Deallocate(pMemory, false);
            table.uiSize = 0;
            table.pTable = 0;
        }
        else
            table.uiSize = 0;
        table.uiFree = table.uiLastFree = 0;
        BSTScatterTableBase_dtor_RadioManager(&table);
    }
}
}   // namespace ns_TransmitterData_dtor

// @f4 0x140cc3a00
namespace ns_ReceiverData_RecalcTunedFreq {
struct Object;

struct Context
{
    Object* self;
    float* first;
    float* second;
};

extern float real_7f7fffff;
extern char TransmitterMap_at_8;

void BSTScatterTableBase_ForEachImpl_lambda_a8e809a9(void* target, Context* context);
void ReceiverData_SetTunedFreq(Object* self, float value);

float ReceiverData_RecalcTunedFreq(Object* self)
{
    float second = 0.0f;
    float first = real_7f7fffff;
    Context context;
    context.self = self;
    context.first = &first;
    context.second = &second;
    BSTScatterTableBase_ForEachImpl_lambda_a8e809a9(&TransmitterMap_at_8, &context);
    ReceiverData_SetTunedFreq(self, second);
    return second;
}
}   // namespace ns_ReceiverData_RecalcTunedFreq

// @f4 0x140cc3b20
namespace ns_ReceiverData_StopStatic {
uint8_t BSSoundHandle_IsValid(char*);
void BSSoundHandle_Release(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ReceiverData_StopStatic(char* arg0)
{
    uint8_t result1 = BSSoundHandle_IsValid((arg0 + 0x30));
    if (result1 != 0) {
        BSSoundHandle_Release((arg0 + 0x30), 0);
    }
}
}   // namespace ns_ReceiverData_StopStatic

// @f4 0x140cc4400
namespace ns_ReceiverData_ClearRangeMap {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry {
	void* key;                  // 00
	void* value;                // 08
	HashEntry* next;  // 10
};

// The table: bucket array at 0x28.
struct HashTable {
	uint8_t unk00[0xc];
	uint32_t count;     // 0c
	uint32_t limit;     // 10
	uint32_t unk14;     // 14
	void* end;          // 18
	uint64_t unk20;
	HashEntry* buckets; // 28
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t RangeInfoCache_2;

void StaticObjectCache_RangeInfo_256_Release(uint8_t* owner, void* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table and frees its bucket array.
void ReceiverData_ClearRangeMap(HashTable* table)
{
	HashEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				StaticObjectCache_RangeInfo_256_Release(&RangeInfoCache_2, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		entry = table->buckets;
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
		table->count = 0;
		table->limit = 0;
		table->buckets = 0;
		table->unk14 = 0;
	} else {
		table->count = 0;
		table->limit = 0;
		table->unk14 = 0;
	}
}
}   // namespace ns_ReceiverData_ClearRangeMap

// @f4 0x140cc4800
namespace ns_GetTransmitterData {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" bool TESObjectREFR_GetTransmitterData(void* self, void* arg);

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool GetTransmitterData_RadioManager(void* self, void* arg)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        bool r = TESObjectREFR_GetTransmitterData(ptr, arg);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return r;
    }
    return false;
}
}   // namespace ns_GetTransmitterData

// @f4 0x140cc4880
namespace ns_SetSoundPositionFromReceiver {
// Resolves the source object and writes it to the out pointer.
// src: traced callee
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* arg, void** out);

// Assigns the resolved value to the owner.  src: traced callee
extern "C" void BSSoundHandle_SetObjectToFollow(void* self, void* value);

// Assigns the embedded value at obj+0xd0 to the owner.  src: traced callee
extern "C" void BSSoundHandle_SetPosition(void* self, void* value);

// The reference-counted interface that the payload begins with.  src: reasoned name
struct RefCounted {
    void** vtable;        // 0x00
    volatile long count;  // 0x08
};

// The payload reached through the looked-up object.  src: reasoned name
struct Payload;

// The virtual table of the payload: the slot at 0x460 returns the value.
// src: reasoned name
struct PayloadVtable {
    uint8_t pad00[0x460];
    void* (*getValue)(Payload* self);  // 0x460
};

// The payload reached through the looked-up object.  src: reasoned name
struct Payload {
    PayloadVtable* vtable;  // 0x000
    uint8_t pad08[0x18];    // 0x008
    RefCounted refcount;    // 0x020
    uint8_t pad30[0xa0];    // 0x030
    uint8_t embedded;       // 0x0d0
};

// The resolver's object.  src: reasoned name
struct ResolverObject {
    PayloadVtable* vtable;  // 0x00
};

// Looks up the object, hands its value to the owner and releases the lookup
// reference.  src: reasoned name
void SetSoundPositionFromReceiver_RadioManager(void* self, void* arg)
{
    void* resolved = NULL;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arg, &resolved);
    Payload* object = (Payload*)resolved;
    if (object == NULL)
        return;

    void* value = object->vtable->getValue(object);
    if (value != NULL)
        BSSoundHandle_SetObjectToFollow(self, value);
    else
        BSSoundHandle_SetPosition(self, &object->embedded);

    RefCounted* ref = &object->refcount;
    long old = _InterlockedExchangeAdd(&ref->count, -1);
    if (((old - 1) & 0x3ff) == 0)
        ((void (*)(RefCounted*))ref->vtable[1])(ref);
}
}   // namespace ns_SetSoundPositionFromReceiver

// @f4 0x140cc4910
namespace ns_GetActiveReceivers {
void BSTScatterTableBase_ForEachImpl_lambda_4eb2a017(char*, void*);
extern char ReceiverMap_at_8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GetActiveReceivers(char* arg0, char* arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg0;
    out1.f8 = arg1;
    BSTScatterTableBase_ForEachImpl_lambda_4eb2a017(ReceiverMap_at_8, &out1);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
    bool value3 = value2 > 0;
    return value3;
}
}   // namespace ns_GetActiveReceivers

// @f4 0x140cc4970
namespace ns_lambda_4eb2a017_operator_call {
// The predicate that decides whether a candidate object joins the collection.  src: reasoned name
extern "C" bool ReceiverData_ActivelyReceives(void* object, void* parameter);

// A scrap-array allocator together with the block it lends to a BSTArray: the scrap heap, the block, its
// capacity and the element count held in the trailing BSTArrayBase.  src: reasoned name
class BSScrapArrayAllocator {
public:
    void* heap;            // 0x00
    void* data;            // 0x08
    uint32_t capacity;     // 0x10
    uint32_t pad14;        // 0x14
    BSTArrayBase base;     // 0x18
};

// The context the collector runs against: the predicate's parameter and the collection to fill.  src: reasoned name
struct CollectorContext {
    void* parameter;                     // 0x00
    BSScrapArrayAllocator* collection;   // 0x08
};

// Adds the object to the collection when the predicate selects it, and keeps the visitor running either way.
// src: reasoned name
int CollectMatchingPointer(void* context, void* unused, void* object)
{
    CollectorContext* collector = (CollectorContext*)context;
    if (ReceiverData_ActivelyReceives(object, collector->parameter))
    {
        BSScrapArrayAllocator* collection = collector->collection;
        uint32_t capacity = collection->capacity;
        uint32_t index = collection->base.AddUninitialized(
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(collection), capacity, 8);
        if (index != (uint32_t)-1)
        {
            size_t offset = (size_t)index * 8;
            void** slot = (void**)((char*)collection->data + offset);
            if (slot)
                *slot = object;
        }
    }
    return 1;
}
}   // namespace ns_lambda_4eb2a017_operator_call

// @f4 0x140cc4a00
namespace ns_GetFirstActiveReceiver {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned int auiVal, unsigned int auiStart);
}

class TESObjectREFR;

template <uint32_t IndexBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : uiHandle(other.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return uiHandle == other.uiHandle; }

    uint32_t uiHandle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace {

struct ReceiverData;
struct TransmitterData;

struct TransmitterEntry {
    ObjectRefHandle key;
    uint32_t pad04;
    TransmitterData* value;
    TransmitterEntry* next;
};

struct TransmitterTable {
    uint64_t field00;
    uint32_t field08;
    uint32_t uiSize;
    uint64_t field10;
    TransmitterEntry* pSentinel;
    uint64_t field20;
    TransmitterEntry* pEntries;

    bool GetAt(const ObjectRefHandle& arKey, TransmitterData*& arOut) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey.uiHandle, 0);

        TransmitterEntry* pFound = nullptr;
        if (pEntries) {
            TransmitterEntry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->next) {
                do {
                    if (pEntry->key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->next;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = (pFound != nullptr);
        if (bFound)
            arOut = pFound->value;
        return bFound;
    }
};

struct ActiveReceiverFunctor {
    ActiveReceiverFunctor(TransmitterData*& arTransData, ReceiverData*& arRetval)
        : pTransData(&arTransData), pRetval(&arRetval) {}

    TransmitterData** pTransData;
    ReceiverData** pRetval;
};

struct ReceiverTable {
    void BSTScatterTableBase_ForEachImpl_lambda_5d8f05d7(const ActiveReceiverFunctor& arFunctor);
    uint64_t field00;
};

}

extern "C" TransmitterTable TransmitterMap_2;
extern "C" ReceiverTable ReceiverMap_at_8;

namespace {

// src: PC_PDB_2019 0x140cc4a00
ReceiverData* GetFirstActiveReceiver(ObjectRefHandle ahTransRef)
{
    ReceiverData* pretval = nullptr;
    TransmitterData* ptransData = nullptr;
    if (TransmitterMap_2.GetAt(ahTransRef, ptransData)) {
        ReceiverMap_at_8.BSTScatterTableBase_ForEachImpl_lambda_5d8f05d7(ActiveReceiverFunctor(ptransData, pretval));
    }
    return pretval;
}

}
}   // namespace ns_GetFirstActiveReceiver

// @f4 0x140cc4af0
namespace ns_lambda_5d8f05d7_operator_call {
uint64_t ReceiverData_ActivelyReceives(uint64_t, uint64_t);

bool lambda_5d8f05d7_operator_call(uint64_t *argument1,uint64_t argument2,uint64_t argument3)

{
  char value1;

  value1 = (char)(ReceiverData_ActivelyReceives((uint64_t)(argument3),(uint64_t)(*(uint64_t *)*argument1)));
  if (value1 != '\0') {
    *(uint64_t *)argument1[1] = argument3;
  }
  return *(int64_t *)argument1[1] == 0;
}
}   // namespace ns_lambda_5d8f05d7_operator_call

// @f4 0x140cc4b40
namespace ns_StopHandlesForReceiver {
namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

class BSSoundHandle
{
public:
    unsigned char BSSoundHandle_IsValid() const;   // GetSoundType (its decorated name is not in the symbol map)
    bool Release(bool abImmediate);

    unsigned int uiSoundID;   // 0x00
    bool bAssumeSuccess;      // 0x04
    unsigned char ucState;    // 0x05
};

namespace
{
struct ReceiverData
{
    unsigned char ucData[0x30];  // 0x00
    BSSoundHandle kStaticSound;  // 0x30
};

struct RadioEntry;

// The radio handle table's key carries no data of its own.
struct RadioKey
{
};

// Radio handle table: scatter-table entries hold the key, the value and the chain link (null when the slot is free).
struct HandleTable
{
    struct Entry
    {
        unsigned __int64 uiKey;  // 0x00
        RadioEntry* pValue;      // 0x08
        Entry* pNext;            // 0x10
    };

    unsigned int uiUnk00;      // 0x00
    unsigned int uiUnk04;      // 0x04
    unsigned int uiUnk08;      // 0x08
    unsigned int uiCapacity;   // 0x0C
    unsigned int uiFree;       // 0x10
    unsigned int uiLastFree;   // 0x14
    Entry* pSentinel;          // 0x18
    unsigned __int64 uiUnk20;  // 0x20
    Entry* pEntries;           // 0x28
};

// The lambda in StopHandlesForReceiver: stops one handle that belongs to the receiver (compiled out of line).
struct StopReceiverHandle
{
    BSContainer::ForEachResult lambda_cfe156ac_operator_call(const RadioKey& arKey, RadioEntry* apEntry) const;   // the lambda's operator()

    ReceiverData* pRcvrData;
};
}

extern HandleTable TransmitterMap_2;

namespace
{
// src: PC_PDB_2019 0x140cc4b40
// Q14: the skip over free slots at the start computes its condition into a bool, which keeps the game's unrotated loop.
void StopHandlesForReceiver(ReceiverData& arRcvrData, bool abStaticToo)
{
    HandleTable::Entry* pEntries = TransmitterMap_2.pEntries;
    unsigned int uiCapacity = TransmitterMap_2.uiCapacity;
    StopReceiverHandle kFunctor = { &arRcvrData };

    HandleTable::Entry* pIter = 0;
    HandleTable::Entry* pLast = 0;
    if (pEntries)
    {
        pIter = pEntries;
        pLast = pEntries + uiCapacity;
        while (true)
        {
            bool bSkip = pIter < pLast && !pIter->pNext;
            if (!bSkip)
                break;
            ++pIter;
        }
    }

    HandleTable::Entry* pEnd = 0;
    if (pEntries)
        pEnd = pEntries + uiCapacity;

    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    while (pIter != pEnd && eResult == BSContainer::FER_CONTINUE)
    {
        RadioKey kKey;
        eResult = kFunctor.lambda_cfe156ac_operator_call(kKey, pIter->pValue);
        do
            ++pIter;
        while (pIter < pLast && !pIter->pNext);
    }

    if (abStaticToo && arRcvrData.kStaticSound.BSSoundHandle_IsValid())
        arRcvrData.kStaticSound.Release(false);
}
}

// Keeps the unit's copy alive for the check.
void (*const DAT_StopHandlesForReceiver)(ReceiverData&, bool) = StopHandlesForReceiver;
}   // namespace ns_StopHandlesForReceiver

// @f4 0x140cc4e40
namespace ns_lambda_d6be22a3_operator_call {
struct SoundData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t channelID;
};

struct Closure
{
    SoundData* data;
};

struct SoundChannel
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* source;
};

struct ChannelObject
{
    uint64_t unk00;
    SoundChannel channel;
};

struct SoundHandle
{
    uint32_t soundID;
    uint8_t status;
    uint8_t status_hi;
    uint16_t unk06;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t& crc, uint32_t value, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_3(SoundChannel* channel, void* source, uint32_t crc, uint32_t* channelID, SoundHandle** handles);
bool BSSoundHandle_IsValid(SoundHandle* handle);
bool BSSoundHandle_Release(SoundHandle* handle, bool flag);

// src: PC_PDB_2019 0x140cc4e40
int lambda_d6be22a3_operator_call(Closure* closure, void*, ChannelObject* channelObject)
{
    SoundData* data = closure->data;
    SoundHandle handles[2];
    handles[0].soundID = 0xffffffff;
    handles[0].status = 0x0; handles[0].status_hi = 0x0;
    handles[1].soundID = 0xffffffff;
    handles[1].status = 0x0; handles[1].status_hi = 0x0;

    uint32_t crc;
    SoundChannel* channel = &channelObject->channel;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, data->channelID, 0);

    SoundHandle* handleList = &handles[0];
    if (BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_3(channel, channel->source, crc, &data->channelID, &handleList))
    {
        if (BSSoundHandle_IsValid(&handles[1]))
            BSSoundHandle_Release(&handles[1], false);
        if (BSSoundHandle_IsValid(&handles[0]))
            BSSoundHandle_Release(&handles[0], false);
    }
    return 1;
}
}   // namespace ns_lambda_d6be22a3_operator_call

// @f4 0x140cc4f00
namespace ns_SyncToTransmitter {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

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
                } while (entry && entry != sentinel);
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

// @f4-second-body 0x0000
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
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


struct ReceiverSlot {
    uint8_t unk00[0x3d];
    bool synced;
};

namespace A0xa30a2e76 {
struct ReceiverData {
    BSTHashMap<uint32_t, ReceiverSlot*, BSTDefaultScatterTable> map;
};

struct TransmitterData {
    BSTHashMap<uint32_t, ReceiverSlot*, BSTDefaultScatterTable> map;
    uint32_t key;
};
}

extern "C" void BSTScatterTableBase_ForEachImpl_lambda_27f8f9c3(void* table, void* functor);

namespace {

// src: PC_PDB_2019 0x140cc4f00
bool SyncToTransmitter(A0xa30a2e76::ReceiverData& arNewRcvrData, A0xa30a2e76::TransmitterData& arTransData)
{
    bool bsynced = false;
    struct Functor {
        A0xa30a2e76::ReceiverData& rcvr;
        bool& synced;
        Functor(A0xa30a2e76::ReceiverData& r, bool& s) : rcvr(r), synced(s) {}
    } functor(arNewRcvrData, bsynced);
    BSTScatterTableBase_ForEachImpl_lambda_27f8f9c3(&arTransData.map.table, &functor);

    ReceiverSlot* slot;
    if (arNewRcvrData.map.GetAt(arTransData.key, slot))
        slot->synced = true;
    return bsynced;
}

}
}   // namespace ns_SyncToTransmitter

// @f4 0x140cc4fd0
namespace ns_lambda_27f8f9c3_operator_call {
// Two values carried by the visitor.
struct VisitorPair {
    void* first;
    void* second;
};

struct VisitedEntry {
    void* key;
    char children[8];
};

// The pair plus the entry being visited, handed to the child walk.
struct VisitorFrame {
    VisitorPair pair;
    VisitedEntry** entry;
};

void BSTScatterTableBase_ForEachImpl_lambda_4d1281f6(void* children, VisitorFrame* frame);

// src: reasoned name (forwards the visitor's pair and the current entry to the walk over the entry's children; always continues)
int VisitEntryChildren(const VisitorPair* pair, void* unused, VisitedEntry* entry)
{
    VisitorFrame frame;
    frame.pair.first = pair->first;
    frame.pair.second = pair->second;
    frame.entry = &entry;
    BSTScatterTableBase_ForEachImpl_lambda_4d1281f6(entry->children, &frame);
    return 1;
}
}   // namespace ns_lambda_27f8f9c3_operator_call

// @f4 0x140cc5430
namespace ns_lambda_5e42481a_operator_call {
// addr: 0x140cc5430
// src: PC_PDB_2019 0x140cc5430
// src: public symbols

class BSISoundOutputModel;
class BSISoundCategory;

class BGSSoundOutput
{
public:
    void* vtbl;
    void* field08;
    void* field10;
    void* field18;
    char  outputModel[8];                 // +0x20
};

class BGSSoundCategory
{
public:
    void* vtbl;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    char  category[8];                    // +0x30
};

struct BSPointerHandle
{
    unsigned int value;
};

struct RadioTarget
{
    char pad[0x30];
    int  tunedId;                         // +0x30
};

struct RadioTargetRef
{
    RadioTarget* target;
};

struct RadioReceiver
{
    char pad[0x38];
    BSPointerHandle object;     // +0x38
    BGSSoundOutput* output;     // +0x40
};

struct RadioCategoryRef
{
    BGSSoundCategory* category;
};

struct SetupSoundClosure
{
    RadioTargetRef*   targetRef;
    int*                        tunedId;
    bool*                       pipboyVoice;
    RadioReceiver*    receiver;
    RadioCategoryRef* categoryRef;
};

struct SoundBase
{
    unsigned int id;
    unsigned char flag;
    unsigned char flag2;
};

struct ManagerBase
{
};

class BSSoundHandle : public SoundBase
{
public:
    void SetOutputModel(const BSISoundOutputModel* apOutputModel);
    void SetSoundCategory(const BSISoundCategory* apCategory, unsigned short ausUnk);
    bool IsPlaying() const;
    bool IsPaused() const;
    bool Play();
};

class BSAudioManager : public ManagerBase
{
public:
    void GetSyncedPlaybackSoundHandle(BSSoundHandle& arhSource, BSSoundHandle& arhDestination, unsigned int auiFlags);
};

BSAudioManager* BSAudioManager_QInstance();
void  SetSoundPositionFromReceiver_RadioManager(BSSoundHandle& arhDestination, const BSPointerHandle& ahObject);
BGSSoundOutput* BGSAudio_QPipboyVoiceOutputModel();

void lambda_5e42481a_operator_call(SetupSoundClosure* apClosure, BSSoundHandle& arhSource,
                   BSSoundHandle& arhDestination, bool aIsVoice)
{
    unsigned int uiFlags = 0x8000;
    if (aIsVoice)
        uiFlags = 0;
    uiFlags |= 0x90;

    BSAudioManager_QInstance()->GetSyncedPlaybackSoundHandle(arhDestination, arhSource, uiFlags);

    apClosure->targetRef->target->tunedId = *apClosure->tunedId;

    if (!*apClosure->pipboyVoice)
    {
        BSPointerHandle hObject = apClosure->receiver->object;
        SetSoundPositionFromReceiver_RadioManager(arhDestination, hObject);
    }

    BGSSoundOutput* pOutput;
    if (*apClosure->pipboyVoice && aIsVoice)
        pOutput = BGSAudio_QPipboyVoiceOutputModel();
    else
        pOutput = apClosure->receiver->output;

    arhDestination.SetOutputModel(pOutput ? reinterpret_cast<const BSISoundOutputModel*>(pOutput->outputModel) : nullptr);

    BGSSoundCategory* pCategory = apClosure->categoryRef->category;
    arhDestination.SetSoundCategory(pCategory ? reinterpret_cast<const BSISoundCategory*>(pCategory->category) : nullptr, 0);

    if (arhSource.IsPlaying() || arhSource.IsPaused())
        arhDestination.Play();
}
}   // namespace ns_lambda_5e42481a_operator_call

// @f4 0x140cc5540
namespace ns_TrySyncPlayback {
void BSTScatterTableBase_ForEachImpl_lambda_8f3db67f(char*, void*);
extern char TransmitterMap_at_8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t TrySyncPlayback_ReceiverData(char* arg0)
{
    struct Local20 {
        char* f0;
        void* f8;
    };
    Local20 out1;
    uint8_t out2;
    out1.f0 = arg0;
    out2 = 0x0;
    out1.f8 = &out2;
    BSTScatterTableBase_ForEachImpl_lambda_8f3db67f(TransmitterMap_at_8, &out1);
    uint8_t value2 = out2;
    return value2;
}
}   // namespace ns_TrySyncPlayback

// @f4 0x140cc55a0
namespace ns_lambda_8f3db67f_operator_call {
extern bool ReceiverData_ActivelyReceives(void* receiver, void* apTransData);
extern bool SyncToTransmitter_ReceiverData_TransmitterData(void* receiver, void* apTransData);

struct RadioSyncCapture {
    void* receiver;
    bool* flag;
};

// src: PC_PDB_2019 0x140cc55a0
int lambda_8f3db67f_operator_call(RadioSyncCapture* self, void* __formal, void* apTransData) {
    if (ReceiverData_ActivelyReceives(self->receiver, apTransData)) {
        *self->flag = SyncToTransmitter_ReceiverData_TransmitterData(self->receiver, apTransData) || *self->flag;
    }
    return 1;
}
}   // namespace ns_lambda_8f3db67f_operator_call

// @f4 0x140cc5600
namespace ns_InitPipboyReceiver {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    int m38;
    uint8_t pad3c[0x4];
    void* m40;
};

struct Object2
{
    uint8_t pad0[0x38];
    int m38;
    uint8_t pad3c[0x4];
    uint64_t m40;
    int m48;
    uint8_t pad4c[0x4];
    uint64_t m50;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20;
};

extern Object* pPipboyReceiver_2;
extern unsigned char ReceiverMap_at_8[];
extern unsigned char RadioStateLock_2[];
extern unsigned char ReceiverDataCache_2[];
extern void* ReceiverMap_pTable;
extern void* pPlayer_2;
void TESObjectREFR_GetHandle(void*, void*);
void* BGSAudio_QPipboyMusicOutputModel(int);
unsigned char BSTScatterTableKernel_SetAt_RadioManager_5(void*, void*, int, void*, void*, void*);
void* StaticObjectCache_ReceiverData_64_Acquire(void*);
void BSTScatterTableBase_Rehash_RadioManager_5(void*);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);

void InitPipboyReceiver()
{
    int hplayerRef;
    char tmp3;
    int tmp2;
    BSReadWriteLock_LockForWrite(RadioStateLock_2);
    pPipboyReceiver_2 = (Object*)StaticObjectCache_ReceiverData_64_Acquire(ReceiverDataCache_2);
    TESObjectREFR_GetHandle(pPlayer_2, &hplayerRef);
    Object* receiver = pPipboyReceiver_2;
    int handleValue = hplayerRef;
    receiver->m38 = handleValue;
    void* result = BGSAudio_QPipboyMusicOutputModel(handleValue);
    pPipboyReceiver_2->m40 = result;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp2, hplayerRef, 0);
    int value = tmp2;
    Object** receiverPtr = &pPipboyReceiver_2;
    if ((BSTScatterTableKernel_SetAt_RadioManager_5(ReceiverMap_at_8, ReceiverMap_pTable, tmp2, &hplayerRef, receiverPtr, &tmp3)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_RadioManager_5(ReceiverMap_at_8);
        } while ((BSTScatterTableKernel_SetAt_RadioManager_5(ReceiverMap_at_8, ReceiverMap_pTable, value, &hplayerRef, receiverPtr, &tmp3)) == 0);
    }
    BSReadWriteLock_UnlockWrite(RadioStateLock_2);
}
}   // namespace ns_InitPipboyReceiver

// @f4 0x140cc5700
namespace ns_RadioPathSearch {
class TESObjectREFR;

class BSPathingLocation
{
 public:
    unsigned char data[48];
};

class BSPathingLockData;

extern void* BSTSingletonSDMBase_pinstanceS_3;

void Pathing_MakePathingLocation_TESObjectREFR(void* pathing, BSPathingLocation* location, const TESObjectREFR* refr);
float Pathing_ComputeTeleportDoorPathLength(void* pathing, const BSPathingLocation* start, const BSPathingLocation* end, float maxRange, BSPathingLockData* lockData, int disposition);
void BSPathingLocation_dtor(BSPathingLocation* location);

namespace
{

// src: PC_PDB_2019 0x140cc5700
float RadioPathSearch(TESObjectREFR& arTransmitter, TESObjectREFR& arReceiver, float aMaxRange)
{
    BSPathingLocation start;
    BSPathingLocation end;
    Pathing_MakePathingLocation_TESObjectREFR(BSTSingletonSDMBase_pinstanceS_3, &start, &arTransmitter);
    Pathing_MakePathingLocation_TESObjectREFR(BSTSingletonSDMBase_pinstanceS_3, &end, &arReceiver);
    float result = Pathing_ComputeTeleportDoorPathLength(BSTSingletonSDMBase_pinstanceS_3, &start, &end, aMaxRange, nullptr, 3);
    BSPathingLocation_dtor(&end);
    BSPathingLocation_dtor(&start);
    return result;
}

}
}   // namespace ns_RadioPathSearch

// @f4 0x140cc5d60
namespace ns_lambda_a048067f_helper_func_cdecl {
void lambda_a048067f_operator_call(uint32_t, uint32_t*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void lambda_a048067f_helper_func_cdecl(char* arg0, void* arg1)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg0);
    out1 = value1;
    lambda_a048067f_operator_call(0, &out1, arg1);
}
}   // namespace ns_lambda_a048067f_helper_func_cdecl

// @f4 0x140cc5e20
namespace ns_PlayDetectionMessage {
extern "C" uint8_t bFirstUpdate_2;
extern "C" const char* sRadioStationDefaultName_uValue_str;
extern SettingT<GameSettingCollection> sRadioStationDiscovered;
extern SettingT<GameSettingCollection> sRadioSignalLost;

const char* TESObjectREFR_GetDisplayFullName(void* p);
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
void SendHUDMessage_ShowRadioMessage(const char* s);

void PlayDetectionMessage(bool discovered, void* obj) {
    if (bFirstUpdate_2) {
        return;
    }
    Setting* s = discovered ? (Setting*)&sRadioStationDiscovered : (Setting*)&sRadioSignalLost;
    const char* name = obj ? TESObjectREFR_GetDisplayFullName(obj) : 0;
    if (!name || !*name) {
        name = sRadioStationDefaultName_uValue_str;
    }
    char buf[1024];
    FormatTextBuffer(buf, 1024, s->uValue.str, name);
    SendHUDMessage_ShowRadioMessage(buf);
}
}   // namespace ns_PlayDetectionMessage

// @f4 0x140cc5ea0
namespace ns_IsAnyOtherDetected {
class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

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
        BSCRC32::GenerateCRC(hash, key.handle, 0);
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
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

namespace A0xa30a2e76 {
struct TransmitterData {
    uint8_t unk00[0x3e];
    bool bDetected;
};
}

struct DetectedVisitor {
    bool& botherDetected;
    const ObjectRefHandle& aQueryRepeater;
    A0xa30a2e76::TransmitterData*& potherTransData;
};

struct ConstShim {
    DetectedVisitor& functor;
};

namespace A0xa30a2e76 {
struct RepeaterData {
    uint64_t unk00;
    struct Set {
        void BSTScatterTableBase_ForEachImpl_RadioManager_4(ConstShim& functor) const; // ForEachImpl<SetForEachConstShimFunctor<lambda>>
    } repeaters;
};
}

typedef BSTHashMap<ObjectRefHandle, A0xa30a2e76::TransmitterData*, BSTDefaultScatterTable> TransmitterMap;
typedef BSTHashMap<ObjectRefHandle, A0xa30a2e76::RepeaterData*, BSTDefaultScatterTable> RepeaterMap;

extern TransmitterMap TransmitterMap_2;
extern RepeaterMap RepeaterMap_2;

namespace {

// src: PC_PDB_2019 0x140cc5ea0
bool IsAnyOtherDetected(ObjectRefHandle aQueryRepeater, ObjectRefHandle aRepeaterSource)
{
    A0xa30a2e76::TransmitterData* potherTransData = 0;
    if (TransmitterMap_2.GetAt(aRepeaterSource, potherTransData) && potherTransData->bDetected)
        return true;

    bool botherDetected = false;
    A0xa30a2e76::RepeaterData* prepeaters;
    if (RepeaterMap_2.GetAt(aRepeaterSource, prepeaters)) {
        DetectedVisitor visitor = { botherDetected, aQueryRepeater, potherTransData };
        ConstShim shim = { visitor };
        prepeaters->repeaters.BSTScatterTableBase_ForEachImpl_RadioManager_4(shim);
    }
    return botherDetected;
}

}
}   // namespace ns_IsAnyOtherDetected

// @f4 0x140cc6030
namespace ns_lambda_16aee748_operator_call {
struct HandleTable;

struct HandleEntry
{
    char pad00[0x3E];
    bool active;  // 3E
};

extern HandleTable TransmitterMap_at_8;

bool BSTScatterTableBase_GetAtImpl_RadioManager_4(HandleTable* table, const uint32_t& handle, HandleEntry*& entry);

struct FindOtherActiveVisitor
{
    bool* found;                 // 00
    const uint32_t* skipHandle;  // 08
    HandleEntry** entry;         // 10
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

BSContainer::ForEachResult lambda_16aee748_operator_call(FindOtherActiveVisitor* visitor, const uint32_t& handle)
{
    *visitor->found = handle != *visitor->skipHandle && BSTScatterTableBase_GetAtImpl_RadioManager_4(&TransmitterMap_at_8, handle, *visitor->entry) &&
                      (*visitor->entry)->active;
    return *visitor->found ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_lambda_16aee748_operator_call

// @f4 0x140cc63c0
namespace ns_lambda_90003d2a_operator_call {
uint8_t BSSoundHandle_IsValid(char*);
void BSSoundHandle_Release(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_90003d2a_operator_call(char* arg0, char* arg1, char* arg2)
{
    uint8_t result1 = BSSoundHandle_IsValid((arg2 + 0x8));
    if (result1 != 0) {
        BSSoundHandle_Release((arg2 + 0x8), 0);
    }
    uint8_t result4 = BSSoundHandle_IsValid(arg2);
    if (result4 != 0) {
        BSSoundHandle_Release(arg2, 0);
    }
    return 1;
}
}   // namespace ns_lambda_90003d2a_operator_call

// @f4 0x140cc6420
namespace ns_lambda_90003d2a_helper_func_cdecl {
struct Handle
{
    void* object;
};

bool BSSoundHandle_IsValid(Handle* handle);
void BSSoundHandle_Release(Handle* handle, void* arg);

struct HandlePair
{
    Handle first;
    Handle second;
};

struct Owner
{
    int lambda_90003d2a_helper_func_cdecl(const HandlePair* source);
};

int Owner::lambda_90003d2a_helper_func_cdecl(const HandlePair* source)
{
    __declspec(align(16)) HandlePair pair = *source;
    if (BSSoundHandle_IsValid(&pair.second))
        BSSoundHandle_Release(&pair.second, 0);
    if (BSSoundHandle_IsValid(&pair.first))
        BSSoundHandle_Release(&pair.first, 0);
    return 1;
}
}   // namespace ns_lambda_90003d2a_helper_func_cdecl

// @f4 0x140cc6480
namespace ns_lambda_11de3acc_operator_call {
extern unsigned char SceneChannelCache_2[];
void StaticObjectCache_SceneChannel_32_Release(void*, void*, void*);

int lambda_11de3acc_operator_call(void* apArg1, void* apArg2, void* apArg3)
{
    StaticObjectCache_SceneChannel_32_Release(SceneChannelCache_2, apArg3, apArg3);
    return 1;
}
}   // namespace ns_lambda_11de3acc_operator_call

// @f4 0x140cc64b0
namespace ns_lambda_11de3acc_helper_func_cdecl {
extern unsigned char SceneChannelCache_2[];
void StaticObjectCache_SceneChannel_32_Release(void*);

int lambda_11de3acc_helper_func_cdecl()
{
    StaticObjectCache_SceneChannel_32_Release(SceneChannelCache_2);
    return 1;
}
}   // namespace ns_lambda_11de3acc_helper_func_cdecl

// @f4 0x140cc6c80
namespace ns_lambda_689284be_ctor {
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* lambda_689284be_ctor(void* rcx, void* rdx, void* r8, void* r9)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = rdx;
    obj->ptr2 = r8;
    obj->ptr3 = r9;
    return rcx;
}
}   // namespace ns_lambda_689284be_ctor

// @f4 0x140cc6ca0
namespace ns_lambda_689284be_operator_call {
class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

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

inline unsigned int HashKey(unsigned int key) { return key; }
inline unsigned int HashKey(const BSPointerHandle<TESObjectREFR>& key) { return key.handle; }

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, HashKey(key), 0);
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
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    static void* operator new(size_t, void* memory) { return memory; }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};


typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

namespace A0xa30a2e76 {
struct TransmitterData {
    uint8_t unk00[0x28];
    float fMinRange;
    float fMaxRange;
    uint8_t unk30[0x0e];
    bool bDetected;
};

struct RepeaterRange {
    uint8_t unk00[0x34];
    float fMinRange;
    float fMaxRange;
    bool bDetected;
};
}

typedef BSTHashMap<ObjectRefHandle, A0xa30a2e76::TransmitterData*, BSTDefaultScatterTable> TransmitterMap;

template <class T>
inline const T& Min(const T& a, const T& b) { return a < b ? a : b; }
template <class T>
inline const T& Max(const T& a, const T& b) { return a > b ? a : b; }

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace {

// the repeater visitor of RadioManager (a lambda capturing by reference)
struct RepeaterVisitor {
    const TransmitterMap& rtransmitters;
    A0xa30a2e76::RepeaterRange*& prange;
    BSScrapArray<A0xa30a2e76::TransmitterData*>& rsources;

    BSContainer::ForEachResult lambda_689284be_operator_call(const ObjectRefHandle& aRepeaterRef) const;
};

// src: PC_PDB_2019 0x140cc6ca0
BSContainer::ForEachResult RepeaterVisitor::lambda_689284be_operator_call(const ObjectRefHandle& aRepeaterRef) const
{
    A0xa30a2e76::TransmitterData* pdata;
    if (rtransmitters.GetAt(aRepeaterRef, pdata)) {
        prange->fMinRange = !(prange->fMinRange >= pdata->fMinRange) ? prange->fMinRange : pdata->fMinRange;
        prange->fMaxRange = prange->fMaxRange > pdata->fMaxRange ? prange->fMaxRange : pdata->fMaxRange;
        prange->bDetected = prange->bDetected || pdata->bDetected;
        rsources.Add(pdata);
    }
    return BSContainer::kContinue;
}

}
}   // namespace ns_lambda_689284be_operator_call

// @f4 0x140cc6fb0
namespace ns_lambda_4ff32c8f_operator_call {
extern unsigned char RangeInfoCache_2[];
void StaticObjectCache_RangeInfo_256_Release(void*, void*, void*);

int lambda_4ff32c8f_operator_call(void* apArg1, void* apArg2, void* apArg3)
{
    StaticObjectCache_RangeInfo_256_Release(RangeInfoCache_2, apArg3, apArg3);
    return 1;
}
}   // namespace ns_lambda_4ff32c8f_operator_call

// @f4 0x140cc6fe0
namespace ns_lambda_4ff32c8f_helper_func_cdecl {
extern unsigned char RangeInfoCache_2[];
void StaticObjectCache_RangeInfo_256_Release(void*);

int lambda_4ff32c8f_helper_func_cdecl()
{
    StaticObjectCache_RangeInfo_256_Release(RangeInfoCache_2);
    return 1;
}
}   // namespace ns_lambda_4ff32c8f_helper_func_cdecl

// @f4 0x140cc7900
namespace ns_lambda_5013f851_operator_call {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" void RegisterRadioTransmitterImpl_TESObjectREFR_u_int_TESObjectREFR_bool(void* self, uint32_t a, void* b, uint32_t c);

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int lambda_5013f851_operator_call(void* self, void* arg)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arg, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void* r8 = *reinterpret_cast<void**>(self);
        RegisterRadioTransmitterImpl_TESObjectREFR_u_int_TESObjectREFR_bool(ptr, 0, r8, 0);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace ns_lambda_5013f851_operator_call

// @f4 0x140cc7a80
namespace ns_lambda_11b8970e_operator_call {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" void RadioManager_UnregisterRadioTransmitter(void* self, uint32_t flags);

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int lambda_11b8970e_operator_call(void* self, void* a)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(a, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        RadioManager_UnregisterRadioTransmitter(ptr, 0);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace ns_lambda_11b8970e_operator_call

// @f4 0x140cc7ae0
namespace ns_lambda_11b8970e_helper_func_cdecl {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* a, void* b);
extern "C" void RadioManager_UnregisterRadioTransmitter(void* self, int flag);

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int lambda_11b8970e_helper_func_cdecl(void* self)
{
    uint32_t value = *static_cast<uint32_t*>(self);
    void* result = nullptr;
    uint32_t key = value;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&key, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        RadioManager_UnregisterRadioTransmitter(ptr, 0);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace ns_lambda_11b8970e_helper_func_cdecl

// @f4 0x140cc7bb0
namespace ns_lambda_a6ccea12_operator_call {
extern unsigned char TransmitterDataCache_2[];
void StaticObjectCache_TransmitterData_64_Release(void*, void*, void*);

int lambda_a6ccea12_operator_call(void* apArg1, void* apArg2, void* apArg3)
{
    StaticObjectCache_TransmitterData_64_Release(TransmitterDataCache_2, apArg3, apArg3);
    return 1;
}
}   // namespace ns_lambda_a6ccea12_operator_call

// @f4 0x140cc7be0
namespace ns_lambda_a6ccea12_helper_func_cdecl {
extern unsigned char TransmitterDataCache_2[];
void StaticObjectCache_TransmitterData_64_Release(void*);

int lambda_a6ccea12_helper_func_cdecl()
{
    StaticObjectCache_TransmitterData_64_Release(TransmitterDataCache_2);
    return 1;
}
}   // namespace ns_lambda_a6ccea12_helper_func_cdecl

// @f4 0x140cc7c10
namespace ns_lambda_7cda01f4_operator_call {
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" void BSSoundHandle_Release(void* self, uint32_t value);
extern "C" void StaticObjectCache_ReceiverData_64_Release(void* self, void* obj);
extern "C" void* ReceiverDataCache_2;

extern "C" int lambda_7cda01f4_operator_call(void* unused, void* unused2, void* obj)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(obj);
    if (BSSoundHandle_IsValid(p + 0x30)) {
        BSSoundHandle_Release(p + 0x30, 0);
    }
    StaticObjectCache_ReceiverData_64_Release(&ReceiverDataCache_2, obj);
    return 1;
}
}   // namespace ns_lambda_7cda01f4_operator_call

// @f4 0x140cc7c60
namespace ns_lambda_7cda01f4_helper_func_cdecl {
uint8_t BSSoundHandle_IsValid(char*);
void BSSoundHandle_Release(char*, uint32_t);
void StaticObjectCache_ReceiverData_64_Release(char*, char*);
extern char ReceiverDataCache_2[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_7cda01f4_helper_func_cdecl(char* arg0, char* arg1)
{
    uint8_t result1 = BSSoundHandle_IsValid((arg1 + 0x30));
    if (result1 != 0) {
        BSSoundHandle_Release((arg1 + 0x30), 0);
    }
    StaticObjectCache_ReceiverData_64_Release(ReceiverDataCache_2, arg1);
    return 1;
}
}   // namespace ns_lambda_7cda01f4_helper_func_cdecl

// @f4 0x140cc7cc0
namespace ns_lambda_6e35c7d1_operator_call {
extern unsigned char RepeaterDataCache_2[];
void StaticObjectCache_RepeaterData_16_Release(void*, void*, void*);

int lambda_6e35c7d1_operator_call(void* apArg1, void* apArg2, void* apArg3)
{
    StaticObjectCache_RepeaterData_16_Release(RepeaterDataCache_2, apArg3, apArg3);
    return 1;
}
}   // namespace ns_lambda_6e35c7d1_operator_call

// @f4 0x140cc7cf0
namespace ns_lambda_6e35c7d1_helper_func_cdecl {
extern unsigned char RepeaterDataCache_2[];
void StaticObjectCache_RepeaterData_16_Release(void*);

int lambda_6e35c7d1_helper_func_cdecl()
{
    StaticObjectCache_RepeaterData_16_Release(RepeaterDataCache_2);
    return 1;
}
}   // namespace ns_lambda_6e35c7d1_helper_func_cdecl

// @f4 0x140cc7d30
namespace ns_lambda_fccf3dca_operator_call {
// The growing byte buffer a save writes into: the block, its capacity and the
// number of bytes already used.  src: reasoned name
typedef struct
{
    uint8_t pad00[8];   // 0x00
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
    uint32_t size;      // 0x14
} Writer;

// Makes room for the given total byte count in the buffer.
// src: reasoned name
extern "C" void BGSSaveGameBuffer_ExpandBuffer(Writer* writer, uint32_t size);

// The stream that owns the buffer.  src: reasoned name
typedef struct
{
    Writer* writer;     // 0x00
} Stream;

// The handle the writer is reached through.  src: reasoned name
typedef struct
{
    Stream* stream;     // 0x00
} Context;

// Appends one float to the buffer and reports success.
// src: reasoned name
int32_t WriteFloat(Context* self, float value)
{
    Writer* w = self->stream->writer;
    uint32_t newSize = w->size + 4;
    if (newSize > w->capacity)
        BGSSaveGameBuffer_ExpandBuffer(w, newSize);
    *(float*)((char*)w->data + w->size) = value;
    w->size = newSize;
    return 1;
}
}   // namespace ns_lambda_fccf3dca_operator_call

// @f4 0x140cc7da0
namespace ns_lambda_593b10fd_operator_call {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(void* self, uint32_t a, uint32_t b);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_RadioManager(void* self, void* a, void* b, void* c, void* d);
extern "C" void StaticObjectCache_SceneChannel_32_Release(void* a, void* b);
extern "C" void* SceneChannelCache_2;

extern "C" uint32_t lambda_593b10fd_operator_call(void** self, uint32_t a, uint8_t* r8)
{
    void* rbx = *self;
    void* local50 = nullptr;
    uint8_t* rdi = r8 + 8;
    uint32_t edx = *reinterpret_cast<uint32_t*>(rbx);
    uint32_t local40;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&local40, edx, 0);
    uint32_t r8d = local40;
    void* rdx = *reinterpret_cast<void**>(rdi + 0x20);
    void* rax = &local50;
    void* r9 = rbx;
    void* rcx = rdi;
    void* local58 = rax;
    void* local20 = &local58;
    bool al = BSTScatterTableKernel_ConditionalRemoveAt_RadioManager(rcx, rdx, reinterpret_cast<void*>(static_cast<uintptr_t>(r8d)), r9, local20);
    if (al) {
        void* rdx2 = local50;
        StaticObjectCache_SceneChannel_32_Release(&SceneChannelCache_2, rdx2);
    }
    return 1;
}
}   // namespace ns_lambda_593b10fd_operator_call

// @f4 0x140cc81e0
namespace ns_lambda_298336ac_helper_func_cdecl {
void lambda_298336ac_operator_call(uint32_t, uint32_t*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void lambda_298336ac_helper_func_cdecl(char* arg0, void* arg1)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg0);
    out1 = value1;
    lambda_298336ac_operator_call(0, &out1, arg1);
}
}   // namespace ns_lambda_298336ac_helper_func_cdecl

// @f4 0x140cc8270
namespace ns_lambda_0eebc84f_operator_call {
class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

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

inline unsigned int HashKey(unsigned int key) { return key; }
inline unsigned int HashKey(const BSPointerHandle<TESObjectREFR>& key) { return key.handle; }

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, HashKey(key), 0);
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
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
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

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator(E* apTable, uint32_t size) : entry(0), last(0)
    {
        if (apTable) {
            entry = apTable;
            last = apTable + size;
            Skip();
        }
    }
    explicit BSTScatterTableIterator(E* apEnd) : entry(apEnd), last(apEnd) {}

    bool IsValid() const { return entry >= last || !entry->IsEmpty(); }
    void Skip()
    {
        while (!IsValid())
            ++entry;
    }

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }
    E* operator->() const { return entry; }

    E* entry;
    E* last;
};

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

    typedef BSTScatterTableIterator<typename Kernel::Entry> iterator;

    iterator begin() const { return iterator(this->entries, this->size); }
    iterator end() const { return iterator(this->entries ? this->entries + this->size : 0); }

    template <class F>
    __forceinline void ForEach(F& functor) const
    {
        iterator it = begin();
        iterator itEnd = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (it != itEnd && result == BSContainer::kContinue) {
            result = functor(it->first, it->second);
            ++it;
        }
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    template <class F>
    __forceinline void ForEach(F& functor) const { table.ForEach(functor); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

struct RADIO_DATA {
    float fFrequency;
    float fUnk04;
    uint32_t unk08;
    bool unk0C;
};

namespace A0xa30a2e76 {
struct ReceiverSlot {
    uint8_t unk00[0x3d];
    bool synced;
};

struct RangeInfo {
    uint8_t unk00[0x38];
    float fStrength;
    bool bDetected;
};

struct ReceiverData {
    RangeInfo* UpdateRangeInfo(ObjectRefHandle ahTransRef, const RADIO_DATA& arRadioData, ObjectRefHandle ahSource, ReceiverSlot* apSlot); // UpdateRangeInfo

    BSTHashMap<ObjectRefHandle, ReceiverSlot*, BSTDefaultScatterTable> map;
};

struct TransmitterData {
    BSTHashMap<uint32_t, ReceiverSlot*, BSTDefaultScatterTable> map;
    uint32_t key;
    ObjectRefHandle hSource;
};
}

namespace {
bool SyncToTransmitter(A0xa30a2e76::ReceiverData& arNewRcvrData, A0xa30a2e76::TransmitterData& arTransData);

// the slot visitor of RadioManager (a lambda capturing by reference)
struct SlotVisitor {
    A0xa30a2e76::ReceiverData*& rpreceiver;

    BSContainer::ForEachResult lambda_626279af_operator_call(uint32_t auiKey, A0xa30a2e76::ReceiverSlot* apSlot) const;
    BSContainer::ForEachResult operator()(uint32_t auiKey, A0xa30a2e76::ReceiverSlot* apSlot) const { return lambda_626279af_operator_call(auiKey, apSlot); }
};

// the transmitter visitor of RadioManager (a lambda capturing by reference)
struct TransmitterVisitor {
    A0xa30a2e76::ReceiverData*& rpreceiver;
    float& rfMinStrength;

    BSContainer::ForEachResult lambda_0eebc84f_operator_call(ObjectRefHandle ahTransRef, A0xa30a2e76::TransmitterData* apTransData, const RADIO_DATA& arRadioData) const;
};

// src: PC_PDB_2019 0x140cc8270
BSContainer::ForEachResult TransmitterVisitor::lambda_0eebc84f_operator_call(ObjectRefHandle ahTransRef, A0xa30a2e76::TransmitterData* apTransData, const RADIO_DATA& arRadioData) const
{
    A0xa30a2e76::ReceiverSlot* pslot = 0;
    bool bsynced = rpreceiver->map.GetAt(ahTransRef, pslot) && pslot && pslot->synced;
    A0xa30a2e76::ReceiverData*& self = rpreceiver;
    A0xa30a2e76::RangeInfo* prange = self->UpdateRangeInfo(ObjectRefHandle(ahTransRef), arRadioData, apTransData->hSource, pslot);
    if (bsynced != prange->bDetected) {
        if (!bsynced) {
            SyncToTransmitter(*rpreceiver, *apTransData);
        } else {
            SlotVisitor visitor = { rpreceiver };
            apTransData->map.ForEach(visitor);
            pslot->synced = false;
        }
    }
    float fstrength = 1.0f - prange->fStrength;
    rfMinStrength = !(rfMinStrength >= fstrength) ? rfMinStrength : fstrength;
    return BSContainer::kContinue;
}

}
}   // namespace ns_lambda_0eebc84f_operator_call

// @f4 0x140cc8440
namespace ns_lambda_140beac6_operator_call {
// src: PC_PDB_2019 0x140cc8440 (declaration types; members are read and written at byte offsets)

extern uint8_t SceneChannelCache_2[];
void BSTScatterTableBase_ConditionalRemoveImpl_lambda_b2753e73(uint8_t*, uint8_t*);
void StaticObjectCache_SceneChannel_32_Release(uint8_t*, uint8_t*);

uint32_t lambda_140beac6_operator_call(uint8_t* a0, uint64_t a1, uint64_t a2, uint64_t a3)
{
    uint8_t* a2_in = (uint8_t*)a2;
    uint64_t l28[4];
    uint8_t h8;
    uint64_t t0;
    a2 = (uint64_t)a2_in;
    *(uint64_t*)((uint8_t*)l28) = *(uint64_t*)(a0);
    *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)(uint8_t*)&h8;
    h8 = (uint8_t)0x0;
    *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)(uint8_t*)&a2;
    BSTScatterTableBase_ConditionalRemoveImpl_lambda_b2753e73((a2_in + 0x8), ((uint8_t*)l28));
    t0 = a2;
    if (*(uint32_t*)((uint8_t*)t0 + 0xc) - *(uint32_t*)((uint8_t*)t0 + 0x10) == 0) {
        *(uint8_t*)((uint8_t*)(uint8_t*)a3) = (uint8_t)0x1;
        StaticObjectCache_SceneChannel_32_Release(SceneChannelCache_2, (uint8_t*)t0);
    }
    return 1;
}
}   // namespace ns_lambda_140beac6_operator_call

// @f4 0x140cc84c0
namespace ns_lambda_626279af_operator_call {
// A script handle: an id and two small tag bytes.  src: reasoned name
struct Handle
{
    int32_t m_iId;      // +0x00
    uint8_t m_ucKind;   // +0x04
    uint8_t m_ucFlags;  // +0x05
};

// The two handles a lookup can fill.  src: reasoned name
struct HandlePair
{
    Handle m_auHandles[2];
};

// The header of the table the lookup reads.  src: reasoned name
struct LookupMap
{
    uint32_t m_uiPad00;
    uint32_t m_uiCount;   // +0x04
    uint64_t m_uiPad08;
    void*    m_pEnd;      // +0x10
    uint64_t m_uiPad18;
    void*    m_pBuckets;  // +0x20
};

// The lookup context, whose map starts at +0x08.  src: reasoned name
struct LookupSource
{
    uint8_t   m_auGap00[0x08];
    LookupMap m_map;         // +0x08
};

// An object that carries the lookup key at +0x38.  src: reasoned name
struct KeyedObject
{
    uint8_t  m_auGap00[0x38];
    uint32_t m_uiKey;        // +0x38
};

extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_3(LookupMap* pMap, void* pBuckets, uint32_t uiHash,
                              const uint32_t* pKey, HandlePair** ppHandles);
extern "C" uint16_t BGSAudio_QRadioStaticAttackTimeMS();
extern "C" bool BSSoundHandle_IsValid(Handle* pHandle);
extern "C" bool BSSoundHandle_FadeOutAndRelease(Handle* pHandle, uint16_t usKind);
extern "C" bool BSSoundHandle_Release(Handle* pHandle, uint8_t ucFlags);
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* pOut, uint32_t uiKey, uint32_t uiSeed);

// Resolves the object's key and releases whatever handles the lookup returned.
// src: reasoned name
int lambda_626279af_operator_call(void** ppOuter, uint32_t uiUnused, LookupSource* pSource)
{
    void* pInner = *(void**)ppOuter;

    HandlePair handles = { { { -1, 0, 0 }, { -1, 0, 0 } } };

    KeyedObject* pObject = *(KeyedObject**)pInner;
    uint32_t uiKey = pObject->m_uiKey;

    LookupMap* pMap = &pSource->m_map;
    uint32_t uiHash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&uiHash, uiKey, 0);

    const uint32_t* pKey = &pObject->m_uiKey;
    HandlePair* pHandles = &handles;
    if (!BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_3(pMap, pMap->m_pBuckets, uiHash, pKey, &pHandles))
        return 1;

    uint16_t usKind = BGSAudio_QRadioStaticAttackTimeMS();

    if (BSSoundHandle_IsValid(&handles.m_auHandles[1]))
    {
        if (usKind != 0)
            BSSoundHandle_FadeOutAndRelease(&handles.m_auHandles[1], usKind);
        else
            BSSoundHandle_Release(&handles.m_auHandles[1], 0);
    }

    if (BSSoundHandle_IsValid(&handles.m_auHandles[0]))
    {
        if (usKind != 0)
            BSSoundHandle_FadeOutAndRelease(&handles.m_auHandles[0], usKind);
        else
            BSSoundHandle_Release(&handles.m_auHandles[0], 0);
    }

    return 1;
}
}   // namespace ns_lambda_626279af_operator_call

// @f4 0x140cc8870
namespace ns_lambda_cc24b6d2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_cc24b6d2_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_cc24b6d2_operator_call

// @f4 0x140cc88f0
namespace ns_lambda_5b38cf02_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5b38cf02_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_5b38cf02_operator_call

// @f4 0x140cc8970
namespace ns_lambda_7b7881b3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7b7881b3_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_7b7881b3_operator_call

// @f4 0x140cc8a00
namespace ns_lambda_6c1e2d61_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_6c1e2d61_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_6c1e2d61_operator_call

// @f4 0x140cc8a20
namespace ns_lambda_6c1e2d61_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_6c1e2d61_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_6c1e2d61_helper_func_cdecl

// @f4 0x140cc8a70
namespace ns_lambda_9b75bac5_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9b75bac5_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_9b75bac5_operator_call

// @f4 0x140cc8ac0
namespace ns_lambda_9b75bac5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9b75bac5_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_9b75bac5_helper_func_cdecl

// @f4 0x140cc8b40
namespace ns_lambda_c50c0f65_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c50c0f65_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_c50c0f65_operator_call

// @f4 0x140cc8b90
namespace ns_lambda_c50c0f65_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c50c0f65_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_c50c0f65_helper_func_cdecl

// @f4 0x140cc8d40
namespace ns_BSCRC32_CRC_float_float_u_int {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t BSCRC32_CRC_float_float_u_int(const uint32_t* id, int flags)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, *id, flags);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_float_float_u_int

// @f4 0x140cc8d60
namespace ns_BSCRC32_CRC_float_float_u_int_BSIntToType_4 {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_float_float_u_int_BSIntToType_4(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace ns_BSCRC32_CRC_float_float_u_int_BSIntToType_4

// @f4 0x140cc8e60
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RadioManager {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RadioManager

// @f4 0x140cc8f30
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_2 {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_2

// @f4 0x140ccc0a0
namespace ns_BSTScatterTableBase_KillTable_lambda_11de3acc_bool {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry {
	void* key;                  // 00
	void* value;                // 08
	HashEntry* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry* buckets; // 20
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t SceneChannelCache_2;

void StaticObjectCache_SceneChannel_32_Release(uint8_t* owner, void* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_lambda_11de3acc_bool(HashTable* table, void* unused, bool freeBuckets)
{
	HashEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				StaticObjectCache_SceneChannel_32_Release(&SceneChannelCache_2, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_11de3acc_bool

// @f4 0x140ccc160
namespace ns_BSTScatterTableKernel_SetAt_RadioManager {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_RadioManager(HashTable* table, HashEntry* entries);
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
bool BSTScatterTableKernel_SetAt_RadioManager(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RadioManager(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager

// @f4 0x140ccc570
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_4 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry {
    uint32_t key;
    uint64_t value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* next;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry(const uint32_t& newKey, const uint64_t& newValue, BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntryKernel;
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* sentinel;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entries);

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntryKernel::InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry), entry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry));
                        home->next = freeEntry;
                        new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_4

// @f4 0x140ccc6e0
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_5 {
struct TableSlot {
    uint32_t key;
    uint64_t value;
    TableSlot* next;

    TableSlot(const uint32_t& newKey, const uint64_t& newValue, TableSlot* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct TableFreeList;
extern TableSlot* TakeFreeTableSlot(TableFreeList* table, TableSlot* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct TableFreeList {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    TableSlot* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(TableSlot* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool TableFreeList::InsertEntry(TableSlot* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        TableSlot* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) TableSlot(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            TableSlot* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                TableSlot* freeEntry = TakeFreeTableSlot(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    TableSlot* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) TableSlot(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(TableSlot), entry, sizeof(TableSlot));
                        home->next = freeEntry;
                        new (entry) TableSlot(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_5

// @f4 0x140ccc850
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_6 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry {
    uint32_t key;
    uint64_t value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* next;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry(const uint32_t& newKey, const uint64_t& newValue, BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntryKernel;
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* sentinel;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entries);

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntryKernel::InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry), entry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry));
                        home->next = freeEntry;
                        new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_6

// @f4 0x140ccc9c0
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_7 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry {
    uint32_t key;
    uint64_t value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* next;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry(const uint32_t& newKey, const uint64_t& newValue, BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntryKernel;
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* sentinel;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entries);

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntryKernel::InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry), entry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry));
                        home->next = freeEntry;
                        new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_7

// @f4 0x140cccb30
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_8 {
struct ValT { uint32_t a, b, c, d;  };

struct ScatterEntry {
    uint32_t key;
    ValT value;
    ScatterEntry* next;
    ScatterEntry(const uint32_t& newKey, const ValT& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_RadioManager_7(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const ValT* value);
};

// src: PC_PDB_2019 0x140cccb30
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const ValT* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RadioManager_7(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_8

// @f4 0x140ccce40
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_RadioManager {
// BSTScatterTableBase_SetAtIfNotPresentImpl_RadioManager: inserts a_value under the 32-bit key *a_key, growing the table while the insert
// reports no room. Returns whether a new entry was created.

struct HashCode
{
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(HashCode* a_out, uint32_t a_key, int a_unk);

struct UIntKeyMap
{
    bool BSTScatterTableBase_SetAtIfNotPresentImpl_RadioManager(uint32_t* a_key, void* a_value, void* a_extra);
    int BSTScatterTableKernel_SetAtIfNotPresent_RadioManager(void* a_entries, uint32_t a_hash, uint32_t* a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash_RadioManager_3();

    unsigned char pad00[0x20];
    void* entries;
};

bool UIntKeyMap::BSTScatterTableBase_SetAtIfNotPresentImpl_RadioManager(uint32_t* a_key, void* a_value, void* a_extra)
{
    HashCode hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    uint32_t hashValue = hash.value;
    int result;
    while ((result = BSTScatterTableKernel_SetAtIfNotPresent_RadioManager(entries, hashValue, a_key, a_value, a_extra)) == 0) {
        BSTScatterTableBase_Rehash_RadioManager_3();
    }
    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_RadioManager

// @f4 0x140cccee0
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_RadioManager(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_RadioManager(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_RadioManager(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_RadioManager(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_RadioManager(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager

// @f4 0x140cccf70
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_2 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_RadioManager_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_RadioManager_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_RadioManager_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_RadioManager_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_RadioManager_2(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_2

// @f4 0x140ccd000
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_3 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_RadioManager_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_RadioManager_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_RadioManager_3(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_RadioManager_3(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_RadioManager_3(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_3

// @f4 0x140ccd090
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_4 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_RadioManager_4(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_RadioManager_4(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_RadioManager_4(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_RadioManager_4(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_RadioManager_4(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_4

// @f4 0x140ccd120
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_5 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_RadioManager_5(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_RadioManager_5(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_RadioManager_5(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_RadioManager_5(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_RadioManager_5(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_5

// @f4 0x140ccd1b0
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_6 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_RadioManager_6(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_RadioManager_6(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_RadioManager_6(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_RadioManager_6(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_RadioManager_6(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_6

// @f4 0x140ccd240
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_7 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_RadioManager_7(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_RadioManager_7(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_RadioManager_7(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_RadioManager_7(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_RadioManager_7(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_7

// @f4 0x140ccd2d0
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_8 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_RadioManager_8(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_RadioManager_8(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_RadioManager_8(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_RadioManager_8(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_RadioManager_8(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_8

// @f4 0x140ccd3d0
namespace ns_BSScrapArray_RangeInfo_ctor {
class Anonymous_namespace_RangeInfo;  // `anonymous_namespace'::RangeInfo
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<`anonymous_namespace'::RangeInfo*>: a BSTArray<`anonymous_namespace'::RangeInfo*, BSScrapArrayAllocator>.
class Anonymous_namespace_RangeInfoPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_RangeInfoPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_RangeInfoPtrScrapArray* Anonymous_namespace_RangeInfoPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(Anonymous_namespace_RangeInfo*));
    return this;
}
}   // namespace ns_BSScrapArray_RangeInfo_ctor

// @f4 0x140ccd440
namespace ns_BSScrapArray_ReceiverData_ctor {
class Anonymous_namespace_ReceiverData;  // `anonymous_namespace'::ReceiverData
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<`anonymous_namespace'::ReceiverData*>: a BSTArray<`anonymous_namespace'::ReceiverData*, BSScrapArrayAllocator>.
class Anonymous_namespace_ReceiverDataPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_ReceiverDataPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_ReceiverDataPtrScrapArray* Anonymous_namespace_ReceiverDataPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(Anonymous_namespace_ReceiverData*));
    return this;
}
}   // namespace ns_BSScrapArray_ReceiverData_ctor

// @f4 0x140ccd4b0
namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_ctor {
class Anonymous_namespace_RangeInfo;  // `anonymous_namespace'::RangeInfo
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::RangeInfo*, BSScrapArrayAllocator>
class Anonymous_namespace_RangeInfoPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_RangeInfoPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_RangeInfoPtrScrapBSTArray* Anonymous_namespace_RangeInfoPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(Anonymous_namespace_RangeInfo*));
    return this;
}
}   // namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_ctor

// @f4 0x140ccd520
namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_ctor {
class Anonymous_namespace_ReceiverData;  // `anonymous_namespace'::ReceiverData
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::ReceiverData*, BSScrapArrayAllocator>
class Anonymous_namespace_ReceiverDataPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_ReceiverDataPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_ReceiverDataPtrScrapBSTArray* Anonymous_namespace_ReceiverDataPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(Anonymous_namespace_ReceiverData*));
    return this;
}
}   // namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_ctor

// @f4 0x140ccd590
namespace ns_BSTArray_ctor_RadioManager {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_RadioManager(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_RadioManager

// @f4 0x140ccd5b0
namespace ns_BSTArray_ctor_RadioManager_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_RadioManager_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_RadioManager_2

// @f4 0x140ccd5d0
namespace ns_BSTArray_ctor_RadioManager_3 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_RadioManager_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_RadioManager_3

// @f4 0x140ccd780
namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_ctor {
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
struct LockedLists140CCD780 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140CCD780();
};

// Starts unlocked with empty lists.
LockedLists140CCD780::LockedLists140CCD780() : flag(false)
{
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_ctor

// @f4 0x140ccd7f0
namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_ctor {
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
struct LockedLists140CCD7F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140CCD7F0();
};

// Starts unlocked with empty lists.
LockedLists140CCD7F0::LockedLists140CCD7F0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_ctor

// @f4 0x140ccd860
namespace ns_BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_ctor {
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
struct LockedLists140CCD860 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140CCD860();
};

// Starts unlocked with empty lists.
LockedLists140CCD860::LockedLists140CCD860() : flag(false)
{
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_ctor

// @f4 0x140cce060
namespace ns_StaticObjectCache_ReceiverData_64_ctor {
extern unsigned char BSTScatterTableKernel_deadbeef_217[];
extern unsigned BSUntypedPointerHandle_21_5_hNull;

namespace
{
struct ReceiverMap
{
    unsigned char pad00[0x0C];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    const void* pTerminator;
    unsigned char pad20[8];
    void* pTable;
    unsigned int lastFreeEntry;
    unsigned short reserved34;
};

// src: PDB 1.10.155
struct ReceiverData
{
    ReceiverMap RangeMap;
    unsigned int handleBits;
    unsigned int reserved3C;
    uint64_t reserved40;
    float fTunedFreq;
    float fCurrFreq;
    float initialValueX;
    float initialValueY;
    float initialValueZ;
    bool bEnabled;
};

template <class T, unsigned int N>
struct StaticObjectCache;

template <>
struct StaticObjectCache<ReceiverData, 64>
{
    ReceiverData ObjectCache[64];
    unsigned char ObjectStatus[8];
    int iOverflowCount;

    StaticObjectCache();
};

// src: PC_PDB_2019 0x140cce060
StaticObjectCache<ReceiverData, 64>::StaticObjectCache()
{
    int i = 63;
    ReceiverData* receiver = ObjectCache;
    do
    {
        --i;
        receiver->RangeMap.uiSize = 0;
        receiver->RangeMap.uiFree = 0;
        receiver->RangeMap.uiLastFree = 0;
        receiver->RangeMap.pTerminator = BSTScatterTableKernel_deadbeef_217;
        receiver->RangeMap.pTable = nullptr;
        receiver->RangeMap.lastFreeEntry = 0xFFFFFFFF;
        receiver->RangeMap.reserved34 = 0;
        ++receiver;
        receiver[-1].handleBits = BSUntypedPointerHandle_21_5_hNull;
        receiver[-1].reserved40 = 0;
        receiver[-1].fTunedFreq = 0.0f;
        receiver[-1].fCurrFreq = 0.0f;
        receiver[-1].initialValueX = 1.0f;
        receiver[-1].initialValueY = 1.0f;
        receiver[-1].initialValueZ = 1.0f;
        receiver[-1].bEnabled = false;
    } while (i >= 0);

    iOverflowCount = 0;
    memset(ObjectStatus, 0, sizeof(ObjectStatus));
}
}
}   // namespace ns_StaticObjectCache_ReceiverData_64_ctor

// @f4 0x140cce0f0
namespace ns_StaticObjectCache_RepeaterData_16_ctor {
extern uint8_t BSTScatterTableKernel_deadbeef_194[];

struct RepeaterData {
    uint32_t unk00[3];
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    void* dataPtr;
    uint64_t unk20;
    uint64_t unk28;
};

struct StaticObjectCache {
    RepeaterData entries[16];
    uint8_t unk300[2];
    uint32_t count;
};

StaticObjectCache* StaticObjectCache_RepeaterData_16_ctor(StaticObjectCache* cache)
{
    RepeaterData* entry = cache->entries;
    for (int i = 15; i >= 0; --i) {
        entry->unk0C = 0;
        entry->unk10 = 0;
        entry->unk14 = 0;
        entry->dataPtr = BSTScatterTableKernel_deadbeef_194;
        entry->unk28 = 0;
        ++entry;
    }
    cache->count = 0;
    memset(cache->unk300, 0, sizeof(cache->unk300));
    return cache;
}
}   // namespace ns_StaticObjectCache_RepeaterData_16_ctor

// @f4 0x140cce140
namespace ns_StaticObjectCache_SceneChannel_32_ctor {
// src: PDB 1.10.155
// BSTScatterTableKernel_deadbeef_215: BSTScatterTable sentinel terminator
extern const void* BSTScatterTableKernel_deadbeef_215[];
// BSUntypedPointerHandle_21_5_hNull: BSUntypedPointerHandle<21,5>::hNull
extern unsigned int BSUntypedPointerHandle_21_5_hNull;

// src: PDB 1.10.155
struct ReceiverMap_t
{
    char pad0[0x0C];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    const void* pTerminator;
    char pad20[8];
    void* pTable;
};

// src: PDB 1.10.155
struct BSPointerHandle
{
    unsigned int iBits;

    BSPointerHandle& operator=(unsigned int rhs)
    {
        iBits = rhs;
        return *this;
    }
};

// src: PDB 1.10.155
struct SceneChannel
{
    ReceiverMap_t ReceiverMap;
    BSPointerHandle PrimaryReceiver;
    unsigned int uiSoundID;
    float fDesiredDuration;
    bool bSoundQueued;
    char pad3D[3];
};

// src: PDB 1.10.155
struct StaticObjectCache_SceneChannel_32
{
    SceneChannel ObjectCache[32];
    unsigned char ObjectStatus[4];
    int iOverflowCount;
};

// src: PDB 1.10.155
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::SceneChannel,32>::StaticObjectCache<`anonymous namespace'::SceneChannel,32>
StaticObjectCache_SceneChannel_32* StaticObjectCache_SceneChannel_32_ctor(StaticObjectCache_SceneChannel_32* self)
{
    int i = 31;
    SceneChannel* channel = self->ObjectCache;
    do {
        --i;
        channel->ReceiverMap.uiSize = 0;
        channel->ReceiverMap.uiFree = 0;
        channel->ReceiverMap.uiLastFree = 0;
        channel->ReceiverMap.pTerminator = (const void*)BSTScatterTableKernel_deadbeef_215;
        channel->ReceiverMap.pTable = nullptr;
        channel->PrimaryReceiver = BSUntypedPointerHandle_21_5_hNull;
        channel->uiSoundID = 0xFFFFFFFF;
        channel->fDesiredDuration = 0.0f;
        channel->bSoundQueued = false;
        ++channel;
    } while (i >= 0);
    *(uint64_t*)self->ObjectStatus = 0;
    return self;
}
}   // namespace ns_StaticObjectCache_SceneChannel_32_ctor

// @f4 0x140cce1a0
namespace ns_StaticObjectCache_TransmitterData_64_ctor {
// addr: 0x140cce1a0
// src: public symbol name, PC_PDB_2019 0x140cce1a0

extern unsigned char BSTScatterTableKernel_deadbeef_216;   // shared empty-string storage
extern unsigned int BSUntypedPointerHandle_21_5_hNull;    // null handle value

// Object handle that starts out as the null handle.
struct Handle
{
    unsigned int uiHandle;            // 0000

    Handle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
};

// String reference that starts out pointing at the empty string.
struct StringRef
{
    const unsigned char* pData;       // 0000

    StringRef() : pData(&BSTScatterTableKernel_deadbeef_216) {}
};

// Head of the free list.
struct ListHead
{
    void* pFirst;                     // 0000
};

// One slot of the cache; only the members the constructor writes are named.
struct TransmitterData
{
    unsigned int unk00;               // 0000
    unsigned int unk04;               // 0004
    unsigned int unk08;               // 0008
    float fX;                         // 000c
    float fY;                         // 0010
    float fZ;                         // 0014
    StringRef name;         // 0018
    unsigned int unk20;               // 0020
    unsigned int unk24;               // 0024
    void* pNext;                      // 0028
    Handle hFirst;          // 0030
    Handle hSecond;         // 0034
    unsigned int unk38;               // 0038
    unsigned short unk3c;             // 003c
    unsigned char unk3e;              // 003e
    unsigned char unk3f;              // 003f

    TransmitterData() : fX(0.0f), fY(0.0f), fZ(0.0f), pNext(0), unk38(0), unk3c(0), unk3e(0)
    {
    }
};

// Fixed-size cache of 64 transmitter records.
class StaticObjectCache
{
public:
    TransmitterData m_entries[64];   // 0000
    ListHead m_head;                 // 1000
    unsigned int m_uiCount;                    // 1008

    StaticObjectCache();
};

// StaticObjectCache_TransmitterData_64_ctor: builds every slot, then empties the free list.

StaticObjectCache::StaticObjectCache()
{
    m_uiCount = 0;
    m_head = ListHead();
}
}   // namespace ns_StaticObjectCache_TransmitterData_64_ctor

// @f4 0x140cce210
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_SceneChannel {
void* BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_SceneChannel(void** self, void* value) { *self = value; return self; }
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_SceneChannel

// @f4 0x140cce220
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_ReceiverData {
void* BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_ReceiverData(void** self, void* value) { *self = value; return self; }
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_ReceiverData

// @f4 0x140cce230
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_SceneChannel_Handles {
void* BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_SceneChannel_Handles(void** self, void* value) { *self = value; return self; }
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_SceneChannel_Handles

// @f4 0x140cce240
namespace ns_BSTScatterTableBase_ConstIterator_ctor_RadioManager {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_RadioManager(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_RadioManager

// @f4 0x140cce250
namespace ns_BSTScatterTableBase_ConstIterator_ctor_RadioManager_2 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTScatterTableBase_ConstIterator_ctor_RadioManager_2(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_RadioManager_2

// @f4 0x140cce270
namespace ns_BSTScatterTableBase_ConstIterator_ctor_RadioManager_3 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_RadioManager_3(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_RadioManager_3

// @f4 0x140cce280
namespace ns_BSTScatterTableBase_ConstIterator_ctor_RadioManager_4 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_RadioManager_4(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_RadioManager_4

// @f4 0x140cce290
namespace ns_BSTScatterTableBase_ConstIterator_ctor_RadioManager_5 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_RadioManager_5(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_RadioManager_5

// @f4 0x140cce2a0
namespace ns_BSTScatterTableBase_ConstIterator_ctor_RadioManager_6 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_RadioManager_6(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_RadioManager_6

// @f4 0x140cce2b0
namespace ns_BSTScatterTableBase_ConstIterator_ctor_RadioManager_7 {
// A pair of 8-byte values.
struct Pair {
    uint64_t first;
    uint64_t second;

    Pair* BSTScatterTableBase_ConstIterator_ctor_RadioManager_7(const Pair& other);
};

// Copy assignment.
Pair* Pair::BSTScatterTableBase_ConstIterator_ctor_RadioManager_7(const Pair& other)
{
    first = other.first;
    second = other.second;
    return this;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_RadioManager_7

// @f4 0x140cce2d0
namespace ns_SceneChannel_Handles_ctor {
// Reasoned: a reference that starts unset.
struct SceneChannel_Handles_ctor_Ref
{
    SceneChannel_Handles_ctor_Ref() : id(0xffffffff), indexLow(0), indexHigh(0) {}
    uint32_t id;    // 0x00
    uint8_t  indexLow;  // 0x04
    uint8_t  indexHigh; // 0x05
};

// Reasoned: constructor; both references start unset.
struct SceneChannel_Handles_ctor_Pair
{
    SceneChannel_Handles_ctor_Pair();

    SceneChannel_Handles_ctor_Ref first;  // 0x00
    SceneChannel_Handles_ctor_Ref second; // 0x08
};

SceneChannel_Handles_ctor_Pair::SceneChannel_Handles_ctor_Pair()
{
}
}   // namespace ns_SceneChannel_Handles_ctor

// @f4 0x140cce2f0
namespace ns_InitialLoadListener_ctor {
struct DispatchObject { const void* dispatch; };
extern const char InitialLoadListener_vftable[];

DispatchObject* InitialLoadListener_ctor(DispatchObject* self)
{
    self->dispatch = InitialLoadListener_vftable;
    return self;
}
}   // namespace ns_InitialLoadListener_ctor

// @f4 0x140cce300
namespace ns_BSTScatterTableBase_Iterator_ctor_RadioManager {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* BSTScatterTableBase_Iterator_ctor_RadioManager(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace ns_BSTScatterTableBase_Iterator_ctor_RadioManager

// @f4 0x140cce310
namespace ns_BSTScatterTableBase_Iterator_ctor_RadioManager_2 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* BSTScatterTableBase_Iterator_ctor_RadioManager_2(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace ns_BSTScatterTableBase_Iterator_ctor_RadioManager_2

// @f4 0x140cce320
namespace ns_LoadGameListener_ctor {
struct DispatchObject { const void* dispatch; };
extern const char LoadGameListener_vftable[];

DispatchObject* LoadGameListener_ctor(DispatchObject* self)
{
    self->dispatch = LoadGameListener_vftable;
    return self;
}
}   // namespace ns_LoadGameListener_ctor

// @f4 0x140cce330
namespace ns_RadioManager_PipboyFrequencyDetectionEvent_ctor {
// A small record holding a scalar value at offset 0 and a byte flag at offset 4.
struct ValueRecord {
    float value;        // offset 0x0
    uint8_t flag;       // offset 0x4
};

// Stores the supplied scalar and flag into the record and returns the record.
// src: reasoned from the instruction sequence (12-byte leaf setter).
ValueRecord* RadioManager_PipboyFrequencyDetectionEvent_ctor(ValueRecord* record, float value, uint8_t flag)
{
    record->value = value;
    record->flag = flag;
    return record;
}
}   // namespace ns_RadioManager_PipboyFrequencyDetectionEvent_ctor

// @f4 0x140cce340
namespace ns_RadioManager_PipboyRadioTuningEvent_ctor {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* RadioManager_PipboyRadioTuningEvent_ctor(char* arg0, float arg1, uint8_t arg2)
{
    *reinterpret_cast<float*>(arg0) = arg1;
    *reinterpret_cast<uint8_t*>((arg0 + 0x4)) = arg2;
    return arg0;
}
}   // namespace ns_RadioManager_PipboyRadioTuningEvent_ctor

// @f4 0x140cce350
namespace ns_RadioManager_PipboyTransmitterDetectionEvent_ctor {
// A pointer paired with a one-byte flag.
struct FlaggedPointer
{
	void* m_pointer;       // 00
	bool m_flag;           // 08

	FlaggedPointer* RadioManager_PipboyTransmitterDetectionEvent_ctor(void* a_pointer, bool a_flag);
};

// Sets both members and returns the object, as an initialiser does.
FlaggedPointer* FlaggedPointer::RadioManager_PipboyTransmitterDetectionEvent_ctor(void* a_pointer, bool a_flag)
{
	m_pointer = a_pointer;
	m_flag = a_flag;
	return this;
}
}   // namespace ns_RadioManager_PipboyTransmitterDetectionEvent_ctor

// @f4 0x140cce360
namespace ns_PlayerCellListener_ctor {
struct DispatchObject { const void* dispatch; };
extern const char PlayerCellListener_vftable[];

DispatchObject* PlayerCellListener_ctor(DispatchObject* self)
{
    self->dispatch = PlayerCellListener_vftable;
    return self;
}
}   // namespace ns_PlayerCellListener_ctor

// @f4 0x140cce370
namespace ns_RangeInfo_ctor {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

// src: reasoned name -- initializes a six-component vector record with extent bounds
struct BoundsRecord {
    float    v0;      // 0x00
    float    v1;      // 0x04
    float    v2;      // 0x08
    float    v3;      // 0x0c
    float    v4;      // 0x10
    float    v5;      // 0x14
    uint64_t z18;     // 0x18
    uint64_t z20;     // 0x20
    float    extent0; // 0x28
    uint32_t z2c;     // 0x2c
    uint32_t z30;     // 0x30
    float    extent1; // 0x34
    uint32_t z38;     // 0x38
    uint32_t z3c;     // 0x3c
};

BoundsRecord* RangeInfo_ctor(BoundsRecord* self)
{
    self->v0 = NiPoint3_ZERO_2;
    self->v1 = NiPoint3_ZERO_y;
    self->v2 = NiPoint3_ZERO_z;
    self->v3 = NiPoint3_ZERO_2;
    self->v4 = NiPoint3_ZERO_y;
    float& rf = self->v5;
    float t = NiPoint3_ZERO_z;
    self->z18 = 0;
    rf = t;
    self->z20 = 0;
    self->extent0 = 3.4028234663852886e+38f;
    self->z2c = 0;
    self->z30 = 0;
    self->extent1 = 3.4028234663852886e+38f;
    self->z38 = 0;
    self->z3c = 0;
    return self;
}
}   // namespace ns_RangeInfo_ctor

// @f4 0x140cce3f0
namespace ns_ReceiverData_ctor {
extern uint8_t BSTScatterTableKernel_deadbeef_217;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// An object of at least 0x5d bytes; only the fields its constructor sets are named.
struct Record {
    // A link to another object with its index and flags.
    struct Link {
        Link() : target(0), index(-1), flags(0) {}

        uint64_t target;
        int32_t index;
        uint16_t flags;
    };

    // The two ends of a list.
    struct List {
        List() : head(0), tail(0) {}

        uint64_t head;
        uint64_t tail;
    };

    Record();

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t first;
    uint32_t second;
    uint32_t third;
    void* table;
    uint64_t unknown20;
    Link link;
    uint32_t stamp;
    List list;
    float scaleX;
    float scaleY;
    float scaleZ;
    bool dirty;
};

// Sets every field to its default: no link, an empty list and a scale of one.
Record::Record() :
    first(0),
    second(0),
    third(0),
    table(&BSTScatterTableKernel_deadbeef_217),
    stamp(BSUntypedPointerHandle_21_5_hNull),
    scaleX(1.0f),
    scaleY(1.0f),
    scaleZ(1.0f),
    dirty(false)
{
}
}   // namespace ns_ReceiverData_ctor

// @f4 0x140cce440
namespace ns_RepeaterData_ctor {
extern char BSTScatterTableKernel_deadbeef_194;

void* RepeaterData_ctor(void* rcx)
{
    *(uint64_t*)((uint8_t*)rcx + 0x0c) = 0;
    *(uint32_t*)((uint8_t*)rcx + 0x14) = 0;
    *(void**)((uint8_t*)rcx + 0x18) = (void*)&BSTScatterTableKernel_deadbeef_194;
    *(uint64_t*)((uint8_t*)rcx + 0x28) = 0;
    return rcx;
}
}   // namespace ns_RepeaterData_ctor

// @f4 0x140cce460
namespace ns_SceneChannel_ctor {
extern "C" uint8_t BSTScatterTableKernel_deadbeef_215[];
extern "C" int BSUntypedPointerHandle_21_5_hNull;

#pragma pack(push, 1)
struct Self
{
    uint8_t  m_auGap00[0x0c];
    uint64_t m_uField0c;   // 0x0c
    uint32_t m_uField14;   // 0x14
    void*    m_pField18;   // 0x18
    uint8_t  m_auGap20[8];
    uint64_t m_uField28;   // 0x28
    uint32_t m_uField30;   // 0x30
    uint32_t m_uField34;   // 0x34
    uint32_t m_uField38;   // 0x38
    uint8_t  m_uField3c;   // 0x3c
};
#pragma pack(pop)

Self* SceneChannel_ctor(Self* self)
{
    self->m_pField18 = BSTScatterTableKernel_deadbeef_215;
    self->m_uField0c = 0;
    self->m_uField14 = 0;
    self->m_uField28 = 0;
    self->m_uField30 = BSUntypedPointerHandle_21_5_hNull;
    uint32_t* slot = &self->m_uField34;
    *slot = 0xffffffff;
    self->m_uField38 = 0;
    self->m_uField3c = 0;
    return self;
}
}   // namespace ns_SceneChannel_ctor

// @f4 0x140cce4a0
namespace ns_TransmitterData_ctor {
extern uint8_t  BSTScatterTableKernel_deadbeef_216[];
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

#pragma pack(push, 4)
struct Object
{
    Object* TransmitterData_ctor(); // constructor

    uint8_t  unk00[0xc];
    uint64_t unk0C; // 0x0c
    uint32_t unk14; // 0x14
    void*    unk18; // 0x18
    uint8_t  unk20[8];
    uint64_t unk28; // 0x28
    uint32_t unk30; // 0x30
    uint32_t unk34; // 0x34
    struct
    {
        void Clear() { a = 0; b = 0; c = 0; }
        uint32_t a; // 0x38
        uint16_t b; // 0x3c
        uint8_t  c; // 0x3e
    } unk38;
};
#pragma pack(pop)

Object* Object::TransmitterData_ctor()
{
    unk18 = BSTScatterTableKernel_deadbeef_216;
    unk0C = 0;
    unk14 = 0;
    unk28 = 0;
    unk30 = BSUntypedPointerHandle_21_5_hNull;
    unk34 = BSUntypedPointerHandle_21_5_hNull;
    unk38.Clear();
    return this;
}
}   // namespace ns_TransmitterData_ctor

// @f4 0x140cce4e0
namespace ns_WorkshopListener_ctor {
struct DispatchObject { const void* dispatch; };
extern const char WorkshopListener_vftable[];

DispatchObject* WorkshopListener_ctor(DispatchObject* self)
{
    self->dispatch = WorkshopListener_vftable;
    return self;
}
}   // namespace ns_WorkshopListener_ctor

// @f4 0x140cce4f0
namespace ns_HandleDetail_AsKeyStorage_dtor_RadioManager {
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_RadioManager()
{
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_RadioManager

// @f4 0x140cce500
namespace ns_HandleDetail_AsKeyStorage_dtor_RadioManager_2 {
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_RadioManager_2()
{
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_RadioManager_2

// @f4 0x140cce510
namespace ns_HandleDetail_AsKeyStorage_dtor_RadioManager_3 {
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_RadioManager_3()
{
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_RadioManager_3

// @f4 0x140cce520
namespace ns_HandleDetail_AsKeyStorage_dtor_RadioManager_4 {
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_RadioManager_4()
{
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_RadioManager_4

// @f4 0x140cce530
namespace ns_HandleDetail_AsKeyStorage_dtor_RadioManager_5 {
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_RadioManager_5()
{
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_RadioManager_5

// @f4 0x140cce540
namespace ns_BSScrapArray_RangeInfo_dtor {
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

    void BSScrapArray_RangeInfo_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_RangeInfo_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_RangeInfo_dtor

// @f4 0x140cce570
namespace ns_BSScrapArray_ReceiverData_dtor {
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

    void BSScrapArray_ReceiverData_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_ReceiverData_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_ReceiverData_dtor

// @f4 0x140cce5a0
namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_dtor {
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

    void BSTArray_RangeInfo_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_RangeInfo_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_dtor

// @f4 0x140cce5d0
namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_dtor {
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

    void BSTArray_ReceiverData_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_ReceiverData_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_dtor

// @f4 0x140cce600
namespace ns_BSTArray_dtor_RadioManager {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_RadioManager();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray::BSTArray_dtor_RadioManager()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_RadioManager

// @f4 0x140cce640
namespace ns_BSTArray_dtor_RadioManager_2 {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_RadioManager_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray::BSTArray_dtor_RadioManager_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_RadioManager_2

// @f4 0x140cce680
namespace ns_BSTArray_dtor_RadioManager_3 {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_RadioManager_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray::BSTArray_dtor_RadioManager_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_RadioManager_3

// @f4 0x140cce7e0
namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_dtor {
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
void BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_dtor

// @f4 0x140cce880
namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_dtor {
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
void BSTEventSource_RadioManager_PipboyRadioTuningEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_dtor

// @f4 0x140cce920
namespace ns_BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_dtor {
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
void BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_dtor

// @f4 0x140cceb10
namespace ns_BSTScatterTableBase_dtor_RadioManager {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_u_int_SceneChannel(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_RadioManager(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_u_int_SceneChannel(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_RadioManager

// @f4 0x140ccebd0
namespace ns_BSTScatterTableBase_dtor_RadioManager_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_float_int(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_dtor_RadioManager_2(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_float_int(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_RadioManager_2

// @f4 0x140ccec90
namespace ns_BSTScatterTableBase_dtor_RadioManager_3 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_RadioManager(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_RadioManager_3(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_RadioManager(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_RadioManager_3

// @f4 0x140cced60
namespace ns_BSTScatterTableBase_dtor_RadioManager_4 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_RadioManager_2(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_RadioManager_4(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_RadioManager_2(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_RadioManager_4

// @f4 0x140ccee30
namespace ns_BSTScatterTableBase_dtor_RadioManager_5 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_RadioManager_3(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_RadioManager_5(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_RadioManager_3(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_RadioManager_5

// @f4 0x140ccef00
namespace ns_BSTScatterTableBase_dtor_RadioManager_6 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}

struct EntryValue
{
    void* resource;
};

struct Entry
{
    uint32_t key;
    EntryValue value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t allocationCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_RadioManager_4(const uint32_t* key, EntryValue* value);

void BSTScatterTableBase_dtor_RadioManager_6(ScatterTable* table)
{
    Entry* entry = table->entries;
    if (entry)
    {
        for (uint32_t remaining = table->capacity; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                const uint32_t key = entry->key;
                BSTScatterTableKernel_NoOpFunctor_RadioManager_4(&key, &entry->value);
                entry->next = 0;
            }
        }
        FreeAllocation(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->freeSlotHint = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->freeSlotHint = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_RadioManager_6

// @f4 0x140ccefd0
namespace ns_BSTScatterTableBase_dtor_RadioManager_7 {
// One chained hash-table slot.
struct HashEntry {
	uint32_t key;               // 00
	uint32_t value[5];          // 04
	HashEntry* next;  // 18
};

// The table: bucket array at 0x20.
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry* buckets; // 20
};

struct OwnedObject;

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_RadioManager_5(uint32_t* key, uint32_t* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table and frees its bucket array.
void BSTScatterTableBase_dtor_RadioManager_7(HashTable* table)
{
	HashEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				uint32_t key = entry->key;
				BSTScatterTableKernel_NoOpFunctor_RadioManager_5(&key, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		entry = table->buckets;
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
		table->count = 0;
		table->limit = 0;
		table->buckets = 0;
		table->unk0C = 0;
	} else {
		table->count = 0;
		table->limit = 0;
		table->unk0C = 0;
	}
}
}   // namespace ns_BSTScatterTableBase_dtor_RadioManager_7

// @f4 0x140ccf240
namespace ns_StaticObjectCache_RangeInfo_256_dtor {
// src: PC_PDB_2019 0x140ccf240
// `anonymous namespace'::StaticObjectCache<RangeInfo,256>::~StaticObjectCache()

extern unsigned char MemoryManager_Instance_cbuffer[];  // src: PDB 1.10.155 (the memory manager's block buffer)
extern int MemoryManager_Instance_uiinitFence;              // src: PDB 1.10.155 (uiinitFence)

extern "C" void BSTArray_DestructItems_BGSDeferredPathHelper(void* items, uint32_t first, uint32_t count);
extern "C" void MemoryManager_Deallocate(void* heap, void* block, bool align);
extern "C" void MemoryManager_UpdateInitState(void* buffer, int* fence);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);

// src: PDB 1.10.155
struct RangeInfo;

// src: PDB 1.10.155: storage of a small array, a heap block or the buffer below
template <unsigned int InlineSize>
struct BSTSmallArrayHeapAllocator
{
    int32_t status;  // 0x00: negative while the items live in the buffer below
    union
    {
        void* data;  // 0x08: heap block, when status is not negative
        char buffer[InlineSize];
    };
};

// src: PDB 1.10.155: BSTArray<RangeInfo, BSTSmallArrayHeapAllocator<24>>
struct RangeInfoArray
{
    BSTSmallArrayHeapAllocator<24> allocator;  // 0x00
    BSTArrayBase base;                         // 0x20: element count
};

// The cached object: its reference count followed by its list of ranges.
struct CachedRangeInfo
{
    volatile long refCount;  // 0x00
    RangeInfoArray ranges;   // 0x08
};

// One slot of the cache's fixed table.
struct ObjectStatus
{
    CachedRangeInfo* object;  // 0x00
    uint8_t reserved[0x38];
};

template <class T, unsigned int N>
struct StaticObjectCache
{
    uint8_t reserved[0x18];
    ObjectStatus status[N];
};

void StaticObjectCache_RangeInfo_256_dtor(StaticObjectCache<RangeInfo, 256>* cache)
{
    int i = 255;
    ObjectStatus* slot = cache->status + 256;
    do
    {
        CachedRangeInfo* object = (--slot)->object;
        if (object != nullptr && _InterlockedDecrement(&object->refCount) == 0)
        {
            RangeInfoArray* ranges = &object->ranges;
            void* items = (ranges->allocator.status & 0x80000000) != 0
                              ? (void*)ranges->allocator.buffer
                              : ranges->allocator.data;
            if (items != nullptr)
            {
                BSTArray_DestructItems_BGSDeferredPathHelper(ranges, 0, ranges->base.size);
                BSTSmallArrayHeapAllocatorCore_Deallocate(ranges);
                ranges->base.size = 0;
            }
            BSTArrayBase_dtor(&ranges->base);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
        }
    } while (--i >= 0);
}
}   // namespace ns_StaticObjectCache_RangeInfo_256_dtor

// @f4 0x140ccf310
namespace ns_StaticObjectCache_ReceiverData_64_dtor {
extern "C" void ReceiverData_ClearRangeMap(void* self);
extern "C" void BSTScatterTableBase_dtor_RadioManager_3(void* self);

extern "C" void StaticObjectCache_ReceiverData_64_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x1800;
    for (int i = 0x3F; i >= 0; --i) {
        p -= 0x60;
        ReceiverData_ClearRangeMap(p);
        BSTScatterTableBase_dtor_RadioManager_3(p + 8);
    }
}
}   // namespace ns_StaticObjectCache_ReceiverData_64_dtor

// @f4 0x140ccf360
namespace ns_StaticObjectCache_RepeaterData_16_dtor {
extern "C" void BSTScatterTableBase_dtor_PipboyMapData(void* self);

extern "C" void StaticObjectCache_RepeaterData_16_dtor(void* self)
{
    int32_t count = 0xF;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x308;
    do {
        p -= 0x30;
        BSTScatterTableBase_dtor_PipboyMapData(p);
        --count;
    } while (count >= 0);
}
}   // namespace ns_StaticObjectCache_RepeaterData_16_dtor

// @f4 0x140ccf3a0
namespace ns_StaticObjectCache_SceneChannel_32_dtor {
// Stand-ins for the game types used by this destructor.
struct BSSoundHandle {
    uint32_t soundId;
    uint32_t reserved;
};

struct SoundPair {
    BSSoundHandle first;
    BSSoundHandle second;
};

struct SceneChannelEntry {
    uint32_t key;
    SoundPair handles;
    uint32_t reserved;
    void* channel;
};

struct SceneChannelTable {
    uint32_t count;
    uint32_t dataLo;
    uint32_t dataHi;
    uint8_t reserved1[0x10];
    uint8_t entryBytes[8];
    uint8_t reserved2[0x1c];
};

bool BSSoundHandle_IsValid(BSSoundHandle* handle);
bool BSSoundHandle_Release(BSSoundHandle* handle, bool b);
void MemoryManager_Deallocate(void* manager, void* p, bool b);
void MemoryManager_UpdateInitState(char* p, unsigned int* fence);
void BSTScatterTableBase_dtor_RadioManager_7(SceneChannelTable* table);

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

struct StaticObjectCache {
    uint8_t reserved[0xc];
    SceneChannelTable tables[32];

    ~StaticObjectCache();
};

// src: PC_PDB_2019 0x140ccf3a0
StaticObjectCache::~StaticObjectCache() {
        int i = 31;
        SceneChannelTable* p = tables + 32;
        for (; i >= 0; --i) {
            --p;
            SceneChannelEntry* e = *reinterpret_cast<SceneChannelEntry**>(p->entryBytes);
            if (e) {
                uint32_t n = p->count;
                while (n--) {
                    if (e->channel) {
                        __declspec(align(16)) BSSoundHandle sounds[2];
                        memcpy(sounds, &e->handles, sizeof(sounds));
                        if (BSSoundHandle_IsValid(&sounds[1]))
                            BSSoundHandle_Release(&sounds[1], false);
                        if (BSSoundHandle_IsValid(&sounds[0]))
                            BSSoundHandle_Release(&sounds[0], false);
                        e->channel = 0;
                    }
                    ++e;
                }
                void* storedEntries = *reinterpret_cast<void**>(p->entryBytes);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storedEntries, false);
                *reinterpret_cast<void**>(p->entryBytes) = 0;
            }
            p->count = 0;
            *reinterpret_cast<uint64_t*>(&p->dataLo) = 0;
            BSTScatterTableBase_dtor_RadioManager_7(reinterpret_cast<SceneChannelTable*>(reinterpret_cast<uint8_t*>(p) - 4));
        }
}
}   // namespace ns_StaticObjectCache_SceneChannel_32_dtor

// @f4 0x140ccf4b0
namespace ns_StaticObjectCache_TransmitterData_64_dtor {
typedef uint8_t SlotStorage40[0x40];
extern void TransmitterData_dtor(SlotStorage40*);

// src: REASONED invokes the per-slot cleanup in reverse order over the fixed-stride storage.
void Destroy64SlotsInReverse(SlotStorage40* slots) {
    SlotStorage40* end = slots + 64;
    for (int remaining = 63; remaining >= 0; --remaining) {
        TransmitterData_dtor(--end);
    }
}
}   // namespace ns_StaticObjectCache_TransmitterData_64_dtor

// @f4 0x140ccf5b0
namespace ns_ReceiverData_dtor {
extern "C" {
    void ReceiverData_ClearRangeMap(void* param);
    void BSTScatterTableBase_dtor_RadioManager_3(void* param2);
}

void ReceiverData_dtor(void* param) {
    ReceiverData_ClearRangeMap(param);
    BSTScatterTableBase_dtor_RadioManager_3((uint8_t*)param + 8);
}
}   // namespace ns_ReceiverData_dtor

// @f4 0x140ccf9b0
namespace ns_BSTSetBase_CopyValues_operator_call_float {
void BSTScatterTableBase_SetAtImpl_float_float(void* apThis, void* apA, void* apB);

int BSTSetBase_CopyValues_operator_call_float(char** apThis, void* apA)
{
	BSTScatterTableBase_SetAtImpl_float_float(*apThis + 8, apA, apA);
	return 1;
}
}   // namespace ns_BSTSetBase_CopyValues_operator_call_float

// @f4 0x140ccf9d0
namespace ns_BSTSetBase_SetForEachConstShimFunctor_operator_call_float_float {
struct Field
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Inner
{
    Field* unknown000;
};

struct Outer
{
    Inner* unknown000;
};

void BSTScatterTableBase_SetAtImpl_float_float(uint8_t* field, void* source, void* other);

int BSTSetBase_SetForEachConstShimFunctor_operator_call_float_float(Outer* object, void* source)
{
    Inner* inner = object->unknown000;
    BSTScatterTableBase_SetAtImpl_float_float(&inner->unknown000->unknown008, source, source);
    return 1;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_operator_call_float_float

// @f4 0x140ccf9f0
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_11b8970e_operator_call {
void lambda_11b8970e_operator_call(char*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTSetBase_SetForEachConstShimFunctor_lambda_11b8970e_operator_call(char* arg0, char* arg1)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    out1 = value1;
    lambda_11b8970e_operator_call(value2, &out1);
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_11b8970e_operator_call

// @f4 0x140ccfa10
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_5013f851_operator_call {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* a, void* b);
extern "C" void RegisterRadioTransmitterImpl_TESObjectREFR_u_int_TESObjectREFR_bool(void* self, uint32_t a, void* b, uint32_t c);

struct Cls {
    void* unk00;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int BSTSetBase_SetForEachConstShimFunctor_lambda_5013f851_operator_call(Cls* self, uint32_t* key)
{
    void* rdi = self->unk00;
    uint32_t eax = *key;
    uint32_t local30 = eax;
    void* local38 = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&local30, &local38);
    void* rbx = local38;
    if (rbx != nullptr) {
        void* r8 = *reinterpret_cast<void**>(rdi);
        RegisterRadioTransmitterImpl_TESObjectREFR_u_int_TESObjectREFR_bool(rbx, 0, r8, 0);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_5013f851_operator_call

// @f4 0x140ccfa80
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_16aee748_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 0,
        kStop = 1
    };
}

struct BSPointerHandle
{
    unsigned int handle;
};

struct TransmitterData
{
    char pad00[0x3e];
    char isActive;
};

struct ShimContext
{
    unsigned char* found;
    unsigned int* currentKey;
    TransmitterData** data;
};

extern unsigned char TransmitterMap_at_8;

bool BSTScatterTableBase_GetAtImpl_RadioManager_4(void* table, unsigned int* key, TransmitterData** data);

// src: PC_PDB_2019 0x140ccfa80
BSContainer::ForEachResult BSTSetBase_SetForEachConstShimFunctor_lambda_16aee748_operator_call(ShimContext* const* pContext, const BSPointerHandle& akKey, const BSPointerHandle&)
{
    BSPointerHandle key = akKey;
    ShimContext* context = *pContext;
    unsigned int* currentKey = context->currentKey;
    BSPointerHandle lookupKey = key;
    *context->found = key.handle != *currentKey &&
        BSTScatterTableBase_GetAtImpl_RadioManager_4(&TransmitterMap_at_8, &lookupKey.handle, context->data) &&
        (*context->data)->isActive ? 1 : 0;

    return static_cast<BSContainer::ForEachResult>(*context->found == false);
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_16aee748_operator_call

// @f4 0x140ccfaf0
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_689284be_operator_call {
void lambda_689284be_operator_call(char*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTSetBase_SetForEachConstShimFunctor_lambda_689284be_operator_call(char* arg0, char* arg1)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    out1 = value1;
    lambda_689284be_operator_call(value2, &out1);
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_689284be_operator_call

// @f4 0x140ccfb10
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_fccf3dca_operator_call {
// src: PC_PDB_2019 0x140ccfb10 (callee: BGSSaveGameBuffer::ExpandBuffer(unsigned int); the buffer keeps its data
//      pointer at +08, capacity at +10 and write position at +14)

// src: RTTI
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t version);

    void SaveData(const float* data, uint32_t size, uint32_t version)
    {
        if (size == sizeof(float)) {
            float value = *data;
            uint32_t newSize = m_size + size;
            if (newSize > m_capacity) {
                ExpandBuffer(newSize);
            }
            *(float*)(m_data + m_size) = value;
            m_size = newSize;
        } else {
            SaveDataEndian(data, size, sizeof(float), version);
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

    uint8_t* m_data;      // 08
    uint32_t m_capacity;  // 10
    uint32_t m_size;      // 14
};

struct SaveStorage
{
    BGSSaveGameBuffer* buffer;
};

struct SaveContext
{
    SaveStorage* storage;
};

struct SaveWriter
{
    SaveContext* context;
};

uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_fccf3dca_operator_call(SaveWriter* writer, const float* value)
{
    float data = *value;
    writer->context->storage->buffer->SaveData(&data, sizeof(data), 0);
    return 1;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_fccf3dca_operator_call

// @f4 0x140ccfbd0
namespace ns_BSTEventSink_Workshop_ItemDestroyedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemDestroyedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemDestroyedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemDestroyedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::ItemDestroyedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::ItemDestroyedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::ItemDestroyedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_Workshop_ItemDestroyedEvent_scalar_deleting_dtor

// @f4 0x140ccfc20
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RadioManager {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_RadioManager(OwnedObject* object, uint32_t flags)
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RadioManager

// @f4 0x140ccfc70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_2 {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_2(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_2

// @f4 0x140ccfcc0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_3 {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object* BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_3(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object* Object::BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_3(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_3

// @f4 0x140ccfd10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_4 {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_4(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_4

// @f4 0x140ccfd60
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_5 {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_5(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_5

// @f4 0x140ccfdb0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_6 {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object* BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_6(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object* Object::BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_6(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_6

// @f4 0x140ccfe00
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_7 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_7(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apObject, 0);
    }
    return apObject;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RadioManager_7

// @f4 0x140ccfe50
namespace ns_InitialLoadListener_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace MainStatus {
    struct StageEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UStageEvent@MainStatus@@@@)
template <>
class BSTEventSink<MainStatus::StageEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVInitialLoadListener@?A0x1850241f@@; in an anonymous namespace in the original)
class InitialLoadListener : public BSTEventSink<MainStatus::StageEvent> {
public:
    virtual ~InitialLoadListener() {}
};

// src: RTTI (slot 0 of InitialLoadListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InitialLoadListener* object, unsigned int flags)
{
    object->InitialLoadListener::~InitialLoadListener();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_InitialLoadListener_scalar_deleting_dtor

// @f4 0x140ccfea0
namespace ns_LoadGameListener_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESLoadGameEvent;

// src: RTTI (BSTEventSink<TESLoadGameEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* LoadGameListener_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESLoadGameEvent>::LoadGameListener_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_LoadGameListener_scalar_deleting_dtor

// @f4 0x140ccfef0
namespace ns_PlayerCellListener_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSActorCellEvent;

// src: RTTI (BSTEventSink<BGSActorCellEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* PlayerCellListener_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSActorCellEvent>::PlayerCellListener_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_PlayerCellListener_scalar_deleting_dtor

// @f4 0x140ccff40
namespace ns_RangeInfo_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSActorPathingMessageQueue_scalar_deleting_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* RangeInfo_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        void* value = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m0) == 0)
        {
            BSActorPathingMessageQueue_scalar_deleting_dtor(value, 1);
        }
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
}   // namespace ns_RangeInfo_scalar_deleting_dtor

// @f4 0x140ccffb0
namespace ns_ReceiverData_scalar_deleting_dtor {
// Deletes an object that holds two small containers, the first at offset 0 and
// the second at 8; the deleting destructor destroys both and returns the block
// to the engine heap when the low flag bit is set.  src: reasoned name
struct Container { void* pad; };

struct Composite
{
    Container first;   // 0x00
    Container second;  // 0x08
};

extern "C" void ReceiverData_ClearRangeMap(Container* container);
extern "C" void BSTScatterTableBase_dtor_RadioManager_3(Container* container);
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

extern "C" void* ReceiverData_scalar_deleting_dtor(Composite* self, unsigned int flags)
{
    ReceiverData_ClearRangeMap(&self->first);
    BSTScatterTableBase_dtor_RadioManager_3(&self->second);
    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(self, false);
    }
    return self;
}
}   // namespace ns_ReceiverData_scalar_deleting_dtor

// @f4 0x140cd0010
namespace ns_RepeaterData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_PipboyMapData(void*, int);

void* RepeaterData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_PipboyMapData((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_RepeaterData_scalar_deleting_dtor

// @f4 0x140cd0070
namespace ns_SceneChannel_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_KillTable_lambda_90003d2a_bool(void*, void*, unsigned char);
void* BSTScatterTableBase_dtor_RadioManager_7(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* SceneChannel_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    int tmp;
    BSTScatterTableBase_KillTable_lambda_90003d2a_bool(&apArg1->m8, &tmp, 1);
    BSTScatterTableBase_dtor_RadioManager_7(&apArg1->m8);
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
}   // namespace ns_SceneChannel_scalar_deleting_dtor

// @f4 0x140cd00f0
namespace ns_TransmitterData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void TransmitterData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TransmitterData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    TransmitterData_dtor(apArg1, apArg2);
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
}   // namespace ns_TransmitterData_scalar_deleting_dtor

// @f4 0x140cd0150
namespace ns_WorkshopListener_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemDestroyedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemDestroyedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemDestroyedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVWorkshopListener@?A0x1850241f@@; in an anonymous namespace in the original)
class WorkshopListener : public BSTEventSink<Workshop::ItemDestroyedEvent> {
public:
    virtual ~WorkshopListener() {}
};

// src: RTTI (slot 0 of WorkshopListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WorkshopListener* object, unsigned int flags)
{
    object->WorkshopListener::~WorkshopListener();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_WorkshopListener_scalar_deleting_dtor

// @f4 0x140cd01a0
namespace ns_StaticObjectCache_RangeInfo_256_Acquire {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct RangeInfo
{
    RangeInfo()
    {
        LastTransLoc.x = NiPoint3_ZERO_2;
        LastTransLoc.y = NiPoint3_ZERO_y;
        LastTransLoc.z = NiPoint3_ZERO_z;
        LastRcvrLoc.x = NiPoint3_ZERO_2;
        LastRcvrLoc.y = NiPoint3_ZERO_y;
        (&LastRcvrLoc.z)[0] = NiPoint3_ZERO_z;
        (&spPathMessageQueue)[0] = 0;
        LastTransParent = 0;
        LastRcvrParent = 0;
        LastRange = 3.402823466e+38f;
        fSignalLevel = 0.0f;
        fNextCheckCountdown = 0.0f;
        BestRange = 3.402823466e+38f;
        BestSignalLevel = 0.0f;
        BestInOuterRadius = false;
        IsSynced = false;
        bInOuterRadius = false;
        CurrentInteriorCanReceive = false;
    }

    NiPoint3 LastTransLoc;
    NiPoint3 LastRcvrLoc;
    void* spPathMessageQueue;
    unsigned int LastTransParent;
    unsigned int LastRcvrParent;
    float LastRange;
    float fSignalLevel;
    float fNextCheckCountdown;
    float BestRange;
    float BestSignalLevel;
    bool BestInOuterRadius;
    bool IsSynced;
    bool bInOuterRadius;
    bool CurrentInteriorCanReceive;
};

class StaticObjectCache
{
public:
    unsigned int FindFirstFree() const;
    RangeInfo* Acquire() const;

    mutable RangeInfo ObjectCache[256];
    mutable unsigned char ObjectStatus[32];
    mutable int iOverflowCount;
};

RangeInfo* StaticObjectCache::Acquire() const
{
    int index = FindFirstFree();
    if (index != -1)
    {
        RangeInfo* p = new (&ObjectCache[(unsigned int)index]) RangeInfo();
        unsigned char bit = index & 7;
        index = (unsigned int)index >> 3;
        ObjectStatus[index] |= (unsigned char)(1 << (7 - bit));
        return p;
    }
    RangeInfo* p = new (MemoryManager::Instance().Allocate(sizeof(RangeInfo), 0, false)) RangeInfo();
    iOverflowCount++;
    return p;
}
}   // namespace ns_StaticObjectCache_RangeInfo_256_Acquire

// @f4 0x140cd0320
namespace ns_StaticObjectCache_ReceiverData_64_Acquire {
extern unsigned int BSTScatterTableKernel_deadbeef_215;      // scatter table end markers
extern unsigned int BSTScatterTableKernel_deadbeef_216;
extern unsigned int BSTScatterTableKernel_deadbeef_194;
extern unsigned int BSTScatterTableKernel_deadbeef_217;

template <class Key, class Value> struct ScatterTableEndMarker { static void* Get() { return &BSTScatterTableKernel_deadbeef_216; } };

class TESObjectREFR;

extern const unsigned int BSUntypedPointerHandle_21_5_hNull; // the empty handle value

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Kernel and allocator layouts follow the corresponding scatter table specializations.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<typename Traits::entry_type*>(ScatterTableEndMarker<typename Traits::key_type, typename Traits::mapped_type>::Get())) {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase() : pTable(0) {}

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

template <class Key, class Value, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > > {};

namespace
{
    struct SceneChannel;
    struct TransmitterData;
    struct RepeaterData;
    struct ReceiverData;
}
template <> struct ScatterTableEndMarker<unsigned, ReceiverData*> { static void* Get() { return &BSTScatterTableKernel_deadbeef_217; } };
template <> struct ScatterTableEndMarker<unsigned, RepeaterData*> { static void* Get() { return &BSTScatterTableKernel_deadbeef_194; } };
template <> struct ScatterTableEndMarker<unsigned, TransmitterData*> { static void* Get() { return &BSTScatterTableKernel_deadbeef_215; } };
namespace
{
    struct TransmitterData;

    struct TransmitterData
    {
        TransmitterData() : frequency(0.0f), registrationCount(0), detected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from registration, unregistration and detection.
        BSTHashMap<unsigned, SceneChannel*> channels;
        BSPointerHandle<TESObjectREFR> transmitter;
        BSPointerHandle<TESObjectREFR> source;
        float frequency;
        uint16_t registrationCount;
        bool detected;
    };

    struct SceneChannel
    {
        SceneChannel() : uiChannelID(0xffffffff), fVolume(0.0f), bActive(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from the constructor's defaults.
        BSTHashMap<unsigned, TransmitterData*> transmitters;
        BSPointerHandle<TESObjectREFR> scene;
        unsigned int uiChannelID;
        float fVolume;
        bool bActive;
    };

    struct RepeaterData
    {
        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        BSTHashMap<unsigned, RepeaterData*> repeaters;
    };

    struct ReceiverData
    {
        ReceiverData() : uiChannelID(0xffffffff), usRegistrationCount(0), pChannel(0), pSound(0),
            fVolumeX(1.0f), fVolumeY(1.0f), fVolumeZ(1.0f), bDetected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from the constructor's defaults.
        BSTHashMap<unsigned, ReceiverData*> sources;
        unsigned int uiChannelID;
        uint16_t usRegistrationCount;
        BSPointerHandle<TESObjectREFR> receiver;
        void* pChannel;
        void* pSound;
        float fVolumeX;
        float fVolumeY;
        float fVolumeZ;
        bool bDetected;
    };

    template <class T, unsigned int Count>
    struct StaticObjectCache
    {
        T* Acquire();
        void SetUsed(const unsigned int& auiIndexRef)
        {
            unsigned int auiIndex = auiIndexRef;
            const uint8_t bit = static_cast<uint8_t>(auiIndex % 8);
            auiIndex /= 8;
            used[auiIndex] |= static_cast<uint8_t>(1 << (7 - bit));
        }

        // Field names inferred from acquisition and free-slot lookup.
        T entries[Count];
        uint8_t used[(Count + 7) / 8]; // one occupancy bit per entry
        unsigned int overflowCount;
    };
}

// StaticObjectCache<ReceiverData, 64>::FindFirstFree
extern "C" unsigned int StaticObjectCache_ReceiverData_64_FindFirstFree(const StaticObjectCache<ReceiverData, 64>*);

// src: PC_PDB_2019 0x140cd0320
template <>
ReceiverData* StaticObjectCache<ReceiverData, 64>::Acquire()
{
    unsigned int index = StaticObjectCache_ReceiverData_64_FindFirstFree(this);
    if (index != ~0u) {
        ReceiverData* result = ::new (&entries[index]) ReceiverData();
        SetUsed(index);
        return result;
    }

    ReceiverData* result = new ReceiverData();
    ++overflowCount;
    return result;
}
}   // namespace ns_StaticObjectCache_ReceiverData_64_Acquire

// @f4 0x140cd0480
namespace ns_StaticObjectCache_RepeaterData_16_Acquire {
extern unsigned int BSTScatterTableKernel_deadbeef_215;      // scatter table end markers
extern unsigned int BSTScatterTableKernel_deadbeef_216;
extern unsigned int BSTScatterTableKernel_deadbeef_194;

template <class Key, class Value> struct ScatterTableEndMarker { static void* Get() { return &BSTScatterTableKernel_deadbeef_216; } };

class TESObjectREFR;

extern const unsigned int BSUntypedPointerHandle_21_5_hNull; // the empty handle value

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Kernel and allocator layouts follow the corresponding scatter table specializations.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<typename Traits::entry_type*>(ScatterTableEndMarker<typename Traits::key_type, typename Traits::mapped_type>::Get())) {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase() : pTable(0) {}

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

template <class Key, class Value, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > > {};

namespace
{
    struct SceneChannel;
    struct TransmitterData;
    struct RepeaterData;
}
template <> struct ScatterTableEndMarker<unsigned, RepeaterData*> { static void* Get() { return &BSTScatterTableKernel_deadbeef_194; } };
template <> struct ScatterTableEndMarker<unsigned, TransmitterData*> { static void* Get() { return &BSTScatterTableKernel_deadbeef_215; } };
namespace
{
    struct TransmitterData;

    struct TransmitterData
    {
        TransmitterData() : frequency(0.0f), registrationCount(0), detected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from registration, unregistration and detection.
        BSTHashMap<unsigned, SceneChannel*> channels;
        BSPointerHandle<TESObjectREFR> transmitter;
        BSPointerHandle<TESObjectREFR> source;
        float frequency;
        uint16_t registrationCount;
        bool detected;
    };

    struct SceneChannel
    {
        SceneChannel() : uiChannelID(0xffffffff), fVolume(0.0f), bActive(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from the constructor's defaults.
        BSTHashMap<unsigned, TransmitterData*> transmitters;
        BSPointerHandle<TESObjectREFR> scene;
        unsigned int uiChannelID;
        float fVolume;
        bool bActive;
    };

    struct RepeaterData
    {
        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        BSTHashMap<unsigned, RepeaterData*> repeaters;
    };

    template <class T, unsigned int Count>
    struct StaticObjectCache
    {
        T* Acquire();
        void SetUsed(const unsigned int& auiIndexRef)
        {
            unsigned int auiIndex = auiIndexRef;
            const uint8_t bit = static_cast<uint8_t>(auiIndex % 8);
            auiIndex /= 8;
            used[auiIndex] |= static_cast<uint8_t>(1 << (7 - bit));
        }

        // Field names inferred from acquisition and free-slot lookup.
        T entries[Count];
        uint8_t used[(Count + 7) / 8]; // one occupancy bit per entry
        unsigned int overflowCount;
    };
}

// StaticObjectCache<RepeaterData, 16>::FindFirstFree
extern "C" unsigned int StaticObjectCache_RepeaterData_16_FindFirstFree(const StaticObjectCache<RepeaterData, 16>*);

// src: PC_PDB_2019 0x140cd0480
template <>
RepeaterData* StaticObjectCache<RepeaterData, 16>::Acquire()
{
    unsigned int index = StaticObjectCache_RepeaterData_16_FindFirstFree(this);
    if (index != ~0u) {
        RepeaterData* result = ::new (&entries[index]) RepeaterData();
        SetUsed(index);
        return result;
    }

    RepeaterData* result = new RepeaterData();
    ++overflowCount;
    return result;
}
}   // namespace ns_StaticObjectCache_RepeaterData_16_Acquire

// @f4 0x140cd0560
namespace ns_StaticObjectCache_SceneChannel_32_Acquire {
extern unsigned int BSTScatterTableKernel_deadbeef_215;      // scatter table end markers
extern unsigned int BSTScatterTableKernel_deadbeef_216;

template <class Key, class Value> struct ScatterTableEndMarker { static void* Get() { return &BSTScatterTableKernel_deadbeef_216; } };

class TESObjectREFR;

extern const unsigned int BSUntypedPointerHandle_21_5_hNull; // the empty handle value

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Kernel and allocator layouts follow the corresponding scatter table specializations.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<typename Traits::entry_type*>(ScatterTableEndMarker<typename Traits::key_type, typename Traits::mapped_type>::Get())) {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase() : pTable(0) {}

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

template <class Key, class Value, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > > {};

namespace
{
    struct SceneChannel;
    struct TransmitterData;
}
template <> struct ScatterTableEndMarker<unsigned, TransmitterData*> { static void* Get() { return &BSTScatterTableKernel_deadbeef_215; } };
namespace
{
    struct TransmitterData;

    struct TransmitterData
    {
        TransmitterData() : frequency(0.0f), registrationCount(0), detected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from registration, unregistration and detection.
        BSTHashMap<unsigned, SceneChannel*> channels;
        BSPointerHandle<TESObjectREFR> transmitter;
        BSPointerHandle<TESObjectREFR> source;
        float frequency;
        uint16_t registrationCount;
        bool detected;
    };

    struct SceneChannel
    {
        SceneChannel() : uiChannelID(0xffffffff), fVolume(0.0f), bActive(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from the constructor's defaults.
        BSTHashMap<unsigned, TransmitterData*> transmitters;
        BSPointerHandle<TESObjectREFR> scene;
        unsigned int uiChannelID;
        float fVolume;
        bool bActive;
    };

    template <class T, unsigned int Count>
    struct StaticObjectCache
    {
        T* Acquire();
        void SetUsed(const unsigned int& auiIndexRef)
        {
            unsigned int auiIndex = auiIndexRef;
            const uint8_t bit = static_cast<uint8_t>(auiIndex % 8);
            auiIndex /= 8;
            used[auiIndex] |= static_cast<uint8_t>(1 << (7 - bit));
        }

        // Field names inferred from acquisition and free-slot lookup.
        T entries[Count];
        uint8_t used[(Count + 7) / 8]; // one occupancy bit per entry
        unsigned int overflowCount;
    };
}

// StaticObjectCache<SceneChannel, 32>::FindFirstFree
extern "C" unsigned int StaticObjectCache_SceneChannel_32_FindFirstFree(const StaticObjectCache<SceneChannel, 32>*);

// src: PC_PDB_2019 0x140cd0560
template <>
SceneChannel* StaticObjectCache<SceneChannel, 32>::Acquire()
{
    unsigned int index = StaticObjectCache_SceneChannel_32_FindFirstFree(this);
    if (index != ~0u) {
        SceneChannel* result = ::new (&entries[index]) SceneChannel();
        SetUsed(index);
        return result;
    }

    SceneChannel* result = new SceneChannel();
    ++overflowCount;
    return result;
}
}   // namespace ns_StaticObjectCache_SceneChannel_32_Acquire

// @f4 0x140cd0670
namespace ns_StaticObjectCache_TransmitterData_64_Acquire {
extern unsigned int BSTScatterTableKernel_deadbeef_216;      // deadbeef: scatter table end marker

class TESObjectREFR;

extern const unsigned int BSUntypedPointerHandle_21_5_hNull; // the empty handle value

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Kernel and allocator layouts follow the corresponding scatter table specializations.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<typename Traits::entry_type*>(&BSTScatterTableKernel_deadbeef_216)) {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase() : pTable(0) {}

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

template <class Key, class Value, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > > {};

namespace
{
    struct SceneChannel;

    struct TransmitterData
    {
        TransmitterData() : frequency(0.0f), registrationCount(0), detected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from registration, unregistration and detection.
        BSTHashMap<unsigned, SceneChannel*> channels;
        BSPointerHandle<TESObjectREFR> transmitter;
        BSPointerHandle<TESObjectREFR> source;
        float frequency;
        uint16_t registrationCount;
        bool detected;
    };

    template <class T, unsigned int Count>
    struct StaticObjectCache
    {
        T* Acquire();
        void SetUsed(const unsigned int& auiIndexRef)
        {
            unsigned int auiIndex = auiIndexRef;
            const uint8_t bit = static_cast<uint8_t>(auiIndex % 8);
            auiIndex /= 8;
            used[auiIndex] |= static_cast<uint8_t>(1 << (7 - bit));
        }

        // Field names inferred from acquisition and free-slot lookup.
        T entries[Count];
        uint8_t used[(Count + 7) / 8]; // one occupancy bit per entry
        unsigned int overflowCount;
    };
}

// StaticObjectCache<TransmitterData, 64>::FindFirstFree
extern "C" unsigned int StaticObjectCache_TransmitterData_64_FindFirstFree(const StaticObjectCache<TransmitterData, 64>*);

// src: PC_PDB_2019 0x140cd0670
template <>
TransmitterData* StaticObjectCache<TransmitterData, 64>::Acquire()
{
    unsigned int index = StaticObjectCache_TransmitterData_64_FindFirstFree(this);
    if (index != ~0u) {
        TransmitterData* result = ::new (&entries[index]) TransmitterData();
        SetUsed(index);
        return result;
    }

    TransmitterData* result = new TransmitterData();
    ++overflowCount;
    return result;
}
}   // namespace ns_StaticObjectCache_TransmitterData_64_Acquire

// @f4 0x140cd0790
namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_RangeInfo_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_Add

// @f4 0x140cd07f0
namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_ReceiverData_BSScrapArrayAllocator_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_Add

// @f4 0x140cd0850
namespace ns_BSTArray_Add_BSTEventSink_RadioManager_PipboyFrequencyDetectionEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_RadioManager_PipboyFrequencyDetectionEvent(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_RadioManager_PipboyFrequencyDetectionEvent

// @f4 0x140cd08b0
namespace ns_BSTArray_Add_BSTEventSink_RadioManager_PipboyRadioTuningEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_RadioManager_PipboyRadioTuningEvent(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_RadioManager_PipboyRadioTuningEvent

// @f4 0x140cd0910
namespace ns_BSTArray_Add_BSTEventSink_RadioManager_PipboyTransmitterDetectionEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_RadioManager_PipboyTransmitterDetectionEvent(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_RadioManager_PipboyTransmitterDetectionEvent

// @f4 0x140cd0990
namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_AddUninitialized {
struct Anonymous_namespace_RangeInfo;  // `anonymous_namespace'::RangeInfo
class ScrapHeap;

// BSTArray<`anonymous_namespace'::RangeInfo*, BSScrapArrayAllocator>
struct Anonymous_namespace_RangeInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_RangeInfoPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_RangeInfo*));
}
}   // namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140cd09d0
namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_AddUninitialized {
struct Anonymous_namespace_ReceiverData;  // `anonymous_namespace'::ReceiverData
class ScrapHeap;

// BSTArray<`anonymous_namespace'::ReceiverData*, BSScrapArrayAllocator>
struct Anonymous_namespace_ReceiverDataPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_ReceiverDataPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_ReceiverData*));
}
}   // namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140cd0a10
namespace ns_BSTArray_AddUninitialized_RadioManager {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_RadioManager

// @f4 0x140cd0a50
namespace ns_BSTArray_AddUninitialized_RadioManager_2 {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRadioManager_PipboyRadioTuningEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_RadioManager_2

// @f4 0x140cd0a90
namespace ns_BSTArray_AddUninitialized_RadioManager_3 {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_RadioManager_3

// @f4 0x140cd0ad0
namespace ns_BSTScatterTableHeapAllocator_Allocate_RadioManager {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_RadioManager(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_RadioManager

// @f4 0x140cd0b20
namespace ns_BSTScatterTableHeapAllocator_Allocate_RadioManager_2 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_RadioManager_2(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_RadioManager_2

// @f4 0x140cd0b70
namespace ns_BSTScatterTableHeapAllocator_Allocate_RadioManager_3 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_RadioManager_3(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_RadioManager_3

// @f4 0x140cd0bc0
namespace ns_BSTScatterTableHeapAllocator_Allocate_RadioManager_4 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_RadioManager_4(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_RadioManager_4

// @f4 0x140cd0c10
namespace ns_BSTScatterTableHeapAllocator_Allocate_RadioManager_5 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_RadioManager_5(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_RadioManager_5

// @f4 0x140cd0c60
namespace ns_BSTScatterTableHeapAllocator_Allocate_RadioManager_6 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_RadioManager_6(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_RadioManager_6

// @f4 0x140cd0cb0
namespace ns_BSTScatterTableHeapAllocator_Allocate_RadioManager_7 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_RadioManager_7(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_RadioManager_7

// @f4 0x140cd0d00
namespace ns_BSTScatterTableHeapAllocator_Allocate_RadioManager_8 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_RadioManager_8(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_RadioManager_8

// @f4 0x140cd0f50
namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_RangeInfo_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_RangeInfo_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_Clear

// @f4 0x140cd0f80
namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_ReceiverData_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_ReceiverData_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_Clear

// @f4 0x140cd0fb0
namespace ns_BSTArray_Clear_RadioManager {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_RadioManager

// @f4 0x140cd0fe0
namespace ns_BSTArray_Clear_RadioManager_2 {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_RadioManager_2

// @f4 0x140cd1010
namespace ns_BSTArray_Clear_RadioManager_3 {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_RadioManager_3

// @f4 0x140cd11a0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_RadioManager {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_RadioManager(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_RadioManager

// @f4 0x140cd11e0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_RadioManager_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_RadioManager_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_RadioManager_2

// @f4 0x140cd1220
namespace ns_BSTScatterTableHeapAllocator_Deallocate_RadioManager_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_RadioManager_3(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_RadioManager_3

// @f4 0x140cd1260
namespace ns_BSTScatterTableHeapAllocator_Deallocate_RadioManager_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_RadioManager_4(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_RadioManager_4

// @f4 0x140cd12a0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_RadioManager_5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_RadioManager_5(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_RadioManager_5

// @f4 0x140cd12e0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_RadioManager_6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_RadioManager_6(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_RadioManager_6

// @f4 0x140cd1320
namespace ns_BSTScatterTableHeapAllocator_Deallocate_RadioManager_7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_RadioManager_7(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_RadioManager_7

// @f4 0x140cd1570
namespace ns_StaticObjectCache_RangeInfo_256_FindFirstFree {
int StaticObjectCache_RangeInfo_256_FindFirstFree(uint8_t* object)
{
    int index = -1;
    uint64_t offset = 0;
    uint32_t bit = 0;
    while (bit < 0x100)
    {
        uint8_t value = object[0x4000 + offset];
        if (value != 0xff)
        {
            int count = 0;
            if ((value & 0xf0) == 0xf0)
            {
                count = 4;
                value <<= 4;
            }
            if ((value & 0xc0) == 0xc0)
            {
                count += 2;
                value <<= 2;
            }
            if ((int8_t)value < 0)
                ++count;
            index = count + bit;
        }
        bit += 8;
        ++offset;
        if (index == -1)
            continue;
        break;
    }
    return index;
}
}   // namespace ns_StaticObjectCache_RangeInfo_256_FindFirstFree

// @f4 0x140cd15e0
namespace ns_StaticObjectCache_ReceiverData_64_FindFirstFree {
struct SlotBitmap
{
    uint8_t unk0000[0x1800];
    uint8_t usedBits[8];  // 1800, most significant bit first

    int StaticObjectCache_ReceiverData_64_FindFirstFree() const;
};

// Returns the index of the first clear bit in the 64-bit usage map, or -1 when all are set.
int SlotBitmap::StaticObjectCache_ReceiverData_64_FindFirstFree() const
{
    int result = -1;
    size_t index = 0;
    for (uint32_t bit = 0; result == -1 && bit < 64; bit += 8, ++index)
    {
        uint8_t bits = usedBits[index];
        if (bits != 0xFF)
        {
            int count = 0;
            if ((bits & 0xF0) == 0xF0)
            {
                count = 4;
                bits <<= 4;
            }
            if ((bits & 0xC0) == 0xC0)
            {
                count += 2;
                bits <<= 2;
            }
            if (bits & 0x80)
                ++count;
            result = count + bit;
        }
    }
    return result;
}
}   // namespace ns_StaticObjectCache_ReceiverData_64_FindFirstFree

// @f4 0x140cd1650
namespace ns_StaticObjectCache_RepeaterData_16_FindFirstFree {
struct BitMapObj {
    uint8_t unk00[0x300];
    uint8_t bits[2];
};

// src: reasoned from disassembly
int StaticObjectCache_RepeaterData_16_FindFirstFree(BitMapObj* obj) {
    int res = -1;
    uint64_t i = 0;
    uint32_t base = 0;
    do {
        if (base >= 16) {
            break;
        }
        uint8_t b = obj->bits[i];
        if (b != 0xff) {
            int pos = 0;
            if ((b & 0xf0) == 0xf0) {
                pos = 4;
                b <<= 4;
            }
            if ((b & 0xc0) == 0xc0) {
                pos += 2;
                b <<= 2;
            }
            if ((int8_t)b < 0) {
                pos += 1;
            }
            res = pos + base;
        }
        base += 8;
        ++i;
    } while (res == -1);
    return res;
}
}   // namespace ns_StaticObjectCache_RepeaterData_16_FindFirstFree

// @f4 0x140cd16c0
namespace ns_StaticObjectCache_SceneChannel_32_FindFirstFree {
struct BitMapObj {
    uint8_t unk00[0x800];
    uint8_t bits[4];
};

// src: reasoned from disassembly
int StaticObjectCache_SceneChannel_32_FindFirstFree(BitMapObj* obj) {
    int res = -1;
    uint64_t i = 0;
    uint32_t base = 0;
    do {
        if (base >= 32) {
            break;
        }
        uint8_t b = obj->bits[i];
        if (b != 0xff) {
            int pos = 0;
            if ((b & 0xf0) == 0xf0) {
                pos = 4;
                b <<= 4;
            }
            if ((b & 0xc0) == 0xc0) {
                pos += 2;
                b <<= 2;
            }
            if ((int8_t)b < 0) {
                pos += 1;
            }
            res = pos + base;
        }
        base += 8;
        ++i;
    } while (res == -1);
    return res;
}
}   // namespace ns_StaticObjectCache_SceneChannel_32_FindFirstFree

// @f4 0x140cd1730
namespace ns_StaticObjectCache_TransmitterData_64_FindFirstFree {
struct BitMapObj {
    uint8_t unk00[0x1000];
    uint8_t bits[8];
};

// src: reasoned from disassembly
int StaticObjectCache_TransmitterData_64_FindFirstFree(BitMapObj* obj) {
    int res = -1;
    uint64_t i = 0;
    uint32_t base = 0;
    do {
        if (base >= 64) {
            break;
        }
        uint8_t b = obj->bits[i];
        if (b != 0xff) {
            int pos = 0;
            if ((b & 0xf0) == 0xf0) {
                pos = 4;
                b <<= 4;
            }
            if ((b & 0xc0) == 0xc0) {
                pos += 2;
                b <<= 2;
            }
            if ((int8_t)b < 0) {
                pos += 1;
            }
            res = pos + base;
        }
        base += 8;
        ++i;
    } while (res == -1);
    return res;
}
}   // namespace ns_StaticObjectCache_TransmitterData_64_FindFirstFree

// @f4 0x140cd17a0
namespace ns_RangeInfo_ForceRangeUpdateNextCycle {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields30And20(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 48) = 0;
    *reinterpret_cast<uint32_t*>(fields + 32) = 0;
}
}   // namespace ns_RangeInfo_ForceRangeUpdateNextCycle

// @f4 0x140cd17b0
namespace ns_BSTHashMapBase_GetAt_u_int_SceneChannel {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_u_int_SceneChannel(void*);

void BSTHashMapBase_GetAt_u_int_SceneChannel(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_u_int_SceneChannel(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_u_int_SceneChannel

// @f4 0x140cd17c0
namespace ns_BSTHashMapBase_GetAt_float_int {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_float_int(void*);

void BSTHashMapBase_GetAt_float_int(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_float_int(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_float_int

// @f4 0x140cd17d0
namespace ns_BSTHashMapBase_GetAt_RadioManager {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_RadioManager(void*);

void BSTHashMapBase_GetAt_RadioManager(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_RadioManager(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_RadioManager

// @f4 0x140cd17e0
namespace ns_BSTHashMapBase_GetAt_RadioManager_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_RadioManager_2(void*);

void BSTHashMapBase_GetAt_RadioManager_2(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_RadioManager_2(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_RadioManager_2

// @f4 0x140cd17f0
namespace ns_BSTHashMapBase_GetAt_RadioManager_3 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_RadioManager_3(void*);

void BSTHashMapBase_GetAt_RadioManager_3(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_RadioManager_3(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_RadioManager_3

// @f4 0x140cd1800
namespace ns_BSTHashMapBase_GetAt_RadioManager_4 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_RadioManager_4(void*);

void BSTHashMapBase_GetAt_RadioManager_4(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_RadioManager_4(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_RadioManager_4

// @f4 0x140cd1810
namespace ns_BSTHashMapBase_GetAt_RadioManager_5 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_RadioManager_5(void*);

void BSTHashMapBase_GetAt_RadioManager_5(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_RadioManager_5(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_RadioManager_5

// @f4 0x140cd1820
namespace ns_BSTScatterTableKernel_GetAt_RadioManager_7 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_RadioManager_7(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_RadioManager_7(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager_7

// @f4 0x140cd18d0
namespace ns_BSTScatterTableKernel_GetAt_RadioManager_8 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_RadioManager_8(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_RadioManager_8(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager_8

// @f4 0x140cd1930
namespace ns_BSTScatterTableKernel_GetAt_RadioManager_9 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_RadioManager_9(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_RadioManager_9(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager_9

// @f4 0x140cd1990
namespace ns_BSTScatterTableKernel_GetAt_RadioManager_10 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_RadioManager_10(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_RadioManager_10(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager_10

// @f4 0x140cd19f0
namespace ns_BSTScatterTableKernel_GetAt_RadioManager_11 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_RadioManager_11(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_RadioManager_11(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager_11

// @f4 0x140cd1aa0
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_SceneChannel {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_u_int_SceneChannel(const HashMap* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_SceneChannel

// @f4 0x140cd1bc0
namespace ns_BSTScatterTableBase_GetAtImpl_RadioManager {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_RadioManager(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_RadioManager

// @f4 0x140cd1c50
namespace ns_BSTScatterTableBase_GetAtImpl_RadioManager_2 {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_RadioManager_2(const HashMap* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_RadioManager_2

// @f4 0x140cd1ce0
namespace ns_BSTScatterTableBase_GetAtImpl_RadioManager_3 {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_RadioManager_3(const HashMap* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_RadioManager_3

// @f4 0x140cd1d70
namespace ns_BSTScatterTableBase_GetAtImpl_RadioManager_4 {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_RadioManager_4(const HashMap* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_RadioManager_4

// @f4 0x140cd1e00
namespace ns_BSTScatterTableBase_GetAtImpl_RadioManager_5 {
struct Value
{
    uint32_t v[4];
};

struct HashEntry
{
    uint32_t key;                     // 0x00
    Value value;            // 0x04
    char pad14[4];
    HashEntry* next;        // 0x18: null when the slot is empty
};

struct HashTable
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    HashEntry* sentinel;    // 0x10
    char pad18[0x8];
    HashEntry* entries;     // 0x20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry* Find(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool BSTScatterTableBase_GetAtImpl_RadioManager_5(HashTable* table, const uint32_t* key, Value* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    HashEntry* entry = Find(table, table->entries, hash, key);
    bool found = entry ? true : false;
    if (found)
        *out = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_RadioManager_5

// @f4 0x140cd1ea0
namespace ns_BSTScatterTableKernel_GetNewEntry_RadioManager {
// BSTScatterTableEntry<uint, `anonymous_namespace'::SceneChannel*>: one slot of the hash table.
struct UintAnonymous_namespace_SceneChannelEntry {
    uint32_t key;
    void* value;
    UintAnonymous_namespace_SceneChannelEntry* next;
};

// BSTScatterTableKernel for keys uint and values `anonymous_namespace'::SceneChannel*: the counts of a hash table.
struct UintAnonymous_namespace_SceneChannelEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintAnonymous_namespace_SceneChannelEntry* GetNewEntry(UintAnonymous_namespace_SceneChannelEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintAnonymous_namespace_SceneChannelEntry* UintAnonymous_namespace_SceneChannelEntryKernel::GetNewEntry(UintAnonymous_namespace_SceneChannelEntry* entries)
{
    UintAnonymous_namespace_SceneChannelEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_RadioManager

// @f4 0x140cd1f00
namespace ns_BSTScatterTableKernel_GetNewEntry_RadioManager_2 {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_RadioManager_2(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_RadioManager_2

// @f4 0x140cd1f50
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScatterTableEntry_float_float_BSTSetKeyValuePolicy {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableEntry_float_float_BSTSetKeyValuePolicy(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScatterTableEntry_float_float_BSTSetKeyValuePolicy

// @f4 0x140cd1fa0
namespace ns_BSTScatterTableKernel_GetNewEntry_RadioManager_3 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, `anonymous_namespace'::RangeInfo*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values `anonymous_namespace'::RangeInfo*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_RadioManager_3

// @f4 0x140cd2000
namespace ns_BSTScatterTableKernel_GetNewEntry_RadioManager_4 {
// An entry of the fixed-size table.  The pointer at +0x10 is null while the
// entry is unused.  src: reasoned name from the 0x18-byte stride and the test.
struct TableSlot {
    uint64_t data[2];
    void*    owner;
};

// The table descriptor: capacity is a power of two, freeCount counts the
// unused entries, and nextSlot is where the previous probe stopped.
// src: reasoned name from the field accesses in the probing loop.
struct TableFreeList {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextSlot;
};

// Take the first free table entry by walking backwards with a mask, or return
// null when the table is empty.  src: reasoned name from the probing loop.
TableSlot* TakeFreeTableSlot(TableFreeList* list, TableSlot* table)
{
    TableSlot* result = nullptr;
    if (list->freeCount != 0) {
        const uint32_t mask = list->capacity - 1;
        uint64_t index = list->nextSlot;
        for (;;) {
            uint32_t slot = uint32_t(index - 1) & mask;
            index = slot;
            list->nextSlot = uint32_t(index);
            TableSlot* candidate = &table[slot];
            if (candidate->owner == nullptr)
                result = candidate;
            if (result != nullptr)
                break;
        }
        list->freeCount = list->freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_RadioManager_4

// @f4 0x140cd2060
namespace ns_BSTScatterTableKernel_GetNewEntry_RadioManager_5 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, `anonymous_namespace'::RepeaterData*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values `anonymous_namespace'::RepeaterData*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_RadioManager_5

// @f4 0x140cd20c0
namespace ns_BSTScatterTableKernel_GetNewEntry_RadioManager_6 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, `anonymous_namespace'::TransmitterData*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values `anonymous_namespace'::TransmitterData*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_RadioManager_6

// @f4 0x140cd2120
namespace ns_BSTScatterTableKernel_GetNewEntry_RadioManager_7 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry_RadioManager_7(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_RadioManager_7

// @f4 0x140cd2170
namespace ns_BSTScatterTableKernel_GetOccupied_RadioManager {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_RadioManager(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_RadioManager

// @f4 0x140cd2190
namespace ns_BSTScatterTableKernel_GetOccupied_RadioManager_2 {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_RadioManager_2(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_RadioManager_2

// @f4 0x140cd21b0
namespace ns_BSTScatterTableKernel_GetOccupied_RadioManager_3 {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_RadioManager_3(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_RadioManager_3

// @f4 0x140cd21d0
namespace ns_BSTScatterTableKernel_GetOccupied_RadioManager_4 {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_RadioManager_4(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_RadioManager_4

// @f4 0x140cd21f0
namespace ns_BSTScatterTableKernel_GetOccupied_RadioManager_5 {
// BSTScatterTableKernel_GetOccupied_RadioManager_5: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_RadioManager_5(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_RadioManager_5

// @f4 0x140cd2240
namespace ns_BSTHashMapBase_GetValue_RadioManager {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTHashMapBase_GetValue_RadioManager(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((value1 + 0x4));
        *reinterpret_cast<uint32_t*>(arg2) = value2;
        uint32_t value3 = *reinterpret_cast<uint32_t*>((value1 + 0x8));
        *reinterpret_cast<uint32_t*>((arg2 + 0x4)) = value3;
        uint32_t value4 = *reinterpret_cast<uint32_t*>((value1 + 0xC));
        *reinterpret_cast<uint32_t*>((arg2 + 0x8)) = value4;
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value1 + 0x10));
        *reinterpret_cast<uint32_t*>((arg2 + 0xC)) = value5;
    }
}
}   // namespace ns_BSTHashMapBase_GetValue_RadioManager

// @f4 0x140cd2270
namespace ns_BSTScatterTableBase_GetValueImpl_RadioManager {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableBase_GetValueImpl_RadioManager(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((value1 + 0x4));
        *reinterpret_cast<uint32_t*>(arg2) = value2;
        uint32_t value3 = *reinterpret_cast<uint32_t*>((value1 + 0x8));
        *reinterpret_cast<uint32_t*>((arg2 + 0x4)) = value3;
        uint32_t value4 = *reinterpret_cast<uint32_t*>((value1 + 0xC));
        *reinterpret_cast<uint32_t*>((arg2 + 0x8)) = value4;
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value1 + 0x10));
        *reinterpret_cast<uint32_t*>((arg2 + 0xC)) = value5;
    }
}
}   // namespace ns_BSTScatterTableBase_GetValueImpl_RadioManager

// @f4 0x140cd22a0
namespace ns_BSTScatterTableDefaultHashPolicy_float_Hash {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_float_Hash(void* apThis, int* apValue)
{
	int iResult;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_float_Hash

// @f4 0x140cd2520
namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_RangeInfo_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_RangeInfo_BSScrapArrayAllocator_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_InitialReserve

// @f4 0x140cd2560
namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_ReceiverData_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_ReceiverData_BSScrapArrayAllocator_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_InitialReserve

// @f4 0x140cd26a0
namespace ns_IsPlayingOrPaused {
bool BSSoundHandle_IsPlaying(void* value);
bool BSSoundHandle_IsPaused(void* value);

// src: reasoned; true when either test (BSSoundHandle_IsPlaying, then BSSoundHandle_IsPaused) holds. Name unknown.
bool IsPlayingOrPaused(void* value)
{
    return BSSoundHandle_IsPlaying(value) || BSSoundHandle_IsPaused(value);
}
}   // namespace ns_IsPlayingOrPaused

// @f4 0x140cd2730
namespace ns_BSTArray_MoveItems_RadioManager {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent*));
}
}   // namespace ns_BSTArray_MoveItems_RadioManager

// @f4 0x140cd2760
namespace ns_BSTArray_MoveItems_RadioManager_2 {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkRadioManager_PipboyRadioTuningEvent*));
}
}   // namespace ns_BSTArray_MoveItems_RadioManager_2

// @f4 0x140cd2790
namespace ns_BSTArray_MoveItems_RadioManager_3 {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent*));
}
}   // namespace ns_BSTArray_MoveItems_RadioManager_3

// @f4 0x140cd27c0
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_SceneChannel {
void BSTScatterTableKernel_NoOpFunctor_u_int_SceneChannel(void* self)
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_SceneChannel

// @f4 0x140cd27d0
namespace ns_BSTScatterTableKernel_NoOpFunctor_float_int {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_float_int()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_float_int

// @f4 0x140cd27e0
namespace ns_BSTScatterTableKernel_NoOpFunctor_RadioManager {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_RadioManager()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_RadioManager

// @f4 0x140cd27f0
namespace ns_BSTScatterTableKernel_NoOpFunctor_RadioManager_2 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_RadioManager_2()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_RadioManager_2

// @f4 0x140cd2800
namespace ns_BSTScatterTableKernel_NoOpFunctor_RadioManager_3 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_RadioManager_3()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_RadioManager_3

// @f4 0x140cd2810
namespace ns_BSTScatterTableKernel_NoOpFunctor_RadioManager_4 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_RadioManager_4()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_RadioManager_4

// @f4 0x140cd2820
namespace ns_BSTScatterTableKernel_NoOpFunctor_RadioManager_5 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_RadioManager_5()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_RadioManager_5

// @f4 0x140cd2830
namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_Notify

// @f4 0x140cd2b30
namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_RadioManager_PipboyRadioTuningEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_RadioManager_PipboyRadioTuningEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_Notify

// @f4 0x140cd2e30
namespace ns_BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_Notify

// @f4 0x140cd31a0
namespace ns_LoadGameListener_ProcessEvent {
enum BSEventNotifyControl : int
{
    BSEventNotifyControl_Continue = 0
};

struct TESLoadGameEvent
{
};

// The cell a reference is in; this accessor is inlined at its call.
inline TESObjectCELL* GetParentCell(const TESObjectREFR* a_ref)
{
    return a_ref->pParentCell;
}

// The player.
class PlayerCharacter : public Actor
{
};

template <class T, template <class> class P> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

template <> class BSTSmartPointer<PlayerCharacter, BSTSmartPointerIntrusiveRefCount>
{
public:
    operator bool() const { return pPtr != nullptr; }
    PlayerCharacter* GetPtr() const { return pPtr; }

    PlayerCharacter* pPtr;          // 0x00
};

extern BSTSmartPointer<PlayerCharacter, BSTSmartPointerIntrusiveRefCount> pPlayer_2;   // the player

extern BSReadWriteLock RadioStateLock_2;      // RadioStateLock

// The radio transmitters, keyed by their reference.
struct TransmitterTable
{
};

extern TransmitterTable TransmitterMap_at_8;

// One transmitter of the player's new cell.
struct LoadGameFunctor
{
    void operator()() const;
};

// src: PC_PDB_2019 0x141b109b0
void BSReadWriteLock_LockForWrite(BSReadWriteLock* a_lock);            // BSReadWriteLock::LockForWrite

// src: PC_PDB_2019 0x141b10c00
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* a_lock);            // BSReadWriteLock::UnlockWrite

// src: PC_PDB_2019 0x140cc57a0
void UpdateInteriorReception_TESObjectCELL(TESObjectCELL* a_cell);              // UpdateInteriorReception

// src: PC_PDB_2019 0x140cca880
void BSTScatterTableBase_ForEachImpl_lambda_a048067f(const TransmitterTable& a_table, const LoadGameFunctor& a_functor);   // ForEachImpl

// A sink that reacts to a loaded game.
class LoadGameListener : public BSTEventSink<TESLoadGameEvent>
{
public:
    // src: PC_PDB_2019 0x140cd31a0
    virtual BSEventNotifyControl ProcessEvent(const TESLoadGameEvent& a_event, BSTEventSource<TESLoadGameEvent>* a_source);
};

// src: PC_PDB_2019 0x140cd31a0
BSEventNotifyControl LoadGameListener::ProcessEvent(const TESLoadGameEvent& a_event, BSTEventSource<TESLoadGameEvent>* a_source)
{
    BSReadWriteLock_LockForWrite(&RadioStateLock_2);
    TESObjectCELL* cell = pPlayer_2 ? GetParentCell(pPlayer_2.GetPtr()) : nullptr;
    if (cell)
    {
        UpdateInteriorReception_TESObjectCELL(cell);
    }
    LoadGameFunctor functor;
    BSTScatterTableBase_ForEachImpl_lambda_a048067f(TransmitterMap_at_8, functor);
    BSReadWriteLock_UnlockWrite(&RadioStateLock_2);
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_LoadGameListener_ProcessEvent

// @f4 0x140cd3200
namespace ns_PlayerCellListener_ProcessEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

// src: PC_PDB_2019 (TESForm; only the form type is used here)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID) throw();

    uint8_t GetFormType() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x1a); }
};

class TESObjectCELL;

// src: PC_PDB_2019 (BGSActorCellEvent)
struct BGSActorCellEvent
{
    enum CELL_EVENT_TYPE
    {
        kEnter = 0,
        kLeave = 1
    };

    unsigned int uiActorID;    // 00 (BGSActorEvent)
    unsigned int uiCellID;     // 04
    CELL_EVENT_TYPE eType;     // 08
};

template <class Event>
class BSTEventSource;

// src: PC_PDB_2019 (BSTEventSink<T>)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& akEvent, BSTEventSource<Event>* apSource) = 0;
};

namespace
{
    // The cell form type.
    const uint8_t kFormType_CELL = 0x3f;

    // Recomputes the radio reception for an interior cell.  src: PC_PDB_2019
    void UpdateInteriorReception_TESObjectCELL(TESObjectCELL* apCell) throw();

    // src: PC_PDB_2019 (`anonymous namespace'::PlayerCellListener in RadioManager.cpp)
    class PlayerCellListener : public BSTEventSink<BGSActorCellEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent& akEvent, BSTEventSource<BGSActorCellEvent>* apSource);
    };

    // src: PC_PDB_2019 0x140cd3200
    BSEventNotifyControl PlayerCellListener::ProcessEvent(const BGSActorCellEvent& akEvent, BSTEventSource<BGSActorCellEvent>*)
    {
        MemoryContextScope scope(0x2f);
        if (akEvent.eType == BGSActorCellEvent::kEnter)
        {
            TESForm* pForm = TESForm::GetFormByNumericID(akEvent.uiCellID);
            if (pForm && pForm->GetFormType() == kFormType_CELL)
                UpdateInteriorReception_TESObjectCELL(reinterpret_cast<TESObjectCELL*>(pForm));
        }
        return BSEventNotifyControl_Continue;
    }
}
}   // namespace ns_PlayerCellListener_ProcessEvent

// @f4 0x140cd3260
namespace ns_WorkshopListener_ProcessEvent {
void TESObjectREFR_MakeTransmitterRepeater(char*, uint32_t, float, float, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t WorkshopListener_ProcessEvent(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x8));
    TESObjectREFR_MakeTransmitterRepeater(value1, 0, 0.0f, 0.0f, 0x0);
    return 0;
}
}   // namespace ns_WorkshopListener_ProcessEvent

// @f4 0x140cd32a0
namespace ns_BSTScatterTableKernel_QContainsKey_RadioManager {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_QContainsKey_RadioManager(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_RadioManager

// @f4 0x140cd3300
namespace ns_BSTScatterTableBase_QContainsKeyImpl_RadioManager {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool BSTScatterTableBase_QContainsKeyImpl_RadioManager(HashTable* table, const unsigned int* key)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_RadioManager

// @f4 0x140cd3620
namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_RegisterSink

// @f4 0x140cd37d0
namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RadioManager_PipboyRadioTuningEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_RegisterSink

// @f4 0x140cd3980
namespace ns_BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_RegisterSink

// @f4 0x140cd3b30
namespace ns_BSTScatterTableBase_Rehash_RadioManager {
class HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void* MemoryManager_Allocate(HeapManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(HeapManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t& crc, uint32_t key, uint32_t seed);

struct ScatterEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterEntry* sentinel;
    void* allocatorPad;
    ScatterEntry* entries;

    bool BSTScatterTableKernel_SetAt_RadioManager_9(ScatterEntry* table, uint32_t hash, ScatterEntry* entry);
    void BSTScatterTableBase_Rehash_RadioManager();
};

// Doubles the table (eight slots when empty) and re-inserts every used entry.
void ScatterTable::BSTScatterTableBase_Rehash_RadioManager()
{
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));

    capacity = newCapacity;
    free = newCapacity;
    entries = newEntries;
    good = newCapacity;

    if (newEntries && newCapacity) {
        ScatterEntry* entry = newEntries;
        uint32_t remaining = newCapacity;
        do {
            entry->next = 0;
            ++entry;
        } while (--remaining);
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_RadioManager_9(entries, hash, entry);
            }
            ++entry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_RadioManager

// @f4 0x140cd3c40
namespace ns_BSTScatterTableBase_Rehash_RadioManager_2 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_RadioManager_2
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_RadioManager_2* next;
};

struct Table_BSTScatterTableBase_Rehash_RadioManager_2
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_RadioManager_2* entries;
};

void BSTScatterTableKernel_SetAt_RadioManager_10(Table_BSTScatterTableBase_Rehash_RadioManager_2* table, Entry_BSTScatterTableBase_Rehash_RadioManager_2* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_RadioManager_2* source);

void BSTScatterTableBase_Rehash_RadioManager_2(Table_BSTScatterTableBase_Rehash_RadioManager_2* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_RadioManager_2* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_RadioManager_2* entries = (Entry_BSTScatterTableBase_Rehash_RadioManager_2*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_RadioManager_2), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_RadioManager_2* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_RadioManager_10(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_RadioManager_2

// @f4 0x140cd3d50
namespace ns_BSTScatterTableBase_Rehash_RadioManager_3 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_RadioManager_3
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_RadioManager_3* next;
};

struct Table_BSTScatterTableBase_Rehash_RadioManager_3
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_RadioManager_3* entries;
};

void BSTScatterTableKernel_SetAt_RadioManager_11(Table_BSTScatterTableBase_Rehash_RadioManager_3* table, Entry_BSTScatterTableBase_Rehash_RadioManager_3* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_RadioManager_3* source);

void BSTScatterTableBase_Rehash_RadioManager_3(Table_BSTScatterTableBase_Rehash_RadioManager_3* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_RadioManager_3* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_RadioManager_3* entries = (Entry_BSTScatterTableBase_Rehash_RadioManager_3*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_RadioManager_3), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_RadioManager_3* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_RadioManager_11(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_RadioManager_3

// @f4 0x140cd3e60
namespace ns_BSTScatterTableBase_Rehash_RadioManager_4 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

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

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_RadioManager_12(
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

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_RadioManager_4();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_RadioManager_4() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_RadioManager_12(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_RadioManager_4

// @f4 0x140cd3f70
namespace ns_BSTScatterTableBase_Rehash_RadioManager_5 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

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

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_RadioManager_13(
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

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_RadioManager_5();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_RadioManager_5() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_RadioManager_13(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_RadioManager_5

// @f4 0x140cd4080
namespace ns_BSTScatterTableBase_Rehash_RadioManager_6 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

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

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_RadioManager_14(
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

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_RadioManager_6();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_RadioManager_6() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_RadioManager_14(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_RadioManager_6

// @f4 0x140cd4190
namespace ns_BSTScatterTableBase_Rehash_RadioManager_7 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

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

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_RadioManager_15(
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

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_RadioManager_7();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_RadioManager_7() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_RadioManager_15(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_RadioManager_7

// @f4 0x140cd42a0
namespace ns_BSTScatterTableBase_Rehash_RadioManager_8 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_RadioManager_8
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    void* value2;
    Entry_BSTScatterTableBase_Rehash_RadioManager_8* next;
};

struct Table_BSTScatterTableBase_Rehash_RadioManager_8
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_RadioManager_8* entries;
};

void BSTScatterTableKernel_SetAt_RadioManager_16(Table_BSTScatterTableBase_Rehash_RadioManager_8* table, Entry_BSTScatterTableBase_Rehash_RadioManager_8* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_RadioManager_8* source);

void BSTScatterTableBase_Rehash_RadioManager_8(Table_BSTScatterTableBase_Rehash_RadioManager_8* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_RadioManager_8* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_RadioManager_8* entries = (Entry_BSTScatterTableBase_Rehash_RadioManager_8*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_RadioManager_8), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_RadioManager_8* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_RadioManager_16(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_RadioManager_8

// @f4 0x140cd43b0
namespace ns_StaticObjectCache_RangeInfo_256_Release {
// The engine memory manager with its one-time-init state.  src: reasoned name
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);

// A reference-counted object hanging off each pool slot.  src: reasoned name
struct RefCounted {
    long refs;  // +0x00
};

// Destroys a reference-counted object.  src: reasoned name
extern "C" void BSActorPathingMessageQueue_scalar_deleting_dtor(RefCounted* object, int flags);

// The arena pool: inline slots, the slot bitmap and the live count.
// src: reasoned name
struct Pool {
    char slots[0x3FC0];      // +0x0000
    char tail[0x40];         // +0x3FC0 (last slot / sentinel)
    uint8_t bitmap[0x20];    // +0x4000
    uint32_t used;           // +0x4020
};

// Frees one 64-byte slot of the arena pool.  src: reasoned name
void StaticObjectCache_RangeInfo_256_Release(Pool* pool, char* object)
{
    char* first = reinterpret_cast<char*>(pool);

    if (object >= first && object <= first + 0x3FC0)
    {
        RefCounted* ref = *reinterpret_cast<RefCounted**>(object + 0x18);
        if (ref != NULL && _InterlockedDecrement(&ref->refs) == 0)
            BSActorPathingMessageQueue_scalar_deleting_dtor(ref, 1);

        uint32_t index = static_cast<uint32_t>((object - first) >> 6);
        uint8_t bit = static_cast<uint8_t>(index & 7);
        index >>= 3;
        uint8_t mask = static_cast<uint8_t>(1u << (7 - static_cast<unsigned>(bit)));
        pool->bitmap[index] &= static_cast<uint8_t>(~mask);
    }
    else
    {
        if (object != NULL)
        {
            RefCounted* ref = *reinterpret_cast<RefCounted**>(object + 0x18);
            if (ref != NULL && _InterlockedDecrement(&ref->refs) == 0)
                BSActorPathingMessageQueue_scalar_deleting_dtor(ref, 1);

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(object, false);
        }

        --pool->used;
    }
}
}   // namespace ns_StaticObjectCache_RangeInfo_256_Release

// @f4 0x140cd4490
namespace ns_StaticObjectCache_ReceiverData_64_Release {
struct Item96 {
    uint64_t pad00;
    uint8_t sub08[0x58];
};

extern "C" void ReceiverData_ClearRangeMap(Item96* item);
extern "C" void BSTScatterTableBase_dtor_RadioManager_3(void* sub);

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, uint32_t* state);
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void* ptr, bool aligned);
};

struct Pool96 {
    Item96 items[64];
    uint8_t bitmap[8];
    int32_t overflowCount;
};

void StaticObjectCache_ReceiverData_64_Release(Pool96* self, Item96* item) {
    if (item >= &self->items[0] && item <= &self->items[63]) {
        ReceiverData_ClearRangeMap(item);
        BSTScatterTableBase_dtor_RadioManager_3(item->sub08);
        uint32_t idx = static_cast<uint32_t>(item - &self->items[0]);
        uint8_t bit = static_cast<uint8_t>(idx) & 7;
        idx >>= 3;
        uint8_t mask = static_cast<uint8_t>(1 << (7 - bit));
        self->bitmap[idx] &= static_cast<uint8_t>(~mask);
        return;
    }
    if (item) {
        ReceiverData_ClearRangeMap(item);
        BSTScatterTableBase_dtor_RadioManager_3(item->sub08);
        MemoryManager::GetSingleton()->Deallocate(item, false);
    }
    --self->overflowCount;
}
}   // namespace ns_StaticObjectCache_ReceiverData_64_Release

// @f4 0x140cd4570
namespace ns_StaticObjectCache_RepeaterData_16_Release {
// A destruction helper for the small table embedded in each pool block.
extern "C" void BSTScatterTableBase_dtor_PipboyMapData(void* table);
extern "C" void MemoryManager_UpdateInitState(void* once, void* state);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;

// Small table embedded in every pool block, starting at offset 8.
struct BlockTable
{
    unsigned char m_bytes[0x28];
};

// One block of the pool.
struct PoolBlock
{
    unsigned char m_header[8];  // 0x00
    BlockTable m_table;         // 0x08
};

// A pool of fixed blocks: sixteen inline blocks plus a bitmap that records
// which inline slots are in use.
struct BlockPool
{
    PoolBlock m_blocks[16];    // 0x000
    unsigned char m_used[2];   // 0x300
    unsigned int m_heapCount;  // 0x304
};

// Releases a block back to the pool: inline blocks only clear their bit, heap
// blocks go back to the memory manager first.
void StaticObjectCache_RepeaterData_16_Release(BlockPool* self, PoolBlock* block)
{
    if (block >= self->m_blocks && block <= &self->m_blocks[15])
    {
        BSTScatterTableBase_dtor_PipboyMapData(&block->m_table);
        unsigned int index = (unsigned int)(((char*)block - (char*)self) / 0x30);
        unsigned char bit = (unsigned char)index;
        bit &= 7;
        index >>= 3;
        self->m_used[index] &= (unsigned char)~(1 << (7 - bit));
    }
    else
    {
        if (block)
        {
            BSTScatterTableBase_dtor_PipboyMapData(&block->m_table);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(block, false);
        }
        --self->m_heapCount;
    }
}
}   // namespace ns_StaticObjectCache_RepeaterData_16_Release

// @f4 0x140cd4640
namespace ns_StaticObjectCache_SceneChannel_32_Release {
class MemoryManager {
    friend void FreeObject(void* p);
protected:
    static void UpdateInitState(char* manager, unsigned int* state);
public:
    void Deallocate(void* block, bool aligned);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

void BSTScatterTableBase_KillTable_lambda_90003d2a_bool(void* member, void* result, bool flag);
void BSTScatterTableBase_dtor_RadioManager_7(void* member);

// The anonymous-namespace scene channel (0x40 bytes); its destructor tears down the member at +8.
struct SceneChannel {
    uint64_t unk00;
    struct Member {
        ~Member() { uint64_t result; BSTScatterTableBase_KillTable_lambda_90003d2a_bool(this, &result, true); BSTScatterTableBase_dtor_RadioManager_7(this); }
        uint8_t data[0x38];
    } member;
};

__forceinline void FreeObject(void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(p, false);
}

struct StaticObjectCache_SceneChannel_32 {
    struct BitPos { uint32_t byteIndex; uint8_t bit; };
    void ClearBit(uint32_t index) {
        BitPos p; p.bit = (uint8_t)index & 7; p.byteIndex = index >> 3;
        used[p.byteIndex] &= ~(uint8_t)(1 << (7 - p.bit));
    }
    void Release(SceneChannel* apObject);

    SceneChannel objects[32];
    uint8_t used[4];
    int32_t count;
};

// src: PC_PDB_2019 0x140cd4640 (`anonymous namespace'::StaticObjectCache<SceneChannel,32>::Release; the namespace hash cannot be reproduced)
void StaticObjectCache_SceneChannel_32::Release(SceneChannel* apObject)
{
    if (apObject >= objects && apObject <= &objects[31]) {
        apObject->~SceneChannel();
        ClearBit((uint32_t)(apObject - objects));
    } else {
        if (apObject) {
            apObject->~SceneChannel();
            FreeObject(apObject);
        }
        --count;
    }
}
}   // namespace ns_StaticObjectCache_SceneChannel_32_Release

// @f4 0x140cd4720
namespace ns_StaticObjectCache_TransmitterData_64_Release {
struct Item64 {
    uint8_t data[0x40];
};

extern "C" void TransmitterData_dtor(Item64* item);

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, uint32_t* state);
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void* ptr, bool aligned);
};

struct Pool64 {
    Item64 items[64];
    uint8_t bitmap[8];
    int32_t overflowCount;
};

void StaticObjectCache_TransmitterData_64_Release(Pool64* self, Item64* item) {
    if (item >= &self->items[0] && item <= &self->items[63]) {
        TransmitterData_dtor(item);
        uint32_t idx = static_cast<uint32_t>(item - &self->items[0]);
        uint8_t bit = static_cast<uint8_t>(idx) & 7;
        idx >>= 3;
        uint8_t mask = static_cast<uint8_t>(1 << (7 - bit));
        self->bitmap[idx] &= static_cast<uint8_t>(~mask);
        return;
    }
    if (item) {
        TransmitterData_dtor(item);
        MemoryManager::GetSingleton()->Deallocate(item, false);
    }
    --self->overflowCount;
}
}   // namespace ns_StaticObjectCache_TransmitterData_64_Release

// @f4 0x140cd47d0
namespace ns_BSTHashMapBase_Remove_float {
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

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_4(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_float(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_4(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_float

// @f4 0x140cd4820
namespace ns_BSTHashMapBase_Remove_RadioManager {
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

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_5(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_RadioManager(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_5(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_RadioManager

// @f4 0x140cd4870
namespace ns_BSTScatterTableKernel_Remove_RadioManager {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_4(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_RadioManager(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_4(table, entries, count, key, &removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_RadioManager

// @f4 0x140cd4890
namespace ns_BSTScatterTableKernel_Remove_RadioManager_2 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_5(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_RadioManager_2(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_5(table, entries, count, key, &removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_RadioManager_2

// @f4 0x140cd48b0
namespace ns_BSTHashMapBase_RemoveAt_u_int_SceneChannel {
// BSTHashMapBase_RemoveAt_u_int_SceneChannel: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_RadioManager(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_u_int_SceneChannel(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_u_int_SceneChannel(const uint32_t& a_key, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_RadioManager(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_u_int_SceneChannel

// @f4 0x140cd4910
namespace ns_BSTHashMapBase_RemoveAt_RadioManager {
// BSTHashMapBase_RemoveAt_RadioManager: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_RadioManager(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_RadioManager(const uint32_t& a_key, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_2(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_RadioManager

// @f4 0x140cd4970
namespace ns_BSTHashMapBase_RemoveAt_RadioManager_2 {
// BSTHashMapBase_RemoveAt_RadioManager_2: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_3(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_RadioManager_2(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_RadioManager_2(const uint32_t& a_key, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_3(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_RadioManager_2

// @f4 0x140cd49d0
namespace ns_BSTScatterTableKernel_RemoveAt_RadioManager {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_RadioManager(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_RadioManager(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_RadioManager(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_RadioManager

// @f4 0x140cd4a00
namespace ns_BSTScatterTableKernel_RemoveAt_RadioManager_2 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_2(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_RadioManager_2(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_2(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_RadioManager_2

// @f4 0x140cd4a30
namespace ns_BSTScatterTableKernel_RemoveAt_RadioManager_3 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_3(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_RadioManager_3(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_3(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_RadioManager_3

// @f4 0x140cd4a60
namespace ns_BSTScatterTableBase_RemoveAtImpl_RadioManager {
struct HashEntry {
    uint32_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t field_0c;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

struct HashIterator {
    HashEntry* current;
    HashEntry* end;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, int flags);

static bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry at a position of a chained hash table and returns the next occupied position.
HashIterator* BSTScatterTableBase_RemoveAtImpl_RadioManager(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* link = entry->next;
        if (link) {
            if (link == table->sentinel) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, entry->key, 0);
                HashEntry* slot = &table->entries[(table->capacity - 1) & hash];
                if (slot != entry) {
                    while (slot->next != entry)
                        slot = slot->next;
                    slot->next = table->sentinel;
                }
                link = entry;
                ++entry;
            } else {
                entry->key = link->key;
                entry->value = link->value;
                entry->next = link->next;
                if (link < entry)
                    ++entry;
            }
            link->next = 0;
            ++table->freeCount;
        }
        while (IsEmpty(entry, position->end))
            ++entry;
    }
    HashEntry* end = position->end;
    result->current = entry;
    result->end = end;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_RadioManager

// @f4 0x140cd4b60
namespace ns_BSTScatterTableBase_RemoveAtImpl_u_int_SceneChannel {
// BSTScatterTableBase_RemoveAtImpl_u_int_SceneChannel: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_RadioManager(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_u_int_SceneChannel(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_u_int_SceneChannel(const uint32_t& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_RadioManager(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_u_int_SceneChannel

// @f4 0x140cd4bc0
namespace ns_BSTScatterTableBase_RemoveAtImpl_RadioManager_2 {
// BSTScatterTableBase_RemoveAtImpl_RadioManager_2: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_RadioManager_2(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_RadioManager_2(const uint32_t& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_2(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_RadioManager_2

// @f4 0x140cd4c20
namespace ns_BSTScatterTableBase_RemoveAtImpl_RadioManager_3 {
extern "C" {
    void __fastcall BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct Entry {
    uint32_t key;
    uint32_t v0;
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;
    uint32_t pad14;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;
    __forceinline Iter(Entry* c, Entry* e) : cur(c), end(e) {}
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry* sentinel;
    uint64_t pad18;
    Entry* entries;

    // Removes the scatter-table entry at the given iterator and returns the next valid iterator.
    // src: PC_PDB_2019 0x140cd4c20
    Iter RemoveAtImpl(const Iter& it);
};

Iter Table::RemoveAtImpl(const Iter& it) {
    Entry* cur = it.cur;
    if (cur) {
        Entry* next = cur->next;
        if (next) {
            Entry* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&h, cur->key, 0);
                Entry* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    while (bucket->next != cur) {
                        bucket = bucket->next;
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                cur->key = next->key;
                cur->v0 = next->v0;
                cur->v1 = next->v1;
                cur->v2 = next->v2;
                cur->v3 = next->v3;
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = 0;
            ++freeCount;
        }
        Entry* end = it.end;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    return Iter(cur, it.end);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_RadioManager_3

// @f4 0x140cd4d30
namespace ns_BSTScatterTableBase_RemoveAtImpl_RadioManager_4 {
// BSTScatterTableBase_RemoveAtImpl_RadioManager_3: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_3(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_RadioManager_3(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_RadioManager_3(const uint32_t& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_3(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_RadioManager_4

// @f4 0x140cd4d90
namespace ns_BSTArray_RemoveFast_RadioManager {
void BSTArray_RemoveFast_RadioManager(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_RadioManager

// @f4 0x140cd4df0
namespace ns_BSTArray_RemoveFast_RadioManager_2 {
void BSTArray_RemoveFast_RadioManager_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_RadioManager_2

// @f4 0x140cd4e50
namespace ns_BSTArray_RemoveFast_RadioManager_3 {
void BSTArray_RemoveFast_RadioManager_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_RadioManager_3

// @f4 0x140cd4eb0
namespace ns_BSTScatterTableBase_RemoveImpl_float {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_4(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_float(UnkMap* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_4(map, map->entries, hash, key, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_float

// @f4 0x140cd4f00
namespace ns_BSTScatterTableBase_RemoveImpl_RadioManager {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_5(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_RadioManager(UnkMap* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_5(map, map->entries, hash, key, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_RadioManager

// @f4 0x140cd5000
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_9 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_RadioManager(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_RadioManager_9(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RadioManager(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_9

// @f4 0x140cd5150
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_10 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_RadioManager_10(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_10

// @f4 0x140cd52e0
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_11 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_RadioManager_11(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_11

// @f4 0x140cd5470
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_12 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_RadioManager_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_RadioManager_12(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RadioManager_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_12

// @f4 0x140cd55c0
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_13 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_RadioManager_4(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_RadioManager_13(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RadioManager_4(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_13

// @f4 0x140cd5710
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_14 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_RadioManager_5(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_RadioManager_14(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RadioManager_5(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_14

// @f4 0x140cd5860
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_15 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_RadioManager_6(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_RadioManager_15(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RadioManager_6(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_15

// @f4 0x140cd59b0
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_16 {
struct SetEntry
{
    uint32_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_RadioManager_16(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_16

// @f4 0x140cd5b40
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_float_float {
// src: PC_PDB_2019 0x140cd5b40

extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t& crc, uint32_t key, uint32_t seed);
extern "C" int BSTScatterTableKernel_SetAtIfNotPresent_RadioManager(void* self, void* table, uint32_t crc, const float& key, const float& value, void* functor);
extern "C" void BSTScatterTableBase_Rehash_RadioManager_3(void* self);

struct NoOpFunctor { };
struct Table { uint8_t pad[0x20]; void* entries; };

bool SetAtIfNotPresent(Table* self, const float& key, const float& value)
{
    uint32_t crcRaw;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(crcRaw, *(const uint32_t*)&key, 0);
    uint32_t crc = crcRaw;
    NoOpFunctor functor;
    int result = BSTScatterTableKernel_SetAtIfNotPresent_RadioManager(self, self->entries, crc, key, value, &functor);
    while (result == 0) {
        BSTScatterTableBase_Rehash_RadioManager_3(self);
        result = BSTScatterTableKernel_SetAtIfNotPresent_RadioManager(self, self->entries, crc, key, value, &functor);
    }
    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_float_float

// @f4 0x140cd5be0
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_SceneChannel {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_RadioManager(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_RadioManager(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_SceneChannel(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_RadioManager(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_RadioManager(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_SceneChannel

// @f4 0x140cd5c70
namespace ns_BSTScatterTableBase_SetAtImpl_float_int {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_RadioManager_2(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_RadioManager_2(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_float_int(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_RadioManager_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_RadioManager_2(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_float_int

// @f4 0x140cd5d00
namespace ns_BSTScatterTableBase_SetAtImpl_float_float {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_RadioManager_3(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_RadioManager_3(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_float_float(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_RadioManager_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_RadioManager_3(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_float_float

// @f4 0x140cd5d90
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_9 {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_RadioManager_4(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_RadioManager_4(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_RadioManager_9(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_RadioManager_4(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_RadioManager_4(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_9

// @f4 0x140cd5e20
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_10 {
// Callee declarations
unsigned int __fastcall BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* crcOut, unsigned int data, unsigned int seed);
bool __fastcall BSTScatterTableKernel_SetAt_RadioManager_5(void* thisPtr, void* pTable, unsigned int crc, const void* aKey, void* aValue, void* pFunctor);
void __fastcall BSTScatterTableBase_Rehash_RadioManager_5(void* thisPtr);

// Minimal struct for the scatter table base (pTable at offset 0x20)
struct ScatterTableBase {
    char pad[0x20];
    void* pTable;
};

// Empty functor for SetAt
struct NoOpFunctor {};

bool __fastcall BSTScatterTableBase_SetAtImpl_RadioManager_10(ScatterTableBase* thisPtr, const void* aKey, void* aValue)
{
    NoOpFunctor functor;
    unsigned int aiCRC;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&aiCRC, *(unsigned int*)aKey, 0);
    unsigned int v6 = aiCRC;
    bool result = BSTScatterTableKernel_SetAt_RadioManager_5(thisPtr, thisPtr->pTable, aiCRC, aKey, aValue, &functor);
    for (; !result; result = BSTScatterTableKernel_SetAt_RadioManager_5(thisPtr, thisPtr->pTable, v6, aKey, aValue, &functor)) {
        BSTScatterTableBase_Rehash_RadioManager_5(thisPtr);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_10

// @f4 0x140cd5eb0
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_11 {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_RadioManager_6(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_RadioManager_6(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_RadioManager_11(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_RadioManager_6(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_RadioManager_6(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_11

// @f4 0x140cd5f40
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_12 {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_RadioManager_7(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_RadioManager_7(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_RadioManager_12(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_RadioManager_7(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_RadioManager_7(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_12

// @f4 0x140cd5fd0
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_13 {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_RadioManager_8(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_RadioManager_8(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_RadioManager_13(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_RadioManager_8(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_RadioManager_8(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_13

// @f4 0x140cd6340
namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_RadioManager(void* array, uint32_t index, uint32_t count);
}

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
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_RadioManager(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_UnregisterSink

// @f4 0x140cd64e0
namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_RadioManager_2(void* array, uint32_t index, uint32_t count);
}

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
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_RadioManager_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_UnregisterSink

// @f4 0x140cd6680
namespace ns_BSTEventSource_UnregisterSink_BSTEventSink_RadioManager_PipboyTransmitterDetectionEvent {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_RadioManager_3(void* array, uint32_t index, uint32_t count);
}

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
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_RadioManager_3(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_BSTEventSink_RadioManager_PipboyTransmitterDetectionEvent

// @f4 0x142a9b8c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RadioManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RadioManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RadioManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RadioManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RadioManager

// @f4 0x142a9b8f0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_RadioManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_RadioManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_RadioManager

// @f4 0x142a9b900
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RadioManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_RadioManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RadioManager

// @f4 0x142a9b910
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RadioManager_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_RadioManager_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RadioManager_2

// @f4 0x142a9b920
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RadioManager_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_RadioManager_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RadioManager_3

// @f4 0x142a9b930
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RadioManager_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_RadioManager_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RadioManager_4

// @f4 0x142a9b940
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RadioManager_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_RadioManager_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RadioManager_5

// @f4 0x142a9b950
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RadioManager_6 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_6();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_RadioManager_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RadioManager_6

// @f4 0x142a9b960
namespace ns_init_DEG_15_RadioManager {
extern float DEG_1_RadioManager;
extern float real_41700000;
extern float DEG_15_RadioManager;

void init_DEG_15_RadioManager()
{
	DEG_15_RadioManager = real_41700000 * DEG_1_RadioManager;
}
}   // namespace ns_init_DEG_15_RadioManager

// @f4 0x142a9b980
namespace ns_init_DEG_1_RadioManager {
extern float DEG_TO_RAD_RadioManager;
extern float DEG_1_RadioManager;

void init_DEG_1_RadioManager()
{
    DEG_1_RadioManager = DEG_TO_RAD_RadioManager;
}
}   // namespace ns_init_DEG_1_RadioManager

// @f4 0x142a9b9a0
namespace ns_init_DiscoveredFreqs {
void atexit_DiscoveredFreqs();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_DiscoveredFreqs()
{
    atexit_atonexit(atexit_DiscoveredFreqs);
}
}   // namespace ns_init_DiscoveredFreqs

// @f4 0x142a9b9b0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_RadioManager {
extern unsigned char EmptyIdentifierSC_RadioManager[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_RadioManager()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_RadioManager, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_RadioManager

// @f4 0x142a9b9c0
namespace ns_init_PipboyFrequencyDetectionEventSource {
extern void *volatile PipboyFrequencyDetectionEventSource_2;
extern volatile uint32_t PipboyFrequencyDetectionEventSource_mLock_uiLockCount;
extern char PipboyFrequencyDetectionEventSource_pSinksA_pBuffer;
extern char PipboyFrequencyDetectionEventSource_pSinksA_iSize;
extern char PipboyFrequencyDetectionEventSource_pPendingRegistersA_pBuffer;
extern char PipboyFrequencyDetectionEventSource_pPendingRegistersA_iSize;
extern char PipboyFrequencyDetectionEventSource_pPendingUnregistersA_pBuffer;
extern char PipboyFrequencyDetectionEventSource_pPendingUnregistersA_iSize;
extern bool PipboyFrequencyDetectionEventSource_cNotifying;
extern char atexit_PipboyFrequencyDetectionEventSource;

void BSTArrayHeapAllocator_ctor(void *object);
void BSTArrayBase_ctor(void *object);
void atexit_atonexit(void *object);

// src: reasoned name: initializes a group of global engine objects.
void InitializeGlobalObjects() {
  PipboyFrequencyDetectionEventSource_mLock_uiLockCount = 0;
  (void)PipboyFrequencyDetectionEventSource_2;
  BSTArrayHeapAllocator_ctor(&PipboyFrequencyDetectionEventSource_pSinksA_pBuffer);
  BSTArrayBase_ctor(&PipboyFrequencyDetectionEventSource_pSinksA_iSize);
  BSTArrayHeapAllocator_ctor(&PipboyFrequencyDetectionEventSource_pPendingRegistersA_pBuffer);
  BSTArrayBase_ctor(&PipboyFrequencyDetectionEventSource_pPendingRegistersA_iSize);
  BSTArrayHeapAllocator_ctor(&PipboyFrequencyDetectionEventSource_pPendingUnregistersA_pBuffer);
  BSTArrayBase_ctor(&PipboyFrequencyDetectionEventSource_pPendingUnregistersA_iSize);
  PipboyFrequencyDetectionEventSource_cNotifying = false;
  atexit_atonexit(&atexit_PipboyFrequencyDetectionEventSource);
}
}   // namespace ns_init_PipboyFrequencyDetectionEventSource

// @f4 0x142a9ba40
namespace ns_init_PipboyRadioTuningEventSource {
extern void *volatile PipboyRadioTuningEventSource;
extern volatile uint32_t PipboyRadioTuningEventSource_mLock_uiLockCount;
extern char PipboyRadioTuningEventSource_pSinksA_pBuffer;
extern char PipboyRadioTuningEventSource_pSinksA_iSize;
extern char PipboyRadioTuningEventSource_pPendingRegistersA_pBuffer;
extern char PipboyRadioTuningEventSource_pPendingRegistersA_iSize;
extern char PipboyRadioTuningEventSource_pPendingUnregistersA_pBuffer;
extern char PipboyRadioTuningEventSource_pPendingUnregistersA_iSize;
extern bool PipboyRadioTuningEventSource_cNotifying;
extern char atexit_PipboyRadioTuningEventSource;

void BSTArrayHeapAllocator_ctor(void *object);
void BSTArrayBase_ctor(void *object);
void atexit_atonexit(void *object);

// src: reasoned name: initializes a group of global engine objects.
void init_PipboyRadioTuningEventSource() {
  PipboyRadioTuningEventSource_mLock_uiLockCount = 0;
  (void)PipboyRadioTuningEventSource;
  BSTArrayHeapAllocator_ctor(&PipboyRadioTuningEventSource_pSinksA_pBuffer);
  BSTArrayBase_ctor(&PipboyRadioTuningEventSource_pSinksA_iSize);
  BSTArrayHeapAllocator_ctor(&PipboyRadioTuningEventSource_pPendingRegistersA_pBuffer);
  BSTArrayBase_ctor(&PipboyRadioTuningEventSource_pPendingRegistersA_iSize);
  BSTArrayHeapAllocator_ctor(&PipboyRadioTuningEventSource_pPendingUnregistersA_pBuffer);
  BSTArrayBase_ctor(&PipboyRadioTuningEventSource_pPendingUnregistersA_iSize);
  PipboyRadioTuningEventSource_cNotifying = false;
  atexit_atonexit(&atexit_PipboyRadioTuningEventSource);
}
}   // namespace ns_init_PipboyRadioTuningEventSource

// @f4 0x142a9bac0
namespace ns_init_PipboyTransmitterDetectionEventSource {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

struct ArrayPair
{
    BSTArrayHeapAllocator_ctor_ allocator;
    BSTArrayBase_ctor_ base;
};

struct Container
{
    union {
        volatile uint64_t word;
        BSSpinLock lock;        // 0x00
    };
    ArrayPair a;      // 0x08
    ArrayPair b;      // 0x20
    ArrayPair c;      // 0x38
    bool flag;                  // 0x50
};

extern Container PipboyTransmitterDetectionEventSource_2;
void atexit_PipboyTransmitterDetectionEventSource();
int atexit_atonexit(void (*function)());

void init_PipboyTransmitterDetectionEventSource()
{
    Container* p = &PipboyTransmitterDetectionEventSource_2;
    p->lock.lockCount = 0;
    (void)p->word;
    new (&p->a) ArrayPair();
    new (&p->b) ArrayPair();
    new (&p->c) ArrayPair();
    p->flag = false;
    atexit_atonexit(atexit_PipboyTransmitterDetectionEventSource);
}
}   // namespace ns_init_PipboyTransmitterDetectionEventSource

// @f4 0x142a9bb40
namespace ns_init_PlayerFreqsMap {
void atexit_PlayerFreqsMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_PlayerFreqsMap()
{
    atexit_atonexit(atexit_PlayerFreqsMap);
}
}   // namespace ns_init_PlayerFreqsMap

// @f4 0x142a9bb50
namespace ns_init_RadioStateLock {
extern unsigned char RadioStateLock_2[];
void BSReadWriteLock_ctor(void*);

void init_RadioStateLock()
{
    BSReadWriteLock_ctor(RadioStateLock_2);
}
}   // namespace ns_init_RadioStateLock

// @f4 0x142a9bb60
namespace ns_init_RangeInfoCache {
extern unsigned char RangeInfoCache_2[];
void StaticObjectCache_RangeInfo_256_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_RangeInfoCache();

void init_RangeInfoCache()
{
    StaticObjectCache_RangeInfo_256_ctor(RangeInfoCache_2);
    atexit_atonexit(atexit_RangeInfoCache);
}
}   // namespace ns_init_RangeInfoCache

// @f4 0x142a9bb80
namespace ns_init_ReceiverDataCache {
// src: PC_PDB_2019 0x142a9bb80
// `anonymous namespace'::`dynamic initializer for 'ReceiverDataCache'' (RadioManager.cpp)

extern const unsigned int BSTScatterTableKernel_deadbeef_217;   // deadbeef
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;   // the player's reference handle
extern "C" int atexit(void (*)(void));
extern void atexit_ReceiverDataCache();   // `dynamic atexit destructor for 'ReceiverDataCache''

namespace
{
    // A handle that is copy-constructed from another handle
    struct RefHandle
    {
        unsigned int iBits;

        RefHandle(unsigned int a_bits) : iBits(a_bits) {}
        RefHandle(const RefHandle& a_other) : iBits(a_other.iBits) {}
        RefHandle& operator=(const RefHandle& a_other)
        {
            iBits = a_other.iBits;
            return *this;
        }
    };

    // The table of sound handles that belong to an object (layout only)
    struct HandleTable
    {
        unsigned int field000;               // 0x08
        unsigned int uiSize;                 // 0x0c
        unsigned int uiPadPow2;              // 0x10
        unsigned int uiGarbageLength;        // 0x14
        const unsigned int* pDeadBeef;       // 0x18 (points at BSTScatterTableKernel_deadbeef_217, "deadbeef")
        unsigned char unused020[0x8];
        void** ppEntries;                    // 0x28
    };

    // A radio receiver of the radio system
    struct ReceiverData
    {
        RefHandle handle;                    // 0x00
        unsigned int unused004;
        HandleTable table;                   // 0x08
        int unk030;                          // 0x30 (-1)
        unsigned short unk034;               // 0x34
        RefHandle playerHandle;              // 0x38
        void* unk040;                        // 0x40
        void* unk048;                        // 0x48
        float unk050;                        // 0x50 (1.0)
        float unk054;                        // 0x54 (1.0)
        float unk058;                        // 0x58 (1.0)
        bool unk05c;                         // 0x5c
        unsigned char unused05d[0x3];
    };

    // Fixed pool of radio objects
    template <class T, unsigned int N>
    class StaticObjectCache
    {
    public:
        ~StaticObjectCache()
        {
        }

        T m_entries[N];
        unsigned char m_byInUse[N / 8];      // one bit per entry
        unsigned int m_uiOverflowCount;      // entries allocated beyond the pool
    };
}

extern StaticObjectCache<ReceiverData, 64> ReceiverDataCache_2;

// Q14: compiler-generated initialization written by hand
void init_ReceiverDataCache()
{
    ReceiverData* pData = ReceiverDataCache_2.m_entries;
    for (int iIndex = 0x3f; iIndex-- >= 0; )
    {
        pData->table.uiSize = 0;
        pData->table.uiPadPow2 = 0;
        pData->table.uiGarbageLength = 0;
        pData->table.pDeadBeef = &BSTScatterTableKernel_deadbeef_217;
        pData->table.ppEntries = nullptr;
        pData->unk030 = -1;
        pData->unk034 = 0;
        pData->playerHandle = RefHandle(BSUntypedPointerHandle_21_5_hNull.iBits);
        pData->unk040 = nullptr;
        pData->unk048 = nullptr;
        pData->unk050 = 1.0f;
        pData->unk054 = 1.0f;
        pData->unk058 = 1.0f;
        pData->unk05c = false;
        ++pData;
    }
    memset(ReceiverDataCache_2.m_byInUse, 0, sizeof(ReceiverDataCache_2.m_byInUse));
    ReceiverDataCache_2.m_uiOverflowCount = 0;
    atexit(&atexit_ReceiverDataCache);
}
}   // namespace ns_init_ReceiverDataCache

// @f4 0x142a9bc10
namespace ns_init_ReceiverMap {
void atexit_ReceiverMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_ReceiverMap()
{
    atexit_atonexit(atexit_ReceiverMap);
}
}   // namespace ns_init_ReceiverMap

// @f4 0x142a9bc20
namespace ns_init_RepeaterDataCache {
struct RepeaterDataCacheEntry {
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    const char* field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

extern RepeaterDataCacheEntry RepeaterDataCache_at_8[16];
extern const char BSTScatterTableKernel_deadbeef_194[];
struct RepeaterFlags {
    uint8_t first;
    uint8_t second;
};
extern RepeaterFlags RepeaterDataCache_ObjectStatus_0;
extern uint32_t RepeaterDataCache_iOverflowCount;
extern void atexit_RepeaterDataCache();

// src: PC_PDB_2019 0x142a9bc20
int InitializeRepeaterDataCache()
{
    RepeaterDataCacheEntry* entry = RepeaterDataCache_at_8;
    int count = 15;
    do {
        --count;
        entry->field04 = 0;
        entry->field08 = 0;
        entry->field0c = 0;
        entry->field10 = BSTScatterTableKernel_deadbeef_194;
        entry->field20 = 0;
        ++entry;
    } while (count >= 0);
    RepeaterDataCache_iOverflowCount = 0;
    RepeaterDataCache_ObjectStatus_0 = RepeaterFlags();
    return atexit(atexit_RepeaterDataCache);
}
}   // namespace ns_init_RepeaterDataCache

// @f4 0x142a9bc80
namespace ns_init_RepeaterMap {
void atexit_RepeaterMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_RepeaterMap()
{
    atexit_atonexit(atexit_RepeaterMap);
}
}   // namespace ns_init_RepeaterMap

// @f4 0x142a9bc90
namespace ns_init_SceneChannelCache {
// src: PC_PDB_2019 0x142a9bc90
// `anonymous namespace'::`dynamic initializer for 'SceneChannelCache'' (RadioManager.cpp)

extern const unsigned int BSTScatterTableKernel_deadbeef_215;   // deadbeef
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;   // the player's reference handle
extern "C" int atexit(void (*)(void));
extern void atexit_SceneChannelCache();   // `dynamic atexit destructor for 'SceneChannelCache''

namespace
{
    // A handle that is copy-constructed from another handle
    struct RefHandle
    {
        unsigned int iBits;

        RefHandle(unsigned int a_bits) : iBits(a_bits) {}
        RefHandle(const RefHandle& a_other) : iBits(a_other.iBits) {}
        RefHandle& operator=(const RefHandle& a_other)
        {
            iBits = a_other.iBits;
            return *this;
        }
    };

    // The table of sound handles that belong to a channel (layout only)
    struct HandleTable
    {
        unsigned int field000;               // 0x08
        unsigned int uiSize;                 // 0x0c
        unsigned int uiPadPow2;              // 0x10
        unsigned int uiGarbageLength;        // 0x14
        const unsigned int* pDeadBeef;       // 0x18 (points at BSTScatterTableKernel_deadbeef_215, "deadbeef")
        unsigned char unused020[0x8];
        void** ppEntries;                    // 0x28
    };

    // A scene channel of the radio system
    struct SceneChannel
    {
        RefHandle handle;                    // 0x00
        unsigned int unused004;
        HandleTable table;                   // 0x08
        RefHandle playerHandle;              // 0x30
        int iLastIndex;                      // 0x34
        unsigned int uiState;                // 0x38
        bool bActive;                        // 0x3c
        unsigned char unused03d[0x3];
    };

    // Fixed pool of radio objects
    template <class T, unsigned int N>
    class StaticObjectCache
    {
    public:
        ~StaticObjectCache()
        {
        }

        T m_entries[N];
        unsigned __int64 m_uiInUseMask;
    };
}

extern StaticObjectCache<SceneChannel, 32> SceneChannelCache_2;

// Q14: compiler-generated initialization written by hand
void init_SceneChannelCache()
{
    SceneChannel* pChannel = SceneChannelCache_2.m_entries;
    for (int iIndex = 0x1f; iIndex-- >= 0; )
    {
        pChannel->table.uiSize = 0;
        pChannel->table.uiPadPow2 = 0;
        pChannel->table.uiGarbageLength = 0;
        pChannel->table.pDeadBeef = &BSTScatterTableKernel_deadbeef_215;
        pChannel->table.ppEntries = nullptr;
        pChannel->playerHandle = RefHandle(BSUntypedPointerHandle_21_5_hNull.iBits);
        pChannel->iLastIndex = -1;
        pChannel->uiState = 0;
        pChannel->bActive = false;
        ++pChannel;
    }
    SceneChannelCache_2.m_uiInUseMask = 0;
    atexit(&atexit_SceneChannelCache);
}
}   // namespace ns_init_SceneChannelCache

// @f4 0x142a9bcf0
namespace ns_init_TheInitialLoadListener {
void atexit_TheInitialLoadListener();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object TheInitialLoadListener is statically initialised with the `anonymous namespace'::InitialLoadListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::InitialLoadListener object.
int RegisterExitDestructor_InitialLoadListener()
{
    return atexit_atonexit(atexit_TheInitialLoadListener);
}
}   // namespace ns_init_TheInitialLoadListener

// @f4 0x142a9bd00
namespace ns_init_TheLoadGameListener {
void atexit_TheLoadGameListener();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object TheLoadGameListener is statically initialised with the `anonymous namespace'::LoadGameListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::LoadGameListener object.
int RegisterExitDestructor_LoadGameListener()
{
    return atexit_atonexit(atexit_TheLoadGameListener);
}
}   // namespace ns_init_TheLoadGameListener

// @f4 0x142a9bd10
namespace ns_init_ThePlayerCellListener {
void atexit_ThePlayerCellListener();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ThePlayerCellListener is statically initialised with the `anonymous namespace'::PlayerCellListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::PlayerCellListener object.
int RegisterExitDestructor_PlayerCellListener()
{
    return atexit_atonexit(atexit_ThePlayerCellListener);
}
}   // namespace ns_init_ThePlayerCellListener

// @f4 0x142a9bd20
namespace ns_init_TheWorkshopListener {
void atexit_TheWorkshopListener();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object TheWorkshopListener is statically initialised with the `anonymous namespace'::WorkshopListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::WorkshopListener object.
int RegisterExitDestructor_WorkshopListener()
{
    return atexit_atonexit(atexit_TheWorkshopListener);
}
}   // namespace ns_init_TheWorkshopListener

// @f4 0x142a9bd30
namespace ns_init_TransmitterDataCache {
// src: PC_PDB_2019 0x142a9bd30
// `anonymous namespace'::`dynamic initializer for 'TransmitterDataCache'' (RadioManager.cpp)

extern const unsigned int BSTScatterTableKernel_deadbeef_216;   // deadbeef
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;   // the player's reference handle
extern "C" int atexit(void (*)(void));
extern void atexit_TransmitterDataCache();   // `dynamic atexit destructor for 'TransmitterDataCache''

namespace
{
    // A handle that is copy-constructed from another handle
    struct RefHandle
    {
        unsigned int iBits;

        RefHandle(unsigned int a_bits) : iBits(a_bits) {}
        RefHandle(const RefHandle& a_other) : iBits(a_other.iBits) {}
        RefHandle& operator=(const RefHandle& a_other)
        {
            iBits = a_other.iBits;
            return *this;
        }
    };

    // The table of sound handles that belong to an object (layout only)
    struct HandleTable
    {
        unsigned int field000;               // 0x08
        unsigned int uiSize;                 // 0x0c
        unsigned int uiPadPow2;              // 0x10
        unsigned int uiGarbageLength;        // 0x14
        const unsigned int* pDeadBeef;       // 0x18 (points at BSTScatterTableKernel_deadbeef_216, "deadbeef")
        unsigned char unused020[0x8];
        void** ppEntries;                    // 0x28
    };

    // A radio transmitter of the radio system
    struct TransmitterData
    {
        RefHandle handle;                    // 0x00
        unsigned int unused004;
        HandleTable table;                   // 0x08
        RefHandle transmitterHandle;         // 0x30
        RefHandle listenerHandle;            // 0x34
        unsigned int uiFlags;                // 0x38
        unsigned short usFlags;              // 0x3c
        bool bActive;                        // 0x3e
        unsigned char unused03f;
    };

    // Fixed pool of radio objects
    template <class T, unsigned int N>
    class StaticObjectCache
    {
    public:
        ~StaticObjectCache()
        {
        }

        T m_entries[N];
        unsigned char m_byInUse[N / 8];      // one bit per entry
        unsigned int m_uiOverflowCount;      // entries allocated beyond the pool
    };
}

extern StaticObjectCache<TransmitterData, 64> TransmitterDataCache_2;

// Q14: compiler-generated initialization written by hand
void init_TransmitterDataCache()
{
    TransmitterData* pData = TransmitterDataCache_2.m_entries;
    for (int iIndex = 0x3f; iIndex-- >= 0; )
    {
        pData->table.uiSize = 0;
        pData->table.uiPadPow2 = 0;
        pData->table.uiGarbageLength = 0;
        pData->table.pDeadBeef = &BSTScatterTableKernel_deadbeef_216;
        pData->table.ppEntries = nullptr;
        pData->transmitterHandle = RefHandle(BSUntypedPointerHandle_21_5_hNull.iBits);
        pData->listenerHandle = RefHandle(BSUntypedPointerHandle_21_5_hNull.iBits);
        pData->uiFlags = 0;
        pData->usFlags = 0;
        pData->bActive = false;
        ++pData;
    }
    memset(TransmitterDataCache_2.m_byInUse, 0, sizeof(TransmitterDataCache_2.m_byInUse));
    TransmitterDataCache_2.m_uiOverflowCount = 0;
    atexit(&atexit_TransmitterDataCache);
}
}   // namespace ns_init_TransmitterDataCache

// @f4 0x142a9bda0
namespace ns_init_TransmitterMap {
void atexit_TransmitterMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_TransmitterMap()
{
    atexit_atonexit(atexit_TransmitterMap);
}
}   // namespace ns_init_TransmitterMap

// @f4 0x142a9bdb0
namespace ns_init_bhkConvert_fBS2HkScaleSC_RadioManager {
extern float fHk2BSScaleSC_RadioManager;
extern float fBS2HkScaleSC_RadioManager;

float init_bhkConvert_fBS2HkScaleSC_RadioManager()
{
    fBS2HkScaleSC_RadioManager = 1.0f / fHk2BSScaleSC_RadioManager;
    return 1.0f / fHk2BSScaleSC_RadioManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_RadioManager

// @f4 0x142a9bdd0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_RadioManager {
extern float DEG_15_RadioManager;
extern float fMaxAngleToConsiderForwardC_RadioManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_RadioManager()
{
    fMaxAngleToConsiderForwardC_RadioManager = DEG_15_RadioManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_RadioManager

// @f4 0x142a9c020
namespace ns_init_Movement_Constants_fSmallAngleS_RadioManager {
extern float DEG_1_RadioManager;
extern float fSmallAngleS_RadioManager;

void init_Movement_Constants_fSmallAngleS_RadioManager()
{
    fSmallAngleS_RadioManager = DEG_1_RadioManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_RadioManager

// @f4 0x142a9c040
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_RadioManager {
extern float DEG_1_RadioManager;
extern float fSmallAngleSpeedS_RadioManager;

void init_Movement_Constants_fSmallAngleSpeedS_RadioManager()
{
    fSmallAngleSpeedS_RadioManager = DEG_1_RadioManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_RadioManager

// @f4 0x142a9c060
namespace ns_init_uMaxRadioPathSearchesPerFrame {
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
extern Setting uMaxRadioPathSearchesPerFrame_2;   // INISetting "uMaxRadioPathSearchesPerFrame:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uMaxRadioPathSearchesPerFrame();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxRadioPathSearchesPerFrame:General": registers it with the INISettingCollection.
// src: STRING "uMaxRadioPathSearchesPerFrame:General" (the key of the setting at uMaxRadioPathSearchesPerFrame_2)
void InitINISetting_uMaxRadioPathSearchesPerFrame_General()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uMaxRadioPathSearchesPerFrame_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_uMaxRadioPathSearchesPerFrame);
}
}   // namespace ns_init_uMaxRadioPathSearchesPerFrame

// @f4 0x142a9c0c0
namespace ns_init_bhkConvert_vBS2HkScaleSC_RadioManager {
extern float fBS2HkScaleSC_RadioManager;
extern float vBS2HkScaleSC_RadioManager;
extern float vBS2HkScaleSC_m128_f32_1_RadioManager;
extern float vBS2HkScaleSC_m128_f32_2_RadioManager;

void init_bhkConvert_vBS2HkScaleSC_RadioManager()
{
	vBS2HkScaleSC_RadioManager = fBS2HkScaleSC_RadioManager;
	vBS2HkScaleSC_m128_f32_1_RadioManager = fBS2HkScaleSC_RadioManager;
	vBS2HkScaleSC_m128_f32_2_RadioManager = fBS2HkScaleSC_RadioManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_RadioManager

// @f4 0x142a9c0f0
namespace ns_init_bhkConvert_vHk2BSScaleSC_RadioManager {
extern float fHk2BSScaleSC_RadioManager;
extern float vHk2BSScaleSC_RadioManager;
extern float vHk2BSScaleSC_m128_f32_1_RadioManager;
extern float vHk2BSScaleSC_m128_f32_2_RadioManager;

void init_bhkConvert_vHk2BSScaleSC_RadioManager()
{
	vHk2BSScaleSC_RadioManager = fHk2BSScaleSC_RadioManager;
	vHk2BSScaleSC_m128_f32_1_RadioManager = fHk2BSScaleSC_RadioManager;
	vHk2BSScaleSC_m128_f32_2_RadioManager = fHk2BSScaleSC_RadioManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_RadioManager

// @f4 0x142bd7a00
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RadioManager {
// dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'  // src: PDB 1.10.155

// One past the end of the 2^21-entry handle table cleared here.  // src: PDB 1.10.155
extern unsigned char BSTSingletonSDMBase_pinstanceS_3[];

// Handle table object with the reference count and the release slot.  // src: PDB 1.10.155
struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: F4SE
    volatile long m_uiRefCount;  // src: PDB 1.10.155
};

struct HandleEntry  // src: PDB 1.10.155
{
    BSHandleRefObject* pObject;  // src: PDB 1.10.155
    unsigned __int64 uiUnused;
};

// Drops the table's reference to every live handle, newest entry first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RadioManager()
{
    int index = 0x1FFFFF;
    HandleEntry* pEntry = reinterpret_cast<HandleEntry*>(BSTSingletonSDMBase_pinstanceS_3);
    do
    {
        --pEntry;
        BSHandleRefObject* pObject = pEntry->pObject;
        if (pObject != nullptr && (_InterlockedDecrement(&pObject->m_uiRefCount) & 0x3FF) == 0)
            pObject->DeleteThis();
    } while (--index >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RadioManager

// @f4 0x142bd7a60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager

// @f4 0x142bd7a70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_2

// @f4 0x142bd7a80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_3

// @f4 0x142bd7a90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_4

// @f4 0x142bd7aa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_5

// @f4 0x142bd7ab0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_RadioManager_6

// @f4 0x142bd7ac0
namespace ns_atexit_DiscoveredFreqs {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DiscoveredFreqs_at_8;
void BSTScatterTableBase_dtor_PipboyRadioData(void *object);

void atexit_DiscoveredFreqs() { BSTScatterTableBase_dtor_PipboyRadioData(&DiscoveredFreqs_at_8); }
}   // namespace ns_atexit_DiscoveredFreqs

// @f4 0x142bd7ad0
namespace ns_atexit_PipboyFrequencyDetectionEventSource {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyFrequencyDetectionEventSource_2;
void BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_dtor(void *object);

void atexit_PipboyFrequencyDetectionEventSource() { BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_dtor(&PipboyFrequencyDetectionEventSource_2); }
}   // namespace ns_atexit_PipboyFrequencyDetectionEventSource

// @f4 0x142bd7ae0
namespace ns_atexit_PipboyRadioTuningEventSource {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyRadioTuningEventSource;
void BSTEventSource_RadioManager_PipboyRadioTuningEvent_dtor(void *object);

void atexit_PipboyRadioTuningEventSource() { BSTEventSource_RadioManager_PipboyRadioTuningEvent_dtor(&PipboyRadioTuningEventSource); }
}   // namespace ns_atexit_PipboyRadioTuningEventSource

// @f4 0x142bd7af0
namespace ns_atexit_PipboyTransmitterDetectionEventSource {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyTransmitterDetectionEventSource_2;
void BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_dtor(void *object);

void atexit_PipboyTransmitterDetectionEventSource() { BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_dtor(&PipboyTransmitterDetectionEventSource_2); }
}   // namespace ns_atexit_PipboyTransmitterDetectionEventSource

// @f4 0x142bd7b00
namespace ns_atexit_PlayerFreqsMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerFreqsMap_at_8;
void BSTScatterTableBase_dtor_RadioManager_2(void *object);

void atexit_PlayerFreqsMap() { BSTScatterTableBase_dtor_RadioManager_2(&PlayerFreqsMap_at_8); }
}   // namespace ns_atexit_PlayerFreqsMap

// @f4 0x142bd7b10
namespace ns_atexit_RangeInfoCache {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RangeInfoCache_2;
void StaticObjectCache_RangeInfo_256_dtor(void *object);

void atexit_RangeInfoCache() { StaticObjectCache_RangeInfo_256_dtor(&RangeInfoCache_2); }
}   // namespace ns_atexit_RangeInfoCache

// @f4 0x142bd7b20
namespace ns_atexit_ReceiverDataCache {
extern unsigned char ReceiverDataCache_ObjectStatus_0[];

void ReceiverData_ClearRangeMap(__int64);  // ReceiverData::ClearRangeMap
void BSTScatterTableBase_dtor_RadioManager_3(__int64);  // ~BSTScatterTableBase

// One receiver record in the cache; the records are laid out back-to-back.
struct ReceiverData  // src: PDB 1.10.155
{
    __int64 field_0;
    __int64 rangeMap;  // RangeMap  // src: PDB 1.10.155
    char reserved[0x50];
};

void atexit_ReceiverDataCache()  // `dynamic atexit destructor for 'ReceiverDataCache'`  // src: PDB 1.10.155
{
    ReceiverData* status = (ReceiverData*)ReceiverDataCache_ObjectStatus_0;
    for (int i = 63; i >= 0; --i)
    {
        ReceiverData_ClearRangeMap((__int64)--status);
        BSTScatterTableBase_dtor_RadioManager_3((__int64)&status->rangeMap);
    }
}
}   // namespace ns_atexit_ReceiverDataCache

// @f4 0x142bd7b70
namespace ns_atexit_ReceiverMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ReceiverMap_at_8;
void BSTScatterTableBase_dtor_RadioManager_4(void *object);

void atexit_ReceiverMap() { BSTScatterTableBase_dtor_RadioManager_4(&ReceiverMap_at_8); }
}   // namespace ns_atexit_ReceiverMap

// @f4 0x142bd7b80
namespace ns_atexit_RepeaterDataCache {
struct Entry {
    char data[0x30];
};
extern Entry atexit_RepeaterDataCache_data[];
void BSTScatterTableBase_dtor_PipboyMapData(Entry* entry);

// Destroys the 16 entries of the table ending at 0x145a731c8, last first.
void atexit_RepeaterDataCache()
{
    int count = 15;
    Entry* entry = atexit_RepeaterDataCache_data;
    do {
        --entry;
        BSTScatterTableBase_dtor_PipboyMapData(entry);
    } while (--count >= 0);
}
}   // namespace ns_atexit_RepeaterDataCache

// @f4 0x142bd7bc0
namespace ns_atexit_RepeaterMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RepeaterMap_at_8;
void BSTScatterTableBase_dtor_RadioManager_5(void *object);

void atexit_RepeaterMap() { BSTScatterTableBase_dtor_RadioManager_5(&RepeaterMap_at_8); }
}   // namespace ns_atexit_RepeaterMap

// @f4 0x142bd7bd0
namespace ns_atexit_SceneChannelCache {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SceneChannelCache_2;
void StaticObjectCache_SceneChannel_32_dtor(void *object);

void atexit_SceneChannelCache() { StaticObjectCache_SceneChannel_32_dtor(&SceneChannelCache_2); }
}   // namespace ns_atexit_SceneChannelCache

// @f4 0x142bd7be0
namespace ns_atexit_TheInitialLoadListener {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_MainStatus_StageEvent_vftable;
extern void* TheInitialLoadListener;

void atexit_TheInitialLoadListener()
{
    TheInitialLoadListener = &BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_atexit_TheInitialLoadListener

// @f4 0x142bd7bf0
namespace ns_atexit_TheLoadGameListener {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_TESLoadGameEvent_vftable;
extern void* TheLoadGameListener;

void atexit_TheLoadGameListener()
{
    TheLoadGameListener = &BSTEventSink_TESLoadGameEvent_vftable;
}
}   // namespace ns_atexit_TheLoadGameListener

// @f4 0x142bd7c00
namespace ns_atexit_ThePlayerCellListener {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_BGSActorCellEvent_vftable;
extern void* ThePlayerCellListener;

void atexit_ThePlayerCellListener()
{
    ThePlayerCellListener = &BSTEventSink_BGSActorCellEvent_vftable;
}
}   // namespace ns_atexit_ThePlayerCellListener

// @f4 0x142bd7c10
namespace ns_atexit_TheWorkshopListener {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_Workshop_ItemDestroyedEvent_vftable;
extern void* TheWorkshopListener;

void atexit_TheWorkshopListener()
{
    TheWorkshopListener = &BSTEventSink_Workshop_ItemDestroyedEvent_vftable;
}
}   // namespace ns_atexit_TheWorkshopListener

// @f4 0x142bd7c20
namespace ns_atexit_TransmitterDataCache {
struct Element {
    char data[0x40];
};
extern Element TransmitterDataCache_2[64];
void TransmitterData_dtor(Element* element);  // destroys one element

// Destroys the 64 elements of the global array at 0x145a6be60 at exit, last first.
void atexit_TransmitterDataCache()
{
    Element* element = TransmitterDataCache_2 + 64;
    int count = 63;
    do {
        --element;
        TransmitterData_dtor(element);
    } while (--count >= 0);
}
}   // namespace ns_atexit_TransmitterDataCache

// @f4 0x142bd7c60
namespace ns_atexit_TransmitterMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TransmitterMap_at_8;
void BSTScatterTableBase_dtor_RadioManager_6(void *object);

void atexit_TransmitterMap() { BSTScatterTableBase_dtor_RadioManager_6(&TransmitterMap_at_8); }
}   // namespace ns_atexit_TransmitterMap

// @f4 0x142bd7c70
namespace ns_atexit_fRadioMinSignalLevel {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRadioMinSignalLevel:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRadioMinSignalLevel_2;

void SettingDestructor_fRadioMinSignalLevel_General()
{
    fRadioMinSignalLevel_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRadioMinSignalLevel_2);

    Setting_dtor(&fRadioMinSignalLevel_2);
}
}   // namespace ns_atexit_fRadioMinSignalLevel
