// Functions of shared/events/BGSStoryEventManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1407ecf10
namespace ns_BGSRegisteredStoryEvent_ctor_BGSStoryEventManager {
// Initialises the sub-record.  src: reasoned name
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* aSub, void* a2, void* a3);

// The sub-record.  src: reasoned name
struct Sub
{
    void* m_p0;           // 0x00
    unsigned int m_u8;    // 0x08
};

// The object being constructed.  src: reasoned name
struct Self
{
    unsigned int m_u0;    // 0x00
    char pad004[0x04];
    void* m_p8;           // 0x08
    Sub m_sub;            // 0x10
    unsigned char m_b20;  // 0x20
};

// Initialises the object and its sub-record.
// src: reasoned name
Self* BGSRegisteredStoryEvent_ctor(Self* self, void* a2, unsigned int a3, void* a4, unsigned char a5)
{
    self->m_u0 = a3;
    self->m_p8 = a4;
    Sub* sub = &self->m_sub;
    sub->m_p0 = NULL;
    sub->m_u8 = 0;
    self->m_b20 = a5;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(sub, a2, 0);
    return self;
}
}   // namespace ns_BGSRegisteredStoryEvent_ctor_BGSStoryEventManager

// @f4 0x1407ecf50
namespace ns_BGSRegisteredStoryEvent_QName {
extern const char string_2[]; // ""

// Reasoned: the name at 0x10, or "".
struct BGSRegisteredStoryEvent_QName_Object
{
    const char* BGSRegisteredStoryEvent_QName() const;

    uint8_t     unk00[0x10];
    const char* name; // 0x10
};

const char* BGSRegisteredStoryEvent_QName_Object::BGSRegisteredStoryEvent_QName() const
{
    return name ? name : string_2;
}
}   // namespace ns_BGSRegisteredStoryEvent_QName

// @f4 0x1407ecf70
namespace ns_BGSRegisteredStoryEvent_GetMemberByID {
struct Entry
{
    uint8_t unknown000[0x4];
    uint32_t value;
    uint8_t unknown008[0x10];
};

struct EntryArray
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct Object
{
    uint8_t unknown000[0x8];
    EntryArray* array;
};

Entry* BGSRegisteredStoryEvent_GetMemberByID(Object* object, uint32_t value)
{
    EntryArray* array = object->array;
    if (array)
    {
        uint32_t count = array->count;
        uint32_t index = 0;
        if (count != 0)
        {
            Entry* entry = array->entries;
            do
            {
                if (entry->value == value)
                    return entry;
                ++index;
                ++entry;
            } while (index < count);
        }
    }
    return nullptr;
}
}   // namespace ns_BGSRegisteredStoryEvent_GetMemberByID

// @f4 0x1407ecfb0
namespace ns_BGSStoryEventManager_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The end mark of the event map.  src: reasoned (.data)
extern uint32_t BSTScatterTableKernel_deadbeef_4;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

class BGSStoryEventManager;
// The one story event manager.  src: reasoned (.data)
extern BGSStoryEventManager* BGSStoryEventManager_pInstance;

// Keeps the story events and who listens to them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSStoryEventManager {
public:
    BGSStoryEventManager();

    BSTArray events;
    BSTHashMap<&BSTScatterTableKernel_deadbeef_4> eventIndex;
    BSTArray registered;
    BSReadWriteLock lock;
};

// src: modding community (Buffout 4 PDB)
BGSStoryEventManager::BGSStoryEventManager()
{
    BGSStoryEventManager_pInstance = this;
}
}   // namespace ns_BGSStoryEventManager_ctor

