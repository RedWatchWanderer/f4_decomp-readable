// Functions of shared/radiant story/BGSStoryManagerQuestNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/Calendar.h"
#include "types/BGSStoryManager.h"

// @f4 0x1407f51b0  shared/radiant story/BGSStoryManagerQuestNode.cpp:607
namespace ns_BGSStoryManagerQuestNode_GetQuestHoursUntilReset {
class TESQuest;
// One entry of the value map (24 bytes): its key, value and chain link.
struct BSTScatterTableEntry_TESQuest_ptr_float {
    const void* Key;          // 00
    float Value;              // 08
    char unk0C[0x04];         // 0C
    BSTScatterTableEntry_TESQuest_ptr_float* pNext;    // 10
};

// The owner of the value map: the map's capacity, sentinel and entries.
struct BGSStoryManagerQuestNode {
    char unk00[0x9C];             // 00
    uint32_t PerQuestHoursUntilReset_uiSize;            // 9C
    char unkA0[0x08];             // A0
    BSTScatterTableEntry_TESQuest_ptr_float* PerQuestHoursUntilReset_pTerminator;    // A8
    char unkB0[0x08];             // B0
    BSTScatterTableEntry_TESQuest_ptr_float* PerQuestHoursUntilReset_pTable;     // B8
    float GetQuestHoursUntilReset(const void* key);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, const void* key, uint32_t seed);  // hashes a key

// The map entry filed under a key, or NULL.
__forceinline BSTScatterTableEntry_TESQuest_ptr_float* KeyedValueFind(BGSStoryManagerQuestNode* owner, const void* key)
{
    BSTScatterTableEntry_TESQuest_ptr_float* found = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    BSTScatterTableEntry_TESQuest_ptr_float* entries = owner->PerQuestHoursUntilReset_pTable;
    if (entries) {
        BSTScatterTableEntry_TESQuest_ptr_float* entry = &entries[hash & (owner->PerQuestHoursUntilReset_uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == key) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != owner->PerQuestHoursUntilReset_pTerminator);
        }
    }
    return found;
}

// src: PDB 1.10.155 (name) (a keyed value with a default).
// The value filed under the key; when there is none (or it is zero), the value filed under no key, else zero.
float BGSStoryManagerQuestNode::GetQuestHoursUntilReset(const void* apQuest)
{
    float ftime = 0.0f;
    BSTScatterTableEntry_TESQuest_ptr_float* entry = KeyedValueFind(this, apQuest);
    if (entry) {
        ftime = entry->Value;
        if (ftime != 0.0f) {
            return ftime;
        }
    }
    entry = KeyedValueFind(this, NULL);
    if (entry) {
        return entry->Value;
    }
    return ftime;
}
}   // namespace ns_BGSStoryManagerQuestNode_GetQuestHoursUntilReset

// @f4 0x1407f52c0  shared/radiant story/BGSStoryManagerQuestNode.cpp:623
namespace ns_BGSStoryManagerQuestNode_SetQuestHoursUntilReset {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        bool result = false;
        if (apEntries) {
            Entry* head = &apEntries[auiHash & (this->m_capacity - 1)];
            if (!head->next) {
                Entry* const next = this->m_sentinel;
                head->key = arKey;
                head->value = arValue;
                head->next = next;
                --this->m_freeCount;
                result = true;
            } else {
                Entry* entry = head;
                do {
                    if (entry->key == arKey) {
                        entry->value = arValue;
                        result = true;
                    } else {
                        entry = entry->next;
                    }
                } while (!result && entry != this->m_sentinel);
                if (!result) {
                    entry = GetNewEntry(apEntries);
                    if (entry) {
                        Entry* home = &apEntries[this->CalcHash(head->key) & (this->m_capacity - 1)];
                        if (head == home) {
                            // the slot holds the head of this key's own chain: the new entry becomes its second
                            Entry* const next = head->next;
                            entry->key = arKey;
                            entry->value = arValue;
                            entry->next = next;
                            head->next = entry;
                        } else {
                            // the slot holds an entry of another chain: that one moves to the free slot
                            while (home->next != head)
                                home = home->next;
                            memcpy_s(entry, sizeof(Entry), head, sizeof(Entry));
                            home->next = entry;
                            Entry* const next = this->m_sentinel;
                            head->key = arKey;
                            head->value = arValue;
                            head->next = next;
                        }
                        result = true;
                    }
                }
            }
        }
        return result;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == this->m_sentinel) {
                            if (prev)
                                prev->next = this->m_sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != this->m_sentinel);
            }
        }
    }
};

