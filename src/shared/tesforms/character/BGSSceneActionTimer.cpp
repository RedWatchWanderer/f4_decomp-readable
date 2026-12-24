// Functions of shared/tesforms/character/BGSSceneActionTimer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <type_traits>
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <memory>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14059cc60
namespace ns_BGSSceneActionTimer_ctor {
__declspec(thread) extern volatile uint32_t etMemContextS;

class BGSSceneAction
{
public:
    BGSSceneAction()
        : iActorID(-1)
        , iStartPhase(0)
        , iEndPhase(0)
        , unk10(0)
        , bBit0(false)
        , bBit1(false)
        , iFlags(0)
    {
    }

    virtual ~BGSSceneAction() {}

    uint32_t iActorID;
    uint16_t iStartPhase;
    uint16_t iEndPhase;
    uint32_t unk10;
    uint8_t bBit0 : 1;
    uint8_t bBit1 : 1;
    uint32_t iFlags : 30;
};

class BGSSceneActionTimer : public BGSSceneAction
{
public:
    BGSSceneActionTimer();

    float fSeconds;
    float fMinSeconds;
    float fTimer;
    bool bScriptEndRun;
    bool bRunEnd;
    float fCurrentSeconds;
};

// src: PC_PDB_2019 0x14059cc60
BGSSceneActionTimer::BGSSceneActionTimer()
    : fSeconds(0.0f)
    , fMinSeconds(0.0f)
{
    uint32_t saved = etMemContextS;
    bScriptEndRun = false;
    bRunEnd = false;
    fTimer = 0.0f;
    fCurrentSeconds = 0.0f;
    etMemContextS = saved;
}
}   // namespace ns_BGSSceneActionTimer_ctor

// @f4 0x14059ccd0
namespace ns_BGSSceneActionTimer_dtor {
// Object whose vtable is installed here (src: RTTI BGSSceneAction).
struct BGSSceneAction {
    const void* const* vtable;
};

// vtable of BGSSceneAction (src: RTTI .?AVBGSSceneAction@@)
extern const void* const BGSSceneAction_vftable[];

// src: RTTI (constructor of BGSSceneAction with nothing to do but install its vtable)
void ConstructBGSSceneAction(BGSSceneAction* object)
{
    object->vtable = BGSSceneAction_vftable;
}
}   // namespace ns_BGSSceneActionTimer_dtor

// @f4 0x14059ccf0
namespace ns_BGSSceneActionTimer_Load {
// src: PC_PDB_2019 0x14059ccf0

enum CHUNK_ID {
    CHUNK_ANAM = 0x4d414e41,
    CHUNK_SNAM = 0x4d414e53,
    CHUNK_TNAM = 0x4d414e54,
    CHUNK_SCQS = 0x53514353,
    CHUNK_INTV = 0x56544e49
};

class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, unsigned int auiMaxSize);
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, uint64_t aulValue, unsigned int auiStart);
}

inline unsigned int HashTimerPtr(const void* apKey) {
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(apKey), 0);
    return hash;
}

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* apFile);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class BGSSceneActionTimer : public BGSSceneAction {
public:
    virtual bool Load(TESFile* apFile);
    void SetQuestStage(unsigned short ausStage);
    inline void SetStageID(unsigned short ausStageID);

    float fSeconds;
    float fMinSeconds;
    float fTimer;
    bool bScriptEndRun;
    bool bRunEnd;
    float fCurrentSeconds;
};

struct TimerStageEntry {
    const BGSSceneActionTimer* key;
    unsigned short value;
    TimerStageEntry* next;
};

struct NoOpPreviousValueFunctor {
};

extern bool BSTScatterTableKernel_SetAt_BGSSceneActionTimer_ushort_NoOpPreviousValueFunctor(
    void* apTable,
    TimerStageEntry* apEntries,
    unsigned int auiHash,
    const BGSSceneActionTimer* const& arKey,
    const unsigned short& arValue,
    NoOpPreviousValueFunctor& arPrev);
extern void BSTScatterTableBase_Rehash_BGSSceneActionTimer(void* apTable);

struct TimerStageMap {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    TimerStageEntry* sentinel;
    uint64_t allocatorPad;
    TimerStageEntry* entries;
};

extern unsigned short TESQuestStage_usInvalidStageIndexC;
extern TimerStageMap AllQuestStageDataMap_at_8_BGSSceneActionTimer;

inline void BGSSceneActionTimer::SetStageID(unsigned short ausStageID) {
    if (ausStageID != TESQuestStage_usInvalidStageIndexC) {
        const BGSSceneActionTimer* key = this;
        const unsigned int hash = HashTimerPtr(key);
        NoOpPreviousValueFunctor prev;
        while (!BSTScatterTableKernel_SetAt_BGSSceneActionTimer_ushort_NoOpPreviousValueFunctor(&AllQuestStageDataMap_at_8_BGSSceneActionTimer, AllQuestStageDataMap_at_8_BGSSceneActionTimer.entries, hash, key, ausStageID, prev)) {
            BSTScatterTableBase_Rehash_BGSSceneActionTimer(&AllQuestStageDataMap_at_8_BGSSceneActionTimer);
        }
    } else {
        const unsigned int hash = HashTimerPtr(this);
        TimerStageEntry* table = AllQuestStageDataMap_at_8_BGSSceneActionTimer.entries;
        if (table) {
            TimerStageEntry* entry = &table[hash & (AllQuestStageDataMap_at_8_BGSSceneActionTimer.capacity - 1)];
            if (entry->next != 0) {
                TimerStageEntry* end = AllQuestStageDataMap_at_8_BGSSceneActionTimer.sentinel;
                TimerStageEntry* prev = 0;
                do {
                    if (entry->key == this) {
                        TimerStageEntry* next = entry->next;
                        if (next == end) {
                            if (prev) {
                                prev->next = end;
                            }
                            entry->next = 0;
                            ++AllQuestStageDataMap_at_8_BGSSceneActionTimer.freeCount;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(TimerStageEntry), next, sizeof(TimerStageEntry));
                            next->next = 0;
                            ++AllQuestStageDataMap_at_8_BGSSceneActionTimer.freeCount;
                        }
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != end);
            }
        }
    }
}