// @f4 0x1407ed250
namespace ns_BGSStoryEventManager_GetEventData {
// A 40-byte record.
struct Record {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct RecordArray {
    Record* records;
};

// BGSStoryEventManager_GetEventData: returns the address of the record at an index.  src: reasoned name (placeholder kept)
Record* BGSStoryEventManager_GetEventData(RecordArray* array, uint32_t index)
{
    return &array->records[index];
}
}   // namespace ns_BGSStoryEventManager_GetEventData

// @f4 0x1407ed270
namespace ns_BGSStoryEventManager_GetEventIndex {
// src: PC_PDB_2019 0x1407ed270
// Shared/Events/BGSStoryEventManager.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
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
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }

protected:
    entry_type* FindImpl(const key_type& kKey) const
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
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey);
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

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T>
struct BSTSingletonImplicit
{
};

struct BGSRegisteredStoryEvent;
class BGSStoryEvent;

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
    unsigned int GetEventIndex(unsigned int auiUniqueID) const;

    BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator> RegisteredEventArray;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> RegisteredEventIDMap;
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> EventArray;
    BSSpinLock EventArrayLock;
};

unsigned int BGSStoryEventManager::GetEventIndex(unsigned int auiUniqueID) const
{
    unsigned int uiIndex;
    if (RegisteredEventIDMap.GetValue(auiUniqueID, uiIndex))
        return uiIndex;
    return 0xFFFFFFFF;
}
}   // namespace ns_BGSStoryEventManager_GetEventIndex

// @f4 0x1407ed300
namespace ns_BGSStoryEventManager_GetEventMemberIndex {
struct Elem {
    uint32_t pad;
    uint32_t key;
    uint32_t rest[4];
};
struct ElemArray {
    Elem *data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};
struct Slot {
    uint64_t pad;
    ElemArray *array;
    uint64_t rest[3];
};
struct Table {
    Slot *slots;
    int BGSStoryEventManager_GetEventMemberIndex(uint32_t index, uint32_t key);
};
int Table::BGSStoryEventManager_GetEventMemberIndex(uint32_t index, uint32_t key) {
    int result = -1;
    ElemArray *arr = slots[index].array;
    for (uint32_t i = 0; i < arr->size; ++i) {
        if (result != -1)
            break;
        if (arr->data[i].key == key)
            result = i;
    }
    return result;
}
}   // namespace ns_BGSStoryEventManager_GetEventMemberIndex

// @f4 0x1407ed350
namespace ns_BGSStoryEventManager_GetEventMemberArray {
struct BGSStoryEventManager_GetEventMemberArray_Entry
{
    uint64_t unk00;
    void*    object; // 0x08
    uint8_t  unk10[0x18];
};

// Reasoned: the object of entry i (40-byte entries at 0x00).
struct BGSStoryEventManager_GetEventMemberArray_Array
{
    void* BGSStoryEventManager_GetEventMemberArray(uint32_t index) const;
    BGSStoryEventManager_GetEventMemberArray_Entry* data;
};

void* BGSStoryEventManager_GetEventMemberArray_Array::BGSStoryEventManager_GetEventMemberArray(uint32_t index) const
{
    return data[index].object;
}
}   // namespace ns_BGSStoryEventManager_GetEventMemberArray

// @f4 0x1407ed570
namespace ns_BGSStoryEventManager_BuildDisplayStringForEvent {
extern const char string_60[];

struct Parts
{
    char text[6][260];
};

void BGSStoryEventManager_BuildDisplayStringsForEvent(void* arg0, Parts* parts, void* arg2);

void BGSStoryEventManager_BuildDisplayStringForEvent(void* arg0, char* buffer, uint32_t size, void* arg3)
{
    Parts parts;
    buffer[0] = 0;
    BGSStoryEventManager_BuildDisplayStringsForEvent(arg0, &parts, arg3);
    for (uint32_t i = 0; i < 6; ++i)
    {
        if (parts.text[i][0])
        {
            if (i)
                strcat_s(buffer, size, string_60);
            strcat_s(buffer, size, parts.text[i]);
        }
    }
}
}   // namespace ns_BGSStoryEventManager_BuildDisplayStringForEvent

