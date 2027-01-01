// Functions of bsanimation/BShkbHkxDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <limits.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>
#include "shared/ScatterEntry.h"
#include "havok_base.h"

// @f4 0x1414ae0b0  bscore/bstintrusiverbtree.h:349
struct TreeKey {
    uint64_t KeyHigh;
    uint64_t KeyLow;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.KeyHigh == y.KeyHigh;
    bool lowLess = x.KeyLow < y.KeyLow;
    bool highLess = x.KeyHigh < y.KeyHigh;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.KeyHigh == y.KeyHigh;
    bool lowMore = x.KeyLow > y.KeyLow;
    bool highMore = x.KeyHigh > y.KeyHigh;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* pLeft;   // +0x10
    TreeNode* pRight;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search_BSAnimationDBData(TreeNode* apTreeRoot, const TreeKey* const& arKey)
{
    TreeNode* pbestNode = 0;
    KeyRef kbest(&BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData);
    while (apTreeRoot) {
        const TreeKey& key = *arKey;
        bool sameHigh = kbest.key->KeyHigh == key.KeyHigh;
        bool sameLow = kbest.key->KeyLow == key.KeyLow;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = apTreeRoot ? KeyRef(&apTreeRoot->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData);
        if (!(*ref.key < key) && *ref.key < *kbest.key) {
            pbestNode = apTreeRoot;
            kbest = ref;
        }
        if (key < *ref.key)
            apTreeRoot = apTreeRoot->pLeft;
        else if (key > *ref.key)
            apTreeRoot = apTreeRoot->pRight;
    }
    return pbestNode;
}

// @f4 0x1414ae1e0  bsresource/bsresourceentrycache.h:814
struct HashKey
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey** ppTable;      // 08
    unsigned int TableSize;  // 10
};

static unsigned long long CombineKey(const HashKey* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey** BSResource_REntryCache_Search_BSAnimationDBData(HashTable* table, const HashKey* arID, HashKey* apTombstone)
{
    unsigned int toexamine = table->TableSize;
    unsigned int mask = toexamine - 1;
    HashKey** result = 0;
    unsigned int index = arID->low & mask;
    do {
        HashKey** slot = &table->ppTable[index];
        HashKey* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            toexamine = 1;
        } else if (entry == apTombstone) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(arID);
            bool sameExtra = entry->extra == arID->extra;
            if (sameId & sameExtra) {
                result = slot;
                toexamine = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--toexamine != 0);
    return result;
}

// @f4 0x1414ae2b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB_2 {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSAnimationDBData(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB_2(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSAnimationDBData(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB_2

// @f4 0x1414ae400  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB_2 {
// Engine helpers, bound by address.
extern void BSCRC32_GenerateCRC_uint64(void* result, void* key, bool flag);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB(void* self, void* list, uint32_t value, void* arg2, void* arg3, uint8_t* out);
extern void BSTScatterTableBase_Rehash_BSAnimationDBData(void* self);

// The owning object: it keeps a list handle at 0x318.
struct BSTScatterTableBase {
    uint8_t unknown[0x318];
    void* pTable;
};

void BSTScatterTableBase_SetAtImpl_BSAnimationDBData(BSTScatterTableBase* self, void** aKey, void* aValue)
{
    uint32_t scratch;
    BSCRC32_GenerateCRC_uint64(&scratch, *aKey, false);
    uint32_t value = scratch;
    uint8_t out;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB(self, self->pTable, value, aKey, aValue, &out))
        BSTScatterTableBase_Rehash_BSAnimationDBData(self);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB_2

// @f4 0x1414ae500  bsresource/bsresourceentrycache.h:156
// addr: 0x1414ae500
// src: reasoned

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct BSSafeSleep
{
    uint32_t uiCounter;
};

struct CtrlValue
{
    volatile long Value;
};

struct REntryCache
{
    CtrlValue Ctrl;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BSAnimationDBData(REntryCache* cache, BSSafeSleep& sleep)
{
    CtrlValue writeCtrl = { LONG_MIN };
    CtrlValue soleReaderCtrl = { 1 };
    const bool acquired =
        _InterlockedCompareExchange(&cache->Ctrl.Value, writeCtrl.Value, soleReaderCtrl.Value) == 1;
    if (!acquired)
    {
        _InterlockedDecrement(&cache->Ctrl.Value);
        if (sleep.uiCounter < 10000)
        {
            ++sleep.uiCounter;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    else
    {
        _mm_mfence();
    }
    return acquired;
}

// @f4 0x1414ae5c0  bsresource/BSResourceEntryDB.h:1377
int BSResource_EntryDB_BShkbHkxDB_DBTraits_UserFlush()
{
    return 0;
}

// @f4 0x1414ae5d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkResource_clearAndDeallocate {
// Empties an hkArray of 8-byte elements and gives its buffer back to the given allocator, unless the array does
// not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void bufFree(void* buffer, int32_t numBytes);
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArrayBase_hkResource_ptr
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_hkResource_clearAndDeallocate(hkMemoryAllocator& allocator);

    uint64_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArrayBase_hkResource_ptr::hkArrayBase_hkResource_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & kDontDeallocate) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & kCapacityMask) * sizeof(uint64_t));
    m_data = 0;
    m_capacityAndFlags = kDontDeallocate;
}
}   // namespace ns_hkArrayBase_hkResource_clearAndDeallocate

