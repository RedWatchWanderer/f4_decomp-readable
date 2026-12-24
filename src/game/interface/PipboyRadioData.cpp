// Functions of game/interface/PipboyRadioData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140c4b8a0
namespace ns_PipboyRadioData_ctor {
struct PipboyObject;
struct PipboyDataGroupArg_PipboyDataGroup_ctor;

class PipboyDataGroup {
public:
    PipboyDataGroup(PipboyDataGroupArg_PipboyDataGroup_ctor* manager, PipboyObject* parent);
    virtual ~PipboyDataGroup();
    char groupData[0x90];
};

template <class Event> struct BSTEventSource;
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source);
};

struct RadioManager { struct PipboyFrequencyDetectionEvent; struct PipboyRadioTuningEvent; };

// src: RTTI (PipboyRadioData and its event sink vtable)
class PipboyRadioData : public PipboyDataGroup,
                          public BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>,
                         public BSTEventSink<RadioManager::PipboyRadioTuningEvent> {
public:
    PipboyRadioData(PipboyDataGroupArg_PipboyDataGroup_ctor* manager, PipboyObject* parent);
    virtual ~PipboyRadioData();
    PipboyObject* radioObject;
};

PipboyRadioData::PipboyRadioData(PipboyDataGroupArg_PipboyDataGroup_ctor* manager, PipboyObject* parent)
    : PipboyDataGroup(manager, parent), radioObject(parent)
{
}
}   // namespace ns_PipboyRadioData_ctor

// @f4 0x140c4b900
namespace ns_PipboyRadioData_Populate {
struct ScatterEntry { float freq; uint64_t state; };
struct ScatterTable {
    uint32_t field0; uint32_t count; uint32_t field2; uint32_t field3;
    const void* sentinel; uint8_t pad18[8]; ScatterEntry* entries;
};
struct BSTScatterTableDefaultHashPolicy {};
template <class T, class P> class BSTSet {
public:
    uint64_t header; ScatterTable table;
};
struct PipboyArray { public: void Clear(); };
namespace RadioManager {
void EnumeratePlayerDiscoveredStations(BSTSet<float, BSTScatterTableDefaultHashPolicy>&);
}
extern uint8_t BSTScatterTableKernel_deadbeef_float_BSTSetKeyValuePolicy[];
void RadioManager_RegisterPipboyFrequencyDetectionSink(void*);
void RadioManager_RegisterPipboyRadioTuningSink(void*);
void BSTScatterTableBase_dtor_float_BSTSetKeyValuePolicy(void*);

class PipboyRadioData {
public:
    uint8_t base[0x98]; uint8_t sink1[8]; uint8_t sink2[8]; PipboyArray& rRadioStations;
private:
    void AddStation(float);
public:
    friend void PipboyRadioData_Populate(PipboyRadioData*, bool);
};

void PipboyRadioData_Populate(PipboyRadioData* radio, bool)
{
    RadioManager_RegisterPipboyFrequencyDetectionSink(radio ? (void*)((char*)radio + 0x98) : nullptr);
    RadioManager_RegisterPipboyRadioTuningSink(radio ? (void*)((char*)radio + 0xa0) : nullptr);
    radio->rRadioStations.Clear();

    BSTSet<float, BSTScatterTableDefaultHashPolicy> radioStations;
    radioStations.table.sentinel = BSTScatterTableKernel_deadbeef_float_BSTSetKeyValuePolicy;
    radioStations.table.count = 0;
    radioStations.table.field2 = 0;
    radioStations.table.field3 = 0;
    radioStations.table.entries = 0;

    RadioManager::EnumeratePlayerDiscoveredStations(radioStations);

    ScatterEntry* block = radioStations.table.entries;
    ScatterEntry* cur = nullptr;
    ScatterEntry* last = nullptr;
    if (block != nullptr) {
        uint32_t count = radioStations.table.count;
        cur = block;
        last = block + count;
        while (block != nullptr) {
            if (cur >= last)
                break;
            if (cur->state != 0)
                break;
            ++cur;
        }
    }

    ScatterEntry* limit = nullptr;
    if (block != nullptr) {
        limit = block + radioStations.table.count;
    }
    if (cur == limit)
        goto done;

    for (;;) {
        radio->AddStation(cur->freq);
        do {
            ++cur;
        } while (cur < last && cur->state == 0);
        if (cur == limit)
            break;
    }

done:
    BSTScatterTableBase_dtor_float_BSTSetKeyValuePolicy(&radioStations.table);
}
}   // namespace ns_PipboyRadioData_Populate

