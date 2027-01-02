// Functions of bsshader/BSPreCulledObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "NiPointer.h"
#include "NiAVObject.h"

// @f4 0x142809720  bsshader/BSPreCulledObjects.cpp:255
namespace ns_BSPreCulledObjects_AddVisibilityCallBackForObj {
class NiAVObject;

template <class T1, class T2>
struct BSTTuple
{
    T1 First;
    T2 Second;
};

typedef BSTTuple<void (*)(void*, bool), void*> VisibilityCallback;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aCRC, unsigned __int64 aValue, unsigned int aSeed);
}

struct Entry;

template <class K>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(K aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aKey, 0);
        return uiHash;
    }
};
struct CallbackMap;
struct LocalNoOpPreviousValueFunctor {};

// BSTScatterTableKernel<...>::SetAt<NoOpPreviousValueFunctor>
bool BSTScatterTableKernel_SetAt_NiAVObject_BSTTuple_bool_NoOpPreviousValueFunctor(CallbackMap* apThis, Entry* apEntries, unsigned int auiHash,
                   NiAVObject* const& aKey, const VisibilityCallback& aValue,
                   LocalNoOpPreviousValueFunctor& arFunctor);
// BSTScatterTableBase<...>::Rehash
void BSTScatterTableBase_Rehash_NiAVObject_BSTTuple(CallbackMap* apThis);

extern Entry* BSPreCulledObjects_ObjToCallbackMap_pTable;          // callback map entries

// BSTScatterTable<NiAVObject*, BSTTuple<void(*)(void*,bool),void*>> kernel (BSPreCulledObjects callback map)
struct CallbackMap
{
};

extern bool BSPreCulledObjects_bUsePreCulledObjects_uValue_str;                      // callbacks enabled
extern BSSpinLock BSPreCulledObjects_CallbackMapsLock;                // callback map lock
extern CallbackMap BSPreCulledObjects_ObjToCallbackMap_at_8;     // callback map

namespace BSPreCulledObjects
{
    void AddVisibilityCallBackForObj(NiAVObject* apObj, const VisibilityCallback& arCallback);
}

// src: PC_PDB_2019 0x142809720
void BSPreCulledObjects::AddVisibilityCallBackForObj(NiAVObject* apObj, const VisibilityCallback& arCallback)
{
    NiAVObject* pObj = apObj;
    if (BSPreCulledObjects_bUsePreCulledObjects_uValue_str)
    {
        BSAutoLock<BSSpinLock> lock(BSPreCulledObjects_CallbackMapsLock);
        if (arCallback.First)
        {
            unsigned int uiHash = BSTScatterTableDefaultHashPolicy<NiAVObject*>()(pObj);
            LocalNoOpPreviousValueFunctor functor;
            while (!BSTScatterTableKernel_SetAt_NiAVObject_BSTTuple_bool_NoOpPreviousValueFunctor(&BSPreCulledObjects_ObjToCallbackMap_at_8, BSPreCulledObjects_ObjToCallbackMap_pTable, uiHash, apObj, arCallback, functor))
                BSTScatterTableBase_Rehash_NiAVObject_BSTTuple(&BSPreCulledObjects_ObjToCallbackMap_at_8);
        }
    }
}
}   // namespace ns_BSPreCulledObjects_AddVisibilityCallBackForObj

// @f4 0x14280a5e0  bsshader/BSPreCulledObjects.cpp:69
namespace ns_BSPreCulledObjects_Get3DForID {
// src: PC_PDB_2019 0x14280a5e0
// BSShader/BSPreCulledObjects.cpp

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




namespace BSPreCulledObjects
{
    NiAVObject* Get3DForID(unsigned int auiID);
}

// the pre-culled objects' 3D, by ID
extern BSTHashMap<unsigned int, NiPointer<NiAVObject>, BSTDefaultScatterTable> BSPreCulledObjects_IDto3Dmap;

NiAVObject* BSPreCulledObjects::Get3DForID(unsigned int auiID)
{
    NiPointer<NiAVObject> sp3D;
    BSPreCulledObjects_IDto3Dmap.GetValue(auiID, sp3D);
    return sp3D;
}
}   // namespace ns_BSPreCulledObjects_Get3DForID