// @f4 0x1407ed610
namespace ns_BGSStoryEventManager_ProcessEvents {
// src: PC_PDB_2019 0x1407ed610

class BGSStoryEvent {
public:
    uint8_t pad[0x38];
};

class BGSStoryTeller {
public:
    void AddStoryEvent(const BGSStoryEvent& aEvent);
};

extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_19;

template <class T>
class BSTSingletonImplicit {
};

class BGSRegisteredStoryEvent;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t idx) {
        return static_cast<T*>(data)[idx];
    }
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

typedef struct MemCtxGuard {
    uint32_t prev;
    MemCtxGuard(uint32_t ctx) throw() : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~MemCtxGuard() throw() {
        etMemContextS_2 = prev;
    }
} MemCtxGuard;

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> {
public:
    void ProcessEvents() throw();

    BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator> RegisteredEventArray;
    uint8_t RegisteredEventIDMap[0x30];
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> EventArray;
    BSSpinLock EventArrayLock;
};

void BGSStoryEventManager::ProcessEvents() throw() {
    MemCtxGuard guard(108);
    if (EventArray.size != 0) {
        EventArrayLock.Lock();
        for (uint32_t i = 0; i < EventArray.size; ++i) {
            BSTSingletonSDMBase_pinstanceS_19->AddStoryEvent(EventArray[i]);
        }
        EventArray.Clear();
        EventArrayLock.Unlock();
    }
}
}   // namespace ns_BGSStoryEventManager_ProcessEvents

// @f4 0x1407ed6e0
namespace ns_BGSStoryEventManager_SaveGame {
struct Stream
{
    char pad00[8];
    char* data;                 // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14

    void BGSSaveGameBuffer_ExpandBuffer(uint32_t newSize) throw();   // grow

    void Write32(const uint32_t& v)
    {
        uint32_t newSize = size + 4;
        if (newSize > capacity)
            BGSSaveGameBuffer_ExpandBuffer(newSize);
        *(uint32_t*)(data + size) = v;
        size = newSize;
    }
};

extern uint32_t BGSStoryEvent_uiNextID;

void BGSSaveGameBuffer_SaveVariableSizedValue_u_int(Stream* stream, uint32_t count) throw();

struct Elem
{
    char pad[0x38];
};

void BGSStoryEvent_SaveGame(Elem* elem, Stream* stream) throw();

struct Array
{
    Elem* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10
};

class Owner
{
public:
    void BGSStoryEventManager_SaveGame(Stream* stream);

    char pad00[0x48];
    Array items;      // 0x48
};

void Owner::BGSStoryEventManager_SaveGame(Stream* stream)
{
    uint32_t tag = BGSStoryEvent_uiNextID;
    stream->Write32(tag);
    Array* arr = &items;
    uint32_t n = arr ? items.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue_u_int(stream, n);
    size_t offset = 0;
    for (uint32_t i = 0; i < n; ++i, offset += sizeof(Elem))
        BGSStoryEvent_SaveGame((Elem*)((char*)arr->data + offset), stream);
}
}   // namespace ns_BGSStoryEventManager_SaveGame

// @f4 0x1407ed790
namespace ns_BGSStoryEventManager_LoadGame {
extern char BGSStoryEvent_uiNextID[];

struct StoryEventEntry {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
};

class BGSStoryEventArray {
public:
    bool SetSize(uint32_t size);

    StoryEventEntry* data;
    uint32_t capacity;
    uint32_t size;
};

struct StoryEventOwner {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    BGSStoryEventArray events;
};

void BGSLoadGameBuffer_LoadDataEndian(void* stream, const char* tag, uint32_t a, uint32_t b);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* stream);
void BGSStoryEvent_LoadGame(StoryEventEntry* entry, void* stream);