// @f4 0x140c4ba10
namespace ns_PipboyRadioData_DoClearData {
// PipboyRadioData_DoClearData: passes the call on to the object held at +0xA8.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void PipboyArray_Clear();
};

struct Object {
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
    Inner* inner;  // A8

    void PipboyRadioData_DoClearData();
};

void Object::PipboyRadioData_DoClearData()
{
    inner->PipboyArray_Clear();
}
}   // namespace ns_PipboyRadioData_DoClearData

// @f4 0x140c4ba30
namespace ns_PipboyRadioData_DoClearSink {
extern "C" void RadioManager_UnregisterPipboyFrequencyDetectionSink(void* self);
extern "C" void RadioManager_UnregisterPipboyRadioTuningSink(void* self);

extern "C" void PipboyRadioData_DoClearSink(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* first = (p != nullptr) ? p + 0x98 : (uint8_t*)nullptr;
    RadioManager_UnregisterPipboyFrequencyDetectionSink(first);
    void* second = (p != nullptr) ? p + 0xA0 : (uint8_t*)nullptr;
    RadioManager_UnregisterPipboyRadioTuningSink(second);
}
}   // namespace ns_PipboyRadioData_DoClearSink

// @f4 0x140c4ba80
namespace ns_PipboyRadioData_GetRadioStation {
struct ObjectWithValue28;
struct ArrayHolder {
    uint8_t pad0[0x18];
    void** items;
};
struct Owner {
    uint8_t pad0[0xa8];
    ArrayHolder* holder;
};

uint32_t ReadValue28(const ObjectWithValue28* obj);
uint32_t PipboyValue_GetId(void* item);

void* PipboyRadioData_GetRadioStation(Owner* self, uint32_t key)
{
    void* result = 0;
    uint32_t i = 0;
    if (ReadValue28((const ObjectWithValue28*)self->holder) != 0)
    {
        do
        {
            void* item = self->holder->items[i];
            uint32_t v = PipboyValue_GetId(item);
            if (v == key)
            {
                result = item;
            }
            ++i;
        } while (i < ReadValue28((const ObjectWithValue28*)self->holder));
    }
    return result;
}
}   // namespace ns_PipboyRadioData_GetRadioStation