bool BGSSceneActionTimer::Load(TESFile* apFile) {
    bool loaded = BGSSceneAction::Load(apFile);
    bool done = false;
    while (!done && loaded) {
        apFile->NextChunk();
        switch (apFile->GetTESChunk()) {
        case CHUNK_ANAM:
            done = true;
            break;
        case CHUNK_SNAM:
            apFile->GetChunkData(&fSeconds, sizeof(fSeconds));
            fMinSeconds = fSeconds;
            break;
        case CHUNK_TNAM:
            apFile->GetChunkData(&fMinSeconds, sizeof(fMinSeconds));
            break;
        case CHUNK_SCQS: {
            unsigned short usquestStage;
            apFile->GetChunkData(&usquestStage, sizeof(usquestStage));
            SetQuestStage(usquestStage);
            break;
        }
        case CHUNK_INTV: {
            unsigned short usstageID = TESQuestStage_usInvalidStageIndexC;
            apFile->GetChunkData(&usstageID, sizeof(usstageID));
            SetStageID(usstageID);
            break;
        }
        default:
            break;
        }
    }
    return loaded;
}
}   // namespace ns_BGSSceneActionTimer_Load

// @f4 0x14059cf60
namespace ns_BGSSceneActionTimer_ClearData {
extern uint16_t TESQuestStage_usInvalidStageIndexC;

void BGSSceneAction_ClearData(void*);
void BGSSceneActionTimer_SetQuestStage(void*, uint32_t);

void BGSSceneActionTimer_ClearData(void* object)
{
    BGSSceneAction_ClearData(object);
    BGSSceneActionTimer_SetQuestStage(object, TESQuestStage_usInvalidStageIndexC);
}
}   // namespace ns_BGSSceneActionTimer_ClearData

// @f4 0x14059cf90
namespace ns_BGSSceneActionTimer_Copy {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
};

struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
};

void BGSSceneAction_Copy();
unsigned short BGSSceneActionTimer_GetQuestStage(Arg1*);
void BGSSceneActionTimer_SetQuestStage(Object*, unsigned int);

void BGSSceneActionTimer_Copy(Object* apThis, Arg1* apArg1)
{
	BGSSceneAction_Copy();
	apThis->u20 = apArg1->u20;
	unsigned int v0 = apArg1->u20;
	unsigned short r1 = BGSSceneActionTimer_GetQuestStage(apArg1);
	BGSSceneActionTimer_SetQuestStage(apThis, (unsigned short)r1);
	unsigned int v1 = apArg1->u24;
	apThis->u24 = v1;
}
}   // namespace ns_BGSSceneActionTimer_Copy

// @f4 0x14059cfe0
namespace ns_BGSSceneActionTimer_GetQuestStage {
// src: RTTI (class key)
class BGSSceneActionTimer;


// The value returned when the table has no entry.  src: reasoned (a constant the game keeps in its data)
extern const uint16_t TESQuestStage_usInvalidStageIndexC;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the quest-stage hash table.  src: reasoned (key, value, next: 24 bytes)
struct QuestStageEntry {
    const BGSSceneActionTimer* key;
    uint16_t value;
    QuestStageEntry* next;
};

// A hash table from scene action timer to quest stage.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct QuestStageMap {
    QuestStageEntry* Find(const BGSSceneActionTimer* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        QuestStageEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    QuestStageEntry* sentinel;
    uint64_t pad20;
    QuestStageEntry* entries;
};

// The quest stage of each scene action timer.  src: reasoned (read by GetQuestStage)
extern QuestStageMap AllQuestStageDataMap;

// src: RTTI
class BGSSceneActionTimer {
public:
    uint16_t GetQuestStage() const;
};

// The quest stage this timer action sets, or the no-stage value.  src: modding community (Buffout 4 PDB)
uint16_t BGSSceneActionTimer::GetQuestStage() const
{
    uint16_t result = TESQuestStage_usInvalidStageIndexC;
    QuestStageEntry* entry = AllQuestStageDataMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_BGSSceneActionTimer_GetQuestStage

// @f4 0x14059d080
namespace ns_BGSSceneActionTimer_SetQuestStage {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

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

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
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
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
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
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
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
                } while (entry != sentinel);
            }
        }
    }
};

class BGSSceneActionTimer;

typedef BSTScatterTableTraits<const BGSSceneActionTimer*, uint16_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const BGSSceneActionTimer*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSSceneActionTimer*, uint16_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSTScatterTable<OverrideTraits> AllQuestStageDataMap_at_8_BGSSceneActionTimer;        // BGSSceneActionTimer -> quest stage

// src: PC_PDB_2019
class BGSSceneActionTimer
{
public:
    void SetQuestStage(uint16_t ausQuestStage);
};

extern const uint16_t TESQuestStage_usInvalidStageIndexC;    // the "no quest stage" value (0xffff)

// src: PC_PDB_2019 0x14059d080
void BGSSceneActionTimer::SetQuestStage(uint16_t ausQuestStage)
{
    if (ausQuestStage != TESQuestStage_usInvalidStageIndexC)
        AllQuestStageDataMap_at_8_BGSSceneActionTimer.SetAt(this, ausQuestStage);
    else
        AllQuestStageDataMap_at_8_BGSSceneActionTimer.Remove(this);
}
}   // namespace ns_BGSSceneActionTimer_SetQuestStage

// @f4 0x14059d1f0
namespace ns_BGSSceneActionTimer_GetActionType {
// src: RTTI .?AVBGSSceneActionTimer@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSSceneActionTimer {
public:
    virtual uint32_t GetActionType();  // vtable slot 8
};

// Returns the constant 2 for this class.
uint32_t BGSSceneActionTimer::GetActionType()
{
    return 2;
}
}   // namespace ns_BGSSceneActionTimer_GetActionType

// @f4 0x14059d240
namespace ns_BGSSceneActionTimer_EndAction {
// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* pObject;
};

namespace REFREventCallbacks
{
    // src: PC_PDB_2019 (REFREventCallbacks::IEventCallback: told the results of a reference event)
    class IEventCallback : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IEventCallback() {}

        void* operator new(size_t auiSize) throw() { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };
}

namespace TESObjectREFR_Events
{
    void SendSceneAction(unsigned int auiSceneID, unsigned int auiActionID, unsigned int auiQuestID, unsigned int auiActorID,
                         unsigned short ausStage, const BSTSmartPointer<REFREventCallbacks::IEventCallback>& arspCallback) throw();
}

class TESQuest;

// src: PC_PDB_2019 (BGSScene: its parent quest at 0xa8)
class BGSScene : public TESForm
{
public:
    char cSceneData[0xa8 - 0x20];
    TESQuest* pParentQuest;   // 0xa8
};

namespace
{
    // Takes the results of a scene action event back to the scene action.
    class SceneActionResultsCallBack : public REFREventCallbacks::IEventCallback
    {
    public:
        SceneActionResultsCallBack(unsigned int auiSceneID, unsigned int auiActionID) : uiSceneID(auiSceneID), uiActionID(auiActionID) {}

        unsigned int uiSceneID;    // 0x10
        unsigned int uiActionID;   // 0x14
    };
}