// BGSStoryEventManager_LoadGame: reads the event count and then each event entry from the stream.
void BGSStoryEventManager_LoadGame(StoryEventOwner* self, void* stream)
{
    BGSLoadGameBuffer_LoadDataEndian(stream, BGSStoryEvent_uiNextID, 4, 4);
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(stream);
    self->events.SetSize(count);
    if (count) {
        size_t n = count;
        size_t offset = 0;
        do {
            BGSStoryEvent_LoadGame((StoryEventEntry*)((uint8_t*)self->events.data + offset), stream);
            offset += sizeof(StoryEventEntry);
            --n;
        } while (n);
    }
}
}   // namespace ns_BGSStoryEventManager_LoadGame

// @f4 0x1407ed820
namespace ns_BGSStoryEventManager_Revert {
extern uint32_t BGSStoryEvent_uiNextID;

// Reasoned: clears the global count, and this object's count (0x58) when it has a target (0x48).
struct BGSStoryEventManager_Revert_Object
{
    void BGSStoryEventManager_Revert();

    uint8_t  unk00[0x48];
    void*    target; // 0x48
    uint8_t  unk50[8];
    uint32_t count;  // 0x58
};

void BGSStoryEventManager_Revert_Object::BGSStoryEventManager_Revert()
{
    BGSStoryEvent_uiNextID = 0;
    if (target)
        count = 0;
}
}   // namespace ns_BGSStoryEventManager_Revert

// @f4 0x1407ed840
namespace ns_BGSStoryEventManager_AddEvent {
extern __declspec(thread) int32_t etMemContextS_2; // current allocation context of this thread

struct Record
{
    uint8_t data[0x38];
};

struct RecordArray
{
    Record* records;
    uint32_t count;
    uint32_t capacity;
};

struct RecordTable
{
    uint8_t unk00[0x48];
    RecordArray array;
    uint8_t unk58[8];
    BSSpinLock lock;

    uint32_t BGSStoryEventManager_AddEvent(uint32_t key, void* extra);
};

void BSSpinLock_Lock(BSSpinLock* lock, int32_t spinCount);
uint32_t BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_Add_unsigned_int_void(RecordArray* array, uint32_t key, void* extra);
uint32_t BGSStoryEvent_AssignNextID(Record* record);

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }
    void Leave() { etMemContextS_2 = previous; }
};

inline void ReleaseLock(BSSpinLock* lock)
{
    uint32_t count = lock->lockCount;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        lock->owningThread = remaining;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Finds or creates the record for the key under the table lock and returns its value.
uint32_t RecordTable::BGSStoryEventManager_AddEvent(uint32_t key, void* extra)
{
    AllocationContextScope scope;
    scope.Enter(0x6c);
    BSSpinLock_Lock(&lock, 0);
    uint32_t index = BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_Add_unsigned_int_void(&array, key, extra);
    uint32_t result = BGSStoryEvent_AssignNextID(&array.records[index]);
    ReleaseLock(&lock);
    scope.Leave();
    return result;
}
}   // namespace ns_BGSStoryEventManager_AddEvent

// @f4 0x1407ed900
namespace ns_lambda_03687292_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_03687292_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_03687292_operator_call