// @f4 0x14280aab0  bsshader/BSPreCulledObjects.cpp:118
namespace ns_BSPreCulledObjects_TriggerAllVisibilityCallbacks {
// A hash map: 32-byte entries (key, value, next); a free entry has no next pointer.
// src: PC_PDB_2019 (BSTHashMap; layout from its use)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key kKey;          // 0x00
        Value kValue;      // 0x08
        Entry* pNext;      // 0x18
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        Entry* const pFirst = pEntries;
        const unsigned int uiCount = uiCapacity;
        if (pFirst)
        {
            it.pEnd = pFirst + uiCount;
            it.pEntry = pFirst;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
    unsigned __int64 uiPad18;   // 0x18
    Entry* pEntries;            // 0x20
};

namespace BSPreCulledObjects
{
    // A visibility callback: the function and the data it is called with.
    struct VisibilityCallback
    {
        // Calls the function with the data.
        void operator()(bool abVisible) const { pFunction(pData, abVisible); }

        void (*pFunction)(void* apData, bool abVisible);   // 0x00
        void* pData;                                      // 0x08
    };

    void TriggerAllVisibilityCallbacks();
}

extern BSSpinLock BSPreCulledObjects_CallbackMapsLock;                                                    // guards the callback maps
extern BSTHashMap<const void*, BSPreCulledObjects::VisibilityCallback> BSPreCulledObjects_IDtoCallbackMap_at_8;   // the first callback map
extern BSTHashMap<const void*, BSPreCulledObjects::VisibilityCallback> BSPreCulledObjects_ObjToCallbackMap_at_8;   // the second callback map

// Calls every registered visibility callback, in both maps, with "visible".
// src: PC_PDB_2019 0x14280aab0
void BSPreCulledObjects::TriggerAllVisibilityCallbacks()
{
    BSAutoLock<BSSpinLock> kLocker(BSPreCulledObjects_CallbackMapsLock);
    for (BSTHashMap<const void*, VisibilityCallback>::iterator it = BSPreCulledObjects_IDtoCallbackMap_at_8.begin(), itEnd = BSPreCulledObjects_IDtoCallbackMap_at_8.end(); it != itEnd; ++it)
    {
        VisibilityCallback kCallback = it->kValue;
        VisibilityCallback& rCallback = kCallback;   // Q14: the game keeps the copy on the stack and calls through it
        rCallback(true);
    }
    for (BSTHashMap<const void*, VisibilityCallback>::iterator it = BSPreCulledObjects_ObjToCallbackMap_at_8.begin(), itEnd = BSPreCulledObjects_ObjToCallbackMap_at_8.end(); it != itEnd; ++it)
    {
        VisibilityCallback kCallback = it->kValue;
        VisibilityCallback& rCallback = kCallback;   // Q14: the game keeps the copy on the stack and calls through it
        rCallback(true);
    }
}
}   // namespace ns_BSPreCulledObjects_TriggerAllVisibilityCallbacks

// @f4 0x14280b6d0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTTuple_bool_NoOpPreviousValueFunctor {
struct ValT { uint64_t a; uint64_t b; ValT(const ValT& o) : a(o.a), b(o.b) {} ValT& operator=(const ValT& o) { if (&o != this) { a = o.a; b = o.b; } return *this; } };

