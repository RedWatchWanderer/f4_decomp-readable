// Functions of game/interface/PipboyStatsData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSTEventSink.h"
#include <type_traits>

// @f4 0x140c410b0
namespace ns_PipboyStatsData_ProcessEvent_PipboyStatsData_5 {
struct _RTL_CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

namespace BGSInventoryItemEvent {
    struct Event {
        uint32_t hOwner;
        uint32_t hItem;
    };
}

template <typename T>
class BSTEventSource;

template <typename T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apEventSource) = 0;
};

namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace PlayerActiveEffectChanged { struct Event; }
struct ConditionBoyEvent;
namespace ActorItemEquipped { struct Event; }

class TESBoundObject {
public:
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandle) const;
};

class TESObjectREFR {
public:
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
};

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void MarkChanged();
};

template <typename T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    uint64_t unk08;
    uint64_t unk10;
    T value;
};

class PipboyObject {
public:
    template <typename T>
    T* GetMember(const uint64_t& arKey);
};

class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();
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
    CRITICAL_SECTION dataLock;
    uint64_t unk88;
    uint64_t unk90;
};

class PipboyStatsData
    : public PipboyDataGroup
    , public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public BSTEventSink<PlayerActiveEffectChanged::Event>
    , public BSTEventSink<ConditionBoyEvent>
    , public BSTEventSink<ActorItemEquipped::Event>
    , public BSTEventSink<BGSInventoryItemEvent::Event>
{
public:
    PipboyObject* pPlayerStatsObject;

protected:
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryItemEvent::Event& arEvent, BSTEventSource<BGSInventoryItemEvent::Event>* apEventSource);
};

extern uint32_t hPlayer_2;
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_49;
extern TESObjectREFR* pPlayer_2;
extern TESBoundObject* StimpakObject_pForm;
extern TESBoundObject* RadAwayObject_pForm;
extern uint64_t PipboyStatsData_StimpakCountKeySC;
extern uint64_t PipboyStatsData_RadawayCountKeySC;

PipboyPrimitiveValue<unsigned int>* PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(PipboyObject* apObject, const uint64_t& arKey);

// src: PC_PDB_2019 0x140c410b0
BSEventNotifyControl PipboyStatsData::ProcessEvent(const BGSInventoryItemEvent::Event& arEvent, BSTEventSource<BGSInventoryItemEvent::Event>*)
{
    if (arEvent.hOwner == hPlayer_2) {
        const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_49->RequestInventoryItem(arEvent.hItem);
        if (item) {
            uint32_t formID = item->object->formID;
            if (formID == StimpakObject_pForm->formID) {
                unsigned int count = pPlayer_2->GetInventoryObjectCount(StimpakObject_pForm);
                CRITICAL_SECTION* lock = &dataLock;
                EnterCriticalSection(lock);
                PipboyPrimitiveValue<unsigned int>* member = PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(pPlayerStatsObject, PipboyStatsData_StimpakCountKeySC);
                if (member->value != count) {
                    member->value = count;
                    member->MarkChanged();
                }
                if (lock) {
                    LeaveCriticalSection(lock);
                }
            } else if (formID == RadAwayObject_pForm->formID) {
                unsigned int count = pPlayer_2->GetInventoryObjectCount(RadAwayObject_pForm);
                CRITICAL_SECTION* lock = &dataLock;
                EnterCriticalSection(lock);
                PipboyPrimitiveValue<unsigned int>* member = PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(pPlayerStatsObject, PipboyStatsData_RadawayCountKeySC);
                if (member->value != count) {
                    member->value = count;
                    member->MarkChanged();
                }
                if (lock) {
                    LeaveCriticalSection(lock);
                }
            }
        }
    }

    return kContinue;
}
}   // namespace ns_PipboyStatsData_ProcessEvent_PipboyStatsData_5

// @f4 0x140c411b0
namespace ns_PipboyStatsData_PopulateActiveEffectsFunctor_operator_call {
uint32_t nsPipboyStatsData_GetEffectIconID(char*);
char* ActiveEffect_QEffectSetting(char*);
void PipboyStatsData_AddEffect(char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyStatsData_PopulateActiveEffectsFunctor_operator_call(char* arg0, char* arg1)
{
    uint32_t result1 = nsPipboyStatsData_GetEffectIconID(arg1);
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        char* result3 = ActiveEffect_QEffectSetting(value2);
        uint32_t value4 = *reinterpret_cast<uint32_t*>((result3 + 0x70));
        uint32_t value5 = value4 >> 0xf;
        if ((value5 & 1) == 0) {
            if (result1 != 0x3B) {
                char* value6 = *reinterpret_cast<char**>(arg0);
                PipboyStatsData_AddEffect(value6, arg1, value5);
            }
        }
    }
    return 1;
}
}   // namespace ns_PipboyStatsData_PopulateActiveEffectsFunctor_operator_call

// @f4 0x140c41390
namespace ns_PipboyStatsData_GetKeyByActorValue {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" uint8_t PipboyStatsData_LArmConditionKeySC;
extern "C" uint8_t PipboyStatsData_RArmConditionKeySC;
extern "C" uint8_t PipboyStatsData_LLegConditionKeySC;
extern "C" uint8_t PipboyStatsData_RLegConditionKeySC;
extern "C" uint8_t PipboyStatsData_HeadConditionKeySC;
extern "C" uint8_t PipboyStatsData_TorsoConditionKeySC;
extern "C" uint8_t PipboyStatsData_DefaultConditionKeySC;

extern "C" void* PipboyStatsData_GetKeyByActorValue(void* self, void* key)
{
    void* rax = BSTSingletonImplicit_ActorValue_QInstance();
    if (key == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x118)) {
        return &PipboyStatsData_LArmConditionKeySC;
    }
    rax = BSTSingletonImplicit_ActorValue_QInstance();
    if (key == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x1f8)) {
        return &PipboyStatsData_RArmConditionKeySC;
    }
    rax = BSTSingletonImplicit_ActorValue_QInstance();
    if (key == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x128)) {
        return &PipboyStatsData_LLegConditionKeySC;
    }
    rax = BSTSingletonImplicit_ActorValue_QInstance();
    if (key == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x208)) {
        return &PipboyStatsData_RLegConditionKeySC;
    }
    rax = BSTSingletonImplicit_ActorValue_QInstance();
    if (key == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x178)) {
        return &PipboyStatsData_HeadConditionKeySC;
    }
    rax = BSTSingletonImplicit_ActorValue_QInstance();
    if (key == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xc8)) {
        return &PipboyStatsData_TorsoConditionKeySC;
    }
    return &PipboyStatsData_DefaultConditionKeySC;
}
}   // namespace ns_PipboyStatsData_GetKeyByActorValue

// @f4 0x140c41450
namespace ns_PipboyStatsData_PopulateActiveEffects {
struct PipboyOwner;

struct PipboyChild {
    uint8_t unk00[0x18];
    uint8_t holdCount;      // 0x18
};

struct Holder {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual PipboyChild* unk38();   // 0x38
};

struct Player_140c41450 {
    uint8_t unk00[0x110];
    Holder holder;    // 0x110
};

struct PipboyOwner {
    uint8_t unk00[0xc8];
    void* unkC8;                // 0xc8
    void* unkD0;                // 0xd0
};

struct Player_140c451e0;

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern Player_140c451e0* pPlayer_2;
extern uint8_t PipboyStatsData_ActiveEffectsKeySC;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void* PipboyArray_ctor(void* storage, void* owner);
void PipboyObject_AddMember(void* owner, void* key, void* object);
void BSTArray_ForEach_PipboyStatsData_PopulateActiveEffectsFunctor(PipboyChild* child, PipboyOwner** owner);

void PipboyStatsData_PopulateActiveEffects(PipboyOwner* self)
{
    void* owner = self->unkC8;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x80, 0, false);
    void* object;
    if (storage)
        object = PipboyArray_ctor(storage, owner);
    else
        object = 0;
    PipboyObject_AddMember(owner, &PipboyStatsData_ActiveEffectsKeySC, object);
    self->unkD0 = object;
    PipboyOwner* target = self;
    PipboyChild* child = ((Player_140c41450*)pPlayer_2)->holder.unk38();
    if (child) {
        ++child->holdCount;
        BSTArray_ForEach_PipboyStatsData_PopulateActiveEffectsFunctor(child, &target);
        --child->holdCount;
    }
}
}   // namespace ns_PipboyStatsData_PopulateActiveEffects