// @f4 0x1414ae630  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkResource_pushBack {
// _pushBack: appends an 8-byte element to an array, growing the buffer through the given allocator first when
// it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(alloc, this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArrayBase<uint64_t>::_pushBack(hkMemoryAllocator& alloc, const uint64_t& t);
}   // namespace ns_hkArrayBase_hkResource_pushBack

// @f4 0x1414ae690  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkResource_hkContainerHeapAllocator_clearAndDeallocate {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct hkArray_hkResource_ptr
{
    void *m_data;
    unsigned int m_size;
    unsigned int m_capacityAndFlags;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkResource_hkContainerHeapAllocator_clearAndDeallocate();
};

void hkArray_hkResource_ptr::hkArray_hkResource_hkContainerHeapAllocator_clearAndDeallocate()
{
    unsigned int cap = this->m_capacityAndFlags;
    this->m_size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(this->m_data, (cap & 0x3fffffff) * 8);
        this->m_data = 0;
        this->m_capacityAndFlags = 0x80000000;
        return;
    }

    this->m_data = 0;
    this->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkResource_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1414ae700  bsanimation/BShkbHkxDB.cpp:179
struct BShkbHkxDB_StreamAdaptor {
    char m_pad_0x0[0x10];
    void* pStream;
};

bool* BShkbHkxDB_StreamAdaptor_isOk(BShkbHkxDB_StreamAdaptor* self, bool* out) { out[0] = self->pStream != 0; return out; }

// @f4 0x1414ae710  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkResource_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkResource_hkContainerHeapAllocator_pushBack

// @f4 0x1414ae770  bsanimation/BShkbHkxDB.cpp:158
class DispatchInterface_1e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoRead(uint64_t, int64_t, uint64_t) = 0;
};

uint64_t BShkbHkxDB_StreamAdaptor_read(uint64_t self, uint64_t apBuf, uint64_t aiBytes)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0xc);
    if (!((value2 & 1) != 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
        reinterpret_cast<DispatchInterface_1e*>(value1)->DoRead(apBuf, static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(aiBytes))), reinterpret_cast<uintptr_t>(&outputValue1));
        const uint64_t value5 = outputValue1;
        *reinterpret_cast<uint64_t*>(self + 0x18) = (*reinterpret_cast<const uint64_t*>(self + 0x18) + value5);
        return value5;
    }
    const uint64_t value3 = outputValue1;
    *reinterpret_cast<uint64_t*>(self + 0x18) = (*reinterpret_cast<const uint64_t*>(self + 0x18) + value3);
    return value3;
}

// @f4 0x1414ae7a0  bsanimation/BShkbHkxDB.cpp:171
struct Arg1;

struct Arg1
{
	unsigned int u0;
};

Arg1* BShkbHkxDB_StreamAdaptor_seek(void*, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apArg1;
}

// @f4 0x1414ae7b0  bsanimation/BShkbHkxDB.cpp:176
unsigned char* BShkbHkxDB_StreamAdaptor_seekTellSupported(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}

// @f4 0x1414ae7c0  bsanimation/BShkbHkxDB.cpp:182
// The record the adaptor points at; layout from this function's own accesses.
struct BShkbHkxDB_StreamAdaptorRecord
{
    int64_t unk00;
    int32_t uiTotalSize;
};

// The stream adaptor of BShkbHkxDB. src: RTTI (vtable)
class BShkbHkxDB
{
public:
    class StreamAdaptor
    {
    public:
        int64_t unk00;
        int64_t unk08;
        BShkbHkxDB_StreamAdaptorRecord *pStream;

        int32_t sysGetFileSize();
    };
};

// Returns the record's 32-bit field.
int32_t BShkbHkxDB::StreamAdaptor::sysGetFileSize()
{
    return pStream->uiTotalSize;
}

// @f4 0x1414ae7d0  bsanimation/BShkbHkxDB.cpp:174
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int BShkbHkxDB_StreamAdaptor_tell(const UnknownRecord* record)
{
    return record->unk18;
}