struct BSTScatterTableEntry_unsigned_int_BSTTuple_void_void_bool_void {
    uint32_t Key;
    ValT Value;
    BSTScatterTableEntry_unsigned_int_BSTTuple_void_void_bool_void* pNext;
    BSTScatterTableEntry_unsigned_int_BSTTuple_void_void_bool_void(const uint32_t& newKey, const ValT& newValue, BSTScatterTableEntry_unsigned_int_BSTTuple_void_void_bool_void* nextEntry)
        : Key(newKey), Value(newValue), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry_unsigned_int_BSTTuple_void_void_bool_void* BSTScatterTableKernel_GetNewEntry_BSTTuple_bool(ScatterTable* table, BSTScatterTableEntry_unsigned_int_BSTTuple_void_void_bool_void* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry_unsigned_int_BSTTuple_void_void_bool_void* sentinel;
    bool SetAt(BSTScatterTableEntry_unsigned_int_BSTTuple_void_void_bool_void* apTable, uint32_t auiHashValue, const uint32_t* aKey, const ValT* aValue);
};

// src: PC_PDB_2019 0x14280b6d0
bool ScatterTable::SetAt(BSTScatterTableEntry_unsigned_int_BSTTuple_void_void_bool_void* apTable, uint32_t auiHashValue, const uint32_t* aKey, const ValT* aValue) {
    bool result = false;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_BSTTuple_void_void_bool_void* phead = &apTable[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry_unsigned_int_BSTTuple_void_void_bool_void(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry_unsigned_int_BSTTuple_void_void_bool_void* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry_unsigned_int_BSTTuple_void_void_bool_void* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTTuple_bool(this, apTable);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_int_BSTTuple_void_void_bool_void* pcoll = &apTable[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry_unsigned_int_BSTTuple_void_void_bool_void(*aKey, *aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry_unsigned_int_BSTTuple_void_void_bool_void), phead, sizeof(BSTScatterTableEntry_unsigned_int_BSTTuple_void_void_bool_void));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry_unsigned_int_BSTTuple_void_void_bool_void(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTTuple_bool_NoOpPreviousValueFunctor

// @f4 0x14280b870  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_BSTTuple_bool_NoOpPreviousValueFunctor {
struct ValT { uint64_t a; uint64_t b; ValT(const ValT& o) : a(o.a), b(o.b) {} ValT& operator=(const ValT& o) { if (&o != this) { a = o.a; b = o.b; } return *this; } };

struct BSTScatterTableEntry_NiAVObject_ptr_BSTTuple_void_void_bool_void {
    uint64_t Key;
    ValT Value;
    BSTScatterTableEntry_NiAVObject_ptr_BSTTuple_void_void_bool_void* pNext;
    BSTScatterTableEntry_NiAVObject_ptr_BSTTuple_void_void_bool_void(const uint64_t& newKey, const ValT& newValue, BSTScatterTableEntry_NiAVObject_ptr_BSTTuple_void_void_bool_void* nextEntry)
        : Key(newKey), Value(newValue), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry_NiAVObject_ptr_BSTTuple_void_void_bool_void* BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTTuple(ScatterTable* table, BSTScatterTableEntry_NiAVObject_ptr_BSTTuple_void_void_bool_void* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry_NiAVObject_ptr_BSTTuple_void_void_bool_void* sentinel;
    bool SetAt(BSTScatterTableEntry_NiAVObject_ptr_BSTTuple_void_void_bool_void* apTable, uint32_t auiHashValue, const uint64_t* aKey, const ValT* aValue);
};

// src: PC_PDB_2019 0x14280b870
bool ScatterTable::SetAt(BSTScatterTableEntry_NiAVObject_ptr_BSTTuple_void_void_bool_void* apTable, uint32_t auiHashValue, const uint64_t* aKey, const ValT* aValue) {
    bool result = false;
    if (apTable) {
        BSTScatterTableEntry_NiAVObject_ptr_BSTTuple_void_void_bool_void* phead = &apTable[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry_NiAVObject_ptr_BSTTuple_void_void_bool_void(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry_NiAVObject_ptr_BSTTuple_void_void_bool_void* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry_NiAVObject_ptr_BSTTuple_void_void_bool_void* freeEntry = BSTScatterTableKernel_GetNewEntry_NiAVObject_BSTTuple(this, apTable);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->Key, 0);
                    BSTScatterTableEntry_NiAVObject_ptr_BSTTuple_void_void_bool_void* pcoll = &apTable[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry_NiAVObject_ptr_BSTTuple_void_void_bool_void(*aKey, *aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry_NiAVObject_ptr_BSTTuple_void_void_bool_void), phead, sizeof(BSTScatterTableEntry_NiAVObject_ptr_BSTTuple_void_void_bool_void));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry_NiAVObject_ptr_BSTTuple_void_void_bool_void(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_BSTTuple_bool_NoOpPreviousValueFunctor
