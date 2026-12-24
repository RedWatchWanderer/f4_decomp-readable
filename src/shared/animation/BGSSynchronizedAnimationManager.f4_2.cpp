// Functions of shared/animation/BGSSynchronizedAnimationManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include <new>
#include <xmmintrin.h>
#include "BaseFormComponent.h"

// @f4 0x140812280
namespace ns_BGSSynchronizedAnimationManager_SaveGame {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void SaveDataEndian(const void* apData, unsigned int auiLength, unsigned int auiSize, unsigned int auiVersion);
    void SaveData(const unsigned int* apValues, unsigned int auiLength, unsigned int auiVersion)
    {
        if (auiLength == 1) {
            unsigned int uiValue = *apValues;
            unsigned int uiEnd = iBufferPosition + 4;
            if (uiEnd > iBufferSize)
                ExpandBuffer(uiEnd);
            *reinterpret_cast<unsigned int*>(pBuffer + iBufferPosition) = uiValue;
            iBufferPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, 4, auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned int auiSize);

    unsigned char* pBuffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class BGSSynchronizedAnimationInstance {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

template <class T>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

class BGSSynchronizedAnimationManager {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    unsigned long long uiUnknown00; // meaning unknown
    unsigned long long uiUnknown08; // meaning unknown
    unsigned long long uiUnknown10; // meaning unknown
    BSTSmartPointer<BGSSynchronizedAnimationInstance>* pData; // CurrentSynchAnimA data
    unsigned int uiCapacity; // CurrentSynchAnimA capacity
    unsigned int uiUnknown24; // meaning unknown
    unsigned int uiSize; // CurrentSynchAnimA size
    unsigned int uiUnknown2C; // meaning unknown
    mutable BSReadWriteLock SynchAnimALock;

    typedef BSTArrayIterator<BSTSmartPointer<BGSSynchronizedAnimationInstance> > iterator;
    iterator begin() const { return iterator(uiSize == 0 ? 0 : pData); }
    iterator end() const { return iterator(uiSize == 0 ? 0 : pData + uiSize); }
};

// src: PC_PDB_2019 0x140812280
void BGSSynchronizedAnimationManager::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(SynchAnimALock);
    unsigned int uisceneSize = uiSize;
    apSaveGameBuffer->SaveData(&uisceneSize, 1, 0);

    iterator kCur = begin();
    iterator kEnd = end();
    for (; kCur != kEnd; ++kCur)
        (*kCur).pPtr->SaveGame(apSaveGameBuffer);
}
}   // namespace ns_BGSSynchronizedAnimationManager_SaveGame

// @f4 0x140812460
namespace ns_BGSSynchronizedAnimationManager_AddSyncAnimData {
template<class A, class B> struct BSTTuple;
template<unsigned Alignment> struct BSTObjectArenaScrapAlignAlloc {
    ScrapHeap* pScrapHeap;
};
template<class T, class Allocator, unsigned Count>
class BSTObjectArena : public Allocator {
public:
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
};

struct SubgraphIdentifier {
    unsigned __int64 ulIdentifier;
    bool operator==(const SubgraphIdentifier& rhs) const { return ulIdentifier == rhs.ulIdentifier; }
};
class BGSSynchronizedAnimationManager {
public:
    struct SceneEventData;
    typedef BSTObjectArena<BSTTuple<BSFixedString, SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32> SceneEvents;