// @f4 0x1407ed980
namespace ns_lambda_53d88bbd_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_53d88bbd_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(&BSTSingletonSDMBase_pinstanceS_2->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_53d88bbd_operator_call

// @f4 0x1407eda10
namespace ns_lambda_bb910095_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bb910095_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_bb910095_operator_call

// @f4 0x1407eda60
namespace ns_lambda_bb910095_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bb910095_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_bb910095_helper_func_cdecl

// @f4 0x1407edae0
namespace ns_lambda_a786b224_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_a786b224_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_a786b224_operator_call

// @f4 0x1407edb00
namespace ns_lambda_a786b224_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_a786b224_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_a786b224_helper_func_cdecl

// @f4 0x1407edbc0
namespace ns_BSTArray_ConstructItems_u_int_u_int_u_int_void {
// A record in the table walked below.
struct TableEntry {
    uint32_t id;
    uint32_t slot;
    void* links[6];
};

// The table header: its first field points at the records.
struct TableHeader {
    TableEntry* entries;
};

void BGSStoryEvent_ctor_u_int_void(TableEntry* entry, uint32_t a4, void* a5);

// Visits a run of table records, skipping an absent table position.
void BSTArray_ConstructItems_u_int_u_int_u_int_void(TableHeader* table, uint32_t first, uint32_t count, uint32_t a4, void* a5) {
    TableEntry* entry = table->entries + first;
    for (uint32_t i = 0; i < count; ++i, ++entry) {
        if (entry)
            BGSStoryEvent_ctor_u_int_void(entry, a4, a5);
    }
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_u_int_void

// @f4 0x1407edc40
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_ctor_BSStringT_char_1_DynamicMemoryManagementPol {
uint64_t BSStringT_char_1_DynamicMemoryManagementPol_Set(uint64_t, uint64_t, uint32_t);

extern unsigned char string_2[];

uint64_t BSStringT_char_1_DynamicMemoryManagementPol_ctor_BSStringT_char_1_DynamicMemoryManagementPol(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arg1, (value3 != 0) ? value3 : reinterpret_cast<uintptr_t>(string_2), 0);
    return arg1;
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_ctor_BSStringT_char_1_DynamicMemoryManagementPol

// @f4 0x1407edc80
namespace ns_BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1407edca0
namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1407edcd0
namespace ns_BGSRegisteredStoryEvent_ctor_BGSRegisteredStoryEvent {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The empty string.  src: reasoned (.rdata)
extern const char string_2[];

// A string that owns its characters.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSStringT {
public:
    BSStringT() : data(0), length(0), capacity(0) {}
    BSStringT(const BSStringT& other) : data(0), length(0), capacity(0) { BSStringT_char_1_DynamicMemoryManagementPol_Set(other.c_str(), 0); }
    BSStringT& operator=(const BSStringT& other)
    {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(other.c_str(), 0);
        return *this;
    }

    const char* c_str() const { return data ? data : string_2; }

    // BSStringT<char,-1,DynamicMemoryManagementPol>::Set  // src: modding community (Buffout 4 PDB)
    void BSStringT_char_1_DynamicMemoryManagementPol_Set(const char* text, uint64_t length);

    char* data;
    uint16_t length;
    uint16_t capacity;
};

// A story event type that scripts registered.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSRegisteredStoryEvent {
public:
    BGSRegisteredStoryEvent(BGSRegisteredStoryEvent& other);

    uint32_t eventID;
    void* keyword;
    BSStringT name;
    bool enabled;
};

// src: modding community (Buffout 4 PDB)
BGSRegisteredStoryEvent::BGSRegisteredStoryEvent(BGSRegisteredStoryEvent& other) : eventID(other.eventID), keyword(other.keyword), name(other.name), enabled(other.enabled)
{
}
}   // namespace ns_BGSRegisteredStoryEvent_ctor_BGSRegisteredStoryEvent

// @f4 0x1407edd30
namespace ns_BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_dtor {
void BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_dtor(void* apArg1)
{
    BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1407edd60
namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_dtor {
struct BGSStoryEvent;  // BGSStoryEvent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>
struct BGSStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSStoryEventArray::BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1407eddb0
namespace ns_BGSRegisteredStoryEvent_dtor {
struct Object
{
    uint8_t unknown000[0x10];
    void* allocation;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* counter);

void BGSRegisteredStoryEvent_dtor(Object* object)
{
    void* allocation = object->allocation;
    if (allocation != NULL)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(allocation, false);
        object->allocation = NULL;
    }
}
}   // namespace ns_BGSRegisteredStoryEvent_dtor

// @f4 0x1407ede50
namespace ns_BGSRegisteredStoryEvent_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

Object* BGSRegisteredStoryEvent_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    void* value3 = apArg1->m10;
    if (apArg1->m10 != 0)
    {
        void* value2 = apArg1->m10;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value = apArg1->m10;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value2 = value;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
        apArg1->m10 = 0;
        value3 = value2;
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
}   // namespace ns_BGSRegisteredStoryEvent_scalar_deleting_dtor

// @f4 0x1407edfa0
namespace ns_BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_AddUninitialized {
struct BGSRegisteredStoryEvent;  // BGSRegisteredStoryEvent

// BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator>
struct BGSRegisteredStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSRegisteredStoryEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BGSRegisteredStoryEvent) */);
}
}   // namespace ns_BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407edfe0
namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_AddUninitialized {
struct BGSStoryEvent;  // BGSStoryEvent

// BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>
struct BGSStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSStoryEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(BGSStoryEvent) */);
}
}   // namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407ee020
namespace ns_BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_Clear {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_Clear(int64_t *argument1,char argument2)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;

