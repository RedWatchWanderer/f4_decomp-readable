// Functions of game/misc/RadioManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <cmath>
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <string.h>
#include <new>

// @f4 0x140cc0ed0
namespace ns_RadioManager_LoadGame {
// One slot of the float set: the key and the next slot of its chain (null while the slot is free).
struct FloatSetEntry {
    float key;
    uint32_t pad04;
    FloatSetEntry* next;

    void Set(float newKey, FloatSetEntry* newNext)
    {
        key = newKey;
        next = newNext;
    }
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t data, uint32_t seed);

// A scatter-table set of floats.
struct FloatSet {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    FloatSetEntry* sentinel;
    uint64_t unk18;
    FloatSetEntry* entries;

    void BSTScatterTableBase_Rehash_RadioManager_3();

    // CRC32 of a key's bits.
    static uint32_t Hash(const float& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, reinterpret_cast<const uint32_t&>(key), 0);
        return hash;
    }

    // Adds value unless it is already present, growing the table when it has no free slot.
    void Insert(const float& value)
    {
        size_t hash = Hash(value);
        for (;;) {
            FloatSetEntry* table = entries;
            if (table) {
                uint32_t mask = capacity - 1;
                FloatSetEntry* bucket = &table[mask & hash];
                if (!bucket->next) {
                    bucket->Set(value, sentinel);
                    --freeCount;
                    return;
                }
                FloatSetEntry* end = sentinel;
                FloatSetEntry* entry = bucket;
                do {
                    if (value == entry->key) {
                        return;
                    }
                    entry = entry->next;
                } while (entry != end);
                FloatSetEntry* freeEntry = 0;
                if (freeCount) {
                    do {
                        lastFree = (lastFree - 1) & mask;
                        FloatSetEntry* candidate = &table[lastFree];
                        if (!candidate->next) {
                            freeEntry = candidate;
                        }
                    } while (!freeEntry);
                    --freeCount;
                    FloatSetEntry* home = &table[Hash(bucket->key) & (capacity - 1)];
                    if (bucket == home) {
                        FloatSetEntry* next = bucket->next;
                        float key = value;
                        freeEntry->next = next;
                        freeEntry->key = key;
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(FloatSetEntry), bucket, sizeof(FloatSetEntry));
                        home->next = freeEntry;
                        bucket->Set(value, sentinel);
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash_RadioManager_3();
        }
    }
};

extern FloatSet DiscoveredFreqs_at_8;

struct LoadStream;

uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(LoadStream* stream);
void BGSLoadGameBuffer_LoadDataEndian(LoadStream* stream, void* buffer, uint32_t size, uint32_t count);

// Reads a count and that many floats from the stream into the global float set.
void RadioManager_LoadGame(LoadStream* stream)
{
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(stream);
    for (uint32_t i = 0; i < count; ++i) {
        float value;
        BGSLoadGameBuffer_LoadDataEndian(stream, &value, 4, 4);
        DiscoveredFreqs_at_8.Insert(value);
    }
}
}   // namespace ns_RadioManager_LoadGame

// @f4 0x140cc1b20
namespace ns_RadioManager_IsPlayerListening {
struct Tracker
{
    char pad00[0x48];
    float value;                // 0x48
    char pad4C[0x10];
    bool active;                // 0x5C
};

extern char RadioStateLock_2;      // lock
extern Tracker* pPipboyReceiver_2;

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

// Under the lock: true when the active tracker holds a non-zero value within 0.01 of the given one.
bool RadioManager_IsPlayerListening(float value)
{
    bool result = false;
    BSReadWriteLock_LockForRead(&RadioStateLock_2);
    Tracker* tracker = pPipboyReceiver_2;
    if (tracker && tracker->active && tracker->value != 0.0f)
        result = fabsf(tracker->value - value) <= 0.01f;
    BSReadWriteLock_UnlockRead(&RadioStateLock_2);
    return result;
}
}   // namespace ns_RadioManager_IsPlayerListening

// @f4 0x140cc44d0
namespace ns_CanPipboyDetect {
float BGSAudio_QPipboyRadioMinFrequency(); // minimum
float BGSAudio_QPipboyRadioMaxFrequency(); // maximum

// True when the value lies within [minimum, maximum].
bool CanPipboyDetect(float value)
{
    return value >= BGSAudio_QPipboyRadioMinFrequency() && value <= BGSAudio_QPipboyRadioMaxFrequency();
}
}   // namespace ns_CanPipboyDetect

// @f4 0x140cc5dd0
namespace ns_CalcSignalLevel {
extern float real_3f800000;
extern float fRadioMinSignalLevel_uValue_str;

float CalcSignalLevel(float x, float x2, float x3)
{
    float f;
    float result;
    float f2;
    f = (x - x3) / (x2 - x3);
    if (!(f <= (float)0)) {
        result = real_3f800000;
        if (f < result) goto done;
        goto done2;
    }
    f = (float)0;
    done:
    result = f;
    done2:
    if (!(x > x3)) {
        f2 = fRadioMinSignalLevel_uValue_str;
        if (!(result >= f2)) {
            result = f2;
        }
    }
    return result;
}
}   // namespace ns_CalcSignalLevel

// @f4 0x140cc79a0
namespace ns_lambda_5df70e84_operator_call {
// src: PDB 1.10.155  anonymous namespace ReceiverData (RadioManager.cpp)
struct ReceiverData
{
    unsigned char gap00[0x48];
    float fTunedFreq;          // 0x48
    float fCurrFreq;           // 0x4c
    unsigned char gap50[0x0c];
    bool bEnabled;             // 0x5c
};

// src: PDB 1.10.155  RangeInfo
struct RangeInfo
{
    unsigned char gap00[0x3c];
    bool BestInOuterRadius;    // 0x3c
};

struct RADIO_DATA;

// BSPointerHandle / BSUntypedPointerHandle<21,5> storage (one 32-bit bit field)
// src: PDB 1.10.155
struct TransmitterHandle
{
    unsigned int iBits;
};

// src: PDB 1.10.155  RegisterRadioTransmitterImpl::__l58 lambda captures
struct RadioRegisterContext
{
    const float* fnewTransFreq;
    TransmitterHandle* hnewTransRef;
    RADIO_DATA* radioData;
    TransmitterHandle* hsourceTransRef;
};

float BGSAudio_QRadioFuzzyRange();
RangeInfo* ReceiverData_UpdateRangeInfo(ReceiverData* receiver, TransmitterHandle* transRef, RADIO_DATA* radioData, TransmitterHandle* sourceRef, void* unused);
void ReceiverData_SetTunedFreq(ReceiverData* receiver, float freq);

extern const float real_7f7fffff;       // FLT_MAX in the low dword
extern const unsigned char xmm_7fffffff7fffffff7fffffff7fffffff;  // 0x7fffffff sign mask

// src: PDB 1.10.155  <lambda_5df70e840502a2f2058f94d7a9b24da0>::operator()
// Tests one receiver against a newly registered transmitter: retunes the
// receiver when the new frequency is closer than the tuned one, then keeps
// the scatter-table walk going.
int lambda_5df70e84_operator_call(RadioRegisterContext* context, ReceiverData* unused, ReceiverData* receiver)
{
    if (receiver->bEnabled)
    {
        float freqDist = fabsf(receiver->fCurrFreq - *context->fnewTransFreq);
        float fuzzyRange = BGSAudio_QRadioFuzzyRange();
        if (freqDist <= fuzzyRange)
        {
            float tunedFreq = receiver->fTunedFreq;
            float tunedDist;
            if (tunedFreq == 0.0f)
                tunedDist = real_7f7fffff;
            else
                tunedDist = fabsf(receiver->fCurrFreq - tunedFreq);

            if (freqDist < tunedDist)
            {
                TransmitterHandle sourceRef;
                sourceRef = *context->hsourceTransRef;

                TransmitterHandle transRef;
                transRef = *context->hnewTransRef;

                if (ReceiverData_UpdateRangeInfo(receiver, &transRef, context->radioData, &sourceRef, nullptr)->BestInOuterRadius)
                    ReceiverData_SetTunedFreq(receiver, *context->fnewTransFreq);
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_5df70e84_operator_call

// @f4 0x140cc7b70
namespace ns_lambda_57ffba7b_operator_call {
extern "C" void ReceiverData_RecalcTunedFreq(void* other);

// src: reasoned name
struct Other
{
    uint8_t m_auGap00[0x48];
    float   m_fField48;  // 0x48
    uint8_t m_auGap4c[0x10];
    uint8_t m_byte5c;    // 0x5c
};

// src: reasoned name
int lambda_57ffba7b_operator_call(void** a, uint32_t b, Other* other)
{
    if (other->m_byte5c && other->m_fField48 == *(float*)*a)
        ReceiverData_RecalcTunedFreq(other);

    return 1;
}
}   // namespace ns_lambda_57ffba7b_operator_call

// @f4 0x140cc7e40
namespace ns_lambda_a8793249_operator_call {
// src: PC_PDB_2019 0x140cc7e40
// RadioManager.cpp lambda (ahTransRef, apTransData): for a transmitter on the receiver's frequency, copies whether the
// Pip-Boy receiver has it in range into the captured flag; stops the visit once that flag is set.

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned int data, unsigned int seed);
}

// src: PC_PDB_2019 (ObjectRefHandle, reduced)
struct ObjectRefHandle
{
    unsigned int handle;
};

// src: PC_PDB_2019 (TransmitterData, reduced)
struct TransmitterData
{
    char unk00[0x38];
    float fFrequency;       // 38
};

// src: PC_PDB_2019 (ReceiverData::TransmitterInfo, reduced)
struct TransmitterInfo
{
    char unk00[0x3c];
    bool bInRange;          // 3c
};

// src: PC_PDB_2019 (BSTScatterTableEntry<ObjectRefHandle, TransmitterInfo*>)
struct TransmitterMapEntry
{
    ObjectRefHandle key;            // 00
    TransmitterInfo* value;         // 08
    TransmitterMapEntry* next;      // 10
};

// src: PC_PDB_2019 (BSTHashMap<ObjectRefHandle, TransmitterInfo*>, reduced)
struct TransmitterMap
{
    __forceinline bool GetAt(const ObjectRefHandle& key, TransmitterInfo*& aValue) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.handle, 0);
        TransmitterMapEntry* pResult = 0;
        if (entries) {
            TransmitterMapEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key.handle == key.handle) {
                        pResult = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool bFound = pResult != 0;
        if (bFound)
            aValue = pResult->value;
        return bFound;
    }

    char unk00[0xc];
    unsigned int capacity;              // 0c
    char unk10[0x8];
    TransmitterMapEntry* sentinel;      // 18
    char unk20[0x8];
    TransmitterMapEntry* entries;       // 28
};

// src: PC_PDB_2019 (`anonymous-namespace'::ReceiverData, reduced)
struct ReceiverData
{
    TransmitterMap Transmitters;
};

extern ReceiverData* pPipboyReceiver_2;   // pPipboyReceiver

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The lambda's captures (both by reference).
struct FrequencyCaptures
{
    const float* pfFrequency;
    bool* pbInRange;
};

BSContainer::ForEachResult lambda_a8793249_operator_call(const FrequencyCaptures* self, const ObjectRefHandle& ahTransRef, TransmitterData* apTransData)
{
    if (fabsf(apTransData->fFrequency - *self->pfFrequency) <= 0.01f) {
        TransmitterInfo* pInfo;
        if (pPipboyReceiver_2->Transmitters.GetAt(ahTransRef, pInfo))
            *self->pbInRange = pInfo->bInRange;
    }
    return *self->pbInRange ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_lambda_a8793249_operator_call

// @f4 0x140cc7f30
namespace ns_lambda_d5b93287_operator_call {
class TESObjectREFR;
class BGSSoundOutput;
class BSActorPathingMessageQueue;
class lambda_b575ef25277f41d5d3191f2b66e7ca30;

// src: PDB 1.10.155, radio data and receiver range map layouts
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class BSSoundHandle
{
public:
    unsigned int iSoundID;     // 00
    bool bAssumeSuccess;       // 04
    unsigned char eState;      // 05
};

template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    const TLookup& QKey() const { return Key; }
    const TStored& QValue() const { return Value; }

private:
    TLookup Key;
    TStored Value;
};

template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{

};

template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int Count>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType Entry;

    static bool IsEmpty(Entry* aCur, const Entry* aEnd)
    {
        return aCur < aEnd && aCur->pNext == 0;
    }

    static Entry* GetOccupied(Entry* aEntry, const Entry* aEnd)
    {
        while (IsEmpty(aEntry, aEnd))
            ++aEntry;
        return aEntry;
    }

protected:
    unsigned int uiSize;      // 04
    unsigned int uiFree;      // 08
    unsigned int uiLastFree;  // 0c
    Entry* pTerminator;       // 10
};

template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename BSTScatterTableKernel<TTraits>::Entry Entry;

    struct ConstIterator
    {
        ConstIterator(Entry* aCurr, const Entry* aEnd) : pCurr(aCurr), pEnd(aEnd) {}

    bool operator!=(const ConstIterator& aRhs) const { return pCurr != aRhs.pCurr; }
        void operator++()
        {
            do
                ++pCurr;
            while (pCurr < pEnd && !pCurr->pNext);
        }

        Entry* pCurr;
        const Entry* pEnd;
    };

    ConstIterator BeginImpl() const
    {
        Entry* aEntry = 0;
        Entry* aEnd = 0;
        if (pTable)
        {
            aEnd = pTable + this->uiSize;
            aEntry = BSTScatterTableKernel<TTraits>::GetOccupied(pTable, aEnd);
        }
        return ConstIterator(aEntry, aEnd);
    }

    ConstIterator EndImpl() const
    {
        Entry* aEnd = pTable ? pTable + this->uiSize : 0;
        return ConstIterator(aEnd, aEnd);
    }

    template <class TFunctor>
    void ForEachImpl(const TFunctor& aFunctor) const
    {
        for (ConstIterator iter = BeginImpl(), iterEnd = EndImpl(); iter != iterEnd; ++iter)
            aFunctor(iter.pCurr->QKey(), iter.pCurr->QValue());
    }


protected:
    Entry* pTable;  // 20
};

template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int Count>
class BSTScatterTable
    : public BSTScatterTableBase<
          BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>,
                                TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, Count> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable
    : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                             BSTScatterTableHeapAllocator, 8>
{
};

template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType TableType;
    typedef typename TableType::ConstIterator ConstIterator;

    ConstIterator Begin() const { return this->BeginImpl(); }
    ConstIterator End() const { return this->EndImpl(); }

    template <class TFunctor>
    void ForEach(const TFunctor& aFunctor) const
    {
        this->ForEachImpl(aFunctor);
    }
};

template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace
{
    struct RangeInfo
    {
        NiPoint3 LastTransLoc;    // 00
        NiPoint3 LastRcvrLoc;     // 0c
        BSActorPathingMessageQueue* pPathMessageQueue;  // 18
        unsigned int LastTransParent;    // 20
        unsigned int LastRcvrParent;     // 24
        float LastRange;                 // 28
        float fSignalLevel;              // 2c
        float fNextCheckCountdown;       // 30
        float BestRange;                 // 34
        float BestSignalLevel;           // 38
        bool BestInOuterRadius;          // 3c
        bool IsSynced;                   // 3d
        bool bInOuterRadius;             // 3e
        bool CurrentInteriorCanReceive;  // 3f
    };

    struct TransmitterData;

    struct ReceiverData
    {
        float RecalcTunedFreq();
        void UpdateStaticHandle(float afStaticLevel);

        BSTHashMap<ObjectRefHandle, RangeInfo*, BSTDefaultScatterTable> RangeMap;  // 00
        BSSoundHandle hStatic;                                                                     // 30
        ObjectRefHandle hRcvrRef;                                                   // 38
        const BGSSoundOutput* pOutputModel;                                                        // 40
        float fTunedFreq;                                                                          // 48
        float fCurrFreq;                                                                           // 4c
        float fVolume;                                                                             // 50
        float fLastTotalStatic;                                                                    // 54
        float fFreqStatic;                                                                         // 58
        bool bEnabled;                                                                             // 5c
        bool NoStatic;                                                                             // 5d
    };

}

// src: PDB 1.10.155, receiver update captures
class lambda_0eebc84f352b72872c79d82fd690bcef
{
public:
    lambda_0eebc84f352b72872c79d82fd690bcef(ReceiverData*& aRcvrData, float& aDistStatic)
        : apRcvrData(aRcvrData), fdistStatic(aDistStatic)
    {
    }