    unsigned AddSyncAnimData(const SubgraphIdentifier& arGraphIdentifier, const SceneEvents& arEventToSceneDataM,
                             unsigned aSceneDataCRC);
private:
    void* eventSinksAndSingleton[3];
    unsigned char CurrentSynchAnimA[24];
    BSReadWriteLock SynchAnimALock;
    int AtomicSyncLock;
    BSSpinLock InternalsLock;
};
typedef BGSSynchronizedAnimationManager::SceneEvents SceneEvents;

class SyncData {
public:
    void* EventToSceneDataM[7];
    void* EventToSceneDataLookup[6];
    unsigned EventToSceneCRC;
    explicit SyncData(const SceneEvents& events);
    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};

struct EventWords {
    unsigned*& pdata;
    int& count;
};
namespace BSContainer { enum ForEachResult : int; }
// The arena visitor receives references to the word buffer and its cursor.
extern BSContainer::ForEachResult BSTObjectArena_ForEach_lambda_f37ef498(const SceneEvents* self, const EventWords& aFunctor);

namespace BSCRC32 {
void GenerateCRC(unsigned& aiCRC, const void* __restrict apData, unsigned aiByteCount, unsigned aInitialValue);
void GenerateCRC(unsigned& aiCRC, unsigned auiData, unsigned aInitialValue);
void GenerateCRC(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}
// Each table call passes the kernel and its entries directly. The two key types use different specializations.
extern bool BSTScatterTableBase_QContainsKeyImpl_BGSSynchronizedAnimationManager(void *self, struct SubgraphIdentifier const & aKey);
extern bool BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager(void* self, void* apTable, unsigned auiHashValue,
                         unsigned int const & aKey, SyncData* const& aValue, void* arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager(void *self);
extern bool BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_2(void* self, void* apTable, unsigned auiHashValue,
                         struct SubgraphIdentifier const & aKey, SyncData* const& aValue, void* arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_2(void *self);

template<class Key>
struct SyncTable {
    struct Entry {
        Key key;
        SyncData* value;
        Entry* next;
    };
    struct NoOpPreviousValueFunctor {};
    unsigned policy, capacity, freeCount, good;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    static unsigned hash(unsigned key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        return crc;
    }
    static unsigned hash(const SubgraphIdentifier& key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key.ulIdentifier, 0);
        return crc;
    }
    __forceinline Entry* Find(const Key& key) const {
        unsigned code = hash(key);
        Entry* found = 0;
        if (entries) {
            Entry* entry = &entries[(capacity - 1) & code];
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
        return found;
    }
    __forceinline void SetAt(const unsigned& key, SyncData* const& value) {
        NoOpPreviousValueFunctor handler;
        unsigned code = hash(key);
        while (!BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager(this, entries, code, key, value, &handler))
            BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager(this);
    }
    __forceinline void SetAt(const SubgraphIdentifier& key, SyncData* const& value) {
        NoOpPreviousValueFunctor handler;
        unsigned code = hash(key);
        while (!BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_2(this, entries, code, key, value, &handler))
            BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_2(this);
    }
};
extern SyncTable<SubgraphIdentifier> SyncAnimData_at_8;
extern SyncTable<unsigned> SyncDataA_at_8;

static inline SyncTable<SubgraphIdentifier>* GetSyncDataTable() { return &SyncAnimData_at_8; }

// src: PC_PDB_2019 0x140812460
unsigned BGSSynchronizedAnimationManager::AddSyncAnimData(const SubgraphIdentifier& arGraphIdentifier,
    const SceneEvents& arEventToSceneDataM, unsigned aSceneDataCRC)
{
    BSAutoLock<BSSpinLock> lock(InternalsLock);
    if (!aSceneDataCRC) {
        const int words = arEventToSceneDataM.Size << 1;
        MemoryManager::AutoScrapBuffer buffer(words * sizeof(unsigned), 8);
        unsigned* pdata = static_cast<unsigned*>(buffer.pPtr);
        int count = 0;
        EventWords visitor = { pdata, count };
        BSTObjectArena_ForEach_lambda_f37ef498(&arEventToSceneDataM, visitor);
        BSCRC32::GenerateCRC(aSceneDataCRC, pdata, words * 4, 0);
    }

    SyncData* existing = 0;
    SyncData* psyncData = existing;
    if (auto entry = SyncDataA_at_8.Find(aSceneDataCRC))
        psyncData = existing = entry->value;

    if (BSTScatterTableBase_QContainsKeyImpl_BGSSynchronizedAnimationManager(&SyncAnimData_at_8, arGraphIdentifier)) {
        // An existing graph triggers a second lookup whose result is discarded.
        SyncAnimData_at_8.Find(arGraphIdentifier);
    }

    if (!existing) {
        psyncData = new SyncData(arEventToSceneDataM);
        psyncData->EventToSceneCRC = aSceneDataCRC;
        SyncDataA_at_8.SetAt(aSceneDataCRC, psyncData);
    }

    SyncTable<SubgraphIdentifier>* table = GetSyncDataTable();
    if (table)
        table->SetAt(arGraphIdentifier, psyncData);
    return aSceneDataCRC;
}
}   // namespace ns_BGSSynchronizedAnimationManager_AddSyncAnimData

// @f4 0x140812a50
namespace ns_CharacterData_ctor_void {
extern uint32_t BSUntypedPointerHandle_21_5_hNull; // the invalid pointer handle value

extern const __m128 NiTransform_IDENTITY; // identity rotation, first row
extern const __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x; // identity rotation, second row
extern const __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x; // identity rotation, third row
extern const __m128 NiTransform_IDENTITY_m_Translate_x; // zero translation with unit scale

struct NiMatrix3
{
    __m128 entry[3];

    NiMatrix3()
    {
        _mm_store_ps(reinterpret_cast<float*>(&entry[0]), _mm_load_ps(reinterpret_cast<const float*>(&NiTransform_IDENTITY)));
        _mm_store_ps(reinterpret_cast<float*>(&entry[1]), _mm_load_ps(reinterpret_cast<const float*>(&NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x)));
        _mm_store_ps(reinterpret_cast<float*>(&entry[2]), _mm_load_ps(reinterpret_cast<const float*>(&NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x)));
    }
};

struct NiTransform
{
    NiMatrix3 m_Rotate; // 00
    union
    {
        struct
        {
            NiPoint3 m_Translate; // 30
            float m_fScale;       // 3c
        };
        __m128 m_TranslateScale;
    };

    NiTransform()
    {
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_TranslateScale), _mm_load_ps(reinterpret_cast<const float*>(&NiTransform_IDENTITY_m_Translate_x)));
    }
};

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};

struct BSUntypedPointerHandle
{
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}