// src: PC_PDB_2019 (BGSSceneAction: the actor alias at 0x8, flags at 0x14, the action index at 0x18 (30 bits), the
// started and ending flags at 0x2c)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual bool IsDone() throw();   // slot 6 (name assumed)

    unsigned int uiActorID;      // 0x08
    char cData0c[0x14 - 0xc];
    unsigned char ucFlags;       // 0x14
    char cPad15[3];
    unsigned int uiIndex : 30;   // 0x18
    unsigned int uiIndexFlags : 2;
    char cData1c[0x2c - 0x1c];
    bool bStarted;               // 0x2c
    bool bEnding;                // 0x2d
};

// src: PC_PDB_2019 (BGSSceneActionTimer)
class BGSSceneActionTimer : public BGSSceneAction
{
public:
    virtual void EndAction(BGSScene* apParentScene);

    unsigned short GetQuestStage() const throw();
};

// Ends the timer: while it is ending only its state is reset; otherwise, the first time, the scene action event is sent.
// src: PC_PDB_2019 0x14059d240
void BGSSceneActionTimer::EndAction(BGSScene* apParentScene)
{
    if (bEnding)
    {
        ucFlags &= ~1;
        if (!IsDone())
            ucFlags |= 2;
        bStarted = false;
        bEnding = false;
    }
    else if (!bStarted)
    {
        BSTSmartPointer<REFREventCallbacks::IEventCallback> spCallback(new SceneActionResultsCallBack(apParentScene->iFormID, uiIndex));
        const unsigned int uiActor = uiActorID;
        const unsigned int uiQuestID = reinterpret_cast<TESForm*>(apParentScene->pParentQuest)->iFormID;
        const unsigned int uiActionID = uiIndex;
        const unsigned int uiSceneID = apParentScene->iFormID;
        TESObjectREFR_Events::SendSceneAction(uiSceneID, uiActionID, uiQuestID, uiActor, GetQuestStage(), spCallback);
        bStarted = true;
    }
}
}   // namespace ns_BGSSceneActionTimer_EndAction

// @f4 0x14059d3b0
namespace ns_BGSSceneActionTimer_ResetActionData {
// Resets the timer action: the values at +0x28, +0x2C and +0x2D to zero, then the scene action's own reset.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSceneAction)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    void Revert();   // the scene action's own reset at slot 0B
    void ResetActionData();   // the scene action's own reset at slot 0D
};

// src: RTTI (BGSSceneActionTimer); the fields are named by their offset
class BGSSceneActionTimer : public BGSSceneAction
{
public:
    void ResetActionData();

    unsigned char unknown008[0x20];
    uint32_t unknown028;   // 028
    bool unknown02C;       // 02C
    bool unknown02D;       // 02D
    unsigned char unknown02E[0x2];
    uint32_t unknown030;   // 030
};

void BGSSceneActionTimer::ResetActionData()
{
    unknown028 = 0;
    unknown02C = false;
    unknown02D = false;
    BGSSceneAction::ResetActionData();
}
}   // namespace ns_BGSSceneActionTimer_ResetActionData

// @f4 0x14059d3d0
namespace ns_BGSSceneActionTimer_LoadGame {
struct Object;

struct Member28_Object
{
	char data[0x4];
};

struct Member2c_Object
{
	char data[0x1];
};

struct Member2d_Object
{
	char data[0x3];
};

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x28];
	Member28_Object k28;
	Member2c_Object k2c;
	Member2d_Object k2d;
	Member30_Object k30;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void BGSSceneAction_LoadGame(Object*, unsigned __int64, unsigned __int64);

void BGSSceneActionTimer_LoadGame(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	BGSLoadGameBuffer_LoadDataEndian(auiArg2, &apThis->k28, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg2, &apThis->k2d, 1, 1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg2, &apThis->k2c, 1, 1);
	BGSSceneAction_LoadGame(apThis, auiArg1, auiArg2);
	BGSLoadGameBuffer_LoadDataEndian(auiArg2, &apThis->k30, 4, 4);
}
}   // namespace ns_BGSSceneActionTimer_LoadGame

// @f4 0x14059d460
namespace ns_BGSSceneActionTimer_SaveGame {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);
extern "C" void BGSSceneAction_SaveGame(void* self, void* dst);

struct Src {
    uint8_t unk00[0x28];
    float f28;
    uint8_t unk2c;
    uint8_t unk2d;
    uint8_t unk2e[2];
    float f30;
};

struct Dst {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void BGSSceneActionTimer_SaveGame(Src* src, Dst* dst)
{
    uint32_t idx = dst->size + 4;
    float f = src->f28;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    uint8_t b1 = src->unk2d;
    idx += 1;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    dst->data[dst->size] = b1;
    dst->size = idx;

    uint8_t b2 = src->unk2c;
    idx += 1;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    dst->data[dst->size] = b2;
    dst->size = idx;

    BGSSceneAction_SaveGame(src, dst);

    idx = dst->size + 4;
    float f2 = src->f30;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f2;
    dst->size = idx;
}
}   // namespace ns_BGSSceneActionTimer_SaveGame

// @f4 0x14059d550
namespace ns_BGSSceneActionTimer_Revert {
// Resets the timer action: the values at +0x28, +0x2C, +0x2D and +0x30 to zero, then the scene action's own reset.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSceneAction)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    void Revert();   // the scene action's own reset at slot 0B
    void ResetActionData();   // the scene action's own reset at slot 0D
};

// src: RTTI (BGSSceneActionTimer); the fields are named by their offset
class BGSSceneActionTimer : public BGSSceneAction
{
public:
    void Revert();

    unsigned char unknown008[0x20];
    uint32_t unknown028;   // 028
    bool unknown02C;       // 02C
    bool unknown02D;       // 02D
    unsigned char unknown02E[0x2];
    uint32_t unknown030;   // 030
};

void BGSSceneActionTimer::Revert()
{
    unknown028 = 0;
    unknown02C = false;
    unknown02D = false;
    unknown030 = 0;
    BGSSceneAction::Revert();
}
}   // namespace ns_BGSSceneActionTimer_Revert