// @f4 0x140c41d00
namespace ns_PipboyStatsData_RemoveEffect {
struct PipboyValue;
struct PipboyArray {
  char valueState[0x18];
  PipboyValue **items;
  unsigned GetSize() const;
  void RemoveElement(unsigned index);
};
struct ActiveEffect {
  char form[0x48];
  void *source;
};
struct KeyName {
  const char *text;
};
extern KeyName PipboyStatsData_ActiveEffectsArrayKeySC;
struct PipboyValue {
  PipboyArray *PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(const KeyName &);
};
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned *, const void *, unsigned);
struct Visitor {
  PipboyValue **value;
};
template <class Key> struct ValueMap {
  struct Entry {
    Key key;
    PipboyValue *value;
    Entry *next;
  };
  unsigned allocation, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned long long storage;
  unsigned hash(const Key &key) const {
    unsigned result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&result, key, 0);
    return result;
  }
  bool locate(const Key &key, Entry *&out) const {
    Entry *found = 0;
    unsigned h = hash(key);
    if (entries) {
      Entry *entry = entries + (h & (capacity - 1));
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
    out = found;
    return found != 0;
  }
  bool find(const Key &key, PipboyValue *&result) const {
    Entry *found = 0;
    locate(key, found);
    bool present = found != 0;
    if (present)
      result = found->value;
    return present;
  }
  void BSTScatterTableKernel_ConditionalRemoveAt_PipboyStatsData_2(Entry *, unsigned, const Key &, Visitor &);
};
struct PipboyEffectList {
  char menuState[0xd0];
  PipboyArray *groups;
  char groupState[8];
  ValueMap<void *> groupMap;
  ValueMap<ActiveEffect *> effectMap;
};
// src: STRING Effects, removal from a grouped Pip-Boy effect list.
void PipboyStatsData_RemoveEffect(PipboyEffectList *list, ActiveEffect *const &effect) {
  PipboyValue *value = 0;
  list->effectMap.find(effect, value);
  if (value) {
    void *key = effect->source;
    PipboyValue *group = 0;
    list->groupMap.find(key, group);
    if (group) {
      PipboyArray *children = group->PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(PipboyStatsData_ActiveEffectsArrayKeySC);
      for (unsigned i = 0; i < children->GetSize(); ++i)
        if (children->items[i] == value) {
          children->RemoveElement(i);
          break;
        }
      if (!children->GetSize()) {
        for (unsigned i = 0; i < list->groups->GetSize(); ++i)
          if (list->groups->items[i] == group) {
            list->groups->RemoveElement(i);
            break;
          }
        do {
          void *key = effect->source;
          unsigned h = list->groupMap.hash(key);
          if (!list->groupMap.entries)
            break;
          ValueMap<void *>::Entry *e =
              list->groupMap.entries + (h & (list->groupMap.capacity - 1));
          if (!e->next)
            break;
          ValueMap<void *>::Entry *prev = 0;
          do {
            if (e->key == key) {
              ValueMap<void *>::Entry *next = e->next;
              if (next == list->groupMap.sentinel) {
                if (prev)
                  prev->next = list->groupMap.sentinel;
                e->next = 0;
              } else {
                e->next = 0;
                memcpy_s(e, sizeof(*e), next, sizeof(*e));
                next->next = 0;
              }
              ++list->groupMap.freeCount;
              break;
            }
            prev = e;
            e = e->next;
          } while (e != list->groupMap.sentinel);
        } while (false);
      }
    }
    unsigned hash = list->effectMap.hash(effect);
    Visitor visit = {&value};
    list->effectMap.BSTScatterTableKernel_ConditionalRemoveAt_PipboyStatsData_2(list->effectMap.entries, hash, effect, visit);
  }
}
}   // namespace ns_PipboyStatsData_RemoveEffect

// @f4 0x140c41ff0
namespace ns_PipboyStatsData_UpdateEffect {
// PipboyStatsData::UpdateEffect (0x140c41ff0): refreshes an active effect's Pip-Boy entries: the icon of its spell's
// group and whether the effect is shown.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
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
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    char cTableData[0x30];
};

class MagicItem;
class EffectItem;

class EffectSetting
{
public:
    bool GetFlag9() const { return ((uiFlags >> 9) & 1) != 0; }

    char cPad00[0x70];
    unsigned int uiFlags;   // 70
};

class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
    bool GetActive() const { return ((uiFlags >> 15) & 1) == 0; }

    char cPad00[0x48];
    MagicItem* pSpell;          // 48
    EffectItem* pEffect;        // 50
    char cPad58[0x84 - 0x58];
    unsigned int uiFlags;       // 84
    char cPad88[0x90 - 0x88];
    int eCastingType;           // 90
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

class PipboyInventoryData
{
public:
    enum ITEM_ICON_ID
    {
        ITEM_ICON_ID_NONE = 0
    };
};

namespace nsPipboyStatsData
{
    PipboyInventoryData::ITEM_ICON_ID GetEffectIconID(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect);

    inline bool ShouldDisplayEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect, float afDuration)
    {
        return arspEffect->GetActive() && (arspEffect->eCastingType != 3 || afDuration > 0.0f || arspEffect->QEffectSetting()->GetFlag9());
    }
}

namespace nsStatsMenuUtils
{
    void GetEffectDisplayInfo(MagicItem* apSpell, EffectItem* apEffect, float& arfMagnitude, float& arfDuration);
}

template <class T>
class PipboyPrimitiveValue
{
public:
    virtual ~PipboyPrimitiveValue();
    virtual void ClearDirtyToGame();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void SetDirtyToGame();      // 28

    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (Value != aValue)
        {
            Value = aValue;
            SetDirtyToGame();
        }
        return *this;
    }

    unsigned int uiID;
    bool bDirtyToGame;
    void* pParent;
    T Value;    // 18
};

class PipboyObject
{
public:
    template <class T>
    T* GetMember(const BSFixedString& arName);
};

class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();
};

extern BSFixedString PipboyStatsData_ActiveEffectTypeKeySC;     // the icon
extern BSFixedString PipboyStatsData_ActiveEffectEntryActiveKeySC;     // shown

class PipboyStatsData : public PipboyDataGroup
{
private:
    void UpdateEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect);

public:
    char cPad008[0xd8 - 0x08];
    BSTHashMap<const MagicItem*, PipboyObject*, BSTDefaultScatterTable> SpellObjects;     // d8
    BSTHashMap<ActiveEffect*, PipboyObject*, BSTDefaultScatterTable> EffectObjects;    // 108
};