    uint32_t uiHandle;
};

extern BSFixedString BSFixedString_QEmptyString_empty; // shared empty string
extern uint32_t BSFixedString_QEmptyString_local_static_guard;      // initialization guard of the shared empty string
void atexit_BSFixedString_QEmptyString_empty();               // releases the shared empty string at exit
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator); // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* apArray);              // BSTArrayBase::BSTArrayBase

inline const BSFixedString& EmptyString()
{
    const uint32_t initialized = 1;
    if (!(BSFixedString_QEmptyString_local_static_guard & initialized))
    {
        BSFixedString_QEmptyString_local_static_guard |= initialized;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

class BSTransformDeltaEvent;
template <class Event>
class BSTEventSource;

// A heap-allocated array: the allocator's block followed by the element count.
template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator; // 00
    BSTArrayBase base;               // 10
};

class CharacterData
{
public:
    CharacterData();

    NiTransform InitialMarkMS;                    // 000
    NiTransform CurrentOffsetMS;                  // 040
    NiTransform CurrentTransWS;                   // 080
    NiTransform UpdateDelta;                      // 0c0
    BSFixedString sEventName;                     // 100
    BSUntypedPointerHandle hRefr;                 // 108
    BSTArray<BSTEventSource<BSTransformDeltaEvent>*> DeltaTransformSourceA; // 110
    BSFixedString AnimationName;                  // 128
    float LastFrameZTranslation;                  // 130
    float LastFrameZDelta;                        // 134
    uint32_t uiStoredCollisionGroup;              // 138
    uint32_t CharacterStateType;                  // 13c
    bool bMarkComputed;                           // 140
    bool bLead;                                   // 141
    bool bAddedToScene;                           // 142
    bool bRemovedEarly;                           // 143
    bool bFlaggedForEarlyRemoval;                 // 144
    bool bForcedTo3rdPerson;                      // 145
};

// src: PC_PDB_2019 0x140812a50
CharacterData::CharacterData()
    : sEventName(EmptyString()),
      AnimationName(EmptyString()),
      LastFrameZTranslation(0.0f),
      LastFrameZDelta(0.0f),
      uiStoredCollisionGroup(0),
      CharacterStateType(0),
      bMarkComputed(false),
      bLead(false),
      bAddedToScene(false),
      bRemovedEarly(false),
      bFlaggedForEarlyRemoval(false),
      bForcedTo3rdPerson(false)
{
}
}   // namespace ns_CharacterData_ctor_void