    ReceiverData*& apRcvrData;
    float& fdistStatic;
};

// src: PDB 1.10.155, transmitter iteration captures
class lambda_b575ef25277f41d5d3191f2b66e7ca30
{
public:
    lambda_b575ef25277f41d5d3191f2b66e7ca30(float& aFreq, BSContainer::ForEachResult& aResult,
                                            const lambda_0eebc84f352b72872c79d82fd690bcef& aFunctor)
        : afFreq(aFreq), eres(aResult), arFunctor(aFunctor)
    {
    }

    float& afFreq;
    BSContainer::ForEachResult& eres;
    const lambda_0eebc84f352b72872c79d82fd690bcef& arFunctor;
};

// src: PDB 1.10.155, scatter table within the transmitter map
struct TransmitterTable;
extern const TransmitterTable TransmitterMap_at_8;
extern void BSTScatterTableBase_ForEachImpl_lambda_b575ef25(const TransmitterTable* table, const lambda_b575ef25277f41d5d3191f2b66e7ca30& filter);

namespace
{
    // src: PC_PDB_2019 0x140ccb130
    template <class TFunctor>
    BSContainer::ForEachResult ForEachTransmitterOnFreq(float afFreq, const TFunctor& arFunctor)
    {
        BSContainer::ForEachResult eres = BSContainer::Continue;
        BSTScatterTableBase_ForEachImpl_lambda_b575ef25(&TransmitterMap_at_8, lambda_b575ef25277f41d5d3191f2b66e7ca30(afFreq, eres, arFunctor));
        return eres;
    }
}

// src: reasoned name for the range countdown update
struct CountdownFunctor
{
    CountdownFunctor(const float& aFdelta) : fdelta(aFdelta) {}
    const float& fdelta;
    void operator()(ObjectRefHandle, RangeInfo* apInfo) const
    {
        apInfo->fNextCheckCountdown -= fdelta;
    }
};

class lambda_d5b93287acb593bc9c952549ef45446f
{
public:
    BSContainer::ForEachResult operator()(ObjectRefHandle, ReceiverData* apRcvrData) const;