class TESQuest;

typedef BSTScatterTableTraits<TESQuest*, float, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<TESQuest*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest*, float,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    QuestHoursTraits;

// src: PC_PDB_2019 (BSTHashMap<TESQuest*, float, BSTDefaultScatterTable>; layout from the code)
struct QuestHoursMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<QuestHoursTraits> m_table;      // 08
};

// src: PC_PDB_2019
class BGSStoryManagerQuestNode
{
public:
    void SetQuestHoursUntilReset(TESQuest* apQuest, float afTime);

    uint8_t pad00[0x90];                            // BGSStoryManagerNodeBase, Children, PerQuestFlags
    QuestHoursMap PerQuestHoursUntilReset;          // 90
};

// src: PC_PDB_2019 0x1407f52c0
void BGSStoryManagerQuestNode::SetQuestHoursUntilReset(TESQuest* apQuest, float afTime)
{
    if (afTime != 0.0f)
        PerQuestHoursUntilReset.m_table.SetAt(apQuest, afTime);
    else
        PerQuestHoursUntilReset.m_table.Remove(apQuest);
}
}   // namespace ns_BGSStoryManagerQuestNode_SetQuestHoursUntilReset

// @f4 0x1407f6090  shared/radiant story/BGSStoryManagerQuestNode.cpp:431
namespace ns_BGSStoryManagerQuestNode_ResetRunStateForAllChildren {
// BGSStoryManagerQuestNode::ResetRunStateForAllChildren: lets every child quest whose reset time has passed run again
// for a new query; returns how many were reset.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }
    unsigned int QSize() const { return size; }
};

class BGSStoryManagerTreeForm : public TESForm
{
public:
    unsigned int uiQueryID;    // 20
};

class TESQuest : public BGSStoryManagerTreeForm
{
public:
    unsigned char QDataFlagsHigh() const { return *(reinterpret_cast<const unsigned char*>(this) + 0xf5); }
    bool QRunOnce() const { return (QDataFlagsHigh() & 1) != 0; }
};


extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;           // the calendar


class BGSStoryManagerQuestNode : public BGSStoryManagerTreeForm
{
public:
    unsigned int ResetRunStateForAllChildren(unsigned int aiQueryID);
    float GetQuestHoursUntilReset(TESQuest* apQuest) const;

    BSTArray<TESQuest*, BSTArrayHeapAllocator>& QChildren() { return *reinterpret_cast<BSTArray<TESQuest*, BSTArrayHeapAllocator>*>(reinterpret_cast<char*>(this) + 0x48); }
    BSTArray<float, BSTArrayHeapAllocator>& QChildrenLastRun() { return *reinterpret_cast<BSTArray<float, BSTArrayHeapAllocator>*>(reinterpret_cast<char*>(this) + 0xc8); }
};

