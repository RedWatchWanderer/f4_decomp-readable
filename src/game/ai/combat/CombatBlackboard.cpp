// Functions of game/ai/combat/CombatBlackboard in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>
#include <type_traits>
#include <new>
#include "shared/BucketNode.h"
#include "shared/HashMap.h"
#include "shared/HashMapCtl.h"
#include "shared/HashMapEntry.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/FixedString.h"
#include "shared/CombatBlackboardMemberBase.h"
#include "types/CombatBlackboardFlag.h"
#include "enums/BSContainer.h"
#include "shared/CombatBehaviorStack.h"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

// @f4 0x141001360  game/ai/combat/CombatBlackboard.cpp:20
namespace ns_CombatBlackboardMemberBase_ctor {
uint64_t BSFixedString_ctor_char(uint64_t);

extern unsigned char CombatBlackboardMemberBase_vftable[];

uint64_t CombatBlackboardMemberBase_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 8) - 0x8) = reinterpret_cast<uintptr_t>(CombatBlackboardMemberBase_vftable);
    BSFixedString_ctor_char((self + 8));
    return self;
}
}   // namespace ns_CombatBlackboardMemberBase_ctor

// @f4 0x141001390  game/ai/combat/CombatBlackboard.cpp:25
namespace ns_CombatBlackboardMemberBase_dtor {
uint64_t BSFixedString_dtor(uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char CombatBlackboardMemberBase_vftable[];

uint64_t CombatBlackboardMemberBase_dtor(uint64_t self, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint64_t*>((self + 8) - 0x8) = reinterpret_cast<uintptr_t>(CombatBlackboardMemberBase_vftable);
    return BSFixedString_dtor((self + 8), arg2, arg3, arg4);
}
}   // namespace ns_CombatBlackboardMemberBase_dtor

// @f4 0x141001430  game/ai/combat/CombatBlackboard.cpp:45
namespace ns_CombatBlackboard_ctor {
// The vtable.  src: reasoned name
extern "C" char BSTScatterTableKernel_deadbeef_CombatBlackboardMemberBase_uint[];

// Initializes the spin lock and returns it.  src: reasoned name
extern "C" volatile BSSpinLock* BSReadWriteLock_ctor(BSSpinLock* a1);

// The object.  src: reasoned name
#pragma pack(push, 4)
struct CombatBlackboard
{
    char pad000[0x0c];
    void* m_qC;           // 0x0c
    int Map_uiLastFree;            // 0x14
    void* Map_pTerminator;    // 0x18
    char pad020[8];
    void* Map_pTable;          // 0x28
    void* Stack_pBuffer;          // 0x30
    void* m_q38;          // 0x38
    BSSpinLock Lock;  // 0x40
    int uiFlags;            // 0x48
};
#pragma pack(pop)

// Constructs the object.
// src: reasoned name
CombatBlackboard* CombatBlackboard_ctor(CombatBlackboard* self)
{
    self->Map_pTerminator = BSTScatterTableKernel_deadbeef_CombatBlackboardMemberBase_uint;
    self->m_qC = NULL;
    self->Map_uiLastFree = 0;
    self->Map_pTable = NULL;
    self->Stack_pBuffer = NULL;
    self->m_q38 = NULL;
    *BSReadWriteLock_ctor(&self->Lock);
    self->uiFlags = 0;
    return self;
}
}   // namespace ns_CombatBlackboard_ctor

// @f4 0x1410015c0  game/ai/combat/CombatBlackboard.cpp:71
namespace ns_CombatBlackboard_Merge {
struct BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int {
    uint64_t Key;
    uint32_t Value;
    uint32_t padVal;
    BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* pNext;
};

struct Iter {
    BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* cur;
    BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* end;