// @f4 0x140c4c080
namespace ns_PipboyRadioData_lambda_321bd5c9_operator_call {
struct Target;
void PipboyRadioData_AddStation(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PipboyRadioData_lambda_321bd5c9_operator_call(Target** slot)
{
    PipboyRadioData_AddStation(*slot);
    return 1;
}
}   // namespace ns_PipboyRadioData_lambda_321bd5c9_operator_call

// @f4 0x140c4c0a0
namespace ns_BSTSetBase_ForEach_lambda_321bd5c9 {
struct AddStationFunctor;
class PipboyRadioData
{
    friend struct AddStationFunctor;

private:
    void AddStation(float afFrequency);
};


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
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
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

// A set stores only the key.
struct BSTSetKeyValuePolicy
{
};
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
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

public:
public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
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

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};

// The lambda passed to ForEach (captures this): add a station for every frequency.
struct AddStationFunctor
{
    BSContainer::ForEachResult operator()(const float& afFrequency) const
    {
        pThis->AddStation(afFrequency);
        return BSContainer::kContinue;
    }
    PipboyRadioData* pThis;
};

typedef BSTSetBase<BSTSetTraits<float, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > TargetSet;

// BSTSetBase<...>::ForEach<AddStationFunctor>; a lambda type cannot be named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x140c4c0a0
void BSTSetBase_ForEach_lambda_321bd5c9(const TargetSet* apSet, const AddStationFunctor& arFunctor)
{
    apSet->ForEach(arFunctor);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_321bd5c9

// @f4 0x140c4c140
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_321bd5c9 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: RTTI
class PipboyRadioData {
public:
    // PipboyRadioData::AddStation  // src: modding community (Buffout 4 PDB)
    void PipboyRadioData_AddStation(float frequency);
};

// A hash table: a set.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FrequencySet {
public:
    struct Entry {
        float key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<float,BSTScatterTableDefaultHashPolicy,BSTScatterTable  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_321bd5c9(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_321bd5c940c24e2e4d863a71598746b7_>: adds a station for each frequency (the lambda's type has no name in C++).
struct SetWork321bd5c9 {
    BSContainer::ForEachResult operator()(const float& key)
    {
        data->PipboyRadioData_AddStation(key);
        return BSContainer::kContinue;
    }

    PipboyRadioData*& data;
};

// Calls the functor on each used entry until it says to stop.
template <>
void FrequencySet::BSTScatterTableBase_ForEachImpl_lambda_321bd5c9<SetWork321bd5c9>(SetWork321bd5c9& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_321bd5c9

// @f4 0x140c4c1e0
namespace ns_BSTScatterTableBase_KillTable_float_BSTSetKeyValuePolicy {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_float_BSTSetKeyValuePolicy(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_float_BSTSetKeyValuePolicy

// @f4 0x140c4c3b0
namespace ns_BSTScatterTableBase_dtor_float_BSTSetKeyValuePolicy {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_float_BSTSetKeyValuePolicy(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_float_BSTSetKeyValuePolicy(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_float_BSTSetKeyValuePolicy(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_float_BSTSetKeyValuePolicy

// @f4 0x140c4c520
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_321bd5c9_operator_call {
void PipboyRadioData_AddStation(char*, float, void*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_321bd5c9_operator_call(char* arg0, char* arg1, void* arg2, void* arg3)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    float value2 = *reinterpret_cast<float*>(arg1);
    char* value3 = *reinterpret_cast<char**>(value1);
    PipboyRadioData_AddStation(value3, value2, arg2, arg3);
    return 1;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_321bd5c9_operator_call

// @f4 0x140c4c560
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_float_BSTSetKeyValuePolicy {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_float_BSTSetKeyValuePolicy(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_float_BSTSetKeyValuePolicy

// @f4 0x140c4c5b0
namespace ns_PipboyRadioData_scalar_deleting_dtor {
struct OwnedObject;

struct Object
{
    void* vtable;
    uint8_t unk08[0x58];
    CRITICAL_SECTION criticalSection;
    uint8_t unk88[0x10];
    void* eventVtable;
    void* radioVtable;
};

extern "C" uint8_t BSTEventSink_RadioManager_PipboyRadioTuningEvent_vftable[];
extern "C" uint8_t BSTEventSink_RadioManager_PipboyFrequencyDetectionEvent_vftable[];
extern "C" uint8_t PipboyDataGroup_vftable[];
extern "C" void (*imp_DeleteCriticalSection)(void*);

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void BSTEventSource_PipboyValueChangedEvent_dtor(void* section);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

Object* PipboyRadioData_scalar_deleting_dtor(Object* object, unsigned int deleteFlags)
{
    object->radioVtable = BSTEventSink_RadioManager_PipboyRadioTuningEvent_vftable;
    object->eventVtable = BSTEventSink_RadioManager_PipboyFrequencyDetectionEvent_vftable;
    object->vtable = PipboyDataGroup_vftable;
    imp_DeleteCriticalSection(&object->criticalSection);
    BSTEventSource_PipboyValueChangedEvent_dtor(&object->unk08);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((uint64_t*)reinterpret_cast<uint8_t*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate((uint64_t*)reinterpret_cast<uint8_t*>(&MemoryManager_Instance_cbuffer), (OwnedObject*)object, false);
    }
    return object;
}
}   // namespace ns_PipboyRadioData_scalar_deleting_dtor

// @f4 0x140c4c680
namespace ns_BSTScatterTableHeapAllocator_Deallocate_float_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_float_BSTSetKeyValuePolicy(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_float_BSTSetKeyValuePolicy

// @f4 0x140c4c720
namespace ns_BSTScatterTableKernel_NoOpFunctor_float_BSTSetKeyValuePolicy {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_float_BSTSetKeyValuePolicy()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_float_BSTSetKeyValuePolicy

// @f4 0x140c4c730
namespace ns_BSTScatterTableEntry_float_float_BSTSetKeyValuePolicy_QKey {
// src: reasoned name: pointer identity operation.
void *PointerIdentity(void *value) { return value; }
}   // namespace ns_BSTScatterTableEntry_float_float_BSTSetKeyValuePolicy_QKey

// @f4 0x140c4c740
namespace ns_BSTSetKeyValuePolicy_float_float_QKey {
// Returns the object itself so callers can use the instance as the result.
void *BSTSetKeyValuePolicy_float_float_QKey(void *object)
{
    return object;
}
}   // namespace ns_BSTSetKeyValuePolicy_float_float_QKey

// @f4 0x140c4c750
namespace ns_BSTScatterTableKernel_QTerminatorAddr_float_BSTSetKeyValuePolicy {
extern char BSTScatterTableKernel_deadbeef_float_BSTSetKeyValuePolicy;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_float_BSTSetKeyValuePolicy() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_float_BSTSetKeyValuePolicy() const
{
    return &BSTScatterTableKernel_deadbeef_float_BSTSetKeyValuePolicy;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_float_BSTSetKeyValuePolicy

// @f4 0x140c4c760
namespace ns_BSTScatterTableEntry_float_float_BSTSetKeyValuePolicy_QValue {
// Returns the object itself so callers can use the instance as the result.
void *BSTScatterTableEntry_float_float_BSTSetKeyValuePolicy_QValue(void *object)
{
    return object;
}
}   // namespace ns_BSTScatterTableEntry_float_float_BSTSetKeyValuePolicy_QValue

// @f4 0x140c4c770
namespace ns_BSTSetKeyValuePolicy_float_float_QValue {
// Returns the object it was given; no other state is read.
void* BSTSetKeyValuePolicy_float_float_QValue(void* object)
{
    return object;
}
}   // namespace ns_BSTSetKeyValuePolicy_float_float_QValue

// @f4 0x142a93e30
namespace ns_init_PipboyRadioData_StationActiveKeySC {
class BSFixedString;

extern BSFixedString PipboyRadioData_StationActiveKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyRadioData_StationActiveKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyRadioData_StationActiveKeySC()
{
    BSFixedString_ctor_char(&PipboyRadioData_StationActiveKeySC, "active");
    atexit_atonexit(atexit_PipboyRadioData_StationActiveKeySC);
}
}   // namespace ns_init_PipboyRadioData_StationActiveKeySC

// @f4 0x142a93e60
namespace ns_init_PipboyRadioData_StationFrequencyKeySC {
class BSFixedString;

extern BSFixedString PipboyRadioData_StationFrequencyKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyRadioData_StationFrequencyKeySC();

// src: The initializer's string literal supplies the name.
void InitializeFrequencyFixedString()
{
    BSFixedString_ctor_char(&PipboyRadioData_StationFrequencyKeySC, "frequency");
    atexit_atonexit(atexit_PipboyRadioData_StationFrequencyKeySC);
}
}   // namespace ns_init_PipboyRadioData_StationFrequencyKeySC

// @f4 0x142a93e90
namespace ns_init_PipboyRadioData_StationInRangeKeySC {
class BSFixedString;

extern BSFixedString PipboyRadioData_StationInRangeKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyRadioData_StationInRangeKeySC();

// src: The initializer's string literal supplies the name.
void InitializeInRangeFixedString()
{
    BSFixedString_ctor_char(&PipboyRadioData_StationInRangeKeySC, "inRange");
    atexit_atonexit(atexit_PipboyRadioData_StationInRangeKeySC);
}
}   // namespace ns_init_PipboyRadioData_StationInRangeKeySC

// @f4 0x142a93ec0
namespace ns_init_PipboyRadioData_StationNameKeySC {
class BSFixedString;

extern BSFixedString PipboyRadioData_StationNameKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyRadioData_StationNameKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyRadioData_StationNameKeySC()
{
    BSFixedString_ctor_char(&PipboyRadioData_StationNameKeySC, "text");
    atexit_atonexit(atexit_PipboyRadioData_StationNameKeySC);
}
}   // namespace ns_init_PipboyRadioData_StationNameKeySC

// @f4 0x142bd4620
namespace ns_atexit_PipboyRadioData_StationActiveKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyRadioData_StationActiveKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyRadioData_StationActiveKeySC() { BSFixedString_dtor(&PipboyRadioData_StationActiveKeySC); }
}   // namespace ns_atexit_PipboyRadioData_StationActiveKeySC

// @f4 0x142bd4630
namespace ns_atexit_PipboyRadioData_StationFrequencyKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyRadioData_StationFrequencyKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyRadioData_StationFrequencyKeySC() { BSFixedString_dtor(&PipboyRadioData_StationFrequencyKeySC); }
}   // namespace ns_atexit_PipboyRadioData_StationFrequencyKeySC

// @f4 0x142bd4640
namespace ns_atexit_PipboyRadioData_StationInRangeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyRadioData_StationInRangeKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyRadioData_StationInRangeKeySC() { BSFixedString_dtor(&PipboyRadioData_StationInRangeKeySC); }
}   // namespace ns_atexit_PipboyRadioData_StationInRangeKeySC

// @f4 0x142bd4650
namespace ns_atexit_PipboyRadioData_StationNameKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyRadioData_StationNameKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyRadioData_StationNameKeySC() { BSFixedString_dtor(&PipboyRadioData_StationNameKeySC); }
}   // namespace ns_atexit_PipboyRadioData_StationNameKeySC