// @f4 0x14059d570
namespace ns_BGSSceneActionTimer_ScriptCallback {
struct TypedEntry_59d570
{
    uint8_t unk00[0x18];
    uint32_t typeId;
    uint8_t unk1C[0x2d - 0x1c];
    uint8_t marked;
};

struct TypedEntryOwner_59d570
{
    uint8_t unk00[0x90];
    TypedEntry_59d570** entries;
    uint8_t unk98[0xa0 - 0x98];
    uint32_t entryCount;
};

TypedEntryOwner_59d570* TESForm_GetFormByNumericID(void* key);

void BGSSceneActionTimer_ScriptCallback(void* key, uint32_t typeId)
{
    TypedEntryOwner_59d570* owner = TESForm_GetFormByNumericID(key);
    if (owner == 0)
        return;

    uint32_t count = owner->entryCount;
    uint32_t index = 0;
    if (count == 0)
        return;

    TypedEntry_59d570** cursor = owner->entries;
    do
    {
        TypedEntry_59d570* entry = *cursor;
        if ((entry->typeId & 0x3fffffff) == typeId)
        {
            TypedEntry_59d570* match = owner->entries[index];
            if (match != 0)
                match->marked = 1;
            return;
        }
        ++index;
        ++cursor;
    } while (index < count);
}
}   // namespace ns_BGSSceneActionTimer_ScriptCallback

// @f4 0x14059d620
namespace ns_BGSSceneActionTimer_lambda_ca60abbb_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSSceneActionTimer_lambda_ca60abbb_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_BGSSceneActionTimer_lambda_ca60abbb_operator_call

// @f4 0x14059d650
namespace ns_BGSSceneActionTimer_lambda_ca60abbb_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSSceneActionTimer_lambda_ca60abbb_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_BGSSceneActionTimer_lambda_ca60abbb_helper_func_cdecl

// @f4 0x14059d690
namespace ns_BGSSceneActionTimer_lambda_abe7f7cf_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSSceneActionTimer_lambda_abe7f7cf_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionTimer_lambda_abe7f7cf_operator_call

// @f4 0x14059d710
namespace ns_BGSSceneActionTimer_lambda_feb71292_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionTimer_lambda_feb71292_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionTimer_lambda_feb71292_operator_call

// @f4 0x14059d7a0
namespace ns_BGSSceneActionTimer_lambda_ab80d40a_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSSceneActionTimer_lambda_ab80d40a_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSSceneActionTimer_lambda_ab80d40a_operator_call

// @f4 0x14059d7f0
namespace ns_BGSSceneActionTimer_lambda_ab80d40a_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionTimer_lambda_ab80d40a_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSceneActionTimer_lambda_ab80d40a_helper_func_cdecl

// @f4 0x14059d870
namespace ns_BGSSceneActionTimer_lambda_a9eb47ce_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSSceneActionTimer_lambda_a9eb47ce_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSSceneActionTimer_lambda_a9eb47ce_operator_call

// @f4 0x14059d890
namespace ns_BGSSceneActionTimer_lambda_a9eb47ce_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSSceneActionTimer_lambda_a9eb47ce_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSSceneActionTimer_lambda_a9eb47ce_helper_func_cdecl