    const float& fdelta;
};

// src: PC_PDB_2019 0x140cc7f30
BSContainer::ForEachResult lambda_d5b93287acb593bc9c952549ef45446f::operator()(
    ObjectRefHandle, ReceiverData* apRcvrData) const
{
    apRcvrData->RangeMap.ForEach(CountdownFunctor(fdelta));
    if (!apRcvrData->bEnabled)
        return BSContainer::Continue;
    // Q14: the tuning test reads a named zero. Written as a literal, the compiler folds it together with the static
    // level's zero below and carries one register across the transmitter search instead of clearing it after the call.
    static const float kUntuned = 0.0f;
    float fdistStatic = 1.0f;

    if (apRcvrData->RecalcTunedFreq() != kUntuned)
        ForEachTransmitterOnFreq(apRcvrData->fTunedFreq, lambda_0eebc84f352b72872c79d82fd690bcef(apRcvrData, fdistStatic));
    float fLevel = 0.0f;
    // Q14: the static floor is the level's starting value; the cap and the floor are tested one after the other.
    if (!apRcvrData->NoStatic)
    {
        float fSum = fdistStatic + apRcvrData->fFreqStatic;
        if (fSum > 1.0f)
            fLevel = 1.0f;
        else if (fSum >= 0.0f)
            fLevel = fSum;
    }
    apRcvrData->UpdateStaticHandle(fLevel * apRcvrData->fVolume);
    return BSContainer::Continue;
}
}   // namespace ns_lambda_d5b93287_operator_call

// @f4 0x140cc90e0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_4 {
// src: PC_PDB_2019 0x140cc90e0

struct BSTScatterTableDefaultKVStorage {
    template <class K, class V>
    struct Storage {
        K key;
        V value;
    };
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, class StoragePolicy>
struct BSTScatterTableEntry : public StoragePolicy::template Storage<K, V> {
    BSTScatterTableEntry* pNext;
};

template <class K, class V, class StoragePolicy, class HashPolicy, class Allocator, unsigned int T_SIZE>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, StoragePolicy> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor {
        bool operator()(const entry_type&) {
            return true;
        }
    };

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;