// src: PC_PDB_2019 0x140c41ff0
void PipboyStatsData::UpdateEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect)
{
    PipboyObject* pSpellObject;
    if (SpellObjects.GetValue(static_cast<const MagicItem*>(arspEffect->pSpell), pSpellObject))
        *pSpellObject->GetMember<PipboyPrimitiveValue<unsigned int> >(PipboyStatsData_ActiveEffectTypeKeySC) = nsPipboyStatsData::GetEffectIconID(arspEffect);
    PipboyObject* pEffectObject;
    if (EffectObjects.GetValue(arspEffect.pObject, pEffectObject))
    {
        float fMagnitude = 0.0f;
        float fDuration = 0.0f;
        nsStatsMenuUtils::GetEffectDisplayInfo(arspEffect->pSpell, arspEffect->pEffect, fMagnitude, fDuration);
        *pEffectObject->GetMember<PipboyPrimitiveValue<bool> >(PipboyStatsData_ActiveEffectEntryActiveKeySC) = nsPipboyStatsData::ShouldDisplayEffect(arspEffect, fDuration);
    }
}
}   // namespace ns_PipboyStatsData_UpdateEffect

// @f4 0x140c421c0
namespace ns_nsPipboyStatsData_GetEffectIconID {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x48];
    Object3* m48; // +0x48
    uint8_t pad50[0x20];
    void* m70; // +0x70
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual int vf103();
};

int PipboyInventoryData_GetItemIconID(void*, int);

int nsPipboyStatsData_GetEffectIconID(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        void* value2 = apArg1->m0->m48;
        if (apArg1->m0->m48 != 0)
        {
            void* value = apArg1->m0->m48;
            if (apArg1->m0->m48->vf103() == 0xa)
            {
                auto t1 = apArg1->m0->m70;
                return PipboyInventoryData_GetItemIconID(t1, 0);
            }
            value2 = value;
        }
        return PipboyInventoryData_GetItemIconID(value2, 0);
    }
    return 1;
}
}   // namespace ns_nsPipboyStatsData_GetEffectIconID