    Iter(BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct BSTDefaultScatterTable {
    uint32_t pad0;
    uint32_t uiSize;
    uint8_t pad1[0x18];
    BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* pTable;

    Iter Begin() const {
        return Iter(pTable, uiSize);
    }

    BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* End() const {
        return pTable ? pTable + uiSize : 0;
    }
};

struct Wrap {
    uint64_t pad00;
    BSTDefaultScatterTable table;
};
struct Ctx {
    void* __this;
    Wrap* arBlackboard;
};
extern "C" uint32_t __fastcall CombatBlackboard_lambda_de2af572_operator_call(Ctx* ctx, uint64_t key, uint32_t val);

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x1410015c0
void Traverse(void* arg0, Wrap* arBlackboard) {
    Ctx ctx;
    ctx.__this = arg0;
    ctx.arBlackboard = arBlackboard;
    Iter it = arBlackboard->table.Begin();
    BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* end = arBlackboard->table.End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = CombatBlackboard_lambda_de2af572_operator_call(&ctx, it.cur->Key, it.cur->Value);
        it.Advance();
    }
}
}   // namespace ns_CombatBlackboard_Merge

// @f4 0x141001670  game/ai/combat/CombatBlackboard.cpp:123
namespace ns_CombatBlackboard_SaveGame {
struct BGSSaveGameBuffer
{
    void* vtable;                 // +0
    char* pBuffer;                // +8
    unsigned int iBufferSize;     // +0x10
    unsigned int iBufferPosition; // +0x14
};

void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* buffer, const char* str, unsigned int arg);
unsigned int BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer* buffer);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* buffer, unsigned int value);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer* buffer, unsigned int value, unsigned int started);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, unsigned int newSize);

const char* BSFixedString_QString(const BSFixedString* name);

struct CombatBlackboardMemberBase
{
    virtual void v0() {}
    virtual void GetObjectSize() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void DestroyObject() {}
    virtual void MergeObjects() {}
    virtual void SaveObject(BGSSaveGameBuffer* buffer, void* data) const {}
    BSFixedString Name; // +8
};

struct BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int
{
    const CombatBlackboardMemberBase* Key; // +0
    unsigned int Value;                    // +8
    unsigned char reserved[4];             // +0xc
    BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* pNext;                       // +0x10
};

static inline bool IsEmpty(const BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* cur, const BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* end)
{
    return cur < end && cur->pNext == nullptr;
}

struct CombatBlackboard
{
    unsigned char reserved0[0xc]; // +0
    unsigned int uiSize;          // +0xc
    unsigned int uiFree;          // +0x10
    unsigned char reserved1[0x14]; // +0x14
    BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* pTable;             // +0x28
    unsigned char* Stack_pBuffer;  // +0x30
    unsigned char reserved2[0x10]; // +0x38
    unsigned int uiFlags;          // +0x48

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const; // src: PC_PDB_2019 0x141001670
};

void CombatBlackboard::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, uiSize - uiFree);

    BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* end = nullptr;
    BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* pTable = this->pTable;
    BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* cur = nullptr;
    BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* tableEnd = nullptr;
    if (pTable != nullptr)
    {
        cur = pTable;
        tableEnd = &pTable[this->uiSize];
        while (cur < tableEnd ? cur->pNext == end : false)
            ++cur;
    }
    if (this->pTable != nullptr)
    {
        end = &pTable[this->uiSize];
    }
    while (cur != end)
    {
        if ((cur->Value & 0xF0000000u) == 0)
        {
            const char* name = BSFixedString_QString(&cur->Key->Name);
            BGSSaveGameBuffer_SaveString(apSaveGameBuffer, name, 0);
            unsigned int started = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
            unsigned int pos = apSaveGameBuffer->iBufferPosition;
            cur->Key->SaveObject(apSaveGameBuffer, &Stack_pBuffer[cur->Value]);
            BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, apSaveGameBuffer->iBufferPosition - pos, started);
        }
        else
        {
            BGSSaveGameBuffer_SaveString(apSaveGameBuffer, nullptr, 0);
            BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, 0);
        }
        do
            ++cur;
        while (cur < tableEnd && cur->pNext == nullptr);
    }

    unsigned int flags = uiFlags;
    unsigned int newPos = apSaveGameBuffer->iBufferPosition + 4;
    if (newPos > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPos);
    *(unsigned int*)(&apSaveGameBuffer->pBuffer[apSaveGameBuffer->iBufferPosition]) = flags;
    apSaveGameBuffer->iBufferPosition = newPos;
}
}   // namespace ns_CombatBlackboard_SaveGame

// @f4 0x141001ae0  game/ai/combat/CombatBlackboard.cpp:175
namespace ns_CombatBlackboardManager_GetMember {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct BSTScatterTableEntry { uint64_t Key; void* Value; BSTScatterTableEntry* pNext; };

struct BSTDefaultScatterTable {
    uint8_t pad0[0x4];
    uint32_t uiSize;
    uint8_t pad8[0x8];
    BSTScatterTableEntry* pTerminator;
    uint8_t pad18[0x8];
    BSTScatterTableEntry* pTable;

