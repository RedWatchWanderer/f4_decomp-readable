// Functions of bsanimation/BSBehaviorGraphSwapSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include "Setting.h"
#include "BSSpinLock.h"

// @f4 0x1416f6170
namespace ns_CompareBehaviorGraphSwapDataToSubBehaviorRoot {
struct Object;
struct Type1_8;

struct Object
{
	char pad00[0x8];
	Type1_8* p8;
};

struct Type1_8
{
	char pad00[0xc0];
	unsigned __int64 uc0;
};

unsigned char CompareBehaviorGraphSwapDataToSubBehaviorRoot(Object* apThis, unsigned __int64 auiArg1)
{
	Type1_8* v0 = apThis->p8;
	if (v0)
	{
	if (v0->uc0 == auiArg1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_CompareBehaviorGraphSwapDataToSubBehaviorRoot

// @f4 0x1416f6190
namespace ns_lambda_9f609f42_ctor {
void* lambda_9f609f42_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_lambda_9f609f42_ctor

// @f4 0x1416f61a0
namespace ns_lambda_9f609f42_operator_call {
extern "C" {
void* BShkbAnimationGraph_GetGraphTypeImpl(void* aObject);
void* BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Reserve(void* aOwner);
extern void* BShkbAnimationGraph_GraphTypeName;
}

int lambda_9f609f42_operator_call(void** aOwner, void** aObject)
{
    void* object = *aObject;
    if (object) {
        void* found = BShkbAnimationGraph_GetGraphTypeImpl(object);
        if (*(void**)found == BShkbAnimationGraph_GraphTypeName) {
            void* value = *aObject;
            void* slot = BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Reserve(*aOwner);
            if (slot) {
                *(void**)slot = value;
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_9f609f42_operator_call

// @f4 0x1416f6200
namespace ns_CalculateStateIndexLookup {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xd0];
    void* md0;
    int md8;
};

struct Object2
{
    uint8_t pad0[0x68];
    int32_t m68;
};

struct Object3
{
    int m0;
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned int m10;
};

struct Object5
{
    uint8_t pad0[0xc0];
    void* mc0;
};

Object3* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve(void*) throw();
void CalculateStateIndexLookup_BSBehaviorGraphSwapSingleton(Object4* apArg1, Object* __restrict apArg2, void* apArg3)
{
    if (apArg2)
    {
        int cur = 1;
        if (apArg2->md8 > cur)
        {
            __int64 cur2 = 8;
            int value6;
            do
            {
                Object2* sub = (Object2*)(*(void**)((uint8_t*)apArg2->md0 + cur2));
                value6 = sub->m68;
                if (value6 > 0)
                {
                    int value4 = value6;
                    Object3* result = (Object3*)BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve(apArg3);
                    if (result)
                    {
                        result->m0 = value4 - 1;
                    }
                    value6 = value4;
                }
                cur2 = cur2 + 8;
                cur = cur + 1;
            } while ((cur) < apArg2->md8);
        }
    }
    else
    {
        unsigned int cur3 = 0;
        if (apArg1->m10 > cur3)
        {
            do
            {
                Object5* sub2 = (Object5*)(((void**)apArg1->m0)[((unsigned __int64)(unsigned int)cur3) * 9 + 1]);
                if ((((void**)apArg1->m0)[((unsigned __int64)(unsigned int)cur3) * 9 + 1]) != 0 && sub2->mc0)
                {
                    Object3* result2 = (Object3*)BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve(apArg3);
                    if (result2 != 0)
                    {
                        result2->m0 = cur3;
                    }
                }
                cur3 = cur3 + 1;
            } while (((unsigned int)(cur3)) < apArg1->m10);
        }
    }
}
}   // namespace ns_CalculateStateIndexLookup

// @f4 0x1416f6c40
namespace ns_AddStateMachineTemplateToMap {
class hkbStateMachine;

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
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(const F& aFunctor) const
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


// The lambda passed to ForEach (captures the id map by reference): copy every entry into the Havok map.
struct AddToIdMapFunctor
{
    BSContainer::ForEachResult operator()(const unsigned short& arusID, hkbStateMachine* const& arpStateMachine) const
    {
        rIdToStateMachineTemplateMap.insert(arusID, arpStateMachine);
        return BSContainer::kContinue;
    }
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>& rIdToStateMachineTemplateMap;
};

struct BSTDefaultScatterTable;

// `anonymous namespace'::AddStateMachineTemplateToMap (the anonymous namespace cannot be named in a matching symbol).
// src: PC_PDB_2019 0x1416f6c40
void AddStateMachineTemplateToMap_BSBehaviorGraphSwapSingleton(const BSTHashMap<unsigned short, hkbStateMachine*, BSTDefaultScatterTable>& arStoredMap,
                   hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>& arIdToStateMachineTemplateMap)
{
    AddToIdMapFunctor kFunctor = {arIdToStateMachineTemplateMap};
    arStoredMap.ForEachImpl(kFunctor);
}
}   // namespace ns_AddStateMachineTemplateToMap

// @f4 0x1416f6d00
namespace ns_lambda_30b19b2a_operator_call {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(unsigned __int64, void*, unsigned int, unsigned __int64);

unsigned int lambda_30b19b2a_operator_call(Object* apThis, unsigned short auiArg1, unsigned __int64 auiArg2)
{
	hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(apThis->u0, hkContainerHeapAllocator_s_alloc, (unsigned short)auiArg1, auiArg2);
	return 1;
}
}   // namespace ns_lambda_30b19b2a_operator_call

// @f4 0x1416f6d40
namespace ns_lambda_cfda2a66_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_cfda2a66_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((char*)BSTSingletonSDMBase_pinstanceS + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_cfda2a66_operator_call

// @f4 0x1416f6dd0
namespace ns_lambda_f72d7ad5_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f72d7ad5_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_f72d7ad5_operator_call

// @f4 0x1416f6e20
namespace ns_lambda_f72d7ad5_helper_func_cdecl {
struct Object
{
    const void* dispatch;
    uint32_t referenceCount;
    volatile uint32_t flags;
};

struct ObjectRegistry
{
    uint8_t storage;
};

struct RegistryOwner
{
    uint8_t ownerState[0x100];
    ObjectRegistry registry;
};

extern RegistryOwner* BSTSingletonSDMBase_pinstanceS;
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(ObjectRegistry* registry, Object* object);

bool lambda_f72d7ad5_helper_func_cdecl(Object* const& entry)
{
    RegistryOwner* owner = BSTSingletonSDMBase_pinstanceS;
    Object* object = entry;
    const uint32_t state = object->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(&owner->registry, object);
        (void)object->flags;
    }
    return true;
}
}   // namespace ns_lambda_f72d7ad5_helper_func_cdecl

// @f4 0x1416f6e80
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Add_int {
struct Result0;
struct Object;

struct Result0
{
	unsigned int u0;
};

struct Object
{
	char pad00[0x38];
	unsigned int u38;
};

Result0* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve();

unsigned int BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Add_int(Object* apThis, unsigned int auiArg1)
{
	Result0* r0 = BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve();
	Result0* v0 = r0;
	if (v0)
	{
	v0->u0 = (unsigned int)auiArg1;
	}
	return apThis->u38 - 1;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Add_int

// @f4 0x1416f6eb0
namespace ns_BSTObjectArena_Add_BShkbAnimationGraph {
uint64_t BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Reserve();

uint32_t BSTObjectArena_Add_BShkbAnimationGraph(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Reserve();
    if (callResult1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return (value2 - 1);
    }
    *reinterpret_cast<uint64_t*>(callResult1) = arg2;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    return (value3 - 1);
}
}   // namespace ns_BSTObjectArena_Add_BShkbAnimationGraph

// @f4 0x1416f6ee0
namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Add_SubgraphHandle {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// A BSTSmallArray with 32 bytes of local storage.
struct Unknown_SmallArray {
    Unknown_SmallArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint64_t local[4];
    };
    BSTArrayBase base;
};

// Identifies a loaded behavior subgraph.  src: PC_PDB_2019 SubgraphHandle
struct SubgraphHandle {
    uint64_t ulHandle;
};

namespace {

// A behavior graph waiting to be swapped in.  src: PC_PDB_2019 (anonymous namespace)::BehaviorGraphSwapData (name)
struct BehaviorGraphSwapData {
    BehaviorGraphSwapData(SubgraphHandle aHandle) : Handle(aHandle), unk08(nullptr), unk40(false), unk41(false) {}

    SubgraphHandle Handle;
    void* unk08;
    Unknown_SmallArray unk10;
    bool unk40;
    bool unk41;
};

} // namespace

// BSTArray<(anonymous namespace)::BehaviorGraphSwapData, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout)
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<(anonymous namespace)::BehaviorGraphSwapData, BSTArrayHeapAllocator>::Add<SubgraphHandle>.
    // src: PC_PDB_2019 0x1416f6ee0
    uint32_t BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Add_SubgraphHandle(SubgraphHandle aP0);
};

uint32_t Unknown_Array::BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Add_SubgraphHandle(SubgraphHandle aP0)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BehaviorGraphSwapData));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<BehaviorGraphSwapData*>(data) + index) BehaviorGraphSwapData(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Add_SubgraphHandle

// @f4 0x1416f6f80
namespace ns_IDDQueueCollection_AddToQueue_BSBehaviorGraphSwapSingleton {
class Object;
struct Arg2;

class Object
{

public:
	virtual unsigned char V0();
};

struct Member80_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0x80];
	Member80_Arg2 k80;
};

extern __declspec(thread) unsigned int etMemContextS_2;
void QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Push(void*, unsigned __int64);
void CleanupQueue_CleanupNow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData(Arg2*, unsigned __int64);

void IDDQueueCollection_AddToQueue_BSBehaviorGraphSwapSingleton(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	unsigned char r0 = apThis->V0();
	if ((unsigned char)r0)
	{
	unsigned int v0 = etMemContextS_2;
	etMemContextS_2 = 0x73;
	QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Push(&apArg2->k80, auiArg1);
	etMemContextS_2 = v0;
	return;
	}
	CleanupQueue_CleanupNow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData(apArg2, auiArg1);
}
}   // namespace ns_IDDQueueCollection_AddToQueue_BSBehaviorGraphSwapSingleton

// @f4 0x1416f7080
namespace ns_BSTArray_ConstructItems_u_int_u_int_SubgraphHandle {
extern void BSTArrayBase_ctor(BSTArrayBase*) throw();

struct SubgraphHandle { unsigned __int64 value; };

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    template<class P0> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0);
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
public:
    BSTSmallArrayHeapAllocator() : capacityAndLocalFlag(0x80000000u) {}
};

namespace {
    struct BehaviorGraphSwapData {
        SubgraphHandle handle;
        unsigned __int64 graph;
        BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<32>> entries;
        unsigned short state;
        explicit BehaviorGraphSwapData(SubgraphHandle handle) : handle(handle), graph(0), state(0) {}
    };
}

template<> template<>
// src: PC_PDB_2019 0x1416f7080
void BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>::ConstructItems<SubgraphHandle>(
    unsigned aiStartIndex, unsigned aiCount, SubgraphHandle aP0)
{
    BehaviorGraphSwapData* next = static_cast<BehaviorGraphSwapData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BehaviorGraphSwapData(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_SubgraphHandle

// @f4 0x1416f7190
namespace ns_Find_BSBehaviorGraphSwapSingleton {
struct Entry
{
    char data[0x48];
};

struct EntryArray
{
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad;
    uint32_t size;              // 0x10
};

typedef bool (*Predicate)(Entry* entry, void* key);

uint32_t Find_BSBehaviorGraphSwapSingleton(EntryArray* array, void* key, uint32_t start, Predicate pred)
{
    uint32_t result = 0xFFFFFFFF;
    uint32_t size = array->size;
    for (uint32_t i = start; i < size && result == 0xFFFFFFFF; ++i)
    {
        Entry* base = array->data;
        if (pred(&base[i], key))
            result = i;
    }
    return result;
}
}   // namespace ns_Find_BSBehaviorGraphSwapSingleton

// @f4 0x1416f7200
namespace ns_Find_BSBehaviorGraphSwapSingleton_2 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

namespace {
struct BehaviorGraphSwapData {
    unsigned char graphData[72];
};
}

template<class T, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x1416f7200
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

typedef bool SwapPredicate(const BehaviorGraphSwapData&, unsigned __int64);
template unsigned Find<BehaviorGraphSwapData, SwapPredicate, BSTArrayHeapAllocator, unsigned __int64>(
    const BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>&, const unsigned __int64&, unsigned, SwapPredicate&);
}   // namespace ns_Find_BSBehaviorGraphSwapSingleton_2

// @f4 0x1416f7270
namespace ns_Find_BSBehaviorGraphSwapSingleton_3 {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

namespace {
struct BehaviorGraphSwapData {
    unsigned char graphData[72];
};
}

template<class T, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x1416f7270
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

typedef bool SwapPredicate(const BehaviorGraphSwapData&, unsigned __int64);
template unsigned Find<BehaviorGraphSwapData, SwapPredicate, BSTArrayHeapAllocator, unsigned __int64>(
    const BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>&, const unsigned __int64&, unsigned, SwapPredicate&);
}   // namespace ns_Find_BSBehaviorGraphSwapSingleton_3

// @f4 0x1416f7400
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_30b19b2a {
class hkbStateMachine;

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
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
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


// The lambda passed to ForEach (captures the id map by reference): copy every entry into the Havok map.
struct AddToIdMapFunctor
{
    BSContainer::ForEachResult operator()(const unsigned short& arusID, hkbStateMachine* const& arpStateMachine) const
    {
        rIdToStateMachineTemplateMap.insert(arusID, arpStateMachine);
        return BSContainer::kContinue;
    }
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>& rIdToStateMachineTemplateMap;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<AddToIdMapFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x1416f7400
void BSTScatterTableBase_ForEachImpl_lambda_30b19b2a(const TargetTable* apTable, const AddToIdMapFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_30b19b2a

// @f4 0x1416f74b0
namespace ns_BSTScatterTableKernel_GetAt_BSBehaviorGraphSwapSingleton {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BSBehaviorGraphSwapSingleton(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(context, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSBehaviorGraphSwapSingleton

// @f4 0x1416f75e0
namespace ns_hkMemoryAllocator_bufAlloc_int {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc_int(Object* object, int& value)
{
    int scaled = value * 4;
    void* result = object->unknown018(&scaled);
    value = scaled / 4;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_int

// @f4 0x1416f76e0
namespace ns_BSTArray_ctor_BSBehaviorGraphSwapSingleton {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_BSBehaviorGraphSwapSingleton(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_BSBehaviorGraphSwapSingleton

// @f4 0x1416f7710
namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_ctor

// @f4 0x1416f7750
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_ctor {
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

void* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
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
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1416f7790
namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_ctor {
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

void* BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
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
}   // namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1416f78d0
namespace ns_BSTSmallArray_BSTTuple_hkbBehaviorGraph_SymbolMapCollection_1_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BSTTuple_hkbBehaviorGraph_SymbolMapCollection_1_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_BSTTuple_hkbBehaviorGraph_SymbolMapCollection_1_ctor

// @f4 0x1416f7910
namespace ns_BSTTuple_hkbBehaviorGraph_SymbolMapCollection_ctor {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void SymbolMapCollection_ctor_SymbolMapCollection(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* BSTTuple_hkbBehaviorGraph_SymbolMapCollection_ctor(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    SymbolMapCollection_ctor_SymbolMapCollection(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace ns_BSTTuple_hkbBehaviorGraph_SymbolMapCollection_ctor

// @f4 0x1416f7960
namespace ns_CleanupQueue_ctor_BSBehaviorGraphSwapSingleton {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const IGCQueue_vftable;   // IGCQueue vftable
extern const void* const CleanupQueue_vftable_8;   // CleanupQueue vftable
extern void* BSTSingletonSDMBase_pinstanceS_329;               // singleton instance
extern void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;               // queue collection

struct ItemQueue { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_BSBehaviorGraphSwapSingleton(ItemQueue* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase { char pad[0x78]; };

struct OverflowList
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow
{
    ItemQueue itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_BSBehaviorGraphSwapSingleton(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase singleton;
    QueueWithOverflow queue;

    CleanupQueue_140d261c0* CleanupQueue_ctor_BSBehaviorGraphSwapSingleton();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::CleanupQueue_ctor_BSBehaviorGraphSwapSingleton()
{
    vtable = &IGCQueue_vftable;
    SingletonBase* base = &singleton;
    BSTSingletonSDMBase_pinstanceS_329 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &CleanupQueue_vftable_8;
    queue.Init();
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
    return this;
}
}   // namespace ns_CleanupQueue_ctor_BSBehaviorGraphSwapSingleton

// @f4 0x1416f7a20
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSBehaviorGraphSwapSingleton {
void BSTLocklessQueue_ObjQueueBase_ctor_BSBehaviorGraphSwapSingleton(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSBehaviorGraphSwapSingleton(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSBehaviorGraphSwapSingleton(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSBehaviorGraphSwapSingleton

// @f4 0x1416f7a40
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSBehaviorGraphSwapSingleton {
struct GlobalTransitionDataQueueItem {
    void* object;

    GlobalTransitionDataQueueItem() : object(0) {}
};

struct GlobalTransitionDataPointerQueue {
    GlobalTransitionDataQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    GlobalTransitionDataPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData(GlobalTransitionDataPointerQueue* queue, GlobalTransitionDataQueueItem* item);

// src: Reasoned from the GlobalTransitionDataQueuePolicy caller and the BSTLocklessQueue object layout.
struct GlobalTransitionDataObjectQueue {
    GlobalTransitionDataQueueItem data[64];
    GlobalTransitionDataPointerQueue queued;
    GlobalTransitionDataPointerQueue free;

    GlobalTransitionDataObjectQueue();
};

GlobalTransitionDataObjectQueue::GlobalTransitionDataObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData(&free, &data[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSBehaviorGraphSwapSingleton

// @f4 0x1416f7c50
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSBehaviorGraphSwapSingleton {
// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>
// src: PDB 1.10.155
struct GlobalTransitionDataQueue
{
    void* QueueA[128];             // 0x000
    unsigned int uiQueueStart;     // 0x400
    unsigned char pad_0x404[0x7C]; // 0x404
    unsigned int uiQueueFetched;   // 0x480
    unsigned char pad_0x484[0x7C]; // 0x484
    unsigned int uiQueueEnd;       // 0x500
    unsigned char pad_0x504[0x7C]; // 0x504
    unsigned int uiQueueAlloced;   // 0x580
};

// memset  // src: PDB 1.10.155
void memset_2(__int64, int, int);

// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>::
// PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>  // src: PDB 1.10.155
GlobalTransitionDataQueue* BSTLocklessQueue_PtrMultiProdCons_ctor_BSBehaviorGraphSwapSingleton(GlobalTransitionDataQueue* queue)
{
    memset_2((__int64)queue, 0, 0x400);
    queue->uiQueueStart = 0;
    queue->uiQueueEnd = 0;
    queue->uiQueueFetched = 0;
    queue->uiQueueAlloced = 0;
    return queue;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSBehaviorGraphSwapSingleton

// @f4 0x1416f7c90
namespace ns_QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_BSBehaviorGraphSwapSingleton(void* self);

struct _1416f7c90_Base {
    _1416f7c90_Base() { BSTLocklessQueue_ObjQueueBase_ctor_BSBehaviorGraphSwapSingleton(this); }
    uint8_t pad[0xe00];
};

struct _1416f7c90_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _1416f7c90_Lock() : threadId(0), lockCount(0) {}
};

struct _1416f7c90_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _1416f7c90_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _1416f7c90_Cls : public _1416f7c90_Base {
public:
    // src: reasoned name
    _1416f7c90_Cls();
private:
    _1416f7c90_Lock lock_;
    _1416f7c90_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_1416f7c90_Cls::_1416f7c90_Cls() : _1416f7c90_Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_ctor

// @f4 0x1416f8050
namespace ns_BShkbAnimationGraphSwapData_ctor {
extern void BSTArrayBase_ctor(uint64_t);
extern void BSTArrayHeapAllocator_ctor(void);

struct SwapDataFields {
  uint64_t field18;
  uint64_t field20;
  uint64_t field28;
};

int64_t BShkbAnimationGraphSwapData_ctor(int64_t argument1,uint64_t argument2)
{
  BSTArrayHeapAllocator_ctor();
  BSTArrayBase_ctor((uint64_t)(argument1 + 0x10));
  SwapDataFields* fields = (SwapDataFields*)(argument1 + 0x18);
  uint64_t* tail = (uint64_t*)(argument1 + 0x28);
  fields->field18 = 0;
  fields->field20 = 0;
  *tail = argument2;
  return argument1;
}
}   // namespace ns_BShkbAnimationGraphSwapData_ctor

// @f4 0x1416f8090
namespace ns_BehaviorGraphSwapData_ctor {
// Initialises the base record.  src: reasoned name
extern "C" void BSTArrayBase_ctor(void* aField);

// The object being constructed.  src: reasoned name
struct Self
{
    void* m_p0;                  // 0x00
    void* m_p8;                  // 0x08
    unsigned int m_u10;          // 0x10
    char pad014[0x24];
    char m_a38[0x08];            // 0x38
    unsigned char m_b40;         // 0x40
    unsigned char m_b41;         // 0x41
};

// Initialises the object from the source record.
// src: reasoned name
Self* BehaviorGraphSwapData_ctor(Self* self, void* a2)
{
    void* value = *(void**)a2;
    self->m_p8 = NULL;
    void** p0 = &self->m_p0;
    *p0 = value;
    self->m_u10 = 0x80000000;
    BSTArrayBase_ctor(self->m_a38);
    self->m_b40 = 0;
    self->m_b41 = 0;
    return self;
}
}   // namespace ns_BehaviorGraphSwapData_ctor

// @f4 0x1416f8320
namespace ns_SymbolMapCollection_ctor_SymbolMapCollection {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* SymbolMapCollection_ctor_SymbolMapCollection(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        HkAddReference(apArg2->m0);
    }
    apArg1->m0 = apArg2->m0;
    if (apArg2->m8 != 0)
    {
        HkAddReference(apArg2->m8);
    }
    apArg1->m8 = apArg2->m8;
    if (apArg2->m10 != 0)
    {
        HkAddReference(apArg2->m10);
    }
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace ns_SymbolMapCollection_ctor_SymbolMapCollection

// @f4 0x1416f83e0
namespace ns_SymbolMapCollection_ctor_void {
struct BufferEntry;

struct BufferRange
{
    BufferEntry* begin;
    BufferEntry* end;
    BufferEntry* capacityEnd;

    BufferRange* SymbolMapCollection_ctor_void();
};

BufferRange* BufferRange::SymbolMapCollection_ctor_void()
{
    begin = 0;
    end = 0;
    capacityEnd = 0;
    return this;
}
}   // namespace ns_SymbolMapCollection_ctor_void

// @f4 0x1416f8400
namespace ns_hkbSymbolIdMap_ctor {
struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	volatile unsigned __int64 u10;
	volatile unsigned int u18;
	volatile unsigned int u1c;
	volatile unsigned __int64 u20;
	volatile unsigned int u28;
	volatile unsigned int u2c;
};
extern void* hkbSymbolIdMap_vftable[];

Object* hkbSymbolIdMap_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = hkbSymbolIdMap_vftable;
	apThis->u1c = 0x80000000;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u2c = 0xffffffff;
	return apThis;
}
}   // namespace ns_hkbSymbolIdMap_ctor

// @f4 0x1416f8440
namespace ns_BSTArray_dtor_BSBehaviorGraphSwapSingleton {
// src: PC_PDB_2019 0x1416f8440
// BSTArray<BSTTuple<const hkbBehaviorGraph*, (anonymous)::SymbolMapCollection>, BSTSmallArrayHeapAllocator<32> >
// ::~BSTArray() (BSAnimation/BSBehaviorGraphSwapSingleton.cpp): destroys the elements, frees the storage and the
// BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

class hkbBehaviorGraph;

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// The swap singleton's symbol map set (anonymous namespace in the original; its destructor is SymbolMapCollection_dtor).
struct SymbolMapCollection1416f8440
{
    ~SymbolMapCollection1416f8440() { SymbolMapCollection_dtor(); }
    void SymbolMapCollection_dtor();

    char data[0x18];
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<BSTTuple<const hkbBehaviorGraph*, SymbolMapCollection1416f8440>, BSTSmallArrayHeapAllocator<32> >;
}   // namespace ns_BSTArray_dtor_BSBehaviorGraphSwapSingleton

// @f4 0x1416f84c0
namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_dtor {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class Array_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_dtor : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~Array_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_dtor() throw();

    void BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems(uint32_t first, uint32_t count) throw();
};

Array_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_dtor::~Array_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_dtor() throw()
{
    if (data)
    {
        BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems(0, size);
        Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_dtor

// @f4 0x1416f8520
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_dtor {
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
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x1416f8640
namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_dtor {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x1416f8760
namespace ns_BSTObjectArena_dtor_BSBehaviorGraphSwapSingleton {
struct BSTObjectArenaHeapAlloc {
	void Deallocate(void* apBlock) const;
};

struct hkbBehaviorGraph {
	class GlobalTransitionData : public hkReferencedObject {};
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
	struct Page {
		T items[N];
		Page* next;
	};
	Page* head;
	Page** nextLink;
	Page* tail;
	Page* freePages;
	T* pEnd;
	T* pBegin;
	unsigned size;

	~BSTObjectArena();

	__forceinline void PopPage()
	{
		Page* n = head->next;
		if (head == tail) {
			pEnd = 0;
			pBegin = 0;
			nextLink = &head;
			tail = 0;
		} else {
			pBegin = reinterpret_cast<T*>(n);
		}
		this->Deallocate(head);
		head = n;
	}
	__forceinline void Clear()
	{
		for (; size; --size) {
			pBegin->~T();
			++pBegin;
			if (pBegin >= head->items + N)
				PopPage();
		}
		while (head)
			PopPage();
		nextLink = &head;
		tail = 0;
		pEnd = 0;
		pBegin = 0;
	}
};

typedef BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256> GlobalTransitionArena;

// src: PC_PDB_2019 0x1416f8760
template <>
GlobalTransitionArena::~BSTObjectArena()
{
	Clear();
	while (freePages) {
		Page* n = freePages->next;
		this->Deallocate(freePages);
		freePages = n;
	}
}
}   // namespace ns_BSTObjectArena_dtor_BSBehaviorGraphSwapSingleton

// @f4 0x1416f8ae0
namespace ns_QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_dtor {
// QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_dtor: runs BSTObjectArena_dtor_BSBehaviorGraphSwapSingleton on its part at +0xE08, then BSTLocklessQueue_ObjQueueBase_dtor_BSBehaviorGraphSwapSingleton on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void BSTObjectArena_dtor_BSBehaviorGraphSwapSingleton();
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
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t unkB70;  // B70
    uint64_t unkB78;  // B78
    uint64_t unkB80;  // B80
    uint64_t unkB88;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t unkBC8;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t unkBD8;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t unkC00;  // C00
    uint64_t unkC08;  // C08
    uint64_t unkC10;  // C10
    uint64_t unkC18;  // C18
    uint64_t unkC20;  // C20
    uint64_t unkC28;  // C28
    uint64_t unkC30;  // C30
    uint64_t unkC38;  // C38
    uint64_t unkC40;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint64_t unkC58;  // C58
    uint64_t unkC60;  // C60
    uint64_t unkC68;  // C68
    uint64_t unkC70;  // C70
    uint64_t unkC78;  // C78
    uint64_t unkC80;  // C80
    uint64_t unkC88;  // C88
    uint64_t unkC90;  // C90
    uint64_t unkC98;  // C98
    uint64_t unkCA0;  // CA0
    uint64_t unkCA8;  // CA8
    uint64_t unkCB0;  // CB0
    uint64_t unkCB8;  // CB8
    uint64_t unkCC0;  // CC0
    uint64_t unkCC8;  // CC8
    uint64_t unkCD0;  // CD0
    uint64_t unkCD8;  // CD8
    uint64_t unkCE0;  // CE0
    uint64_t unkCE8;  // CE8
    uint64_t unkCF0;  // CF0
    uint64_t unkCF8;  // CF8
    uint64_t unkD00;  // D00
    uint64_t unkD08;  // D08
    uint64_t unkD10;  // D10
    uint64_t unkD18;  // D18
    uint64_t unkD20;  // D20
    uint64_t unkD28;  // D28
    uint64_t unkD30;  // D30
    uint64_t unkD38;  // D38
    uint64_t unkD40;  // D40
    uint64_t unkD48;  // D48
    uint64_t unkD50;  // D50
    uint64_t unkD58;  // D58
    uint64_t unkD60;  // D60
    uint64_t unkD68;  // D68
    uint64_t unkD70;  // D70
    uint64_t unkD78;  // D78
    uint64_t unkD80;  // D80
    uint64_t unkD88;  // D88
    uint64_t unkD90;  // D90
    uint64_t unkD98;  // D98
    uint64_t unkDA0;  // DA0
    uint64_t unkDA8;  // DA8
    uint64_t unkDB0;  // DB0
    uint64_t unkDB8;  // DB8
    uint64_t unkDC0;  // DC0
    uint64_t unkDC8;  // DC8
    uint64_t unkDD0;  // DD0
    uint64_t unkDD8;  // DD8
    uint64_t unkDE0;  // DE0
    uint64_t unkDE8;  // DE8
    uint64_t unkDF0;  // DF0
    uint64_t unkDF8;  // DF8
    uint64_t unkE00;  // E00
    Inner part;  // E08

    void BSTLocklessQueue_ObjQueueBase_dtor_BSBehaviorGraphSwapSingleton();
    void QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_dtor();
};

void Object::QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_dtor()
{
    part.BSTObjectArena_dtor_BSBehaviorGraphSwapSingleton();
    BSTLocklessQueue_ObjQueueBase_dtor_BSBehaviorGraphSwapSingleton();
}
}   // namespace ns_QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_dtor

// @f4 0x1416f8b10
namespace ns_hkArray_hkbBehaviorGraph_StateMachineInfo_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 48-byte array element; its fields are not used here.
struct hkArrayElement {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // container heap allocator

template <typename T>
struct hkArray {
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: reasoned name (hkArray::clearAndDeallocate with the container heap, 48-byte element)
void hkArray_ClearAndDeallocate(hkArray<hkArrayElement>* array)
{
    array->_clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
}
}   // namespace ns_hkArray_hkbBehaviorGraph_StateMachineInfo_hkContainerHeapAllocator_dtor

// @f4 0x1416f8b80
namespace ns_hkPointerMap_dtor_BSBehaviorGraphSwapSingleton {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_dtor_BSBehaviorGraphSwapSingleton(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_BSBehaviorGraphSwapSingleton

// @f4 0x1416f8bb0
namespace ns_hkPointerMap_dtor_BSBehaviorGraphSwapSingleton_2 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_dtor_BSBehaviorGraphSwapSingleton_2(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_BSBehaviorGraphSwapSingleton_2

// @f4 0x1416f8be0
namespace ns_hkPointerMap_hkbStateMachine_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_hkbStateMachine_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_hkbStateMachine_int_hkContainerHeapAllocator_dtor

// @f4 0x1416f8c10
namespace ns_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_dtor_BSBehaviorGraphSwapSingleton {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_dtor_BSBehaviorGraphSwapSingleton

// @f4 0x1416f8c70
namespace ns_hkRefPtr_SubGraphCharacterPropertySymbolMap_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_SubGraphCharacterPropertySymbolMap_dtor

// @f4 0x1416f8cd0
namespace ns_hkRefPtr_SubGraphEventSymbolMap_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_SubGraphEventSymbolMap_dtor

// @f4 0x1416f8d30
namespace ns_hkRefPtr_SubGraphVariableSymbolMap_dtor {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_SubGraphVariableSymbolMap_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_hkRefPtr_SubGraphVariableSymbolMap_dtor

// @f4 0x1416f8d90
namespace ns_hkRefPtr_hkbStateMachine_dtor {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hkbStateMachine_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkbStateMachine_dtor

// @f4 0x1416f8df0
namespace ns_BShkbAnimationGraphSwapData_dtor {
union RefCountWord {
    volatile long m_packed;
    struct {
        uint16_t m_count;
        uint16_t m_valid;
    };
};
class RefCounted {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
    RefCountWord m_word;
};
struct ManagedArray {
    BSTArrayHeapAllocator m_alloc;
    BSTArrayBase m_base;
    RefCounted* m_p18;
    RefCounted* m_p20;
};
extern "C" void BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems(void* array, uint32_t begin, uint32_t count);
extern "C" void BSTArrayBase_dtor(void* base);
extern "C" void BSTArrayHeapAllocator_dtor(void* allocator);

static __forceinline short DecrementRef(RefCountWord* word)
{
    long old, nw;
    do {
        old = word->m_packed;
        nw = (old & 0xFFFF0000l) | ((old - 1) & 0xFFFFl);
    } while (_InterlockedCompareExchange(&word->m_packed, nw, old) != old);
    return (short)(uint16_t)nw;
}

// Releases the two pointers and destroys the array.  src: reasoned name
void DestroyManagedArray(ManagedArray* self)
{
    RefCounted*& slot20 = self->m_p20;
    RefCounted* p20 = slot20;
    if (p20 != NULL && p20->m_word.m_valid != 0) {
        if (DecrementRef(&p20->m_word) == 0)
            p20->Release();
    }
    slot20 = NULL;

    RefCounted*& slot18 = self->m_p18;
    RefCounted* p18 = slot18;
    if (p18 != NULL && p18->m_word.m_valid != 0) {
        if (DecrementRef(&p18->m_word) == 0)
            p18->Release();
    }
    slot18 = NULL;

    if (self->m_alloc.data != NULL) {
        BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems(self, 0, self->m_base.size);
        self->m_alloc.Deallocate();
        self->m_base.size = 0;
    }
    BSTArrayBase_dtor(&self->m_base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BShkbAnimationGraphSwapData_dtor

// @f4 0x1416f8ed0
namespace ns_BehaviorGraphSwapData_dtor {
uint64_t BSSubBehaviorGraphSingleton_RemoveSubGraph(uint64_t, uint64_t);
uint64_t BSTArray_dtor_BSBehaviorGraphSwapSingleton(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_328;

uint64_t BehaviorGraphSwapData_dtor(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x40);
    if (value61 > 0) {
        const uint64_t value241 = BSTSingletonSDMBase_pinstanceS_328;
        const uint64_t callResult311 = BSSubBehaviorGraphSingleton_RemoveSubGraph(value241, arg1);
    } else {
        const uint8_t value151 = *reinterpret_cast<const uint8_t*>(arg1 + 0x41);
        if (!(value151 == 0)) {
            const uint64_t value241 = BSTSingletonSDMBase_pinstanceS_328;
            const uint64_t callResult311 = BSSubBehaviorGraphSingleton_RemoveSubGraph(value241, arg1);
        }
    }
    return BSTArray_dtor_BSBehaviorGraphSwapSingleton(arg1 + 0x10);
}
}   // namespace ns_BehaviorGraphSwapData_dtor

// @f4 0x1416fa0b0
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Begin_void {
struct ChunkedQueueOwner;

// Position in a chunked queue; a position without an owner is a raw chunk cursor.
struct ChunkedQueueCursor {
    explicit ChunkedQueueCursor(uint8_t* position) : position(position), owner(nullptr) {}
    ChunkedQueueCursor(uint8_t* position, ChunkedQueueOwner* owner) : position(owner ? position : nullptr), owner(owner) {}
    ChunkedQueueCursor(const ChunkedQueueCursor& other) : position(other.position), owner(other.owner) {}

    uint8_t* position;
    ChunkedQueueOwner* owner;
};

struct ChunkedQueue {
    ChunkedQueueCursor Begin();

    // The read position; at the end of the first chunk it moves on to the linked chunk.
    uint8_t* HeadPosition() const
    {
        uint8_t* position = head;
        if (firstChunk) {
            uint8_t** link = reinterpret_cast<uint8_t**>(firstChunk + 0x80);
            if (position >= reinterpret_cast<uint8_t*>(link) && *link) {
                position = *link;
            }
        }
        return position;
    }

    uint8_t unknown00[0x8];
    ChunkedQueueOwner* owner;
    uint8_t unknown10[0x8];
    uint8_t* firstChunk;
    uint8_t unknown20[0x8];
    uint8_t* head;
    uint8_t* tail;
};

// src: reasoned name (cursor at the queue's current position; when empty, steps past a full first chunk)
ChunkedQueueCursor ChunkedQueue::Begin()
{
    return tail == head ? ChunkedQueueCursor(HeadPosition()) : ChunkedQueueCursor(tail, owner);
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Begin_void

// @f4 0x1416fa120
namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Begin_void {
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
Cursor* BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Begin_void(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Begin_void

// @f4 0x1416fa210
namespace ns_CleanupQueue_CleanNextItem_BSBehaviorGraphSwapSingleton {
// src: PC_PDB_2019 0x141719aa0

class hkbBehaviorGraph;

class BSTSmartPointerHavokRefCount {};

union RefCountWord {
    uint32_t value;
    struct Halves {
        uint16_t count;
        uint16_t lockFlag;
    } halves;
};

typedef volatile long InterlockedLong;

class hkbBehaviorGraphImpl {
public:
    void** vtable;
    RefCountWord refCount;
};

template <class T, class Policy>
struct BSTSmartPointer {
    T* pPtr;

    void release()
    {
        hkbBehaviorGraphImpl* graph = reinterpret_cast<hkbBehaviorGraphImpl*>(pPtr);
        if (graph != 0 && graph->refCount.halves.lockFlag != 0) {
            uint32_t newCount = 0;
            for (;;) {
                const uint32_t oldCount = graph->refCount.value;
                newCount = (((oldCount - 1) ^ oldCount) & 0xffffu) ^ oldCount;
                if (_InterlockedCompareExchange(reinterpret_cast<InterlockedLong*>(&graph->refCount.value),
                                                static_cast<long>(newCount), static_cast<long>(oldCount))
                    == static_cast<long>(oldCount))
                    break;
            }
            if ((newCount & 0xffffu) == 0) {
                typedef void(__fastcall* DestroyFn)(hkbBehaviorGraphImpl*);
                hkbBehaviorGraphImpl* target = reinterpret_cast<hkbBehaviorGraphImpl*>(pPtr);
                (reinterpret_cast<DestroyFn>(target->vtable[3]))(target);
            }
        }
    }
};

template <class T, size_t N>
struct QueueWithOverflow {};

class CleanupQueue {
public:
    uint8_t padding[128];
    QueueWithOverflow<BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount>, 64> ItemQueue;

    bool CleanNextItem();
};

bool QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Pop(void* queue, void* item);

// src: PC_PDB_2019 0x141719aa0
bool CleanupQueue_CleanNextItem_BSBehaviorGraphSwapSingleton(CleanupQueue* self)
{
    BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> topItem;
    topItem.pPtr = 0;
    const bool popped = QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Pop(&self->ItemQueue, &topItem);
    topItem.release();
    return popped;
}
}   // namespace ns_CleanupQueue_CleanNextItem_BSBehaviorGraphSwapSingleton

// @f4 0x1416fa2a0
namespace ns_CleanupQueue_CleanupNow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

class hkbBehaviorGraph {
public:
    class GlobalTransitionData : public hkReferencedObject {
    };
};

// The no-op policies of a cleanup queue.
class DoNothingCleanupPolicy {
public:
    template <class T> void Cleanup(T& arItem) {}
};
class DoNothingProcessPolicy {
public:
    template <class T> void Process(T& arItem) {}
};
class DoNothingPostCleanupPolicy {
public:
    void PostCleanup() {}
};

namespace {
// The queue policy of the behavior-graph swap singleton: its items are global transition data.
struct GlobalTransitionDataQueuePolicy {
    typedef hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> ItemType;
};
}

// A queue of items to clean up later, built from four policies.
template <class QueuePolicy, class CleanupPolicy, class ProcessPolicy, class PostCleanupPolicy>
class CleanupQueue {
public:
    typedef typename QueuePolicy::ItemType ItemType;

    ProcessPolicy ItemProcessPolicy;
    PostCleanupPolicy ItemPostCleanupPolicy;

private:
    void CleanupNow(const ItemType& aItem);
    __declspec(nothrow) __forceinline void ProcessItem(const ItemType& aItem)
    {
        // An empty item that is then assigned, not a copy: the assignment's release of the old (null) pointer is
        // what leaves the game's padding before the pointer is stored.
        ItemType aprocessedItem;
        aprocessedItem = aItem;
        ItemType& rItem = aprocessedItem;
        ItemProcessPolicy.Process(rItem);
    }
};

// src: PC_PDB_2019 0x1416fa2a0
template <class QueuePolicy, class CleanupPolicy, class ProcessPolicy, class PostCleanupPolicy>
void CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy>::CleanupNow(const ItemType& aItem)
{
    MemoryContextScope Context(0x73);
    ProcessItem(aItem);
}

template class CleanupQueue<GlobalTransitionDataQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>;
}   // namespace ns_CleanupQueue_CleanupNow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData

// @f4 0x1416fa370
namespace ns_BSTArray_Clear_BSBehaviorGraphSwapSingleton {
struct ReferencedObject;
struct EntryReferences
{
    ReferencedObject* first;
    ReferencedObject* second;
    ReferencedObject* third;
};

struct ReferenceEntry
{
    uint64_t key;
    EntryReferences references;
};

union ReferenceStorage
{
    ReferenceEntry inlineEntry;
    ReferenceEntry* allocation;
};

struct ReferenceArray
{
    uint32_t capacityAndFlags;
    ReferenceStorage storage;
    uint32_t count;

    ReferenceEntry* Data(uint32_t usesInlineStorage)
    {
        ReferenceEntry* data = &storage.inlineEntry;
        if (!usesInlineStorage)
            data = storage.allocation;
        return data;
    }
};

void SymbolMapCollection_dtor(EntryReferences* references);
void BSTSmallArrayHeapAllocatorCore_Deallocate(ReferenceArray* array);

void BSTArray_Clear_BSBehaviorGraphSwapSingleton(ReferenceArray* array, bool releaseStorage)
{
    const uint32_t usesInlineStorage = array->capacityAndFlags >> 31;
    if (array->Data(usesInlineStorage))
    {
        const uint32_t count = array->count;
        ReferenceEntry* entry = array->Data(usesInlineStorage);
        if (count)
        {
            size_t remaining = count;
            do
            {
                SymbolMapCollection_dtor(&entry->references);
                ++entry;
            }
            while (--remaining);
        }
        if (releaseStorage)
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->count = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSBehaviorGraphSwapSingleton

// @f4 0x1416fa400
namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Clear {
// BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Clear: empties a heap array: when it has a buffer, destroys its elements (BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems over the whole
// range), gives the buffer back when asked, and sets the size to 0. The array uses include/ BSTArray.h; the owning
// struct is a private stand-in in own words.

struct ElementArray
{
    void BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Clear(bool release);
    void BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems(uint32_t first, uint32_t count);   // destroys a range of elements

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ElementArray::BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Clear(bool release)
{
    if (allocator.data)
    {
        BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems(0, base.size);
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Clear

// @f4 0x1416fa440
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Clear {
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
void BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Clear(ObjectArena* arena, bool release)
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
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x1416fa590
namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Clear {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x1416fa6e0
namespace ns_BSTObjectArena_Clear_BSBehaviorGraphSwapSingleton {
struct BSTObjectArenaHeapAlloc {
	void Deallocate(void* apBlock) const;
};

struct hkbBehaviorGraph {
	class GlobalTransitionData : public hkReferencedObject {};
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
	struct Page {
		T items[N];
		Page* next;
	};
	Page* head;
	Page** nextLink;
	Page* tail;
	Page* freePages;
	T* pEnd;
	T* pBegin;
	unsigned size;

	void Clear(bool abFreeMemory);

	__forceinline void PopPage(bool abFreeMemory)
	{
		Page* n = head->next;
		if (head == tail) {
			pEnd = 0;
			pBegin = 0;
			nextLink = &head;
			tail = 0;
		} else {
			pBegin = reinterpret_cast<T*>(n);
		}
		if (abFreeMemory) {
			this->Deallocate(head);
		} else {
			head->next = freePages;
			freePages = head;
		}
		head = n;
	}
};

typedef BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256> GlobalTransitionArena;

// src: PC_PDB_2019 0x1416fa6e0
template <>
void GlobalTransitionArena::Clear(bool abFreeMemory)
{
	for (; size; --size) {
		pBegin->~hkRefPtr();
		++pBegin;
		if (pBegin >= head->items + 256)
			PopPage(abFreeMemory);
	}
	while (head)
		PopPage(abFreeMemory);
	nextLink = &head;
	tail = 0;
	pEnd = 0;
	pBegin = 0;
	if (abFreeMemory) {
		while (freePages) {
			Page* n = freePages->next;
			this->Deallocate(freePages);
			freePages = n;
		}
	}
}
}   // namespace ns_BSTObjectArena_Clear_BSBehaviorGraphSwapSingleton

// @f4 0x1416fa870
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSBehaviorGraphSwapSingleton {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_BSBehaviorGraphSwapSingleton(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSBehaviorGraphSwapSingleton

// @f4 0x1416fa8b0
namespace ns_BehaviorGraphSwapData_Clear {
// src: PC_PDB_2019 0x1416fa8b0
// void (anonymous)::BehaviorGraphSwapData::Clear() (BSAnimation/BSBehaviorGraphSwapSingleton.cpp): removes the swapped
// sub-graph from the sub-behaviour graph singleton, forgets it, clears the symbol maps and the active flag.

class hkbBehaviorGraph;

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// The swap singleton's symbol map set (anonymous namespace in the original; its destructor is SymbolMapCollection_dtor).
struct SymbolMapCollection
{
    ~SymbolMapCollection() { SymbolMapCollection_dtor(); }
    void SymbolMapCollection_dtor();

    char data[0x18];
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (SubgraphHandle)
struct SubgraphHandle
{
    uint64_t uiHandle;
};

// src: PC_PDB_2019 (BSSubBehaviorGraphSingleton)
class BSSubBehaviorGraphSingleton
{
public:
    void RemoveSubGraph(const SubgraphHandle& arHandle);
};

extern BSSubBehaviorGraphSingleton* BSTSingletonSDMBase_pinstanceS_328;   // BSSubBehaviorGraphSingleton::pinstanceS

// The swap data (anonymous namespace in the original; reduced).
struct BehaviorGraphSwapData1416fa8b0
{
    void BehaviorGraphSwapData_Clear();   // Clear

    SubgraphHandle hSubGraph;                                                                            // 00
    void* pGraph;                                                                                         // 08
    BSTArray<BSTTuple<const hkbBehaviorGraph*, SymbolMapCollection>, BSTSmallArrayHeapAllocator<32> > SymbolMapsA;   // 10
    bool bLoaded;                                                                                         // 40
    bool bActive;                                                                                         // 41
};

void BehaviorGraphSwapData1416fa8b0::BehaviorGraphSwapData_Clear()
{
    BSTSingletonSDMBase_pinstanceS_328->RemoveSubGraph(hSubGraph);
    hSubGraph.uiHandle = 0;
    pGraph = 0;
    SymbolMapsA.Clear(true);
    bActive = false;
}
}   // namespace ns_BehaviorGraphSwapData_Clear

// @f4 0x1416fa970
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_ClearFront {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for uint (4 bytes, read from the page size).  src: reasoned
struct UintItem {
    uint8_t bytes[0x4];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<UintItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<UintItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x1416faa00
namespace ns_BSTObjectArena_ClearFront_BSBehaviorGraphSwapSingleton {
// BSTObjectArena_ClearFront_BSBehaviorGraphSwapSingleton: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront_BSBehaviorGraphSwapSingleton(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_BSBehaviorGraphSwapSingleton(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSBehaviorGraphSwapSingleton

// @f4 0x1416faa90
namespace ns_BSTObjectArena_ClearFront_BSBehaviorGraphSwapSingleton_2 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x20];
    Object2* m28; // +0x28
    int m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x800];
    unsigned char m800; // +0x800
};


void* BSTObjectArena_RemoveHeadPage_BSBehaviorGraphSwapSingleton_2(Object*, int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void BSTObjectArena_ClearFront_BSBehaviorGraphSwapSingleton_2(Object* apArg1, unsigned char apArg2)
{
    Object2* value2 = apArg1->m28;
    if (apArg1->m28->m0 != 0)
    {
        void* value = apArg1->m28;
        HkRemoveReference(apArg1->m28->m0);
        value2 = (Object2*)value;
    }
    value2->m0 = 0;
    Object3* value3 = apArg1->m0;
    (*(__int64*)&apArg1->m28) += 8;
    if ((void*)apArg1->m28 >= (void*)&value3->m800)
    {
        BSTObjectArena_RemoveHeadPage_BSBehaviorGraphSwapSingleton_2(apArg1, apArg2);
    }
    --apArg1->m30;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSBehaviorGraphSwapSingleton_2

// @f4 0x1416fab90
namespace ns_BSTArray_DestructItems_BSBehaviorGraphSwapSingleton {
struct SlotEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct SlotArrayHeader
{
    uint32_t flags;
    uint32_t unk04;
    SlotEntry* heapEntries;
};

static inline SlotEntry* GetSlotEntries(SlotArrayHeader* header)
{
    if (header->flags & 0x80000000u)
        return reinterpret_cast<SlotEntry*>(reinterpret_cast<uint8_t*>(header) + 8);
    return header->heapEntries;
}

void SymbolMapCollection_dtor(uint64_t* value);

void BSTArray_DestructItems_BSBehaviorGraphSwapSingleton(SlotArrayHeader* header, uint32_t index, uint32_t count)
{
    SlotEntry* entry = &GetSlotEntries(header)[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        SymbolMapCollection_dtor(&entry->unk08);
        ++entry;
    }
}
}   // namespace ns_BSTArray_DestructItems_BSBehaviorGraphSwapSingleton

// @f4 0x1416fabe0
namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems {
struct SubgraphHandle {
    uint64_t handleLow;
    uint64_t handleHigh;
};

struct BSSubBehaviorGraphSingleton {
    void RemoveSubGraph(const SubgraphHandle& aHandle);
};

struct SymbolMapEntry {
    uint64_t key;
    uint8_t symbolMap[0x18];
};

struct BSTSmallArrayHeapAllocatorCore {
    void Deallocate();

    uint32_t capacityAndFlags;
    uint32_t pad04;
    SymbolMapEntry* data;
    uint8_t inlineStorage[0x18];
};

extern BSSubBehaviorGraphSingleton* BSTSingletonSDMBase_pinstanceS_328;
void SymbolMapCollection_dtor(void* apSymbolMap);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

namespace {
struct BehaviorGraphSwapData {
    SubgraphHandle handle;                      // 0x00
    BSTSmallArrayHeapAllocatorCore allocator;   // 0x10
    BSTArrayBase arrayBase;                     // 0x38
    uint32_t pad3C;                             // 0x3C
    uint8_t swapState;                          // 0x40
    uint8_t swapFlag;                           // 0x41
    uint8_t pad42[6];                           // 0x42

    void Destroy()
    {
        if (swapState > 0 || swapFlag != 0) {
            BSTSingletonSDMBase_pinstanceS_328->RemoveSubGraph(handle);
        }
        SymbolMapEntry* block = (allocator.capacityAndFlags >> 31)
            ? reinterpret_cast<SymbolMapEntry*>(&allocator.data)
            : allocator.data;
        if (block) {
            uint32_t count = arrayBase.size;
            SymbolMapEntry* entry = (allocator.capacityAndFlags >> 31)
                ? reinterpret_cast<SymbolMapEntry*>(&allocator.data)
                : allocator.data;
            for (uint32_t i = 0; i < count; ++i) {
                SymbolMapCollection_dtor(entry[i].symbolMap);
            }
            allocator.Deallocate();
            arrayBase.size = 0;
        }
        BSTArrayBase_dtor(&arrayBase);
    }
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1416fabe0
void BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BehaviorGraphSwapData* item = static_cast<BehaviorGraphSwapData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        item->Destroy();
        ++item;
    }
}
}   // namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems

// @f4 0x1416fadf0
namespace ns_BSTScatterTableKernel_GetAt_BSBehaviorGraphSwapSingleton_2 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_BSBehaviorGraphSwapSingleton_2(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSBehaviorGraphSwapSingleton_2

// @f4 0x1416fae50
namespace ns_BSTScatterTableBase_GetAtImpl_BSBehaviorGraphSwapSingleton {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_BSBehaviorGraphSwapSingleton(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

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
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(destination, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSBehaviorGraphSwapSingleton

// @f4 0x1416faf30
namespace ns_CleanupQueue_GetName_BSBehaviorGraphSwapSingleton {
extern char string_1425;

class BGSProcedureRangeExecState
{
public:
    const void* CleanupQueue_GetName_BSBehaviorGraphSwapSingleton() const;
};

const void* BGSProcedureRangeExecState::CleanupQueue_GetName_BSBehaviorGraphSwapSingleton() const
{
    return &string_1425;
}
}   // namespace ns_CleanupQueue_GetName_BSBehaviorGraphSwapSingleton

// @f4 0x1416faf40
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSBehaviorGraphSwapSingleton {
uint32_t BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSBehaviorGraphSwapSingleton(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x500);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x400);
    if (!(static_cast<int32_t>((value1 & 0x7f)) < static_cast<int32_t>((value2 & 0x7f)))) {
        return ((value1 & 0x7f) - (value2 & 0x7f));
    }
    return (((value1 & 0x7f) - (value2 & 0x7f)) - 0xffffff80u);
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSBehaviorGraphSwapSingleton

// @f4 0x1416faf60
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSBehaviorGraphSwapSingleton {
uint32_t BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSBehaviorGraphSwapSingleton(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x700);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x600);
    if (!(static_cast<int32_t>((value1 & 0x7f)) < static_cast<int32_t>((value2 & 0x7f)))) {
        return ((value1 & 0x7f) - (value2 & 0x7f));
    }
    return (((value1 & 0x7f) - (value2 & 0x7f)) - 0xffffff80u);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSBehaviorGraphSwapSingleton

// @f4 0x1416faf80
namespace ns_BSTScatterTableKernel_GetOccupied_BSBehaviorGraphSwapSingleton {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BSBehaviorGraphSwapSingleton(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSBehaviorGraphSwapSingleton

// @f4 0x1416fafa0
namespace ns_BSTScatterTableKernel_GetOccupied_BSBehaviorGraphSwapSingleton_2 {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BSBehaviorGraphSwapSingleton_2(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSBehaviorGraphSwapSingleton_2

// @f4 0x1416fafc0
namespace ns_GetPtr_BSBehaviorGraphSwapSingleton {
__int64 GetPtr_BSBehaviorGraphSwapSingleton(const __int64* value)
{
    return *value;
}
}   // namespace ns_GetPtr_BSBehaviorGraphSwapSingleton

// @f4 0x1416fafd0
namespace ns_BSTHashMapBase_GetValue_BSBehaviorGraphSwapSingleton {
struct Node
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

void BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(void* target, uint8_t* field);

void BSTHashMapBase_GetValue_BSBehaviorGraphSwapSingleton(void* object, Node* const& node, void* target)
{
    if (node == nullptr)
        return;
    BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(target, &node->unknown008);
}
}   // namespace ns_BSTHashMapBase_GetValue_BSBehaviorGraphSwapSingleton

// @f4 0x1416faff0
namespace ns_BSTScatterTableBase_GetValueImpl_BSBehaviorGraphSwapSingleton {
struct Node
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

void BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(void* target, uint8_t* field);

void BSTScatterTableBase_GetValueImpl_BSBehaviorGraphSwapSingleton(void* object, Node* const& node, void* target)
{
    if (node == nullptr)
        return;
    BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(target, &node->unknown008);
}
}   // namespace ns_BSTScatterTableBase_GetValueImpl_BSBehaviorGraphSwapSingleton

// @f4 0x1416fb010
namespace ns_CleanupQueue_HasItems_BSBehaviorGraphSwapSingleton {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems_BSBehaviorGraphSwapSingleton() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_BSBehaviorGraphSwapSingleton() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_BSBehaviorGraphSwapSingleton

// @f4 0x1416fb050
namespace ns_DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_HasItems {
// Always false (a trivial override).
bool DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_HasItems()
{
    return false;
}
}   // namespace ns_DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_HasItems

// @f4 0x1416fb060
namespace ns_QueueWithOverflow_HasItems_BSBehaviorGraphSwapSingleton {
// 128-slot ring buffer shared between threads; the indices are volatile shared state.
struct Queue
{
    bool QueueWithOverflow_HasItems() const;

    int Count() const
    {
        int w = writeIndex & 0x7f;
        int r = readIndex & 0x7f;
        return w >= r ? w - r : w - r + 0x80;
    }

    char pad000[0x600];
    volatile uint32_t readIndex;     // 0x600
    char pad604[0x700 - 0x604];
    volatile uint32_t writeIndex;    // 0x700
    char pad704[0xe38 - 0x704];
    uint32_t extra;                  // 0xe38
};

bool Queue::QueueWithOverflow_HasItems() const
{
    bool has = Count() > 0;
    if (!has)
        has = extra != 0;
    return has;
}
}   // namespace ns_QueueWithOverflow_HasItems_BSBehaviorGraphSwapSingleton

// @f4 0x1416fb0a0
namespace ns_BSTScatterTableKernel_HashToEntry_BSBehaviorGraphSwapSingleton {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_BSBehaviorGraphSwapSingleton(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSBehaviorGraphSwapSingleton

// @f4 0x1416fb0c0
namespace ns_BSTScatterTableKernel_HashToIndex_BSBehaviorGraphSwapSingleton {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSBehaviorGraphSwapSingleton(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSBehaviorGraphSwapSingleton

// @f4 0x1416fb0d0
namespace ns_BSTSingletonSDM_InitSDM_BSBehaviorGraphSwapSingleton {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_205[];
extern void* BSTSingletonSDMBase_pinstanceS_329;
void* CleanupQueue_ctor_BSBehaviorGraphSwapSingleton(void*);

void BSTSingletonSDM_InitSDM_BSBehaviorGraphSwapSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_329 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_329 = CleanupQueue_ctor_BSBehaviorGraphSwapSingleton(BSTSingletonSDMOpStaticBuffer_cBuffer_205);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSBehaviorGraphSwapSingleton

// @f4 0x1416fb140
namespace ns_BSTSingletonSDMBase_InitSDM_BSBehaviorGraphSwapSingleton {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_205[];
extern void* BSTSingletonSDMBase_pinstanceS_329;
void* CleanupQueue_ctor_BSBehaviorGraphSwapSingleton(void*);

void BSTSingletonSDMBase_InitSDM_BSBehaviorGraphSwapSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_329 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_329 = CleanupQueue_ctor_BSBehaviorGraphSwapSingleton(BSTSingletonSDMOpStaticBuffer_cBuffer_205);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSBehaviorGraphSwapSingleton

// @f4 0x1416fb1b0
namespace ns_CleanupQueue_ItemCount_BSBehaviorGraphSwapSingleton {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int CleanupQueue_ItemCount_BSBehaviorGraphSwapSingleton() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::CleanupQueue_ItemCount_BSBehaviorGraphSwapSingleton() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_CleanupQueue_ItemCount_BSBehaviorGraphSwapSingleton

// @f4 0x1416fb1e0
namespace ns_DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_ItemCount {
// src: reasoned; a stub that reports no value.
int DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_ItemCount()
{
    return 0;
}
}   // namespace ns_DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_ItemCount

// @f4 0x1416fb1f0
namespace ns_QueueWithOverflow_ItemCount_BSBehaviorGraphSwapSingleton {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int QueueWithOverflow_ItemCount_BSBehaviorGraphSwapSingleton() const;
};

int Owner::QueueWithOverflow_ItemCount_BSBehaviorGraphSwapSingleton() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_QueueWithOverflow_ItemCount_BSBehaviorGraphSwapSingleton

// @f4 0x1416fb220
namespace ns_BSTSingletonSDM_KillSDM_BSBehaviorGraphSwapSingleton {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_329;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_BSBehaviorGraphSwapSingleton() {
    if (BSTSingletonSDMBase_pinstanceS_329) {
        BSTSingletonSDMBase_pinstanceS_329->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_329 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSBehaviorGraphSwapSingleton

// @f4 0x1416fb250
namespace ns_BSTSingletonSDM_KillSDM_BSBehaviorGraphSwapSingleton_2 {
// BSBehaviorGraphSwapSingleton: the singleton object (destroyed through its virtual destructor).
class BSBehaviorGraphSwapSingleton {
public:
    virtual ~BSBehaviorGraphSwapSingleton();
};

extern BSBehaviorGraphSwapSingleton* BSTSingletonSDMBase_pinstanceS_100;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSBehaviorGraphSwapSingleton,BSTSingletonSDMOpStaticBuffer>
struct BSBehaviorGraphSwapSingletonSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSBehaviorGraphSwapSingletonSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_100) {
        BSTSingletonSDMBase_pinstanceS_100->~BSBehaviorGraphSwapSingleton();
        BSTSingletonSDMBase_pinstanceS_100 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSBehaviorGraphSwapSingleton_2

// @f4 0x1416fb280
namespace ns_BSTSingletonSDMBase_KillSDM_BSBehaviorGraphSwapSingleton {
struct GlobalService {
    virtual void Destroy(unsigned flags);
};

extern "C" GlobalService* BSTSingletonSDMBase_pinstanceS_329;

void BSTSingletonSDMBase_KillSDM_BSBehaviorGraphSwapSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_329) {
        BSTSingletonSDMBase_pinstanceS_329->Destroy(0);
        BSTSingletonSDMBase_pinstanceS_329 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSBehaviorGraphSwapSingleton

// @f4 0x1416fb2b0
namespace ns_BSTSingletonSDMBase_KillSDM_BSBehaviorGraphSwapSingleton_2 {
// BSBehaviorGraphSwapSingleton: the singleton object (destroyed through its virtual destructor).
class BSBehaviorGraphSwapSingleton {
public:
    virtual ~BSBehaviorGraphSwapSingleton();
};

extern BSBehaviorGraphSwapSingleton* BSTSingletonSDMBase_pinstanceS_100;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSBehaviorGraphSwapSingleton,BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>>>
struct BSBehaviorGraphSwapSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSBehaviorGraphSwapSingletonSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_100) {
        BSTSingletonSDMBase_pinstanceS_100->~BSBehaviorGraphSwapSingleton();
        BSTSingletonSDMBase_pinstanceS_100 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSBehaviorGraphSwapSingleton_2

// @f4 0x1416fb300
namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_MoveItems {
struct Anonymous_namespace_BehaviorGraphSwapData;  // `anonymous_namespace'::BehaviorGraphSwapData

// BSTArray<`anonymous_namespace'::BehaviorGraphSwapData, BSTArrayHeapAllocator>
struct Anonymous_namespace_BehaviorGraphSwapDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_BehaviorGraphSwapDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 72  /* sizeof(`anonymous_namespace'::BehaviorGraphSwapData) */);
}
}   // namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_MoveItems

// @f4 0x1416fb330
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSBehaviorGraphSwapSingleton {
// Lock-free ring of 128 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing {
    void* slots[128];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer(LockFreePointerRing* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x7f];
    ring->slots[reserved & 0x7f] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x7f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSBehaviorGraphSwapSingleton

// @f4 0x1416fb3e0
namespace ns_BSTEventSource_BSSubGraphActivationUpdate_Notify {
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

    void BSTEventSource_BSSubGraphActivationUpdate_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSSubGraphActivationUpdate_Notify(const UnknownEvent* event)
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
}   // namespace ns_BSTEventSource_BSSubGraphActivationUpdate_Notify

// @f4 0x1416fb740
namespace ns_QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Pop {
class hkbBehaviorGraph {
public:
    class GlobalTransitionData : public hkReferencedObject {
    public:
        int m_pad[4];
    };
};
typedef hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> TransitionPtr;

extern void *BSTLocklessQueue_PtrMultiProdCons_Next_BSBehaviorGraphSwapSingleton(void *self) throw();
extern void QueueInternals_ClearItem_Run_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData(TransitionPtr &arItem) throw();
extern void BSTLocklessQueue_PtrMultiProdCons_Add_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData(void *self, void *apElement) throw();
extern void BSTObjectArena_ClearFront_BSBehaviorGraphSwapSingleton_2(void *self, bool abFreeMemory) throw();

struct ItemQueueData {
    char m_pad[0x200];
    char m_items[0x600];
    char m_free[0x600];

    __forceinline bool Pop(TransitionPtr &arItem) throw() {
        TransitionPtr *p = static_cast<TransitionPtr *>(BSTLocklessQueue_PtrMultiProdCons_Next_BSBehaviorGraphSwapSingleton(m_items));
        if (p) {
            arItem = *p;
            QueueInternals_ClearItem_Run_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData(*p);
            BSTLocklessQueue_PtrMultiProdCons_Add_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData(m_free, p);
            return true;
        }
        return false;
    }
};
struct ItemArena {
    char m_head[0x28];
    TransitionPtr *m_pBegin;
    unsigned m_size;
    unsigned m_pad;
};

struct QueueWithOverflow {
    ItemQueueData ItemQueue;
    BSSpinLock OverflowLock;
    ItemArena OverflowA;
    bool Pop(TransitionPtr &arItem) throw();
};

// src: PC_PDB_2019 0x1416fb740
bool QueueWithOverflow::Pop(TransitionPtr &arItem) {
    bool popped = false;
    if (ItemQueue.Pop(arItem)) {
        popped = true;
    } else {
        BSAutoLock<BSSpinLock> guard(OverflowLock);
        if (OverflowA.m_size) {
            arItem = *OverflowA.m_pBegin;
            BSTObjectArena_ClearFront_BSBehaviorGraphSwapSingleton_2(&OverflowA, true);
            popped = true;
        }
    }
    return popped;
}
}   // namespace ns_QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Pop

// @f4 0x1416fb910
namespace ns_CleanupQueue_PostCleanup_BSBehaviorGraphSwapSingleton {
extern __declspec(thread) volatile int etMemContextS_2;
void CleanupQueue_GlobalTransitionData_TouchMemoryContext() { etMemContextS_2 = etMemContextS_2; }
}   // namespace ns_CleanupQueue_PostCleanup_BSBehaviorGraphSwapSingleton

// @f4 0x1416fb930
namespace ns_CleanupQueue_ProcessNextItem_BSBehaviorGraphSwapSingleton {
// Always false (a trivial override).
bool CleanupQueue_ProcessNextItem_BSBehaviorGraphSwapSingleton()
{
    return false;
}
}   // namespace ns_CleanupQueue_ProcessNextItem_BSBehaviorGraphSwapSingleton

// @f4 0x1416fb940
namespace ns_DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_ProcessNow {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_1416fb940 {
    // Takes the new reference, drops the old one.
    __forceinline hkRefPtr_1416fb940& operator=(const hkRefPtr_1416fb940& other)
    {
        if (other.object)
            other.object->addReference();
        if (object)
            object->removeReference();
        object = other.object;
        return *this;
    }
    hkReferencedObject* object;
};

// src: reasoned name (copy callback: assigns source to destination and reports success; the context is unused)
int AssignHavokReference(void* context, const hkRefPtr_1416fb940& source, hkRefPtr_1416fb940& destination)
{
    destination = source;
    return 0;
}
}   // namespace ns_DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_ProcessNow

// @f4 0x1416fbd00
namespace ns_CleanupQueue_QueueSize_BSBehaviorGraphSwapSingleton {
// src: reasoned - constant getter
int CleanupQueue_QueueSize_BSBehaviorGraphSwapSingleton()
{
    return 0x40;
}
}   // namespace ns_CleanupQueue_QueueSize_BSBehaviorGraphSwapSingleton

// @f4 0x1416fbd10
namespace ns_DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_QueueSize {
// DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_QueueSize: returns zero.
int DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_QueueSize()
{
	return 0;
}
}   // namespace ns_DoNothingProcessPolicy_GlobalTransitionDataQueuePolicy_QueueSize

// @f4 0x1416fbd20
namespace ns_BSTSmartPointerHavokRefCount_hkbAnimationBindingWithTriggers_Release {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// src: reasoned name (drops one reference of a Havok object, if any)
void RemoveHavokReference(hkReferencedObject* object)
{
    if (object)
        object->removeReference();
}
}   // namespace ns_BSTSmartPointerHavokRefCount_hkbAnimationBindingWithTriggers_Release

// @f4 0x1416fbd60
namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_RemoveFast {
struct Object;

struct Object
{
    void* unknown000;
    uint8_t unknown008[0x8];
    int unknown010;
};

void BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems(Object*, uint32_t, uint32_t);
void BSTArrayBase_MoveItems(int*, void*, uint32_t, uint32_t, uint32_t, uint32_t);  // BSTArrayBase::MoveItems (src: f4decomp symbol map)

void BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_RemoveFast(Object* object, uint32_t value, uint32_t count)
{
    uint32_t index;
    uint32_t flags;

    index = object->unknown010 - value - count;
    flags = count;
    if (index < count)
    {
        flags = index;
    }
    BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_DestructItems(object, value, count);
    BSTArrayBase_MoveItems(&object->unknown010, object->unknown000, value, object->unknown010 - flags, flags, 0x48);
    object->unknown010 = object->unknown010 - count;
}
}   // namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1416fbde0
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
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

void BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(Object* object, bool removeNow)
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
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x1416fbe60
namespace ns_BSTObjectArena_RemoveHeadPage_BSBehaviorGraphSwapSingleton {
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
void BSTObjectArena_RemoveHeadPage_BSBehaviorGraphSwapSingleton(NodeQueue* queue, bool release)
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
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSBehaviorGraphSwapSingleton

// @f4 0x1416fbee0
namespace ns_BSTObjectArena_RemoveHeadPage_BSBehaviorGraphSwapSingleton_2 {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct PagedPointerQueue2048 {
    QueuePage2048* first;
    QueuePage2048** tailLink;
    QueuePage2048* last;
    QueuePage2048* recycled;
    void** writeCursor;
    QueuePage2048* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(PagedPointerQueue2048* queue, bool releaseMemory)
{
    QueuePage2048* page = queue->first;
    QueuePage2048* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSBehaviorGraphSwapSingleton_2

// @f4 0x1416fbf60
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve {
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
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x1416fbff0
namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Reserve {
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

void** BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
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
}   // namespace ns_BSTObjectArena_BShkbAnimationGraph_BSTObjectArenaScrapAlloc_32_Reserve