// @f4 0x140813800
namespace ns_GetMatchingSyncEvent_SubgraphIdentifier_TESObjectREFR_BSFixedString_BSFixedString {
extern void BSFixedString_ctor_void(void *);

extern void BSFixedString_dtor(void *);

class BSFixedString {
public:
  const char *data;
  unsigned __int64 hashValue() const {
    return reinterpret_cast<unsigned __int64>(data);
  }
  bool equals(const BSFixedString &rhs) const { return data == rhs.data; }

public:
  BSFixedString() { BSFixedString_ctor_void(this); }

  ~BSFixedString() { BSFixedString_dtor(this); }
};

struct SubgraphIdentifier {
  unsigned __int64 identifier;
  unsigned __int64 hashValue() const { return identifier; }
  bool equals(const SubgraphIdentifier &rhs) const {
    return identifier == rhs.identifier;
  }
};

class __declspec(align(16)) NiMatrix3 {
public:
  __m128 rows[3];
  NiMatrix3(const NiMatrix3 &o) {
    rows[0] = o.rows[0];
    rows[1] = o.rows[1];
    rows[2] = o.rows[2];
  }
};
struct NiTransform;
extern const NiTransform NiTransform_IDENTITY;
struct NiTransform {
  NiMatrix3 rotation;
  NiPoint3 translate;
  float scale;
  NiTransform(const NiTransform &other)
      : rotation(other.rotation), scale(1.0f) {
    _mm_store_ps(&translate.x, _mm_load_ps(&other.translate.x));
  }
};

struct SceneEventData {
  NiTransform transform;
  unsigned uiLinkCRC;
  BSFixedString BehaviorGraphName;