    __forceinline BSTScatterTableEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        BSTScatterTableEntry* result = 0;
        if (pTable) {
            BSTScatterTableEntry* e = &pTable[hash & (uiSize - 1)];
            if (e && e->pNext) {
                do {
                    if (e->Key == key) { result = e; break; }
                    e = e->pNext;
                } while (e && e != pTerminator);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    BSTDefaultScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint64_t& arName)
{
    void* value = 0;
    BSTScatterTableEntry* e = table->table.find(arName);
    if (e)
        value = e->Value;
    return value;
}
}   // namespace ns_CombatBlackboardManager_GetMember

// @f4 0x141001b70  game/ai/combat/CombatBlackboard.cpp:184
namespace ns_CombatBlackboardManager_AddMember {
struct CombatBlackboardMemberBase;
struct CombatBlackboardManager;
struct Object3;
struct BSTScatterTableBase;

struct CombatBlackboardMemberBase
{
    uint8_t pad0[0x8];
    uint64_t Name;
};

struct CombatBlackboardManager
{
    uint8_t pad0[0x8];
    uint64_t m8;
    void AddMember(const CombatBlackboardMemberBase* apArg2);
};

struct Object3
{
    uint64_t pData;
};

struct BSTScatterTableBase
{
    uint8_t pad0[0x20];
    void* pTable;
};

unsigned char BSTScatterTableKernel_SetAt_BSFixedString_CombatBlackboardMemberBase_NoOpPreviousValueFunctor(BSTScatterTableBase*, void*, int, Object3*, void*, void*);
void BSTScatterTableBase_Rehash_BSFixedString_CombatBlackboardMemberBase(BSTScatterTableBase*);
void BSCRC32_GenerateCRC_uint64(void*, uint64_t, int);

void CombatBlackboardManager::AddMember(const CombatBlackboardMemberBase* apMember)
{
    int tmp;
    char tmp2;
    Object3* sub = (Object3*)&apMember->Name;
    BSTScatterTableBase* sub2 = (BSTScatterTableBase*)&m8;
    BSCRC32_GenerateCRC_uint64(&tmp, sub->pData, 0);
    int value3 = tmp;
    if ((BSTScatterTableKernel_SetAt_BSFixedString_CombatBlackboardMemberBase_NoOpPreviousValueFunctor(sub2, sub2->pTable, tmp, sub, &apMember, &tmp2)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_BSFixedString_CombatBlackboardMemberBase(sub2);
        } while (0 == (BSTScatterTableKernel_SetAt_BSFixedString_CombatBlackboardMemberBase_NoOpPreviousValueFunctor(sub2, sub2->pTable, value3, sub, &apMember, &tmp2)));
    }
}
}   // namespace ns_CombatBlackboardManager_AddMember

// @f4 0x141001c10  game/ai/combat/CombatBlackboard.cpp:193
namespace ns_CombatBlackboardManager_GetFlag {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr { uint32_t Key; void* Value; BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* pNext; };

struct BSTDefaultScatterTable_unsigned_int_CombatBlackboardFlag_ptr {
    uint8_t pad0[0x4];
    uint32_t uiSize;
    uint8_t pad8[0x8];
    BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* pTerminator;
    uint8_t pad18[0x8];
    BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* pTable;

    __forceinline BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* result = 0;
        if (pTable) {
            BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* e = &pTable[hash & (uiSize - 1)];
            if (e && e->pNext) {
                do {
                    if (e->Key == key) { result = e; break; }
                    e = e->pNext;
                } while (e && e != pTerminator);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x38];
    BSTDefaultScatterTable_unsigned_int_CombatBlackboardFlag_ptr table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, uint32_t auiFlag)
{
    void* value = 0;
    BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* e = table->table.find(auiFlag);
    if (e)
        value = e->Value;
    return value;
}
}   // namespace ns_CombatBlackboardManager_GetFlag

// @f4 0x141001c90  game/ai/combat/CombatBlackboard.cpp:202
namespace ns_CombatBlackboardManager_AddFlag {

class FlagScatterTable
{
public:
    char pad[0x20];
    void* pTable;
};

class CombatBlackboardManager  // src: PDB 1.10.155
{
public:
    char pad[0x38];
    FlagScatterTable FlagMap;