    template <class Functor>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, Functor& arFunctor);
};

template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, Functor& arFunctor) {
    bool bRemoved = false;
    if (apTable) {
        entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->pNext) {
            entry_type* pPrev = 0;
            do {
                if (pEntry->key == arKey && arFunctor(*pEntry)) {
                    bRemoved = true;
                    entry_type* pNext = pEntry->pNext;
                    if (pNext == pTerminator) {
                        if (pPrev) {
                            pPrev->pNext = pTerminator;
                        }
                        pEntry->pNext = 0;
                    } else {
                        pEntry->pNext = 0;
                        memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                        pNext->pNext = 0;
                    }
                    ++uiFree;
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                }
            } while (!bRemoved && pEntry != pTerminator);
        }
    }
    return bRemoved;
}

typedef BSTScatterTableTraits<
    float,
    int,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<float>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage> >,
    8
> RadioTraits;

template bool BSTScatterTableKernel<RadioTraits>::ConditionalRemoveAt<
    BSTScatterTableKernel<RadioTraits>::AlwaysMatchFunctor
>(
    BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>*,
    unsigned int,
    float const&,
    BSTScatterTableKernel<RadioTraits>::AlwaysMatchFunctor&
);
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_4

// @f4 0x140cc9e10
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_57ffba7b {
// RadioManager (RadioManager.cpp): re-tune every enabled receiver that is tuned to a frequency to the best
// transmitter left. Map, entry and iterator layouts follow the matched siblings submitted/0x140cc10d0 and
// lost/0x140cc4c30; the caller (0x140cc10d0) passes the receiver map's storage and a visitor holding the old
// frequency.
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class K, class T> struct RadioMap {
  struct Entry {
    K key;
    T value;
    Entry *next;
  };
  struct Iterator {
    Entry *pCurrent;
    Entry *pEnd;
    bool Ready() const { return pCurrent >= pEnd || pCurrent->next != 0; }
    void Skip() {
      while (!Ready())
        ++pCurrent;
    }
    Iterator() {}
    Iterator &operator++() {
      do
        ++pCurrent;
      while (pCurrent < pEnd && !pCurrent->next);
      return *this;
    }
    bool operator!=(const Iterator &arOther) const { return pCurrent != arOther.pCurrent; }
  };
  struct Storage {
    unsigned int uiPad, uiCapacity, uiFree, uiGood;
    Entry *pSentinel;
    void *pAllocator;
    Entry *pEntries;
    Iterator begin() const {
      Entry *pFirst = pEntries;
      Iterator it;
      it.pCurrent = 0;
      it.pEnd = 0;
      if (pFirst) {
        it.pCurrent = pFirst;
        it.pEnd = pFirst + uiCapacity;
        it.Skip();
      }
      return it;
    }
    Iterator end() const {
      Iterator it;
      if (pEntries) {
        it.pCurrent = pEntries + uiCapacity;
        it.pEnd = it.pCurrent;
      } else {
        it.pCurrent = 0;
        it.pEnd = 0;
      }
      return it;
    }
  };
  void *pPolicy;
  Storage storage;
};

struct TransmitterData;
struct ReceiverData {
  char unk00[0x48];
  float fTunedFreq;
  float fRequestedFreq;
  char unk50[0xc];
  bool bEnabled;
};
struct FrequencyVisitor {
  const float &frequency;
};
// The transmitter lambda's captures, in capture order.
struct BestTransmitterClosure {
  ReceiverData *preceiver;
  float &fbestDiff;
  float &fbestFreq;
};

typedef RadioMap<ObjectRefHandle, ReceiverData *> ReceiverMap;
typedef RadioMap<ObjectRefHandle, TransmitterData *> TransmitterMap;
extern TransmitterMap TransmitterMap_2;
// <lambda_a8e809a9ecab1717c29c694da8329b76>::operator()
extern BSContainer::ForEachResult lambda_a8e809a9_operator_call(const BestTransmitterClosure *self, const ObjectRefHandle &ahTransRef,
                                                TransmitterData *apTransData);
// `anonymous namespace'::ReceiverData::SetTunedFreq
extern void ReceiverData_SetTunedFreq(ReceiverData *self, float afFreq);

// The transmitter map's ForEach with the lambda above, inlined at its one call.
static inline void ForEachTransmitter(const BestTransmitterClosure &arClosure) {
  TransmitterMap::Iterator it = TransmitterMap_2.storage.begin();
  TransmitterMap::Iterator itEnd = TransmitterMap_2.storage.end();
  BSContainer::ForEachResult eresult = BSContainer::kContinue;
  for (; it != itEnd && eresult == BSContainer::kContinue; ++it) {
    ObjectRefHandle htransRef = it.pCurrent->key;
    eresult = lambda_a8e809a9_operator_call(&arClosure, htransRef, it.pCurrent->value);
  }
}

void BSTScatterTableBase_ForEachImpl_lambda_57ffba7b(const ReceiverMap::Storage *apReceivers, const FrequencyVisitor &arVisitor) {
  ReceiverMap::Iterator it = apReceivers->begin();
  ReceiverMap::Iterator itEnd = apReceivers->end();
  for (; it != itEnd; ++it) {
    ReceiverData *preceiver = it.pCurrent->value;
    if (preceiver->bEnabled && preceiver->fTunedFreq == arVisitor.frequency) {
      float fbestFreq = 0.0f;
      float fbestDiff = 3.402823466e+38f;
      BestTransmitterClosure closure = {preceiver, fbestDiff, fbestFreq};
      ForEachTransmitter(closure);
      ReceiverData_SetTunedFreq(preceiver, fbestFreq);
    }
  }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_57ffba7b

// @f4 0x140ccc440
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_3 {
struct ScatterEntry {
    union {
        float key;
        uint32_t keyBits;
    };
    uint32_t unk04;
    ScatterEntry* next;

    ScatterEntry(const float& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern "C" ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableEntry_float_float_BSTSetKeyValuePolicy(ScatterTable* table, ScatterEntry* entries);
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const float* key, const float* unusedVal);
};

// src: PC_PDB_2019 0x140ccc440
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const float* key, const float* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTScatterTableEntry_float_float_BSTSetKeyValuePolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->keyBits, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_3

// @f4 0x140ccccf0
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_RadioManager {
struct ScatterEntry {
    union {
        float key;
        uint32_t keyBits;
    };
    uint32_t unk04;
    ScatterEntry* next;

    ScatterEntry(const float& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern "C" ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableEntry_float_float_BSTSetKeyValuePolicy(ScatterTable* table, ScatterEntry* entries);
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    int32_t SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const float* key, const float* unusedVal);
};

// src: PC_PDB_2019 0x140ccccf0
int32_t ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const float* key, const float* unusedVal) {
    int32_t result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTScatterTableEntry_float_float_BSTSetKeyValuePolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->keyBits, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_RadioManager

// @f4 0x140cd1b30
namespace ns_BSTScatterTableBase_GetAtImpl_float_int {
// src: PC_PDB_2019 0x140cd1b30

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aResult, unsigned int aValue, unsigned int aSeed);
}

struct BSTScatterTableEntry
{
    float key;                  // +0x00
    int value;                  // +0x04
    BSTScatterTableEntry* next; // +0x08
};

class BSTScatterTableBase
{
public:
    bool GetAtImpl(float const& aKey, int& aValue) const;

    const BSTScatterTableEntry* GetAt(const BSTScatterTableEntry* apTable, unsigned int aHashValue, float const& aKey) const
    {
        const BSTScatterTableEntry* pResult = nullptr;
        const BSTScatterTableEntry* pEntry = apTable ? &apTable[aHashValue & (size_t)(m_uiMask - 1)] : nullptr;
        if (pEntry && pEntry->next)
        {
            do
            {
                if (pEntry->key == aKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != m_pSentinel);
        }
        return pResult;
    }

private:
    uint32_t m_unk00;                        // +0x00
    uint32_t m_uiMask;                       // +0x04
    uint32_t m_unk08;                        // +0x08
    uint32_t m_unk0C;                        // +0x0C
    const BSTScatterTableEntry* m_pSentinel; // +0x10
    uint64_t m_unk18;                        // +0x18
    const BSTScatterTableEntry* m_pTable;    // +0x20
};

bool BSTScatterTableBase::GetAtImpl(float const& aKey, int& aValue) const
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned int const&>(aKey), 0);

    const BSTScatterTableEntry* pEntry = GetAt(m_pTable, hash, aKey);
    bool result = pEntry != nullptr;
    if (result)
        aValue = pEntry->value;
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_float_int

// @f4 0x140cd2210
namespace ns_ReceiverData_GetTunedFreqDist {
extern float real_7f7fffff;

struct Object
{
    uint8_t unknown000[0x48];
    float unknown048;
    float unknown04c;
};

float ReceiverData_GetTunedFreqDist(Object* object)
{
    float value = object->unknown048;
    if (value == 0.0f)
        return real_7f7fffff;
    return fabsf(object->unknown04c - value);
}
}   // namespace ns_ReceiverData_GetTunedFreqDist

// @f4 0x140cd26d0
namespace ns_RangeInfo_LocationChanged {
namespace {

class RangeInfo {
public:
    bool LocationChanged(const NiPoint3& arTransLoc, const NiPoint3& arRecLoc,
                         unsigned int auiTransParent, unsigned int auiRecParent) const;

    NiPoint3 m_kTransLoc;         // +0x00
    NiPoint3 m_kRecLoc;           // +0x0C
    unsigned char pad_18[0x8];    // +0x18
    unsigned int m_uiTransParent; // +0x20
    unsigned int m_uiRecParent;   // +0x24
};

// src: PC_PDB_2019 0x140cd26d0
bool RangeInfo::LocationChanged(const NiPoint3& arTransLoc, const NiPoint3& arRecLoc,
                                unsigned int auiTransParent, unsigned int auiRecParent) const
{
    if (auiTransParent != m_uiTransParent)
        return true;
    if (auiRecParent != m_uiRecParent)
        return true;
    if (arTransLoc.x != m_kTransLoc.x || arTransLoc.y != m_kTransLoc.y || arTransLoc.z != m_kTransLoc.z)
        return true;
    if (arRecLoc.x != m_kRecLoc.x || arRecLoc.y != m_kRecLoc.y || arRecLoc.z != m_kRecLoc.z)
        return true;
    return false;
}

}  // namespace
}   // namespace ns_RangeInfo_LocationChanged