// @f4 0x14059d8e0
namespace ns_BSCRC32_CRC_BGSSceneActionTimer {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSSceneActionTimer: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSSceneActionTimer(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BGSSceneActionTimer

// @f4 0x14059d900
namespace ns_BSCRC32_CRC_BGSSceneActionTimer_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BGSSceneActionTimer_BSIntToType(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *key, flags);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_BGSSceneActionTimer_BSIntToType

// @f4 0x14059d920
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSceneActionTimer {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSceneActionTimer

// @f4 0x14059d9f0
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSSceneActionTimer_ushort_BGSSceneActionTimer {
struct MapKey;

// One slot of a hash map keyed by pointers; an unused slot has a null next.
struct HashEntry
{
    MapKey* key;
    uint16_t value;   // 0x08
    HashEntry* next;  // 0x10
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;    // 0x04
    uint8_t pad08[8];
    HashEntry* sentinel;  // 0x10 (end of chain)

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSSceneActionTimer_ushort_BGSSceneActionTimer(HashEntry* entries, uint32_t hash, MapKey* const* key, uint16_t* value);
};

// Looks the key up in the given buckets; on success copies its value out.
bool HashMap::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSSceneActionTimer_ushort_BGSSceneActionTimer(HashEntry* entries, uint32_t hash, MapKey* const* key, uint16_t* value)
{
    HashEntry* found = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != sentinel);
        }
    }
    bool result = found != 0;
    if (result)
        *value = found->value;
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSSceneActionTimer_ushort_BGSSceneActionTimer

// @f4 0x14059da60
namespace ns_BSTScatterTableBase_KillTable_BGSSceneActionTimer {
struct TableKey { uint64_t value; };
struct TableValue { void* object; };

struct TableEntry
{
    TableKey key;
    TableValue value;
    TableEntry* next;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeEntries(TableEntry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

struct ScatterTable
{
    uint32_t capacityLimit;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    TableEntry* chainEnd;
    MemoryManager* allocator;
    TableEntry* entries;

    void BSTScatterTableBase_KillTable_BGSSceneActionTimer(void (*dispose)(TableKey&, TableValue&), bool releaseStorage);
};

void ScatterTable::BSTScatterTableBase_KillTable_BGSSceneActionTimer(void (*dispose)(TableKey&, TableValue&), bool releaseStorage)
{
    TableEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                dispose(entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (releaseStorage)
        {
            FreeEntries(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    nextFree = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSSceneActionTimer

// @f4 0x14059db20
namespace ns_BSTScatterTableKernel_SetAt_BGSSceneActionTimer_ushort_NoOpPreviousValueFunctor {
// BSTScatterTable<uint64_t, uint16_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint16_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint16_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSSceneActionTimer(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint16_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSSceneActionTimer_ushort_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint16_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSSceneActionTimer_ushort_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint16_t*    value) {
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSceneActionTimer(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSceneActionTimer_ushort_NoOpPreviousValueFunctor

// @f4 0x14059dc90
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSceneActionTimer_ushort_BSTScatterTableKernel {
// BSTScatterTableBase<BGSSceneActionTimer const*, unsigned short>::SetAtImpl<NoOpPreviousValueFunctor>  // src: PDB 1.10.155
// Inserts a key into the scatter table, rehashing until the insertion succeeds.

struct SceneActionTimerTable {
    char reserved[0x20];
    void* pTable;  // src: PDB 1.10.155
};

extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outCrc, uint64_t key, int seed);
extern "C" bool BSTScatterTableKernel_SetAt_BGSSceneActionTimer_ushort_NoOpPreviousValueFunctor(SceneActionTimerTable* table, void* pTable,
                              uint32_t crc, const void** aKey, uint16_t* aValue,
                              void* previousValue);
extern "C" void BSTScatterTableBase_Rehash_BGSSceneActionTimer(SceneActionTimerTable* table);

bool BSTScatterTableBase_SetAtImpl_BGSSceneActionTimer_ushort_BSTScatterTableKernel(SceneActionTimerTable* table, const void** aKey,
                   uint16_t* aValue, void* previousValue)
{
    uint32_t crc;
    BSCRC32_GenerateCRC_uint64(&crc, (uint64_t)*aKey, 0);
    uint32_t hash = crc;

    bool inserted = BSTScatterTableKernel_SetAt_BGSSceneActionTimer_ushort_NoOpPreviousValueFunctor(table, table->pTable, hash, aKey, aValue, previousValue);
    while (!inserted)
    {
        BSTScatterTableBase_Rehash_BGSSceneActionTimer(table);
        inserted = BSTScatterTableKernel_SetAt_BGSSceneActionTimer_ushort_NoOpPreviousValueFunctor(table, table->pTable, hash, aKey, aValue, previousValue);
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSceneActionTimer_ushort_BSTScatterTableKernel

// @f4 0x14059de40
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_ctor_SceneActionResultsCallBack {
extern "C" void* REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneActionResultsCallBack;
extern "C" __declspec(dllimport) int __cdecl strncpy_s(char* dest, size_t destSize, const char* src, size_t count);
extern "C" void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void* self);

struct SceneActionResultsCallBack {
    void* vtable;
    char name[0x50];
    uint64_t unk58;
};

extern "C" SceneActionResultsCallBack* REFREventCallbacks_ConcreteEventCallbackFactory_ctor_SceneActionResultsCallBack(SceneActionResultsCallBack* self, const char* src)
{
    self->unk58 = 0;
    self->vtable = &REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneActionResultsCallBack;
    strncpy_s(self->name, 0x50, src, 0x4F);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(self);
    return self;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_ctor_SceneActionResultsCallBack

// @f4 0x14059df10
namespace ns_BSTScatterTableBase_dtor_BGSSceneActionTimer {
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

void BSTScatterTableKernel_NoOpFunctor_BGSSceneActionTimer(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSSceneActionTimer(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSSceneActionTimer(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSSceneActionTimer

// @f4 0x14059e010
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_dtor_SceneActionResultsCallBack {
extern void* REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneActionResultsCallBack[];
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* apThis);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* apThis);

void REFREventCallbacks_ConcreteEventCallbackFactory_dtor_SceneActionResultsCallBack(void** apThis)
{
	*apThis = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneActionResultsCallBack;
	REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(apThis);
	REFREventCallbacks_IEventCallbackFactory_dtor(apThis);
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_dtor_SceneActionResultsCallBack

// @f4 0x14059e070
namespace ns_SceneActionResultsCallBack_operator_call {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

struct Cls {
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint32_t unk14;
};

struct Cls_holder {
    uint8_t unk00[0x90];
    void** unk90;
    uint8_t unk98[8];
    uint32_t unka0;
};

struct Cls_entry {
    uint8_t unk00[0x18];
    uint32_t unk18;
};

extern "C" void SceneActionResultsCallBack_operator_call(Cls* self)
{
    uint32_t ebx = self->unk14;
    void* rax = TESForm_GetFormByNumericID(self->unk10);
    if (rax == nullptr) {
        return;
    }
    Cls_holder* holder = static_cast<Cls_holder*>(rax);
    uint32_t r9d = holder->unka0;
    uint32_t edx = 0;
    if (r9d == 0) {
        return;
    }
    void** r10 = holder->unk90;
    void** r8 = r10;
    do {
        Cls_entry* entry = static_cast<Cls_entry*>(*r8);
        uint32_t ecx = entry->unk18 & 0x3fffffff;
        if (ecx == ebx) {
            void* rcx = r10[edx];
            if (rcx != nullptr) {
                static_cast<uint8_t*>(rcx)[0x2d] = 1;
            }
            return;
        }
        ++edx;
        r8 += 1;
    } while (edx < r9d);
}
}   // namespace ns_SceneActionResultsCallBack_operator_call

// @f4 0x14059e0e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSceneActionTimer {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSSceneActionTimer(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSceneActionTimer

// @f4 0x14059e130
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_scalar_deleting_dtor_SceneActionResultsCallBack {
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
extern const void* const REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneActionResultsCallBack[];
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteEventCallbackFactoryOfSceneActionResultsCallBack; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteEventCallbackFactoryOfSceneActionResultsCallBack(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneActionResultsCallBack;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(object);
    REFREventCallbacks_IEventCallbackFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_scalar_deleting_dtor_SceneActionResultsCallBack

// @f4 0x14059e1a0
namespace ns_BGSSceneActionTimer_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSSceneAction_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSSceneActionTimer_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSSceneAction_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSSceneActionTimer_scalar_deleting_dtor

// @f4 0x14059e1f0
namespace ns_SceneActionResultsCallBack_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void REFREventCallbacks_IEventCallback_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* SceneActionResultsCallBack_scalar_deleting_dtor(void* object, uint32_t flags)
{
    REFREventCallbacks_IEventCallback_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_SceneActionResultsCallBack_scalar_deleting_dtor

// @f4 0x14059e260
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSceneActionTimer {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSSceneActionTimer(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSceneActionTimer

// @f4 0x14059e2d0
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_Create_SceneActionResultsCallBack {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace REFREventCallbacks
{
class IEventCallback : public BSIntrusiveRefCounted
{
public:
    virtual ~IEventCallback();
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
};

class IEventCallbackFactory
{
public:
    virtual ~IEventCallbackFactory();
    virtual void Create(BSTSmartPointer<IEventCallback>& apNewObj) const = 0;
};

template <class T>
class ConcreteEventCallbackFactory : public IEventCallbackFactory
{
public:
    virtual void Create(BSTSmartPointer<IEventCallback>& apNewObj) const;
};

template <class T>
void ConcreteEventCallbackFactory<T>::Create(BSTSmartPointer<IEventCallback>& apNewObj) const
{
    apNewObj = new T();
}
}

namespace
{
class SceneActionResultsCallBack : public REFREventCallbacks::IEventCallback
{
public:
    SceneActionResultsCallBack() : uiUnk10(0), uiUnk14(0) {}
    virtual ~SceneActionResultsCallBack();
    unsigned int uiUnk10;
    unsigned int uiUnk14;
};
}

// src: PC_PDB_2019 0x14059e2d0
template class REFREventCallbacks::ConcreteEventCallbackFactory<SceneActionResultsCallBack>;
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_Create_SceneActionResultsCallBack

// @f4 0x14059e370
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSceneActionTimer {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSSceneActionTimer(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSceneActionTimer

// @f4 0x14059e3d0
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSSceneActionTimer_ushort_BGSSceneActionTimer_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSSceneActionTimer_ushort_BGSSceneActionTimer_2(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSSceneActionTimer_ushort_BGSSceneActionTimer_2

// @f4 0x14059e430
namespace ns_BSTScatterTableBase_GetAtImpl_BGSSceneActionTimer {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

struct HashEntry {
    const void *key;
    uint16_t value;
    uint8_t unk0a[6];
    HashEntry *next;
};

struct HashTable {
    uint32_t unk000;
    uint32_t mask;
    uint32_t unk008;
    uint32_t unk00c;
    HashEntry *end;
    uint64_t unk018;
    HashEntry *buckets;
};

bool BSTScatterTableBase_GetAtImpl_BGSSceneActionTimer(HashTable *table, const void **key, uint16_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);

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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSSceneActionTimer

// @f4 0x14059e4d0
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType_SceneActionResultsCallBack {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType_SceneActionResultsCallBack(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType_SceneActionResultsCallBack

// @f4 0x14059e4e0
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSceneActionTimer {
struct HashSlot
{
    uint64_t key;
    uint64_t value;
    HashSlot* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;

    HashSlot* BSTScatterTableKernel_GetNewEntry_BGSSceneActionTimer(HashSlot* slots);
};

HashSlot* HashTable::BSTScatterTableKernel_GetNewEntry_BGSSceneActionTimer(HashSlot* slots)
{
    const uint32_t available = freeCount;
    HashSlot* result = 0;
    if (available)
    {
        const uint32_t mask = capacity - 1;
        size_t cursor = nextFree;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            nextFree = static_cast<uint32_t>(cursor);
            HashSlot* slot = slots + index;
            result = slot->next == 0 ? slot : result;
        }
        while (!result);
        freeCount = available - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSceneActionTimer

// @f4 0x14059e540
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetNext_SceneActionResultsCallBack {
struct UnkObject {
    uint64_t unk00;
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
    void* unk58;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetNext_SceneActionResultsCallBack(UnkObject* self) {
    return self->unk58;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetNext_SceneActionResultsCallBack

// @f4 0x14059e550
namespace ns_SceneActionResultsCallBack_GetType {
extern void* SceneActionResultsCallBack_sCallbackTypeC;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459daa30.
void* SceneActionResultsCallBack_GetType()
{
    return &SceneActionResultsCallBack_sCallbackTypeC;
}
}   // namespace ns_SceneActionResultsCallBack_GetType

// @f4 0x14059e560
namespace ns_BSTScatterTableDefaultHashPolicy_BGSSceneActionTimer_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_BGSSceneActionTimer_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *key, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSSceneActionTimer_Hash

// @f4 0x14059e5f0
namespace ns_SceneActionResultsCallBack_Load {
struct Object;
struct SceneActionResultsCallBack;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4(int, void*);
};

struct SceneActionResultsCallBack
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    int m14; // +0x14
};

struct StackObj30
{
    uint8_t m0;
    uint8_t m0_hi; // +0x0
    unsigned char m2; // +0x2
};

unsigned char REFREventCallbacks_IEventCallback_Load(void*, void*);
int BGSNumericIDIndex_GetNumericID(void*);

bool SceneActionResultsCallBack_Load(SceneActionResultsCallBack* apThis, Object* akStorage)
{
    StackObj30 tmp;
    int tmp2;
    int value3;
    unsigned char result;
    int result2;
    int result3;
    int result4;
    result = REFREventCallbacks_IEventCallback_Load(apThis, akStorage);
    tmp.m0 = 0x0; tmp.m0_hi = 0x0;
    tmp.m2 = 0;
    unsigned char value5;
    if (result != 0)
    {
        result2 = akStorage->vf4(3, &tmp);
        if (result2 != 0)
        {
            value3 = result2;
            goto L_45;
        }
        value5 = 1;
    }
    else
    {
        value3 = result;
        L_45: ;
        value5 = 0;
    }
    result3 = BGSNumericIDIndex_GetNumericID(&tmp);
    apThis->m10 = result3;
    if (value5 != 0)
    {
        result4 = akStorage->vf4(4, &tmp2);
        if (result4 == 0)
        {
            apThis->m14 = tmp2;
            return true;
        }
    }
    return false;
}
}   // namespace ns_SceneActionResultsCallBack_Load

// @f4 0x14059e690
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSceneActionTimer {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSSceneActionTimer()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSceneActionTimer

// @f4 0x14059e6a0
namespace ns_BSTScatterTableDefaultKVStorage_BGSSceneActionTimer_unsigned_short_QKey {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_BGSSceneActionTimer_unsigned_short_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_BGSSceneActionTimer_unsigned_short_QKey

// @f4 0x14059e6b0
namespace ns_BSTScatterTableEntry_QKey_BGSSceneActionTimer {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSSceneActionTimer(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_BGSSceneActionTimer

// @f4 0x14059e6c0
namespace ns_BGSSceneActionTimer_QSeconds {
// The object whose value this accessor exposes; only the fields before the
// returned one are named here.
struct UnkValueSource
{
    void* vtable;      // 00
    uint64_t unk08;    // 08
    uint64_t unk10;    // 10
    uint64_t unk18;    // 18
    uint64_t unk20;    // 20
    uint64_t unk28;    // 28
    float unk30;       // 30
};

float BGSSceneActionTimer_QSeconds(UnkValueSource* self)
{
    return self->unk30;
}
}   // namespace ns_BGSSceneActionTimer_QSeconds

// @f4 0x14059e6d0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSSceneActionTimer {
extern void* BSTScatterTableKernel_deadbeef_BGSSceneActionTimer;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143714ad0.
void* BSTScatterTableKernel_QTerminatorAddr_BGSSceneActionTimer()
{
    return &BSTScatterTableKernel_deadbeef_BGSSceneActionTimer;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSSceneActionTimer

// @f4 0x14059e6e0
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSSceneActionTimer {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSSceneActionTimer(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSSceneActionTimer

// @f4 0x14059e6f0
namespace ns_BSTScatterTableEntry_QValue_BGSSceneActionTimer {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSSceneActionTimer(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSSceneActionTimer

// @f4 0x14059e700
namespace ns_BSTScatterTableBase_Rehash_BGSSceneActionTimer {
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

// src: reasoned
struct ActorEffectCacheMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, ActorEffectCacheMapTag> ActorEffectCacheScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSSceneActionTimer_ushort_BSTScatterTableHeapAllocator(
    ActorEffectCacheScatterTable* table,
    ActorEffectCacheScatterTable::Entry* entries,
    uint32_t hash,
    ActorEffectCacheScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, ActorEffectCacheMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, ActorEffectCacheMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSSceneActionTimer_ushort_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSSceneActionTimer

// @f4 0x14059e810
namespace ns_BSTHashMapBase_Remove_BGSSceneActionTimer {
struct LookupEntry {
    uint64_t key;
    void* value;
    LookupEntry* next;
};

struct LookupTable {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    LookupEntry* endOfChain;
    void* allocator;
    LookupEntry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSceneActionTimer(LookupEntry* buckets, uint32_t hash, const uint64_t& key,
                       bool* movedEntry);
    bool Remove(const uint64_t& key);
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t value, uint32_t seed);

inline bool LookupTable::Remove(const uint64_t& key) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    bool movedEntry;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSceneActionTimer(entries, hash, key, &movedEntry);
}

struct LookupOwner {
    void* dispatch;
    LookupTable table;
    bool BSTHashMapBase_Remove_BGSSceneActionTimer(const uint64_t& key);
};

bool LookupOwner::BSTHashMapBase_Remove_BGSSceneActionTimer(const uint64_t& key) {
    return table.Remove(key);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSSceneActionTimer

// @f4 0x14059e860
namespace ns_BSTScatterTableKernel_Remove_BGSSceneActionTimer {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSSceneActionTimer(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSSceneActionTimer(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSceneActionTimer(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSSceneActionTimer

// @f4 0x14059e880
namespace ns_BSTScatterTableBase_RemoveImpl_BGSSceneActionTimer {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSceneActionTimer(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSSceneActionTimer(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSSceneActionTimer(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSSceneActionTimer

// @f4 0x14059e8d0
namespace ns_SceneActionResultsCallBack_Save {
// src: PC_PDB_2019 0x14059e8d0

class BSIntrusiveRefCounted
{
public:
    int32_t iRefCount;  // 0x00
    int32_t iUnk04;     // 0x04
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kErrorNone = 0
    };

    class StreamBuffer
    {
    public:
        unsigned char* pBuffer;  // 0x00
        unsigned char* pEnd;     // 0x08
        unsigned char* pCursor;  // 0x10
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();                                                            // 0x00
    virtual void* GetStreamBufferPtr() const;                                        // 0x08
    virtual uint64_t GetStreamBufferSize() const;                                    // 0x10
    virtual BSStorageDefs::ErrorCode Seek(int64_t iOffset, int32_t eMode) const;     // 0x18
    virtual BSStorageDefs::ErrorCode Read(uint64_t uiSize, unsigned char* pData) const;  // 0x20
    virtual BSStorageDefs::ErrorCode Write(uint64_t uiSize, const unsigned char* pData); // 0x28

    template <typename T>
    BSStorageDefs::ErrorCode Write(const T& arg)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult != BSStorageDefs::kErrorNone)
                return eResult;

            BSStorageDefs::StreamBuffer* pStreamBuffer = upStreamBuffer.get();
            *reinterpret_cast<T*>(pStreamBuffer->pCursor) = arg;
            pStreamBuffer->pCursor += sizeof(T);
            return BSStorageDefs::kErrorNone;
        }

        return Write(sizeof(T), reinterpret_cast<const unsigned char*>(&arg));
    }

    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;  // 0x10
    bool UseStreamBuffer;                                          // 0x18

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t uiSize);
};

class BGSNumericIDIndex
{
public:
    BGSNumericIDIndex() : ucHigh(0), ucMid(0), ucLow(0) {}

    void SetNumericID(unsigned int auiID);

private:
    uint8_t ucHigh;  // 0x00
    uint8_t ucMid;   // 0x01
    uint8_t ucLow;   // 0x02
};

namespace REFREventCallbacks
{
    class IEventCallback : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IEventCallback();                                // 0x00
        virtual bool IsValid() const;                             // 0x08
        virtual bool Save(BSStorage& arkStorage) const;           // 0x10
    };
}

namespace
{
    class SceneActionResultsCallBack : public REFREventCallbacks::IEventCallback
    {
    public:
        virtual bool Save(BSStorage& arkStorage) const;  // 0x10

        uint32_t uiFormID;  // 0x10
        uint32_t uiTimer;   // 0x14
    };

    bool SceneActionResultsCallBack::Save(BSStorage& arkStorage) const
    {
        bool bSaved = REFREventCallbacks::IEventCallback::Save(arkStorage);

        BGSNumericIDIndex formIDIndex;
        formIDIndex.SetNumericID(uiFormID);

        if (bSaved)
        {
            if (arkStorage.Write(3, reinterpret_cast<const unsigned char*>(&formIDIndex)) == 0)
            {
                uint32_t uiTimerValue = uiTimer;

                if (arkStorage.Write(uiTimerValue) == 0)
                    return true;
            }
        }

        return false;
    }
}
}   // namespace ns_SceneActionResultsCallBack_Save

// @f4 0x14059e9d0
namespace ns_BSTScatterTableKernel_SetAt_BGSSceneActionTimer_ushort_BSTScatterTableHeapAllocator {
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
    bool BSTScatterTableKernel_SetAt_BGSSceneActionTimer_ushort_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BGSSceneActionTimer(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSSceneActionTimer_ushort_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_BGSSceneActionTimer(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSceneActionTimer_ushort_BSTScatterTableHeapAllocator

// @f4 0x14059eb20
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSceneActionTimer_ushort_BSTScatterTableHeapAllocator {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSceneActionTimer_ushort_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSSceneActionTimer(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSSceneActionTimer_ushort_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSceneActionTimer_ushort_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSSceneActionTimer(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSceneActionTimer_ushort_BSTScatterTableHeapAllocator

// @f4 0x14059ebb0
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_SetNext_SceneActionResultsCallBack {
// Replaces the handler stored at +0x58, handing the previous one to the new handler first.

struct Handler58
{
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void TakeOver(Handler58* a_previous);
};

struct Owner58
{
	void*      field00;
	void*      field08;
	void*      field10;
	void*      field18;
	void*      field20;
	void*      field28;
	void*      field30;
	void*      field38;
	void*      field40;
	void*      field48;
	void*      field50;
	Handler58* current;
};

void REFREventCallbacks_ConcreteEventCallbackFactory_SetNext_SceneActionResultsCallBack(Owner58* a_this, Handler58* a_new)
{
	if (a_this->current) {
		a_new->TakeOver(a_this->current);
	}
	a_this->current = a_new;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_SetNext_SceneActionResultsCallBack

// @f4 0x1429d52e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionTimer {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionTimer;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionTimer(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionTimer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionTimer

// @f4 0x1429d52f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionTimer {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionTimer;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionTimer(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionTimer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionTimer

// @f4 0x1429d5300
namespace ns_init_SceneActionResultsCallBack_sCallbackTypeC {
class BSFixedString;

extern BSFixedString SceneActionResultsCallBack_sCallbackTypeC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_SceneActionResultsCallBack_sCallbackTypeC();
extern int atexit_atonexit(void (*cleanup)());

void init_SceneActionResultsCallBack_sCallbackTypeC()
{
    BSFixedString_ctor_char(&SceneActionResultsCallBack_sCallbackTypeC, "SceneActionResults");
    atexit_atonexit(atexit_SceneActionResultsCallBack_sCallbackTypeC);
}
}   // namespace ns_init_SceneActionResultsCallBack_sCallbackTypeC

// @f4 0x1429d5330
namespace ns_init_SceneActionTimerInternal_AllQuestStageDataMap {
extern uint8_t atexit_SceneActionTimerInternal_AllQuestStageDataMap;
void* atexit_atonexit(void*);

void* init_SceneActionTimerInternal_AllQuestStageDataMap(void) {
    return atexit_atonexit(&atexit_SceneActionTimerInternal_AllQuestStageDataMap);
}
}   // namespace ns_init_SceneActionTimerInternal_AllQuestStageDataMap

// @f4 0x1429d5340
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneActionTimer {
extern unsigned char EmptyIdentifierSC_BGSSceneActionTimer[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneActionTimer()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSceneActionTimer, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneActionTimer

// @f4 0x1429d5350
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSceneActionTimer {
extern float fHk2BSScaleSC_BGSSceneActionTimer;
extern float fBS2HkScaleSC_BGSSceneActionTimer;

float init_bhkConvert_fBS2HkScaleSC_BGSSceneActionTimer()
{
    fBS2HkScaleSC_BGSSceneActionTimer = 1.0f / fHk2BSScaleSC_BGSSceneActionTimer;
    return 1.0f / fHk2BSScaleSC_BGSSceneActionTimer;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSceneActionTimer

// @f4 0x1429d5370
namespace ns_init_sSceneActionResultsCallbackFactory {
struct StringBox
{
    uint64_t unk00;
};

struct CallbackFactory
{
    const void* vtable;
    char name[0x50];
    uint64_t unk58;
};

typedef int (__cdecl *StrncpySFunc)(char*, size_t, const char*, size_t);

extern "C" {
    extern StringBox SceneActionResultsCallBack_sCallbackTypeC;
    extern CallbackFactory sSceneActionResultsCallbackFactory;
    extern char REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneActionResultsCallBack;
    extern char atexit_sSceneActionResultsCallbackFactory;
    extern StrncpySFunc imp_strncpy_s;

    const char* BSFixedString_QString(StringBox* box);
    void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(CallbackFactory* factory);
    void atexit_atonexit(const void* callback);
}

void init_sSceneActionResultsCallbackFactory()
{
    const char* name = BSFixedString_QString(&SceneActionResultsCallBack_sCallbackTypeC);
    sSceneActionResultsCallbackFactory.vtable = &REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneActionResultsCallBack;
    sSceneActionResultsCallbackFactory.unk58 = 0;
    imp_strncpy_s(&sSceneActionResultsCallbackFactory.name[0], 0x50, name, 0x4f);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(&sSceneActionResultsCallbackFactory);
    atexit_atonexit(&atexit_sSceneActionResultsCallbackFactory);
}
}   // namespace ns_init_sSceneActionResultsCallbackFactory

// @f4 0x1429d53d0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSceneActionTimer {
extern float fBS2HkScaleSC_BGSSceneActionTimer;
extern float vBS2HkScaleSC_BGSSceneActionTimer;
extern float vBS2HkScaleSC_m128_f32_1_BGSSceneActionTimer;
extern float vBS2HkScaleSC_m128_f32_2_BGSSceneActionTimer;

void init_bhkConvert_vBS2HkScaleSC_BGSSceneActionTimer()
{
	vBS2HkScaleSC_BGSSceneActionTimer = fBS2HkScaleSC_BGSSceneActionTimer;
	vBS2HkScaleSC_m128_f32_1_BGSSceneActionTimer = fBS2HkScaleSC_BGSSceneActionTimer;
	vBS2HkScaleSC_m128_f32_2_BGSSceneActionTimer = fBS2HkScaleSC_BGSSceneActionTimer;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSceneActionTimer

// @f4 0x1429d5400
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSceneActionTimer {
extern float fHk2BSScaleSC_BGSSceneActionTimer;
extern float vHk2BSScaleSC_BGSSceneActionTimer;
extern float vHk2BSScaleSC_m128_f32_1_BGSSceneActionTimer;
extern float vHk2BSScaleSC_m128_f32_2_BGSSceneActionTimer;

void init_bhkConvert_vHk2BSScaleSC_BGSSceneActionTimer()
{
	vHk2BSScaleSC_BGSSceneActionTimer = fHk2BSScaleSC_BGSSceneActionTimer;
	vHk2BSScaleSC_m128_f32_1_BGSSceneActionTimer = fHk2BSScaleSC_BGSSceneActionTimer;
	vHk2BSScaleSC_m128_f32_2_BGSSceneActionTimer = fHk2BSScaleSC_BGSSceneActionTimer;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSceneActionTimer

// @f4 0x142b6dfb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionTimer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionTimer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionTimer

// @f4 0x142b6dfc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionTimer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionTimer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionTimer

// @f4 0x142b6dfd0
namespace ns_atexit_SceneActionResultsCallBack_sCallbackTypeC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SceneActionResultsCallBack_sCallbackTypeC;
void BSFixedString_dtor(void *object);

void atexit_SceneActionResultsCallBack_sCallbackTypeC() { BSFixedString_dtor(&SceneActionResultsCallBack_sCallbackTypeC); }
}   // namespace ns_atexit_SceneActionResultsCallBack_sCallbackTypeC

// @f4 0x142b6dfe0
namespace ns_atexit_SceneActionTimerInternal_AllQuestStageDataMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllQuestStageDataMap_at_8_BGSSceneActionTimer;
void BSTScatterTableBase_dtor_BGSSceneActionTimer(void *object);

void atexit_SceneActionTimerInternal_AllQuestStageDataMap() { BSTScatterTableBase_dtor_BGSSceneActionTimer(&AllQuestStageDataMap_at_8_BGSSceneActionTimer); }
}   // namespace ns_atexit_SceneActionTimerInternal_AllQuestStageDataMap

// @f4 0x142b6dff0
namespace ns_atexit_sSceneActionResultsCallbackFactory {
extern unsigned char REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneActionResultsCallBack[];
extern void* sSceneActionResultsCallbackFactory;

void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);

void atexit_sSceneActionResultsCallbackFactory()
{
    sSceneActionResultsCallbackFactory = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_SceneActionResultsCallBack;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(&sSceneActionResultsCallbackFactory);
    REFREventCallbacks_IEventCallbackFactory_dtor(&sSceneActionResultsCallbackFactory);
}
}   // namespace ns_atexit_sSceneActionResultsCallbackFactory