    void AddFlag(const CombatBlackboardFlag* apFlag);
};


void __cdecl BSCRC32_GenerateCRC_2(int* crcOut, int key, int zero);
bool __cdecl BSTScatterTableKernel_SetAt_CombatBlackboardFlag_NoOpPreviousValueFunctor(FlagScatterTable* table, void* buckets, unsigned int hash, unsigned int* key, const CombatBlackboardFlag** value, NoOpPreviousValueFunctor* previous);
void __cdecl BSTScatterTableBase_Rehash_CombatBlackboardFlag(FlagScatterTable* table);

void CombatBlackboardManager::AddFlag(const CombatBlackboardFlag* apFlag)  // src: PC_PDB_2019 0x141001c90
{
    FlagScatterTable* table = &FlagMap;
    unsigned int aKey = apFlag->uiFlag;
    int aiCRC;
    BSCRC32_GenerateCRC_2(&aiCRC, aKey, 0);
    unsigned int hash = aiCRC;
    NoOpPreviousValueFunctor previous;
    while (!BSTScatterTableKernel_SetAt_CombatBlackboardFlag_NoOpPreviousValueFunctor(table, table->pTable, hash, &aKey, &apFlag, &previous))
    {
        BSTScatterTableBase_Rehash_CombatBlackboardFlag(table);
    }
}
}   // namespace ns_CombatBlackboardManager_AddFlag

// @f4 0x141001d50  game/ai/combat/CombatBlackboard.cpp:73
namespace ns_CombatBlackboard_lambda_de2af572_operator_call {
struct BSTScatterTableDefaultKVStorage {};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry> struct BSTScatterTableHeapAllocator {};
// CombatBlackboard_lambda_de2af572_operator_call: copies one blackboard member's value from a source blackboard into this one, giving the member a
// slot in the destination's buffer first if it has none.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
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
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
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
    template <class> friend class BSTScatterTableKernel;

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
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (; it != itEnd && eResult == BSContainer::Continue; ++it)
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

private:
    void Rehash();

protected:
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

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

// One value kept on a combat blackboard; it knows its size and how to copy itself.
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual unsigned int GetObjectSize() const;                                       // 08
    virtual void CreateObject(void* apDest, const void* apSource) const;       // 10
    virtual void V18();
    virtual void DestroyObject();
    virtual void MergeObjects(void* apDest, const void* apSource) const;                // 28
};

class CombatBehaviorStack
{
public:
    void CheckBuffer(unsigned int auiSize);

    // Reserves room for a value at the end of the buffer and returns its offset.
    unsigned int Allocate(unsigned int auiSize)
    {
        const unsigned int uiNewSize = ((auiSize + 3) & ~3u) + uiSize;
        CheckBuffer(uiNewSize);
        const unsigned int uiOffset = uiSize;
        uiSize = uiNewSize;
        return uiOffset;
    }

    char* pBuffer;              // 00
    unsigned int uiBufferSize;    // 08
    unsigned int uiSize;        // 0c
};

class CombatBlackboard
{
public:
    BSTHashMap<const CombatBlackboardMemberBase*, unsigned int> Map;   // 00
    CombatBehaviorStack Stack;                                                 // 30
};

// Copies the members of one blackboard into another.
struct CopyBlackboardMemberFunctor
{
    BSContainer::ForEachResult CombatBlackboard_lambda_de2af572_operator_call(const CombatBlackboardMemberBase* apMember, unsigned int auiSourceOffset);