  SceneEventData() : transform(NiTransform_IDENTITY), uiLinkCRC(0) {}
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, unsigned __int64, unsigned);
template <class K, class V> struct EventMap {
  struct Node {
    K key;
    V value;
    Node *next;
  };
  unsigned flags, capacity, freeCount, freeIndex;
  Node *sentinel;
  void *allocator;
  Node *entries;
  bool get(const K &key, V &out) const {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key.hashValue(), 0);
    Node *found = 0;
    if (entries) {
      Node *n = &entries[hash & (capacity - 1)];
      if (n && n->next) {
        do {
          if (n->key.equals(key)) {
            found = n;
            break;
          }
          n = n->next;
        } while (n && n != sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }
};
struct SyncData {
  char arena[0x40];
  EventMap<BSFixedString, SceneEventData *> events;
};
extern EventMap<SubgraphIdentifier, SyncData *> SyncAnimData_at_8;
inline EventMap<SubgraphIdentifier, SyncData *> *GetSyncDataTable() {
  return &SyncAnimData_at_8;
}
struct GraphInfo {
  BSFixedString graph, name;
  SubgraphIdentifier id;
  unsigned __int64 flags;
};
class BSScrapArrayAllocator {
public:
  void *heap;
  GraphInfo *data;
  unsigned capacity;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
struct GraphArray : BSScrapArrayAllocator, BSTArrayBase {
  GraphArray() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f(this);
    BSTArrayBase_InitialReserve(this, f, 5, sizeof(GraphInfo));
  }
  ~GraphArray() {
    if (data) {
      GraphInfo *p = data;
      unsigned n = size;
      if (n) {
        size_t remaining = n;
        do {
          p->~GraphInfo();
          ++p;
        } while (--remaining);
      }
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
class TESObjectREFR {
public:
  struct Methods {
    void *preceding[151];
    void (*graphs)(const TESObjectREFR *, unsigned, GraphArray &);
  };
  Methods *methods;
};
extern bool GetMatchingSyncEvent_BGSSynchronizedAnimationManager(const SubgraphIdentifier &, SceneEventData &,
                          BSFixedString &);
extern void *BGSSynchronizedAnimationManager_SceneEventData_operator_assign(SceneEventData *, const SceneEventData *);
// src: PC_PDB_2019 0x140813800
bool GetMatchingSyncEvent(const SubgraphIdentifier &arGraphIdentifier,
                          const TESObjectREFR *apTargetRef,
                          const BSFixedString &arEventName,
                          BSFixedString &arFoundEvent) {
  bool result = false;
  SceneEventData eventData;
  SyncData *sync;
  SceneEventData *event;
  EventMap<SubgraphIdentifier, SyncData *> *table = GetSyncDataTable();
  if (table && table->get(arGraphIdentifier, sync) &&
      sync->events.get(arEventName, event)) {
    BGSSynchronizedAnimationManager_SceneEventData_operator_assign(&eventData, event);
    bool matched = false;
    GraphArray graphs;
    apTargetRef->methods->graphs(apTargetRef, 0, graphs);
    for (unsigned i = 0; i < graphs.size && !matched; ++i)
      matched = GetMatchingSyncEvent_BGSSynchronizedAnimationManager(graphs.data[i].id, eventData, arFoundEvent);
    result = true;
  }
  return result;
}
}   // namespace ns_GetMatchingSyncEvent_SubgraphIdentifier_TESObjectREFR_BSFixedString_BSFixedString

// @f4 0x140813a70
namespace ns_GetMatchingSyncEvent_TESObjectREFR_BSFixedString_TESObjectREFR_BSFixedString {
// The engine's thread-local memory context.
extern __declspec(thread) uint32_t etMemContextS_2;

// Selects a memory context for the current thread and restores the previous one on scope exit.  src: reasoned name
struct AllocatorContext {
    AllocatorContext(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~AllocatorContext() { etMemContextS_2 = saved; }

    uint32_t saved;
};

// src: RTTI (class name)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (type of GetMatchingSyncEvent's first parameter)
struct SubgraphIdentifier {
    uint64_t identifier;
};

// src: PC_PDB_2019 0x140431bf0 (constructor arguments)
struct BGSBehaviorRootData {
    BSFixedString behaviorGraph;
    BSFixedString rootName;
    SubgraphIdentifier identifier;
    bool firstPerson;
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    void* heap;
    void* data;
    uint32_t capacity;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base);

// The engine's dynamic array.  src: RTTI (class key)
template <class T, class Allocator>
class BSTArray {
public:
    explicit BSTArray(uint32_t reserveCount)
    {
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, reserveCount, sizeof(T));
    }

    ~BSTArray()
    {
        T* items = (T*)allocator.data;
        if (items) {
            uint32_t count = base.size;
            if (count) {
                uint64_t remaining = count;
                do {
                    items->~T();
                    ++items;
                } while (--remaining);
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    T* GetData() { return (T*)allocator.data; }

    Allocator allocator;
    BSTArrayBase base;
};

// src: RTTI (class name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t reserveCount) : BSTArray<T, BSScrapArrayAllocator>(reserveCount) {}
};

// src: RTTI (class name)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    // src: PC_PDB_2019 0x140430800
    virtual bool GetBehaviorRootData(bool firstPersonOnly, BSScrapArray<BGSBehaviorRootData>& rootData) const;
};

// src: PC_PDB_2019 0x140813800
bool GetMatchingSyncEvent(const SubgraphIdentifier& subgraph, const TESObjectREFR* partner, const BSFixedString& eventName, BSFixedString& matchingEvent);

// src: PC_PDB_2019 0x140813a70
bool GetMatchingSyncEvent(const TESObjectREFR* ref, const BSFixedString& eventName, const TESObjectREFR* partner, BSFixedString& matchingEvent)
{
    AllocatorContext context(0x73);
    bool found = false;
    if (ref && partner) {
        BSScrapArray<BGSBehaviorRootData> rootData(5);
        ref->GetBehaviorRootData(false, rootData);
        for (uint32_t i = 0; i < rootData.base.size && !found; ++i) {
            found = GetMatchingSyncEvent(rootData.GetData()[i].identifier, partner, eventName, matchingEvent);
        }
    }
    return found;
}
}   // namespace ns_GetMatchingSyncEvent_TESObjectREFR_BSFixedString_TESObjectREFR_BSFixedString

// @f4 0x140813d80
namespace ns_IsFirstPersonGraph {
namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    const char* QString() const;

private:
    BSStringPool::Entry* pData;
};

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

private:
    void* pAllocator;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

public:
    class iterator
    {
    public:
        iterator(T* apCurrent, Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}

        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T& operator*() const { return *pCurrent; }

        iterator& operator++()
        {
            T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }

    private:
        T* pCurrent;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0), uiSize(0) {}
    ~BSTObjectArena();

    __forceinline iterator end() const
    {
        T* p = pEnd;
        if (pTail && p >= pTail->aItems + N && pTail->pNext)
            p = pTail->pNext->aItems;
        return iterator(p, 0);
    }

    __forceinline iterator begin() const
    {
        return pBegin == pEnd ? end() : iterator(pHead ? pBegin : 0, pHead);
    }

    __forceinline void Add(const T& arItem)
    {
        T* pItem = AddUninitialized();
        if (pItem)
            new (pItem) T(arItem);
    }

private:
    __forceinline T* AddUninitialized()
    {
        if (!pTail || pEnd == pTail->aItems + N) {
            Page* pPage = pFree;
            if (pPage)
                pFree = pPage->pNext;
            else
                pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));

            if (pPage) {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
                pTail = pPage;
                pEnd = pPage->aItems;
            } else {
                pEnd = 0;
                pTail = 0;
            }
            pBegin = pBegin ? pBegin : pEnd;
        }
        ++uiSize;
        return pEnd++;
    }

    Page* pHead;
    Page** ppTail;
    Page* pTail;
    Page* pFree;
    T* pEnd;
    T* pBegin;
    unsigned int uiSize;
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> BehaviorRootArena;

class AIProcess
{
public:
    bool GetSubGraphIdleManagerRoots(bool abFirstPerson, BehaviorRootArena& arRoots) const;
};

class BGSBehaviorGraphModel : public BaseFormComponent
{
public:
    virtual const char* GetModel() const;

private:
    char modelData[0x28];
};

class TESRace
{
public:
    char raceData[0x2E8];
    BGSBehaviorGraphModel behaviorGraph[2];
};

enum SEX { SEX_MALE, SEX_FEMALE };

class Actor
{
public:
    SEX GetAnimationSex() const;

    char referenceData[0x300];
    AIProcess* pCurrentProcess;
    char processData[0x110];
    TESRace* pRace;
};

struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

void SubgraphIdentifier_ctor_void(SubgraphIdentifier* apIdentifier);

namespace AnimationSystemUtils
{
    bool GetPotentialFirstPersonProject(const char* apProject, BSFixedString& arProject);
}

namespace BSSubBehaviorUtils
{
    bool CreateID(const char* apRoot, SubgraphIdentifier& arIdentifier);
}

// src: PC_PDB_2019 0x140813d80
bool IsFirstPersonGraph(const Actor& arActor, const SubgraphIdentifier& arGraphIdentifier)
{
    bool bFound = false;
    BehaviorRootArena behaviorRootA;
    if (arActor.pCurrentProcess)
        arActor.pCurrentProcess->GetSubGraphIdleManagerRoots(true, behaviorRootA);

    BSFixedString sfirstBehaviorProject;
    const TESRace* pRace = arActor.pRace;
    const char* pProject = pRace->behaviorGraph[arActor.GetAnimationSex()].GetModel();
    if (AnimationSystemUtils::GetPotentialFirstPersonProject(pProject, sfirstBehaviorProject))
        behaviorRootA.Add(sfirstBehaviorProject);

    SubgraphIdentifier graphIdentifier;
    SubgraphIdentifier_ctor_void(&graphIdentifier);
    for (BehaviorRootArena::iterator it = behaviorRootA.begin(), itEnd = behaviorRootA.end();
         it != itEnd && !bFound; ++it) {
        bFound = BSSubBehaviorUtils::CreateID((*it).QString(), graphIdentifier) &&
                 arGraphIdentifier.ulIdentifier == graphIdentifier.ulIdentifier;
    }
    return bFound;
}
}   // namespace ns_IsFirstPersonGraph

// @f4 0x140814b60
namespace ns_BSTArray_ConstructItems_u_int_u_int_CharacterData {
class BSFixedString;
extern void BSFixedString_ctor_BSFixedString(BSFixedString*, const BSFixedString&);
class BSFixedString {
    const char* data;
public:
    BSFixedString(const BSFixedString& rhs) { BSFixedString_ctor_BSFixedString(this, rhs); }
};

struct TransformSources;
extern void BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor_BGSSynchronizedAnimationManager(TransformSources*, const TransformSources&);
struct TransformSources : BSTArrayHeapAllocator, BSTArrayBase {
    TransformSources(const TransformSources& rhs) { BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor_BGSSynchronizedAnimationManager(this, rhs); }
};

struct __declspec(align(16)) NiPoint4 {
    float m_pt[4];
    NiPoint4() {}
    NiPoint4(const NiPoint4& v) { _mm_store_ps(m_pt, _mm_load_ps(v.m_pt)); }
    NiPoint4& operator=(const NiPoint4& v) {
        _mm_store_ps(m_pt, _mm_load_ps(v.m_pt));
        return *this;
    }
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
    NiMatrix3(const NiMatrix3& other) {
        m_pEntry[0] = other.m_pEntry[0];
        m_pEntry[1] = other.m_pEntry[1];
        m_pEntry[2] = other.m_pEntry[2];
    }
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    union {
        __m128 translationAndScale;
        struct { float x, y, z, m_fScale; };
    };
    NiTransform(const NiTransform& other) : m_Rotate(other.m_Rotate), m_fScale(1.0f) {
        _mm_store_ps(&x, _mm_load_ps(&other.x));
    }
};

struct CharacterData {
    NiTransform InitialMarkMS, CurrentOffsetMS, CurrentTransWS, UpdateDelta;
    BSFixedString sEventName;
    unsigned hRefr;
    TransformSources DeltaTransformSourceA;
    BSFixedString AnimationName;
    float LastFrameZTranslation, LastFrameZDelta;
    unsigned uiStoredCollisionGroup, CharacterStateType;
    bool bMarkComputed, bLead, bAddedToScene, bRemovedEarly, bFlaggedForEarlyRemoval, bForcedTo3rdPerson;
};

template<int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
};

template<int Alignment> class BSTAlignedHeapArrayAllocator<Alignment>::Allocator {
protected:
    void* data;
    unsigned capacity;
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned, unsigned, Arg);
};

template<> template<>
// src: PC_PDB_2019 0x140814b60
void BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<const CharacterData&>(
    unsigned aiStartIndex, unsigned aiCount, const CharacterData& aP0) {
    CharacterData* next = static_cast<CharacterData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CharacterData(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_CharacterData

// @f4 0x1408189d0
namespace ns_BSTObjectArena_Add_BGSSynchronizedAnimationManager {
// src: PC_PDB_2019 0x1408189d0
// BSTObjectArena<BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>>::Add: reserves
// a slot, copy-constructs the element into it and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};


struct SubgraphIdentifier
{
    unsigned __int64 uiID;
};

struct __declspec(align(16)) NiTransform
{
    // The rotation rows are copied first; the translate/scale block is default-initialised (scale 1) and then
    // assigned.
    NiTransform(const NiTransform& arSrc)
    {
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[0]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[0])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[1]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[1])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[2]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[2])));
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[3]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[3])));
    }

    union
    {
        __m128 m_Block[4];
        struct
        {
            float m_afPad[15];
            float m_fScale;
        };
    };
};

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        NiTransform kTransform;
        unsigned int uiValue;
        BSFixedString kName;
    };
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const BSTTuple& arRHS) : first(arRHS.first), second(arRHS.second) {}

    T1 first;
    T2 second;
};

