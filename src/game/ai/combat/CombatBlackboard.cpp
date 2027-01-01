// Functions of game/ai/combat/CombatBlackboard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>
#include <type_traits>
#include <new>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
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
namespace ns_BSTScatterTableKernel_GetAt_CombatBlackboard {
struct BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr
{
	uint32_t Key;
	void* Value;
	BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* pNext;
};

struct BSTScatterTableKernel
{
	uint32_t unk00;
	uint32_t uiSize;
	uint64_t unk08;
	BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* pTerminator;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_CombatBlackboard(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* found = NULL;
	if (apTable)
	{
		BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* entry = &apTable[auiHashValue & (table->uiSize - 1)];
		if (entry && entry->pNext)
		{
			do
			{
				if (entry->Key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->pNext;
			} while (entry && entry != table->pTerminator);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->Value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatBlackboard

// @f4 0x1410021b0  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_CombatBlackboard_2(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x141002220  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_CombatBlackboardMemberBase_uint {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_CombatBlackboardMemberBase_uint(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_CombatBlackboardMemberBase_uint

// @f4 0x1410022e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_CombatBlackboardFlag_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* pTerminator;
};

extern BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* BSTScatterTableKernel_GetNewEntry_CombatBlackboardFlag(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* entry, BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* next, const uint32_t* key, const uintptr_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* start, const uint32_t* key)
{
    BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_CombatBlackboardFlag_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* pentry = BSTScatterTableKernel_GetNewEntry_CombatBlackboardFlag(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(pentry, phead->pNext, aKey, aValue);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatBlackboardFlag_NoOpPreviousValueFunctor

// @f4 0x141002450  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_CombatBlackboardMemberBase_NoOpPreviousValueFunctor {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* pData;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct BSTScatterTableEntry
{
	BSFixedString Key;           // 00
	void* Value;                 // 08
	BSTScatterTableEntry* pNext;     // 10

	BSTScatterTableEntry(const BSFixedString& a_key, void* const& a_value, BSTScatterTableEntry* a_next) :
		Key(a_key), Value(a_value), pNext(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_CombatBlackboardMemberBase(BSTScatterTableEntry* a_entry, BSTScatterTableEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	BSTScatterTableEntry* m_eolPtr;   // 10

	BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_CombatBlackboardMemberBase(BSTScatterTableEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	BSTScatterTableEntry* Find(BSTScatterTableEntry* a_start, const BSFixedString& a_key) const
	{
		BSTScatterTableEntry* iter = a_start;
		do {
			if (iter->Key.pData == a_key.pData) {
				return iter;
			}
			iter = iter->pNext;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedString_CombatBlackboardMemberBase_NoOpPreviousValueFunctor(BSTScatterTableEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSFixedString_CombatBlackboardMemberBase_NoOpPreviousValueFunctor(BSTScatterTableEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		BSTScatterTableEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->pNext) {
			new (entry) BSTScatterTableEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			BSTScatterTableEntry* found = Find(entry, aKey);
			if (found) {
				found->Value = aValue;
				inserted = true;
			} else {
				BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_CombatBlackboardMemberBase(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->Key.pData, 0);
					BSTScatterTableEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_CombatBlackboardMemberBase(freeEntry, entry->pNext, aKey, aValue);
						entry->pNext = freeEntry;
					} else {
						BSTScatterTableEntry* prev = home;
						while (prev->pNext != entry) {
							prev = prev->pNext;
						}
						memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), entry, sizeof(BSTScatterTableEntry));
						prev->pNext = freeEntry;
						BSTScatterTableKernel_ConstructEntry_CombatBlackboardMemberBase(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_CombatBlackboardMemberBase_NoOpPreviousValueFunctor

// @f4 0x1410025c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_CombatBlackboardFlag_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_CombatBlackboardFlag_NoOpPreviousValueFunctor(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_CombatBlackboardFlag(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_CombatBlackboardFlag_BSTScatterTableKernel(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_CombatBlackboardFlag_NoOpPreviousValueFunctor(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_CombatBlackboardFlag(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_CombatBlackboardFlag_BSTScatterTableKernel

// @f4 0x141002650  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_CombatBlackboardMemberBase_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSFixedString_CombatBlackboardMemberBase(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_CombatBlackboardMemberBase_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_CombatBlackboardMemberBase_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_CombatBlackboardMemberBase_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSFixedString_CombatBlackboardMemberBase(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_CombatBlackboardMemberBase_BSTScatterTableKernel

// @f4 0x1410027a0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_CombatBlackboardMemberBase {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_CombatBlackboardMemberBase(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_CombatBlackboardMemberBase

// @f4 0x1410027f0  bscore/BSTScatterTable.h:70
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t pNext;

    PairItem* BSTScatterTableEntry_ctor_CombatBlackboardMemberBase(uint64_t apNext, const void* aKey, const uint64_t& aValue);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_CombatBlackboardMemberBase(uint64_t apNext, const void* aKey, const uint64_t& aValue) {
    BSFixedString_ctor_2(&name, aKey);
    val = aValue;
    pNext = apNext;
    return this;
}

// @f4 0x1410028f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CombatBlackboardMemberBase_uint {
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

void BSTScatterTableKernel_NoOpFunctor_CombatBlackboardMemberBase_uint(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_CombatBlackboardMemberBase_uint(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_CombatBlackboardMemberBase_uint(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_CombatBlackboardMemberBase_uint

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
namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatBlackboardFlag {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CombatBlackboardFlag(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatBlackboardFlag

// @f4 0x141002bb0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_CombatBlackboardMemberBase {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSFixedString_CombatBlackboardMemberBase(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_CombatBlackboardMemberBase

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
namespace ns_BSTScatterTableKernel_ConstructEntry_CombatBlackboardMemberBase {
// src: PDB 1.10.155


// src: PDB 1.10.155 -- BSFixedString::BSFixedString(BSFixedString* dst, const BSFixedString* src)
extern void BSFixedString_ctor_2(BSFixedString* dst, const BSFixedString* src);

// src: PDB 1.10.155 -- BSTScatterTableEntry<BSFixedString, const CombatBlackboardMemberBase*>
struct BSTScatterTableEntry {
    BSFixedString Key;                        // 0x00
    const CombatBlackboardMemberBase* Value;  // 0x08
    BSTScatterTableEntry* pNext;              // 0x10
};

// src: PDB 1.10.155 -- BSTScatterTableKernel<...>::ConstructEntry
void BSTScatterTableKernel_ConstructEntry_CombatBlackboardMemberBase(BSTScatterTableEntry* apEntry,
                   BSTScatterTableEntry* apNext,
                   const BSFixedString* aKey,
                   const CombatBlackboardMemberBase** aValue)
{
    if (apEntry)
    {
        BSFixedString_ctor_2(&apEntry->Key, aKey);
        const CombatBlackboardMemberBase* value = *aValue;
        apEntry->pNext = apNext;
        apEntry->Value = value;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_CombatBlackboardMemberBase

// @f4 0x141002e70  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_CombatBlackboard_3 {
struct BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* pTerminator;

    BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* BSTScatterTableKernel_GetAt_CombatBlackboard_3(BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_CombatBlackboard_3(BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* presult = 0;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatBlackboard_3

// @f4 0x141002ed0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_CombatBlackboard_4 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_CombatBlackboard_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_CombatBlackboard_4(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatBlackboard_4

// @f4 0x141002f30  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_CombatBlackboardFlag {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashMapEntry* pTerminator;
    uint64_t unk18;
    HashMapEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_CombatBlackboardFlag(const BSTScatterTableBase* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->pTable) {
        const HashMapEntry* entry = &a_map->pTable[hash & (a_map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->pTerminator);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CombatBlackboardFlag

// @f4 0x141002fe0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_CombatBlackboardMemberBase {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct BSTScatterTableEntry {
    const void *Key;    // +0x00
    uint64_t Value;     // +0x08
    BSTScatterTableEntry *pNext;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct BSTScatterTableBase {
    uint32_t unk000;      // +0x00
    uint32_t uiSize;        // +0x04
    uint32_t uiFree;      // +0x08
    uint32_t uiLastFree;      // +0x0c
    BSTScatterTableEntry *pTerminator;       // +0x10
    uint64_t unk018;      // +0x18
    BSTScatterTableEntry *pTable;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BSFixedString_CombatBlackboardMemberBase(BSTScatterTableBase *table, const BSFixedString* aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey->pData, 0);

    BSTScatterTableEntry *found = 0;
    BSTScatterTableEntry *buckets = table->pTable;
    if (buckets) {
        uint64_t index = (table->uiSize - 1) & (uint64_t)hash;
        BSTScatterTableEntry *entry = &buckets[index];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == reinterpret_cast<void*>(aKey->pData)) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->Value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_CombatBlackboardMemberBase

// @f4 0x141003080  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBlackboardFlag {
// BSTScatterTableEntry<uint, CombatBlackboardFlag*>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* pNext;
};

// BSTScatterTableKernel for keys uint and values CombatBlackboardFlag*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* GetNewEntry(BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* apTable)
{
    BSTScatterTableEntry_unsigned_int_CombatBlackboardFlag_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBlackboardFlag

// @f4 0x1410030e0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_CombatBlackboardMemberBase {
// BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase*>: one slot of the hash table.
struct BSTScatterTableEntry {
    void* Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableKernel for keys BSFixedString and values CombatBlackboardMemberBase*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* GetNewEntry(BSTScatterTableEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_CombatBlackboardMemberBase

// @f4 0x141003240  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatBlackboardMemberBase_uint {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CombatBlackboardMemberBase_uint()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatBlackboardMemberBase_uint

// @f4 0x141003250  bscore/bsthashmap.h:309
struct Obj {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_CombatBlackboardMemberBase(Obj* self) { return self->uiSize - self->uiFree; }

// @f4 0x141003260  bscore/BSTScatterTable.h:1243
struct Record
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTScatterTableBase_QSizeImpl_CombatBlackboardMemberBase(const Record* record)
{
    return record->uiSize - record->uiFree;
}

// @f4 0x141003270  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatBlackboardMemberBase {
extern char BSTScatterTableKernel_deadbeef_CombatBlackboardMemberBase_uint;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_CombatBlackboardMemberBase() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_CombatBlackboardMemberBase() const
{
    return &BSTScatterTableKernel_deadbeef_CombatBlackboardMemberBase_uint;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatBlackboardMemberBase

// @f4 0x141003280  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CombatBlackboardFlag {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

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


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_CombatBlackboardFlag_BSTScatterTableHeapAllocator(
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
    void BSTScatterTableBase_Rehash_CombatBlackboardFlag();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_CombatBlackboardFlag() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_CombatBlackboardFlag_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatBlackboardFlag

// @f4 0x141003390  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFixedString_CombatBlackboardMemberBase {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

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

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSFixedString_CombatBlackboardMemberBase_BSTScatterTableHeapAllocator(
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
    void BSTScatterTableBase_Rehash_BSFixedString_CombatBlackboardMemberBase();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BSFixedString_CombatBlackboardMemberBase() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_BSFixedString_CombatBlackboardMemberBase_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedString_CombatBlackboardMemberBase

// @f4 0x1410034c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_CombatBlackboardFlag_BSTScatterTableHeapAllocator {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_CombatBlackboardFlag(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_CombatBlackboardFlag_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_CombatBlackboardFlag(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatBlackboardFlag_BSTScatterTableHeapAllocator

// @f4 0x141003610  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_CombatBlackboardMemberBase_BSTScatterTableHeapAllocator {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_CombatBlackboardMemberBase(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSFixedString_CombatBlackboardMemberBase_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSFixedString_CombatBlackboardMemberBase(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_CombatBlackboardMemberBase_BSTScatterTableHeapAllocator

// @f4 0x141003760  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_CombatBlackboardFlag_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBlackboardFlag_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_CombatBlackboardFlag(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_CombatBlackboardFlag_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_CombatBlackboardFlag_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_CombatBlackboardFlag(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_CombatBlackboardFlag_BSTScatterTableHeapAllocator

// @f4 0x1410037f0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_CombatBlackboardMemberBase_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_CombatBlackboardMemberBase_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedString_CombatBlackboardMemberBase(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_CombatBlackboardMemberBase_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_CombatBlackboardMemberBase_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSFixedString_CombatBlackboardMemberBase(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_CombatBlackboardMemberBase_BSTScatterTableHeapAllocator