    CombatBlackboard* __this;    // 00
    CombatBlackboard* arBlackboard;  // 08
};

BSContainer::ForEachResult CopyBlackboardMemberFunctor::CombatBlackboard_lambda_de2af572_operator_call(const CombatBlackboardMemberBase* apMember, unsigned int auiOffset)
{
    unsigned int uioffset;
    if (__this->Map.GetValue(apMember, uioffset))
    {
        apMember->MergeObjects(__this->Stack.pBuffer + uioffset, arBlackboard->Stack.pBuffer + auiOffset);
    }
    else
    {
        uioffset = __this->Stack.Allocate(apMember->GetObjectSize());
        apMember->CreateObject(__this->Stack.pBuffer + uioffset, arBlackboard->Stack.pBuffer + auiOffset);
        __this->Map.SetAt(apMember, uioffset);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatBlackboard_lambda_de2af572_operator_call

// @f4 0x141001f10  game/ai/combat/CombatBlackboard.cpp:137
namespace ns_CombatBlackboard_lambda_32632f4d_operator_call {

struct BGSSaveGameBuffer
{
    void* context;
    char* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

struct CombatBlackboard
{
    std::aligned_storage<0x30, 8>::type Map;
    const char* Stack_pBuffer;
};

struct StateOffset
{
    uint32_t value;
};

struct CombatBlackboardMemberBase;
struct ProcedureDispatch
{
    void (*operations[6])();
    void (*SaveObject)(CombatBlackboardMemberBase* procedure, BGSSaveGameBuffer* buffer, const void* state);
};

struct CombatBlackboardMemberBase
{
    const ProcedureDispatch* dispatch;
    FixedString Name;
};

struct ProcedureSaveContext
{
    const CombatBlackboard* __this;
    BGSSaveGameBuffer* const* apSaveGameBuffer;
};

const char* BSFixedString_QString(const FixedString* value);
void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* writer, const char* text, bool force);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer* writer);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer* writer, uint32_t length, uint32_t sizePosition);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* writer, uint32_t value);

int CombatBlackboard_lambda_32632f4d_operator_call(ProcedureSaveContext* context, CombatBlackboardMemberBase* const& pmember, const StateOffset& uioffset)
{
    const uint32_t offsetFlags = 0xf0000000;
    if (!(uioffset.value & offsetFlags))
    {
        BGSSaveGameBuffer_SaveString(*context->apSaveGameBuffer, BSFixedString_QString(&pmember->Name), false);
        const uint32_t isizePosition = BGSSaveGameBuffer_StartVariableSizedValue(*context->apSaveGameBuffer);
        BGSSaveGameBuffer* writer = *context->apSaveGameBuffer;
        const uint32_t previousPosition = writer->iBufferPosition;
        pmember->dispatch->SaveObject(pmember, writer, context->__this->Stack_pBuffer + uioffset.value);
        writer = *context->apSaveGameBuffer;
        BGSSaveGameBuffer_SaveVariableSizedValue_2(writer, writer->iBufferPosition - previousPosition, isizePosition);
    }
    else
    {
        BGSSaveGameBuffer_SaveString(*context->apSaveGameBuffer, 0, false);
        BGSSaveGameBuffer_SaveVariableSizedValue(*context->apSaveGameBuffer, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatBlackboard_lambda_32632f4d_operator_call

// @f4 0x141002000  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_32632f4d {
int CombatBlackboard_lambda_32632f4d_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    uint64_t field_18;
    Entry* pTable;

    Entry* end() const
    {
        return pTable ? pTable + uiSize : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_CombatBlackboardMemberBase(BSTScatterTableBase* table, void* aFunctor)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->pTable) {
        current = table->pTable;
        limit = table->pTable + table->uiSize;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = CombatBlackboard_lambda_32632f4d_operator_call(aFunctor, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_32632f4d

// @f4 0x1410020a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_de2af572 {
extern "C" uint32_t CombatBlackboard_lambda_de2af572_operator_call(void* visitor, uint64_t key, uint32_t val);

struct BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int {
    uint64_t Key;
    uint32_t Value;
    uint32_t padVal;
    BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* pNext;
};

struct Iter {
    BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* cur;
    BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* end;

    Iter(BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct BSTScatterTableBase {
    uint32_t pad0;
    uint32_t uiSize;
    uint8_t pad1[0x18];
    BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* pTable;

    Iter Begin() const {
        return Iter(pTable, uiSize);
    }

    BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* End() const {
        return pTable ? pTable + uiSize : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void TraverseEntries(BSTScatterTableBase* table, void* aFunctor) {
    Iter it = table->Begin();
    BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = CombatBlackboard_lambda_de2af572_operator_call(aFunctor, it.cur->Key, it.cur->Value);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_de2af572

// @f4 0x141002140  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const*>::TableEntry*, unsigned int, const unsigned int&, const CombatBlackboardFlag*&) const;

// @f4 0x1410021b0  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableEntry*, unsigned int, const BSFixedString&, const CombatBlackboardMemberBase*&) const;

// @f4 0x141002220  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<CombatBlackboardMemberBase const*, unsigned int>::TableBase::KillTable(void (&)(const CombatBlackboardMemberBase* const&, const unsigned int&), bool);

// @f4 0x1410022e0  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const*>::TableEntry*, unsigned int, const unsigned int&, const CombatBlackboardFlag* const&, BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141002450  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableEntry*, unsigned int, const BSFixedString&, const CombatBlackboardMemberBase* const&, BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1410025c0  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const*>::TableBase::SetAtImpl(const unsigned int&, const CombatBlackboardFlag* const&, BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141002650  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableBase::SetAtImpl(const BSFixedString&, const CombatBlackboardMemberBase* const&, BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1410027a0  bscore/BSTScatterTable.h:1611
template BSTScatterTableDefaultKVStorage<BSFixedString, CombatBlackboardMemberBase const*>::BSTScatterTableDefaultKVStorage(const BSFixedString&, const CombatBlackboardMemberBase* const&);

// @f4 0x1410027f0  bscore/BSTScatterTable.h:70
template BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const*, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry*, const BSFixedString&, const CombatBlackboardMemberBase* const&);

// @f4 0x1410028f0  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<CombatBlackboardMemberBase const*, unsigned int>::TableBase::~BSTScatterTableBase();

// @f4 0x1410029f0  game/ai/combat/CombatBehaviorStack.inl:19
namespace ns_CombatBehaviorStack_dtor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void CombatBehaviorStack_dtor(const CombatBehaviorStack* storage)
{
    void* block = storage->pBuffer;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_CombatBehaviorStack_dtor

// @f4 0x141002aa0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatBlackboardMemberBase_BSTScatterTableDefaultKVStorage {
struct BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int
{
    void *Key;
    void *field08;
    void *pNext;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void *allocator, int *state);
void MemoryManager_Deallocate(void *allocator, void *memory, unsigned int flags);

BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int *BSTScatterTableEntry_scalar_deleting_dtor_CombatBlackboardMemberBase_BSTScatterTableDefaultKVStorage(BSTScatterTableEntry_CombatBlackboardMemberBase_ptr_unsigned_int *object, unsigned char flags)
{
    object->pNext = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatBlackboardMemberBase_BSTScatterTableDefaultKVStorage

// @f4 0x141002af0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t CombatBlackboardMemberBase_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* CombatBlackboardMemberBase_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = CombatBlackboardMemberBase_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 8);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x141002b60  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatBlackboardFlag const*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x141002bb0  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase const*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x141002cc0  game/ai/combat/CombatBehaviorStack.inl:179
namespace ns_CombatBehaviorStack_Clear {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct CombatBehaviorStack {
    void* pBuffer;
    void* unk08;
};

extern "C" void CombatBehaviorStack_Clear(CombatBehaviorStack* self)
{
    void* node = self->pBuffer;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    self->pBuffer = nullptr;
    self->unk08 = nullptr;
}
}   // namespace ns_CombatBehaviorStack_Clear

// @f4 0x141002d40  bscore/BSTScatterTable.h:209
template void BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableKernel::ConstructEntry(BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableEntry*, BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableEntry*, const BSFixedString&, const CombatBlackboardMemberBase* const&);

// @f4 0x141002e70  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const*>::TableEntry* BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const*>::TableEntry*, unsigned int, const unsigned int&) const;

// @f4 0x141002ed0  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableEntry* BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableEntry*, unsigned int, const BSFixedString&) const;

// @f4 0x141002f30  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const*>::TableBase::GetAtImpl(const unsigned int&, const CombatBlackboardFlag*&) const;

// @f4 0x141002fe0  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableBase::GetAtImpl(const BSFixedString&, const CombatBlackboardMemberBase*&) const;

// @f4 0x141003080  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const*>::TableEntry* BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const*>::TableEntry*);

// @f4 0x1410030e0  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableEntry* BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableEntry*);

// @f4 0x141003240  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<CombatBlackboardMemberBase const*, unsigned int>::TableKernel::NoOpFunctor(const CombatBlackboardMemberBase* const&, const unsigned int&);

// @f4 0x141003250  bscore/bsthashmap.h:309
template unsigned int BSTHashMap<CombatBlackboardMemberBase const*, unsigned int>::MapBase::QSize() const;

// @f4 0x141003260  bscore/BSTScatterTable.h:1243
template unsigned int BSTDefaultScatterTable<CombatBlackboardMemberBase const*, unsigned int>::TableBase::QSizeImpl() const;

// @f4 0x141003270  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<CombatBlackboardMemberBase const*, unsigned int>::TableEntry* BSTDefaultScatterTable<CombatBlackboardMemberBase const*, unsigned int>::TableKernel::QTerminatorAddr();

// @f4 0x141003280  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const*>::TableBase::Rehash();

// @f4 0x141003390  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableBase::Rehash();

// @f4 0x1410034c0  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const*>::TableEntry*, unsigned int, BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const*>::TableEntry*);

// @f4 0x141003610  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableEntry*);

// @f4 0x141003760  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<unsigned int, CombatBlackboardFlag const*>::TableBase::SetAtImpl(const unsigned int&, const CombatBlackboardFlag* const&);

// @f4 0x1410037f0  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<BSFixedString, CombatBlackboardMemberBase const*>::TableBase::SetAtImpl(const BSFixedString&, const CombatBlackboardMemberBase* const&);