template <unsigned int Align>
struct BSTObjectArenaScrapAlignAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(const T& arElem);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Add(const BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>& arElem)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>(arElem);
    return uiSize - 1;
}
}   // namespace ns_BSTObjectArena_Add_BGSSynchronizedAnimationManager

// @f4 0x140818a40
namespace ns_BSTObjectArena_Add_BGSSynchronizedAnimationManager_2 {
// src: PC_PDB_2019 0x140818a40
// BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>>::Add: reserves
// a slot, copy-constructs the element into it and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    BSFixedString(BSFixedString&& arString);

    const char* pData;
};


struct SubgraphIdentifier
{
    unsigned __int64 uiID;
};

struct __declspec(align(16)) NiTransform
{
    // The rotation rows are copied first; the translate/scale block is default-initialised (scale 1) and then
    // assigned.
    NiTransform(const NiTransform& arSrc)
    {
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[0]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[0])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[1]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[1])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[2]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[2])));
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[3]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[3])));
    }

    union
    {
        __m128 m_Block[4];
        struct
        {
            float m_afPad[15];
            float m_fScale;
        };
    };
};

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        NiTransform kTransform;
        unsigned int uiValue;
        BSFixedString kName;
    };
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(BSTTuple&& arRHS) : first(static_cast<T1&&>(arRHS.first)), second(static_cast<T2&&>(arRHS.second)) {}

    T1 first;
    T2 second;
};