  if (*argument1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      destination2 = (int64_t *)(*argument1 + 0x10);
      value3 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
          }
          MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 5;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_Clear

// @f4 0x1407ee0d0
namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_Clear {
struct BGSStoryEvent;  // BGSStoryEvent

// BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>
struct BGSStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSStoryEventArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_Clear

// @f4 0x1407ee100
namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_ConstructDefaultItems {
// BGSStoryEvent (56 bytes)
struct BGSStoryEvent {
    // BGSStoryEvent::BGSStoryEvent  // src: modding community (Buffout 4 PDB)
    void BGSStoryEvent_ctor_void();

    uint8_t bytes[56];
};

// BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>
struct BGSStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BGSStoryEventArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    BGSStoryEvent* item = &static_cast<BGSStoryEvent*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->BGSStoryEvent_ctor_void();
        }
        ++item;
    }
}
}   // namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x1407ee150
namespace ns_BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_DestructItems {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);

template<class Char, int Max> class DynamicMemoryManagementPol {};
template<class Char, int Max, template<class, int> class Policy>
class BSStringT : private Policy<Char, Max> {
    Char* pString;
    unsigned short sLen, sMaxLen;
public:
    ~BSStringT() {
        Char* buffer = pString;
        if (buffer) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, false);
            pString = 0;
        }
    }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
class BGSStoryEventMember;
class BGSRegisteredStoryEvent {
    unsigned uiUniqueID;
    BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>* pMemberArray;
    BSStringT<char, -1, DynamicMemoryManagementPol> Name;
    bool bImmediate;
};

template<>
// src: PC_PDB_2019 0x1407ee150
void BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BGSRegisteredStoryEvent* items = static_cast<BGSRegisteredStoryEvent*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        items[i].~BGSRegisteredStoryEvent();
}
}   // namespace ns_BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_DestructItems

// @f4 0x1407ee200
namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_SetSize {
struct BGSStoryEvent;  // BGSStoryEvent
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>
struct BGSStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BGSStoryEventArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 56  /* sizeof(BGSStoryEvent) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 56  /* sizeof(BGSStoryEvent) */);
        }
        if (result) {
            BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_SetSize

// @f4 0x142a6af30
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryEventManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryEventManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryEventManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryEventManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryEventManager

// @f4 0x142a6af60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSStoryEventManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStoryEventManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSStoryEventManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStoryEventManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSStoryEventManager

// @f4 0x142a6af70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSStoryEventManager_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStoryEventManager_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSStoryEventManager_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStoryEventManager_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSStoryEventManager_2

// @f4 0x142a6af80
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSStoryEventManager {
extern unsigned char EmptyIdentifierSC_BGSStoryEventManager[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSStoryEventManager()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSStoryEventManager, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSStoryEventManager

// @f4 0x142bc1ec0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryEventManager {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryEventManager

// @f4 0x142bc1f20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStoryEventManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStoryEventManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStoryEventManager

// @f4 0x142bc1f30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStoryEventManager_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStoryEventManager_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSStoryEventManager_2