// @f4 0x140c42240
namespace ns_nsPipboyStatsData_ShouldStoreEffectData_PipboyStatsData {
struct Object;
struct Result0;

struct Object
{
	unsigned __int64 u0;
};

struct Result0
{
	char pad00[0x70];
	unsigned int u70;
};

Result0* ActiveEffect_QEffectSetting(unsigned __int64);

unsigned char nsPipboyStatsData_ShouldStoreEffectData_PipboyStatsData(Object* apThis, unsigned int auiArg1)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	Result0* r0 = ActiveEffect_QEffectSetting(v0);
	Result0* v1 = r0;
	if (!((unsigned char)(r0->u70 >> 0xf) & 1))
	{
	if ((unsigned int)auiArg1 != 0x3b)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_nsPipboyStatsData_ShouldStoreEffectData_PipboyStatsData

// @f4 0x140c42280
namespace ns_nsPipboyStatsData_ShouldStoreEffectData_PipboyStatsData_2 {
struct Object;
struct Result1;

struct Object
{
	unsigned __int64 u0;
};

struct Result1
{
	char pad00[0x70];
	unsigned int u70;
};

unsigned int nsPipboyStatsData_GetEffectIconID();
Result1* ActiveEffect_QEffectSetting(unsigned __int64);

unsigned char nsPipboyStatsData_ShouldStoreEffectData_PipboyStatsData_2(Object* apThis)
{
	unsigned int r0 = nsPipboyStatsData_GetEffectIconID();
	unsigned __int64 v0 = apThis->u0;
	unsigned int v1 = (unsigned int)r0;
	if (v0)
	{
	Result1* r1 = ActiveEffect_QEffectSetting(v0);
	Result1* v2 = r1;
	if (!((unsigned char)(r1->u70 >> 0xf) & 1))
	{
	if (v1 != 0x3b)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_nsPipboyStatsData_ShouldStoreEffectData_PipboyStatsData_2

// @f4 0x140c422e0
namespace ns_nsPipboyStatsData_ShouldDisplayEffect {
extern "C" void* ActiveEffect_QEffectSetting(void* self);

struct Obj
{
    char pad000[0x70];
    unsigned int m_u70;
    char pad074[0x10];
    unsigned int m_u84;
    char pad088[0x08];
    int m_i90;
};

struct Self
{
    Obj* m_p0;
};

bool nsPipboyStatsData_ShouldDisplayEffect(Self* self, float a2)
{
    Obj* p = self->m_p0;
    bool b = (p->m_u84 & 0x8000) == 0;
    if (b)
    {
        if (p->m_i90 != 3 || a2 > 0.0f)
            return true;
        Obj* r = (Obj*)ActiveEffect_QEffectSetting(p);
        bool ok = (r->m_u70 >> 9) & 1;
        if (ok)
            return true;
    }
    return false;
}
}   // namespace ns_nsPipboyStatsData_ShouldDisplayEffect

// @f4 0x140c42340
namespace ns_lambda_b5d03d07_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b5d03d07_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_b5d03d07_operator_call

// @f4 0x140c423c0
namespace ns_lambda_688a8905_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_688a8905_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_688a8905_operator_call

// @f4 0x140c42440
namespace ns_lambda_86d537a9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_86d537a9_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_86d537a9_operator_call

// @f4 0x140c424d0
namespace ns_lambda_a70f3fef_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_a70f3fef_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_a70f3fef_operator_call

// @f4 0x140c424f0
namespace ns_lambda_a70f3fef_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_a70f3fef_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, sink);
    return true;
}
}   // namespace ns_lambda_a70f3fef_helper_func_cdecl

// @f4 0x140c42540
namespace ns_lambda_950755d7_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_950755d7_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_950755d7_operator_call

// @f4 0x140c42590
namespace ns_lambda_950755d7_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_950755d7_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_950755d7_helper_func_cdecl

// @f4 0x140c425f0
namespace ns_lambda_bc9b805d_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bc9b805d_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_bc9b805d_operator_call

// @f4 0x140c42640
namespace ns_lambda_bc9b805d_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bc9b805d_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_bc9b805d_helper_func_cdecl

// @f4 0x140c426a0
namespace ns_BSCRC32_CRC_MagicItem_MagicItem_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_MagicItem_MagicItem_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_MagicItem_MagicItem_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_MagicItem_MagicItem_u_int

// @f4 0x140c426c0
namespace ns_BSCRC32_CRC_MagicItem_MagicItem_u_int_BSIntToType_8 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_MagicItem_MagicItem_u_int_BSIntToType_8(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&handle, *key, flags);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_MagicItem_MagicItem_u_int_BSIntToType_8

// @f4 0x140c426e0
namespace ns_BSCRC32_CRC_PipboyStatsData {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_PipboyStatsData: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_PipboyStatsData(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_PipboyStatsData

// @f4 0x140c42700
namespace ns_BSCRC32_CRC_PipboyStatsData_2 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_PipboyStatsData_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&handle, *key, flags);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_PipboyStatsData_2

// @f4 0x140c42720
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PipboyStatsData {
struct ScatterTableEntry
{
    uint64_t key;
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
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PipboyStatsData

// @f4 0x140c42800
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PipboyStatsData_2 {
struct RefObj {
    virtual ~RefObj();
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;

    __forceinline ~SmartPtr() {
        RefObj* p = ptr;
        if (p && (_InterlockedExchangeAdd(&p->refCount, -1) - 1) == 0) {
            delete p;
        }
    }
};

struct ScatterEntry {
    SmartPtr key;
    uint64_t value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ExtractFunctor {
    uint64_t* outValue;
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const SmartPtr* key, ExtractFunctor* pred);
};

// src: PC_PDB_2019 0x140c42800
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const SmartPtr* key, ExtractFunctor* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key.ptr == key->ptr) {
                    *pred->outValue = cur->value;
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PipboyStatsData_2

// @f4 0x140c42930
namespace ns_BSTArray_ForEach_PipboyStatsData_PopulateActiveEffectsFunctor {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : current(item) {}
    T& operator*() const { return *current; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
private:
    T* current;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
    template <class F> BSContainer::ForEachResult ForEach(F& functor);
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != nullptr; }

    T* pObject;
};

// src: PC_PDB_2019 (class names)
class TESForm {
public:
    virtual void VirtualFunction00();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction0A();
    virtual void VirtualFunction0B();
    virtual void VirtualFunction0C();
    virtual void VirtualFunction0D();
    virtual void VirtualFunction0E();
    virtual void VirtualFunction0F();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction1A();
    virtual void VirtualFunction1B();
    virtual void VirtualFunction1C();
    virtual void VirtualFunction1D();
    virtual void VirtualFunction1E();
    virtual void VirtualFunction1F();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction2A();
    virtual void VirtualFunction2B();
    virtual void VirtualFunction2C();
    virtual void VirtualFunction2D();
    virtual void VirtualFunction2E();
    virtual void VirtualFunction2F();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction3A();
    virtual void VirtualFunction3B();
    virtual void VirtualFunction3C();
    virtual void VirtualFunction3D();
    virtual void VirtualFunction3E();
    virtual void VirtualFunction3F();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction4A();
    virtual void VirtualFunction4B();
    virtual void VirtualFunction4C();
    virtual void VirtualFunction4D();
    virtual void VirtualFunction4E();
    virtual void VirtualFunction4F();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual void VirtualFunction57();
    virtual void VirtualFunction58();
    virtual void VirtualFunction59();
    virtual void VirtualFunction5A();
    virtual void VirtualFunction5B();
    virtual void VirtualFunction5C();
    virtual void VirtualFunction5D();
    virtual void VirtualFunction5E();
    virtual void VirtualFunction5F();
    virtual void VirtualFunction60();
    virtual void VirtualFunction61();
    virtual void VirtualFunction62();
    virtual void VirtualFunction63();
    virtual void VirtualFunction64();
    virtual void VirtualFunction65();
    virtual void VirtualFunction66();
};

// The spell type an active effect reports.  Reasoned name; 10 marks an addiction.
enum SPELL_TYPE {
    SPELL_TYPE_ADDICTION = 10
};

// src: PC_PDB_2019 (class name); the spell type is read through the vtable.
class MagicItem : public TESForm {
public:
    virtual SPELL_TYPE GetSpellType() const;
};

// src: PC_PDB_2019 (class name)
class EffectSetting {
public:
    enum {
        HIDE_IN_UI_BIT = 15
    };

    bool IsHiddenInUI() const { return ((uiFlags >> HIDE_IN_UI_BIT) & 1) != 0; }

    char Unknown00[0x70];
    unsigned int uiFlags;   // +0x70
};

// src: PC_PDB_2019 (class name and QEffectSetting)
class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;

    char Unknown00[0x48];
    MagicItem* pSpell;     // +0x48
    char Unknown50[0x20];
    TESForm* pSource;      // +0x70  the item an addiction came from.  Reasoned name.
};

// src: PC_PDB_2019 (class names)
class BGSInventoryItem {
public:
    class Stack;
};

// src: PC_PDB_2019 (class name and GetItemIconID)
class PipboyInventoryData {
public:
    enum ITEM_ICON_ID {
        ITEM_ICON_NONE = 0x3b
    };

    static ITEM_ICON_ID GetItemIconID(TESForm* apForm, const BGSInventoryItem::Stack* apStack);
};

// src: PC_PDB_2019 (class name, AddEffect and the functor layout)
class PipboyStatsData {
private:
    void AddEffect(const BSTSmartPointer<ActiveEffect>& arEffect);

public:
    class PopulateActiveEffectsFunctor {
    public:
        BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& arEffect)
        {
            if (arEffect) {
                MagicItem* pSpell = arEffect->pSpell;
                PipboyInventoryData::ITEM_ICON_ID eIcon;
                if (pSpell && pSpell->GetSpellType() == SPELL_TYPE_ADDICTION) {
                    TESForm* pSource = arEffect->pSource;
                    eIcon = PipboyInventoryData::GetItemIconID(pSource, nullptr);
                } else {
                    eIcon = PipboyInventoryData::GetItemIconID(pSpell, nullptr);
                }
                if (arEffect && !arEffect->QEffectSetting()->IsHiddenInUI() && eIcon != PipboyInventoryData::ITEM_ICON_NONE) {
                    rStatsData.AddEffect(arEffect);
                }
            }
            return BSContainer::Continue;
        }

        PipboyStatsData& rStatsData;
    };
};

// src: PC_PDB_2019 0x140c42930
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult
BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::ForEach(PipboyStatsData::PopulateActiveEffectsFunctor&);
}   // namespace ns_BSTArray_ForEach_PipboyStatsData_PopulateActiveEffectsFunctor

// @f4 0x140c429f0
namespace ns_ActiveEffectList_ForEach_PipboyStatsData_PopulateActiveEffectsFunctor {
class TESObjectREFR;

void BSTArray_ForEach_PipboyStatsData_PopulateActiveEffectsFunctor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_PipboyStatsData_PopulateActiveEffectsFunctor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_PipboyStatsData_PopulateActiveEffectsFunctor()
{
    unk18++;
    BSTArray_ForEach_PipboyStatsData_PopulateActiveEffectsFunctor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_PipboyStatsData_PopulateActiveEffectsFunctor

// @f4 0x140c42a10
namespace ns_MagicTarget_ForEachActiveEffect_PipboyStatsData_PopulateActiveEffectsFunctor {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_PipboyStatsData_PopulateActiveEffectsFunctor(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_PipboyStatsData_PopulateActiveEffectsFunctor(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_PipboyStatsData_PopulateActiveEffectsFunctor(node, arg);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_PipboyStatsData_PopulateActiveEffectsFunctor

// @f4 0x140c42a50
namespace ns_BSTScatterTableKernel_GetAt_PipboyStatsData {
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

    bool BSTScatterTableKernel_GetAt_PipboyStatsData(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_PipboyStatsData(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyStatsData

// @f4 0x140c42ac0
namespace ns_BSTScatterTableKernel_GetAt_PipboyStatsData_2 {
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

    bool BSTScatterTableKernel_GetAt_PipboyStatsData_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_PipboyStatsData_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyStatsData_2

// @f4 0x140c42b30
namespace ns_BSTScatterTableKernel_GetAt_PipboyStatsData_3 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_PipboyStatsData_3(HashTableHeader* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyStatsData_3

// @f4 0x140c42ba0
namespace ns_BSTScatterTableKernel_SetAt_PipboyStatsData {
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

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_PipboyStatsData(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_PipboyStatsData(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_PipboyStatsData(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PipboyStatsData(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_PipboyStatsData

// @f4 0x140c42d10
namespace ns_BSTScatterTableKernel_SetAt_PipboyStatsData_2 {
struct RefKey {
    uint64_t unk00;
    volatile long refCount;
};

struct SPKey {
    RefKey* ptr;
    SPKey(const SPKey& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    SPKey key;
    uint64_t value;
    ScatterEntry* next;
    ScatterEntry(const SPKey& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PipboyStatsData_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, RefKey* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const SPKey* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x140c42d10
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const SPKey* key, const uint64_t* value) {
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
                if (cur->key.ptr == key->ptr) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PipboyStatsData_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.ptr, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_PipboyStatsData_2

// @f4 0x140c42eb0
namespace ns_BSTScatterTableBase_SetAtImpl_PipboyStatsData {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_PipboyStatsData(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_PipboyStatsData(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_PipboyStatsData(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_PipboyStatsData(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_PipboyStatsData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PipboyStatsData

// @f4 0x140c42f40
namespace ns_BSTScatterTableBase_SetAtImpl_PipboyStatsData_2 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

// The 32-bit hash of a 64-bit key.
inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    return hash;
}

struct TableEntry;

struct Table {
    void BSTScatterTableBase_SetAtImpl_PipboyStatsData_2(const uint64_t& key, void* value, TableEntry** result);
    bool BSTScatterTableKernel_SetAt_PipboyStatsData_2(TableEntry* entries, uint32_t hash, const uint64_t& key, void* value, TableEntry** result);
    void BSTScatterTableBase_Rehash_PipboyStatsData_2();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TableEntry* entries;
};

// Inserts the key and value, growing the table until the insertion succeeds; `result` receives the entry.
void Table::BSTScatterTableBase_SetAtImpl_PipboyStatsData_2(const uint64_t& key, void* value, TableEntry** result)
{
    uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt_PipboyStatsData_2(entries, hash, key, value, result)) {
        BSTScatterTableBase_Rehash_PipboyStatsData_2();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PipboyStatsData_2

// @f4 0x140c432ac
namespace ns_PipboyStatsData_vector_deleting_dtor {
struct PipboyStatsDataPrimaryBase {
    virtual ~PipboyStatsDataPrimaryBase();
    char pad[0x90];
};

struct PipboyStatsDataSecondaryBase {
    virtual ~PipboyStatsDataSecondaryBase();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase, public PipboyStatsDataSecondaryBase {
public:
    // src: RTTI 0x140c432ac
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatsData>();
}   // namespace ns_PipboyStatsData_vector_deleting_dtor

// @f4 0x140c432b8
namespace ns_PipboyStatsData_vector_deleting_dtor_2 {
// src: RTTI PipboyStatsData
class PipboyThrottleManager;
class PipboyObject;
namespace BGSInventoryListEvent { struct Event; }

// src: reasoned from the secondary base position. The preceding base
// subobjects are opaque to the deleting destructor.
class PipboyStatsPrimaryBases
{
public:
    virtual ~PipboyStatsPrimaryBases();

private:
    std::aligned_storage<0xA0 - sizeof(void*), 8>::type state;
};

class PipboyStatsData : public PipboyStatsPrimaryBases, public BSTEventSink<BGSInventoryListEvent::Event>
{
public:
    PipboyStatsData(PipboyThrottleManager&, PipboyObject&);
    virtual ~PipboyStatsData();
};

PipboyStatsData::PipboyStatsData(PipboyThrottleManager&, PipboyObject&)
{
}
}   // namespace ns_PipboyStatsData_vector_deleting_dtor_2

// @f4 0x140c432c4
namespace ns_PipboyStatsData_vector_deleting_dtor_3 {
struct PipboyStatsDataPrimaryBase {
    virtual ~PipboyStatsDataPrimaryBase();
    char pad[0xa0];
};

struct PipboyStatsDataSecondaryBase {
    virtual ~PipboyStatsDataSecondaryBase();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase, public PipboyStatsDataSecondaryBase {
public:
    // src: RTTI 0x140c432c4
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatsData>();
}   // namespace ns_PipboyStatsData_vector_deleting_dtor_3

// @f4 0x140c432d0
namespace ns_PipboyStatsData_vector_deleting_dtor_4 {
struct PipboyStatsDataPrimaryBase {
    virtual ~PipboyStatsDataPrimaryBase();
    char pad[0xa8];
};

struct PipboyStatsDataSecondaryBase {
    virtual ~PipboyStatsDataSecondaryBase();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase, public PipboyStatsDataSecondaryBase {
public:
    // src: RTTI 0x140c432d0
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatsData>();
}   // namespace ns_PipboyStatsData_vector_deleting_dtor_4

// @f4 0x140c432dc
namespace ns_PipboyStatsData_vector_deleting_dtor_5 {
struct PipboyStatsDataPrimaryBase {
    virtual ~PipboyStatsDataPrimaryBase();
    char pad[0xb0];
};

struct PipboyStatsDataSecondaryBase {
    virtual ~PipboyStatsDataSecondaryBase();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase, public PipboyStatsDataSecondaryBase {
public:
    // src: RTTI 0x140c432dc
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatsData>();
}   // namespace ns_PipboyStatsData_vector_deleting_dtor_5

// @f4 0x140c432e8
namespace ns_PipboyStatsData_vector_deleting_dtor_6 {
struct PipboyStatsDataPrimaryBase {
    virtual ~PipboyStatsDataPrimaryBase();
    char pad[0xb8];
};

struct PipboyStatsDataSecondaryBase {
    virtual ~PipboyStatsDataSecondaryBase();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase, public PipboyStatsDataSecondaryBase {
public:
    // src: RTTI 0x140c432e8
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatsData>();
}   // namespace ns_PipboyStatsData_vector_deleting_dtor_6

// @f4 0x140c43300
namespace ns_PipboyStatsData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PipboyStatsData;

void PipboyStatsData_dtor(PipboyStatsData* object);  // PipboyStatsData's destructor

// src: RTTI (slot 0 of PipboyStatsData's vtable, .?AVPipboyStatsData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyStatsData* object, unsigned int flags)
{
    PipboyStatsData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyStatsData_scalar_deleting_dtor

// @f4 0x140c43360
namespace ns_BSTScatterTableHeapAllocator_Allocate_PipboyStatsData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PipboyStatsData(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PipboyStatsData

// @f4 0x140c433b0
namespace ns_BSTScatterTableHeapAllocator_Allocate_PipboyStatsData_2 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PipboyStatsData_2(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PipboyStatsData_2

// @f4 0x140c434d0
namespace ns_BSTScatterTableKernel_GetAt_PipboyStatsData_4 {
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

    TableEntry* BSTScatterTableKernel_GetAt_PipboyStatsData_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_PipboyStatsData_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyStatsData_4

// @f4 0x140c43530
namespace ns_BSTScatterTableKernel_GetAt_PipboyStatsData_5 {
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

    TableEntry* BSTScatterTableKernel_GetAt_PipboyStatsData_5(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_PipboyStatsData_5(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyStatsData_5

// @f4 0x140c43590
namespace ns_BSTScatterTableBase_GetAtImpl_MagicItem_PipboyObject {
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

bool BSTScatterTableBase_GetAtImpl_MagicItem_PipboyObject(HashTable *table, const void **key, uint64_t *out)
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_MagicItem_PipboyObject

// @f4 0x140c43630
namespace ns_BSTScatterTableBase_GetAtImpl_PipboyStatsData {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_PipboyStatsData(HashMap* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_PipboyStatsData

// @f4 0x140c436d0
namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyStatsData {
// BSTScatterTableEntry<MagicItem*, PipboyObject*>: one slot of the hash table.
struct MagicItemPipboyObjectEntry {
    void* key;
    void* value;
    MagicItemPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys MagicItem* and values PipboyObject*: the counts of a hash table.
struct MagicItemPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    MagicItemPipboyObjectEntry* GetNewEntry(MagicItemPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
MagicItemPipboyObjectEntry* MagicItemPipboyObjectEntryKernel::GetNewEntry(MagicItemPipboyObjectEntry* entries)
{
    MagicItemPipboyObjectEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyStatsData

// @f4 0x140c43730
namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyStatsData_2 {
// BSTScatterTableEntry<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>, PipboyObject*>: one slot of the hash table.
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry {
    void* key;
    void* value;
    BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount> and values PipboyObject*: the counts of a hash table.
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* GetNewEntry(BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntryKernel::GetNewEntry(BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* entries)
{
    BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PipboyStatsData_2

// @f4 0x140c43790
namespace ns_BSTScatterTableDefaultHashPolicy_MagicItem_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_MagicItem_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&handle, *key, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_MagicItem_Hash

// @f4 0x140c437b0
namespace ns_BSTScatterTableDefaultHashPolicy_Hash_PipboyStatsData {
struct Result
{
    Result(const Result& o) : value(o.value) {}
    uint32_t value;
};

Result BSCRC32_GenerateCRC_u_int_u_int64_u_int(void* object, uint32_t flag);

uint32_t BSTScatterTableDefaultHashPolicy_Hash_PipboyStatsData(void* unused, void** object)
{
    Result r = BSCRC32_GenerateCRC_u_int_u_int64_u_int(*object, 0);
    return r.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_Hash_PipboyStatsData

// @f4 0x140c438d0
namespace ns_BSTScatterTableKernel_QContainsKey_PipboyStatsData {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_PipboyStatsData(HashTableHeader* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_PipboyStatsData

// @f4 0x140c43940
namespace ns_BSTScatterTableBase_QContainsKeyImpl_MagicItem {
struct HashEntry
{
    uint64_t key;                     // 0x00
    void* value;                      // 0x08
    HashEntry* next;        // 0x10: null when the slot is empty
};

struct HashTable
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry* sentinel;    // 0x10
    char pad18[0x8];
    HashEntry* entries;     // 0x20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

static inline HashEntry* Find(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key)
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

bool BSTScatterTableBase_QContainsKeyImpl_MagicItem(HashTable* table, const uint64_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    HashEntry* entry = Find(table, table->entries, hash, key);
    return entry ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_MagicItem

// @f4 0x140c439e0
namespace ns_ActorValue_QENDURANCE_CONDITION {
// ActorValue_QENDURANCE_CONDITION: the pointer at +0xC8 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    void*    value;  // C8
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QENDURANCE_CONDITION()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QENDURANCE_CONDITION

// @f4 0x140c43a20
namespace ns_BSTScatterTableBase_Rehash_PipboyStatsData {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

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

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_PipboyStatsData_3(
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

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_PipboyStatsData();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_PipboyStatsData() {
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
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_PipboyStatsData_3(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PipboyStatsData

// @f4 0x140c43b30
namespace ns_BSTScatterTableBase_Rehash_PipboyStatsData_2 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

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

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_PipboyStatsData_4(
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

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_PipboyStatsData_2();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_PipboyStatsData_2() {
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
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_PipboyStatsData_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PipboyStatsData_2

// @f4 0x140c43c40
namespace ns_BSTHashMapBase_RemoveAt_MagicItem_PipboyObject {
// BSTHashMapBase_RemoveAt_MagicItem_PipboyObject: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_PipboyStatsData(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_MagicItem_PipboyObject(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_MagicItem_PipboyObject(void* const& a_key, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_PipboyStatsData(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_MagicItem_PipboyObject

// @f4 0x140c43ca0
namespace ns_BSTHashMapBase_RemoveAt_PipboyStatsData {
// BSTHashMapBase_RemoveAt_PipboyStatsData: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_PipboyStatsData_2(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_PipboyStatsData(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_PipboyStatsData(void* const& a_key, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_PipboyStatsData_2(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_PipboyStatsData

// @f4 0x140c43d00
namespace ns_BSTScatterTableKernel_RemoveAt_PipboyStatsData {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_PipboyStatsData(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_PipboyStatsData(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_PipboyStatsData(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_PipboyStatsData

// @f4 0x140c43d30
namespace ns_BSTScatterTableKernel_RemoveAt_PipboyStatsData_2 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_PipboyStatsData_2(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_PipboyStatsData_2(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_PipboyStatsData_2(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_PipboyStatsData_2

// @f4 0x140c43d60
namespace ns_BSTScatterTableBase_RemoveAtImpl_MagicItem_PipboyObject {
// BSTScatterTableBase_RemoveAtImpl_MagicItem_PipboyObject: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_PipboyStatsData(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_MagicItem_PipboyObject(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_MagicItem_PipboyObject(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_PipboyStatsData(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_MagicItem_PipboyObject

// @f4 0x140c43dc0
namespace ns_BSTScatterTableBase_RemoveAtImpl_PipboyStatsData {
// BSTScatterTableBase_RemoveAtImpl_PipboyStatsData: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_PipboyStatsData_2(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_PipboyStatsData(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_PipboyStatsData(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_PipboyStatsData_2(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_PipboyStatsData

// @f4 0x140c43e40
namespace ns_BSTScatterTableKernel_SetAt_PipboyStatsData_3 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_PipboyStatsData_3(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_PipboyStatsData(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_PipboyStatsData_3(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_PipboyStatsData(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PipboyStatsData_3

// @f4 0x140c43f90
namespace ns_BSTScatterTableKernel_SetAt_PipboyStatsData_4 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_PipboyStatsData_4(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_PipboyStatsData_2(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_PipboyStatsData_4(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_PipboyStatsData_2(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PipboyStatsData_4

// @f4 0x140c440e0
namespace ns_BSTScatterTableBase_SetAtImpl_MagicItem_PipboyObject {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_PipboyStatsData(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_PipboyStatsData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_MagicItem_PipboyObject(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_PipboyStatsData(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_PipboyStatsData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_MagicItem_PipboyObject

// @f4 0x140c44170
namespace ns_BSTScatterTableBase_SetAtImpl_PipboyStatsData_3 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_PipboyStatsData_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_PipboyStatsData_2(HashMap* map);

void BSTScatterTableBase_SetAtImpl_PipboyStatsData_3(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_PipboyStatsData_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_PipboyStatsData_2(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PipboyStatsData_3

// @f4 0x142a930b0
namespace ns_init_PipboyStatsData_ActiveEffectEntryActiveKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectEntryActiveKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_ActiveEffectEntryActiveKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsActiveFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectEntryActiveKeySC, "IsActive");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectEntryActiveKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectEntryActiveKeySC

// @f4 0x142a930e0
namespace ns_init_PipboyStatsData_ActiveEffectEntryCustomDescKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectEntryCustomDescKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_ActiveEffectEntryCustomDescKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCustomDescFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectEntryCustomDescKeySC, "CustomDesc");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectEntryCustomDescKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectEntryCustomDescKeySC

// @f4 0x142a93110
namespace ns_init_PipboyStatsData_ActiveEffectEntryDurationKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectEntryDurationKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyStatsData_ActiveEffectEntryDurationKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyStatsData_ActiveEffectEntryDurationKeySC()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectEntryDurationKeySC, "Duration");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectEntryDurationKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectEntryDurationKeySC

// @f4 0x142a93140
namespace ns_init_PipboyStatsData_ActiveEffectEntryNameKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectEntryNameKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyStatsData_ActiveEffectEntryNameKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyStatsData_ActiveEffectEntryNameKeySC()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectEntryNameKeySC, "Name");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectEntryNameKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectEntryNameKeySC

// @f4 0x142a93170
namespace ns_init_PipboyStatsData_ActiveEffectEntryShowPercentKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectEntryShowPercentKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyStatsData_ActiveEffectEntryShowPercentKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyStatsData_ActiveEffectEntryShowPercentKeySC()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectEntryShowPercentKeySC, "ShowAsPercent");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectEntryShowPercentKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectEntryShowPercentKeySC

// @f4 0x142a931a0
namespace ns_init_PipboyStatsData_ActiveEffectEntryValueKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectEntryValueKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyStatsData_ActiveEffectEntryValueKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyStatsData_ActiveEffectEntryValueKeySC()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectEntryValueKeySC, "Value");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectEntryValueKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectEntryValueKeySC

// @f4 0x142a931d0
namespace ns_init_PipboyStatsData_ActiveEffectSourceNameKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectSourceNameKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_ActiveEffectSourceNameKeySC();

// src: The initializer's string literal supplies the name.
void InitializeSourceFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectSourceNameKeySC, "Source");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectSourceNameKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectSourceNameKeySC

// @f4 0x142a93200
namespace ns_init_PipboyStatsData_ActiveEffectTypeKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectTypeKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyStatsData_ActiveEffectTypeKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyStatsData_ActiveEffectTypeKeySC()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectTypeKeySC, "Type");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectTypeKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectTypeKeySC

// @f4 0x142a93230
namespace ns_init_PipboyStatsData_ActiveEffectsArrayKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectsArrayKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_ActiveEffectsArrayKeySC();

// src: The initializer's string literal supplies the name.
void InitializeEffectsFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectsArrayKeySC, "Effects");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectsArrayKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectsArrayKeySC

// @f4 0x142a93260
namespace ns_init_PipboyStatsData_ActiveEffectsKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectsKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_ActiveEffectsKeySC();

// src: The initializer's string literal supplies the name.
void InitializeActiveEffectsFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectsKeySC, "ActiveEffects");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectsKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectsKeySC

// @f4 0x142a93290
namespace ns_init_PipboyStatsData_BodyFlagKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_BodyFlagKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_BodyFlagKeySC();

// src: The initializer's string literal supplies the name.
void InitializeBodyFlagsFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_BodyFlagKeySC, "BodyFlags");
    atexit_atonexit(atexit_PipboyStatsData_BodyFlagKeySC);
}
}   // namespace ns_init_PipboyStatsData_BodyFlagKeySC

// @f4 0x142a932c0
namespace ns_init_PipboyStatsData_DefaultConditionKeySC {
extern unsigned char string_2[];
extern unsigned char PipboyStatsData_DefaultConditionKeySC[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_PipboyStatsData_DefaultConditionKeySC();

void init_PipboyStatsData_DefaultConditionKeySC()
{
    BSFixedString_ctor_char(PipboyStatsData_DefaultConditionKeySC, string_2);
    atexit_atonexit(atexit_PipboyStatsData_DefaultConditionKeySC);
}
}   // namespace ns_init_PipboyStatsData_DefaultConditionKeySC

// @f4 0x142a93330
namespace ns_init_PipboyStatsData_HeadConditionKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_HeadConditionKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_HeadConditionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeHeadConditionFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_HeadConditionKeySC, "HeadCondition");
    atexit_atonexit(atexit_PipboyStatsData_HeadConditionKeySC);
}
}   // namespace ns_init_PipboyStatsData_HeadConditionKeySC

// @f4 0x142a93360
namespace ns_init_PipboyStatsData_HeadFlagKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_HeadFlagKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_HeadFlagKeySC();

// src: The initializer's string literal supplies the name.
void InitializeHeadFlagsFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_HeadFlagKeySC, "HeadFlags");
    atexit_atonexit(atexit_PipboyStatsData_HeadFlagKeySC);
}
}   // namespace ns_init_PipboyStatsData_HeadFlagKeySC

// @f4 0x142a933e0
namespace ns_init_PipboyStatsData_LArmConditionKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_LArmConditionKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_LArmConditionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeLArmConditionFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_LArmConditionKeySC, "LArmCondition");
    atexit_atonexit(atexit_PipboyStatsData_LArmConditionKeySC);
}
}   // namespace ns_init_PipboyStatsData_LArmConditionKeySC

// @f4 0x142a93410
namespace ns_init_PipboyStatsData_LLegConditionKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_LLegConditionKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_LLegConditionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeLLegConditionFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_LLegConditionKeySC, "LLegCondition");
    atexit_atonexit(atexit_PipboyStatsData_LLegConditionKeySC);
}
}   // namespace ns_init_PipboyStatsData_LLegConditionKeySC

// @f4 0x142a93470
namespace ns_init_PipboyStatsData_RArmConditionKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_RArmConditionKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_RArmConditionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRArmConditionFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_RArmConditionKeySC, "RArmCondition");
    atexit_atonexit(atexit_PipboyStatsData_RArmConditionKeySC);
}
}   // namespace ns_init_PipboyStatsData_RArmConditionKeySC

// @f4 0x142a934a0
namespace ns_init_PipboyStatsData_RLegConditionKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_RLegConditionKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_RLegConditionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRLegConditionFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_RLegConditionKeySC, "RLegCondition");
    atexit_atonexit(atexit_PipboyStatsData_RLegConditionKeySC);
}
}   // namespace ns_init_PipboyStatsData_RLegConditionKeySC

// @f4 0x142a934d0
namespace ns_init_PipboyStatsData_RadawayCountKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_RadawayCountKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_RadawayCountKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRadawayCountFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_RadawayCountKeySC, "RadawayCount");
    atexit_atonexit(atexit_PipboyStatsData_RadawayCountKeySC);
}
}   // namespace ns_init_PipboyStatsData_RadawayCountKeySC

// @f4 0x142a93500
namespace ns_init_PipboyStatsData_StimpakCountKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_StimpakCountKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_StimpakCountKeySC();

// src: The initializer's string literal supplies the name.
void InitializeStimpakCountFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_StimpakCountKeySC, "StimpakCount");
    atexit_atonexit(atexit_PipboyStatsData_StimpakCountKeySC);
}
}   // namespace ns_init_PipboyStatsData_StimpakCountKeySC

// @f4 0x142a93530
namespace ns_init_PipboyStatsData_TorsoConditionKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_TorsoConditionKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_TorsoConditionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeTorsoConditionFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_TorsoConditionKeySC, "TorsoCondition");
    atexit_atonexit(atexit_PipboyStatsData_TorsoConditionKeySC);
}
}   // namespace ns_init_PipboyStatsData_TorsoConditionKeySC

// @f4 0x142a93560
namespace ns_init_DEG_15_PipboyStatsData {
extern float DEG_1_PipboyStatsData;
extern float real_41700000;
extern float DEG_15_PipboyStatsData;

void init_DEG_15_PipboyStatsData()
{
	DEG_15_PipboyStatsData = real_41700000 * DEG_1_PipboyStatsData;
}
}   // namespace ns_init_DEG_15_PipboyStatsData

// @f4 0x142a93580
namespace ns_init_DEG_1_PipboyStatsData {
extern float DEG_TO_RAD_PipboyStatsData;
extern float DEG_1_PipboyStatsData;

void init_DEG_1_PipboyStatsData()
{
    DEG_1_PipboyStatsData = DEG_TO_RAD_PipboyStatsData;
}
}   // namespace ns_init_DEG_1_PipboyStatsData

// @f4 0x142a935a0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyStatsData {
extern unsigned char EmptyIdentifierSC_PipboyStatsData[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyStatsData()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_PipboyStatsData, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyStatsData

// @f4 0x142a935b0
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyStatsData {
extern float fHk2BSScaleSC_PipboyStatsData;
extern float fBS2HkScaleSC_PipboyStatsData;

float init_bhkConvert_fBS2HkScaleSC_PipboyStatsData()
{
    fBS2HkScaleSC_PipboyStatsData = 1.0f / fHk2BSScaleSC_PipboyStatsData;
    return 1.0f / fHk2BSScaleSC_PipboyStatsData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyStatsData

// @f4 0x142a935d0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyStatsData {
extern float DEG_15_PipboyStatsData;
extern float fMaxAngleToConsiderForwardC_PipboyStatsData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyStatsData()
{
    fMaxAngleToConsiderForwardC_PipboyStatsData = DEG_15_PipboyStatsData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyStatsData

// @f4 0x142a935f0
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyStatsData {
extern float DEG_1_PipboyStatsData;
extern float fSmallAngleS_PipboyStatsData;

void init_Movement_Constants_fSmallAngleS_PipboyStatsData()
{
    fSmallAngleS_PipboyStatsData = DEG_1_PipboyStatsData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyStatsData

// @f4 0x142a93610
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyStatsData {
extern float DEG_1_PipboyStatsData;
extern float fSmallAngleSpeedS_PipboyStatsData;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyStatsData()
{
    fSmallAngleSpeedS_PipboyStatsData = DEG_1_PipboyStatsData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyStatsData

// @f4 0x142a93630
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyStatsData {
extern float fBS2HkScaleSC_PipboyStatsData;
extern float vBS2HkScaleSC_PipboyStatsData;
extern float vBS2HkScaleSC_m128_f32_1_PipboyStatsData;
extern float vBS2HkScaleSC_m128_f32_2_PipboyStatsData;

void init_bhkConvert_vBS2HkScaleSC_PipboyStatsData()
{
	vBS2HkScaleSC_PipboyStatsData = fBS2HkScaleSC_PipboyStatsData;
	vBS2HkScaleSC_m128_f32_1_PipboyStatsData = fBS2HkScaleSC_PipboyStatsData;
	vBS2HkScaleSC_m128_f32_2_PipboyStatsData = fBS2HkScaleSC_PipboyStatsData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyStatsData

// @f4 0x142a93660
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyStatsData {
extern float fHk2BSScaleSC_PipboyStatsData;
extern float vHk2BSScaleSC_PipboyStatsData;
extern float vHk2BSScaleSC_m128_f32_1_PipboyStatsData;
extern float vHk2BSScaleSC_m128_f32_2_PipboyStatsData;

void init_bhkConvert_vHk2BSScaleSC_PipboyStatsData()
{
	vHk2BSScaleSC_PipboyStatsData = fHk2BSScaleSC_PipboyStatsData;
	vHk2BSScaleSC_m128_f32_1_PipboyStatsData = fHk2BSScaleSC_PipboyStatsData;
	vHk2BSScaleSC_m128_f32_2_PipboyStatsData = fHk2BSScaleSC_PipboyStatsData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyStatsData

// @f4 0x142bd41b0
namespace ns_atexit_PipboyStatsData_ActiveEffectEntryActiveKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectEntryActiveKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectEntryActiveKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectEntryActiveKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectEntryActiveKeySC

// @f4 0x142bd41c0
namespace ns_atexit_PipboyStatsData_ActiveEffectEntryCustomDescKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectEntryCustomDescKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectEntryCustomDescKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectEntryCustomDescKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectEntryCustomDescKeySC

// @f4 0x142bd41d0
namespace ns_atexit_PipboyStatsData_ActiveEffectEntryDurationKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectEntryDurationKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectEntryDurationKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectEntryDurationKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectEntryDurationKeySC

// @f4 0x142bd41e0
namespace ns_atexit_PipboyStatsData_ActiveEffectEntryNameKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectEntryNameKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectEntryNameKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectEntryNameKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectEntryNameKeySC

// @f4 0x142bd41f0
namespace ns_atexit_PipboyStatsData_ActiveEffectEntryShowPercentKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectEntryShowPercentKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectEntryShowPercentKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectEntryShowPercentKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectEntryShowPercentKeySC

// @f4 0x142bd4200
namespace ns_atexit_PipboyStatsData_ActiveEffectEntryValueKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectEntryValueKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectEntryValueKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectEntryValueKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectEntryValueKeySC

// @f4 0x142bd4210
namespace ns_atexit_PipboyStatsData_ActiveEffectSourceNameKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectSourceNameKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectSourceNameKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectSourceNameKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectSourceNameKeySC

// @f4 0x142bd4220
namespace ns_atexit_PipboyStatsData_ActiveEffectTypeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectTypeKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectTypeKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectTypeKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectTypeKeySC

// @f4 0x142bd4230
namespace ns_atexit_PipboyStatsData_ActiveEffectsArrayKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectsArrayKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectsArrayKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectsArrayKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectsArrayKeySC

// @f4 0x142bd4240
namespace ns_atexit_PipboyStatsData_ActiveEffectsKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectsKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectsKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectsKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectsKeySC

// @f4 0x142bd4250
namespace ns_atexit_PipboyStatsData_BodyFlagKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_BodyFlagKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_BodyFlagKeySC() { BSFixedString_dtor(&PipboyStatsData_BodyFlagKeySC); }
}   // namespace ns_atexit_PipboyStatsData_BodyFlagKeySC

// @f4 0x142bd4260
namespace ns_atexit_PipboyStatsData_DefaultConditionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_DefaultConditionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_DefaultConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_DefaultConditionKeySC); }
}   // namespace ns_atexit_PipboyStatsData_DefaultConditionKeySC

// @f4 0x142bd4270
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatsData {
struct HandleRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long referenceCount;

    void Release()
    {
        uint32_t previous = _InterlockedExchangeAdd(&referenceCount, -1);
        if (((previous - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct HandleEntry
{
    uint32_t handle;
    HandleRefObject* object;
};

const int32_t handleCapacity = 0x200000;
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[handleCapacity];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatsData()
{
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries + handleCapacity;
    for (int32_t index = handleCapacity - 1; index >= 0; --index)
    {
        HandleRefObject* object = (--entry)->object;
        if (object)
            object->Release();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatsData

// @f4 0x142bd42d0
namespace ns_atexit_PipboyStatsData_HeadConditionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_HeadConditionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_HeadConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_HeadConditionKeySC); }
}   // namespace ns_atexit_PipboyStatsData_HeadConditionKeySC

// @f4 0x142bd42e0
namespace ns_atexit_PipboyStatsData_HeadFlagKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_HeadFlagKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_HeadFlagKeySC() { BSFixedString_dtor(&PipboyStatsData_HeadFlagKeySC); }
}   // namespace ns_atexit_PipboyStatsData_HeadFlagKeySC

// @f4 0x142bd42f0
namespace ns_atexit_PipboyStatsData_LArmConditionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_LArmConditionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_LArmConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_LArmConditionKeySC); }
}   // namespace ns_atexit_PipboyStatsData_LArmConditionKeySC

// @f4 0x142bd4300
namespace ns_atexit_PipboyStatsData_LLegConditionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_LLegConditionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_LLegConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_LLegConditionKeySC); }
}   // namespace ns_atexit_PipboyStatsData_LLegConditionKeySC

// @f4 0x142bd4340
namespace ns_atexit_PipboyStatsData_RArmConditionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_RArmConditionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_RArmConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_RArmConditionKeySC); }
}   // namespace ns_atexit_PipboyStatsData_RArmConditionKeySC

// @f4 0x142bd4350
namespace ns_atexit_PipboyStatsData_RLegConditionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_RLegConditionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_RLegConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_RLegConditionKeySC); }
}   // namespace ns_atexit_PipboyStatsData_RLegConditionKeySC

// @f4 0x142bd4360
namespace ns_atexit_PipboyStatsData_RadawayCountKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_RadawayCountKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_RadawayCountKeySC() { BSFixedString_dtor(&PipboyStatsData_RadawayCountKeySC); }
}   // namespace ns_atexit_PipboyStatsData_RadawayCountKeySC

// @f4 0x142bd4370
namespace ns_atexit_PipboyStatsData_StimpakCountKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_StimpakCountKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_StimpakCountKeySC() { BSFixedString_dtor(&PipboyStatsData_StimpakCountKeySC); }
}   // namespace ns_atexit_PipboyStatsData_StimpakCountKeySC

// @f4 0x142bd4380
namespace ns_atexit_PipboyStatsData_TorsoConditionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_TorsoConditionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_TorsoConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_TorsoConditionKeySC); }
}   // namespace ns_atexit_PipboyStatsData_TorsoConditionKeySC