template <unsigned int Align>
struct BSTObjectArenaHeapAlignAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(T&& amValue);

private:
    void* Reserve();

    uint8_t unk00[0x30];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaHeapAlignAlloc<16>, 32>::Add(BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>&& amValue)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>(static_cast<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>&&>(amValue));
    return uiSize - 1;
}
}   // namespace ns_BSTObjectArena_Add_BGSSynchronizedAnimationManager_2

// @f4 0x140818b40
namespace ns_BSTObjectArena_Add_BGSSynchronizedAnimationManager_4 {
// src: PC_PDB_2019 0x140818b40
// BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>>::Add: reserves
// a slot, copy-constructs the element into it and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    BSFixedString(BSFixedString&& arString);

    const char* pData;
};


struct SubgraphIdentifier
{
    unsigned __int64 uiID;
};

struct __declspec(align(16)) NiTransform
{
    // The rotation rows are copied first; the translate/scale block is default-initialised (scale 1) and then
    // assigned.
    NiTransform(const NiTransform& arSrc)
    {
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[0]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[0])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[1]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[1])));
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[2]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[2])));
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_Block[3]), _mm_load_ps(reinterpret_cast<const float*>(&arSrc.m_Block[3])));
    }

    union
    {
        __m128 m_Block[4];
        struct
        {
            float m_afPad[15];
            float m_fScale;
        };
    };
};

class BGSSynchronizedAnimationManager
{
public:
    struct SceneEventData
    {
        NiTransform kTransform;
        unsigned int uiValue;
        BSFixedString kName;
    };
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(BSTTuple&& arRHS) : first(static_cast<T1&&>(arRHS.first)), second(static_cast<T2&&>(arRHS.second)) {}

    T1 first;
    T2 second;
};

template <unsigned int Align>
struct BSTObjectArenaScrapAlignAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(T&& amValue);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Add(BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>&& amValue)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>(static_cast<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>&&>(amValue));
    return uiSize - 1;
}
}   // namespace ns_BSTObjectArena_Add_BGSSynchronizedAnimationManager_4