// src: PC_PDB_2019 0x1407f6090
unsigned int BGSStoryManagerQuestNode::ResetRunStateForAllChildren(unsigned int aiQueryID)
{
    unsigned int uiReset = 0;
    const unsigned int uiCount = QChildren().QSize();
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        const float flastrun = QChildrenLastRun()[i];
        if (flastrun > 0.0f && !QChildren()[i]->QRunOnce())
        {
            if (GetQuestHoursUntilReset(QChildren()[i]) != 0.0f)
            {
                TESQuest* pQuest = QChildren()[i];
                Calendar* pCalendar = BSTSingletonSDMBase_pinstanceS_Calendar;
                const float fResetDays = GetQuestHoursUntilReset(pQuest) * (1.0f / 24.0f);
                if (!(pCalendar->GetDaysPassedExact() - flastrun >= fResetDays))
                    continue;
            }
            ++uiReset;
            QChildren()[i]->uiQueryID = aiQueryID - 1;
            QChildrenLastRun()[i] = 0.0f;
            AddChange(0x80000000);
        }
    }
    return uiReset;
}
}   // namespace ns_BGSStoryManagerQuestNode_ResetRunStateForAllChildren

// @f4 0x1407f61e0  shared/radiant story/BGSStoryManagerQuestNode.cpp:509
namespace ns_BGSStoryManagerQuestNode_ShouldRunQuest {
// An entry held in the owner's slot list: only the fields this function reads.
struct TESQuest
{
    void* vtable;                 // 00
    uint64_t SourceFiles;               // 08
    uint64_t unk10;               // 10
    uint64_t unk18;               // 18
    int32_t iLastVisitorID;                // 20
    int32_t unk24;                // 24
    uint64_t unk28;               // 28
    uint64_t strFullName;               // 30
    uint64_t InstanceDataA_pBuffer;               // 38
    uint64_t unk40;               // 40
    uint64_t unk48;               // 48
    uint64_t unk50;               // 50
    uint64_t FileOffsetA_pBuffer;               // 58
    uint64_t unk60;               // 60
    uint64_t unk68;               // 68
    uint64_t pAliasesA_pBuffer;               // 70
    uint64_t unk78;               // 78
    uint64_t unk80;               // 80
    uint64_t unk88;               // 88
    uint64_t unk90;               // 90
    uint64_t unk98;               // 98
    uint64_t pAliasedLocMap_pTerminator;               // A0
    uint64_t unkA8;               // A8
    uint64_t pAliasedLocMap_pTable;               // B0
    uint64_t hAliasedHandlesA_pBuffer;               // B8
    uint64_t unkC0;               // C0
    uint64_t unkC8;               // C8
    uint64_t AliasAccessLock;               // D0
    uint64_t pNonDormantLocation;               // D8
    uint64_t pQuestCompleteXPGlobal;               // E0
    uint64_t cSWFFile;               // E8
    float data_fQuestDelayTime;               // F0
    uint8_t unkF4;                // F4
    uint8_t unkF5;                // F5: bit 0 tested below
};

// The object that owns the slots: a list of entries and, per slot, a stored time.
struct BGSStoryManagerQuestNode
{
    void* vtable;                 // 00
    uint64_t SourceFiles;               // 08
    uint64_t unk10;               // 10
    uint64_t unk18;               // 18
    uint64_t unk20;               // 20
    uint64_t pParent;               // 28
    uint64_t pPrevSibling;               // 30
    uint32_t iMaxQuests;               // 38
    uint16_t unk3C;               // 3C
    uint8_t unk3E;                // 3E: bit 0 tested below
    uint8_t unk3F;                // 3F
    uint64_t Conditions;               // 40
    TESQuest** Children_pBuffer;  // 48
    uint64_t unk50;               // 50
    uint64_t unk58;               // 58
    uint64_t unk60;               // 60
    uint64_t unk68;               // 68
    uint64_t unk70;               // 70
    uint64_t PerQuestFlags_pTerminator;               // 78
    uint64_t unk80;               // 80
    uint64_t PerQuestFlags_pTable;               // 88
    uint64_t unk90;               // 90
    uint64_t unk98;               // 98
    uint64_t unkA0;               // A0
    uint64_t PerQuestHoursUntilReset_pTerminator;               // A8
    uint64_t unkB0;               // B0
    uint64_t PerQuestHoursUntilReset_pTable;               // B8
    uint64_t unkC0;               // C0
    float* ChildrenLastRunA_pBuffer;             // C8
    bool ShouldRunQuest(int32_t value, uint32_t slot);
};

struct UnkFilter;
struct UnkTimer;
struct UnkEventQueue;

extern UnkFilter* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern UnkTimer* BSTSingletonSDMBase_pinstanceS_Calendar;
extern UnkEventQueue* BSTSingletonSDMBase_pinstanceS_BGSStoryManager;

bool BGSStoryTeller_GetIsQuestStarted(UnkFilter* filter, TESQuest* entry);
float BGSStoryManagerQuestNode_GetQuestHoursUntilReset(BGSStoryManagerQuestNode* owner, TESQuest* entry);
float Calendar_GetDaysPassedExact(UnkTimer* timer);
void BGSStoryManager_AddLogEntry(UnkEventQueue* queue, int32_t eventType, int32_t flags, TESQuest* entry,
                   BGSStoryManagerQuestNode* owner, bool immediate, float elapsed, float duration);

bool BGSStoryManagerQuestNode::ShouldRunQuest(int32_t auiQueryID, uint32_t auiIndex)
{
    TESQuest* entry = Children_pBuffer[auiIndex];
    if (entry->iLastVisitorID == auiQueryID)
    {
        return false;
    }
    if (BGSStoryTeller_GetIsQuestStarted(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, entry))
    {
        return false;
    }

    if (BGSStoryManagerQuestNode_GetQuestHoursUntilReset(this, entry) * 0.041666668f > 0.0f)
    {
        float flastRun = ChildrenLastRunA_pBuffer[auiIndex];
        if (flastRun != 0.0f)
        {
            UnkTimer* timer = BSTSingletonSDMBase_pinstanceS_Calendar;
            float limit = BGSStoryManagerQuestNode_GetQuestHoursUntilReset(this, entry) * 0.041666668f;
            if (Calendar_GetDaysPassedExact(timer) - flastRun < limit)
            {
                UnkTimer* clock = BSTSingletonSDMBase_pinstanceS_Calendar;
                UnkEventQueue* queue = BSTSingletonSDMBase_pinstanceS_BGSStoryManager;
                float duration = BGSStoryManagerQuestNode_GetQuestHoursUntilReset(this, entry);
                BGSStoryManager_AddLogEntry(queue, BGSStoryManager::LOG_ENTRY_WAITINGTORESETQUEST, 0, entry, this, false, Calendar_GetDaysPassedExact(clock) - flastRun, duration);
                return false;
            }
        }
    }
    else if ((entry->unkF5 & 1) != 0 && ChildrenLastRunA_pBuffer[auiIndex] > 0.0f)
    {
        BGSStoryManager_AddLogEntry(BSTSingletonSDMBase_pinstanceS_BGSStoryManager, BGSStoryManager::LOG_ENTRY_ALREADYRANQUEST_DOONCE, 0, entry, this, false, 0.0f, 0.0f);
        return false;
    }

    if ((unk3E & 1) != 0)
    {
        float startTime = ChildrenLastRunA_pBuffer[auiIndex];
        if (startTime > 0.0f)
        {
            UnkTimer* clock = BSTSingletonSDMBase_pinstanceS_Calendar;
            UnkEventQueue* queue = BSTSingletonSDMBase_pinstanceS_BGSStoryManager;
            float duration = BGSStoryManagerQuestNode_GetQuestHoursUntilReset(this, entry);
            BGSStoryManager_AddLogEntry(queue, BGSStoryManager::LOG_ENTRY_ALREADYRANQUEST_DOALLNODE, 0, entry, this, false, Calendar_GetDaysPassedExact(clock) - startTime, duration);
            return false;
        }
    }
    return true;
}
}   // namespace ns_BGSStoryManagerQuestNode_ShouldRunQuest
