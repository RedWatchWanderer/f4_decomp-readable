// Functions of shared/radiant story/BGSStoryTeller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x1407f8ab0
namespace ns_BGSStoryTeller_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void *BSTSingletonSDMBase_pinstanceS_19;

extern void MemoryManager_UpdateInitState(MemoryManager *instance, unsigned *fence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *mem, bool aligned);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self);
extern void TESObjectREFR_Events_UnregisterForQuestStageItemDone(void *apSink);
extern void BSTScatterTableBase_dtor_BGSLocation(void *table);

struct ArrayData : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
template <class T> struct SArray : ArrayData {
    ~SArray() {
        this->Clear();
        BSTArrayBase_dtor(static_cast<BSTArrayBase *>(this));
        BSTArrayHeapAllocator_dtor(static_cast<BSTArrayHeapAllocator *>(this));
    }
};

struct TupleArray : SArray<unsigned> {
    static void operator delete(void *mem) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, mem, false);
    }
};

struct WaitEntry { unsigned key; unsigned pad; TupleArray *value; WaitEntry *next; };

struct WaitBase {
    unsigned pad08, capacity, freeList, freeCount;
    void *sentinel, *allocator;
    WaitEntry *entries;
    ~WaitBase() { BSTScatterTableBase_dtor_BGSLocation(this); }
    __forceinline void Clear() {
        if (entries) {
            WaitEntry *entry = entries;
            unsigned n = capacity; if (n) do { --n; if (entry->next) { if (entry->value) delete entry->value; entry->next = 0; } ++entry; } while (n);
        } else {
            capacity = 0;
        }
        freeList = capacity;
        freeCount = capacity;
    }
};
struct WaitTable {
    void *pad00;
    WaitBase table;
};

class TESQuest;
class BGSStoryEvent;

struct TESQuestStageItemDoneEvent;
template <class E> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};
typedef BSTEventSink<TESQuestStageItemDoneEvent> SinkBase;

template <class T> struct SingletonSDM {
    char pad;
    ~SingletonSDM() { BSTSingletonSDMBase_pinstanceS_19 = 0; }
};

class BGSStoryTeller : public SingletonSDM<BGSStoryTeller>, public SinkBase {
public:
    virtual ~BGSStoryTeller();
    SArray<BGSStoryEvent> ImmediateEventsA;
    SArray<BGSStoryEvent> StoryEventQueueA;
    SArray<TESQuest *> QueuedStartQuestsA;
    SArray<TESQuest *> RunningQuestsA;
    SArray<TESQuest *> QueuedStopQuestsA;
    SArray<TESQuest *> InfoClearQuestsA;
    SArray<TESQuest *> HelloTopicQuestsA;
    SArray<TESQuest *> GreetingTopicQuestsA;
    bool bStartUpQuestsInitted;
    WaitTable QuestStageWaitMap;
};

// src: PC_PDB_2019 0x1407f8ab0
BGSStoryTeller::~BGSStoryTeller() {
    WaitBase &t = QuestStageWaitMap.table;
    if (t.entries) {
        WaitEntry *entry = t.entries;
        unsigned n = t.capacity; if (n) do { --n; if (entry->next) { if (entry->value) delete entry->value; entry->next = 0; } ++entry; } while (n);
    } else {
        t.capacity = 0;
    }
    t.freeList = t.capacity;
    t.freeCount = t.capacity;
    TESObjectREFR_Events_UnregisterForQuestStageItemDone(static_cast<SinkBase *>(this));
}
}   // namespace ns_BGSStoryTeller_dtor

// @f4 0x1407f8d40
namespace ns_BGSStoryTeller_AddStoryEvent {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& arItem);
};

class BGSStoryEvent {
public:
    unsigned int uiID;
    unsigned int uiIndex;
    unsigned __int64 MemberArray[6];
};

// How the story manager registered an event type.
class BGSRegisteredStoryEvent {
public:
    unsigned char unknown0[0x20];
    bool bImmediate;   // 0x20: handled right away rather than queued
};

class BGSStoryEventManager {
public:
    const BGSRegisteredStoryEvent* GetEventData(unsigned int auiIndex) const;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSStoryTeller {
public:
    void AddStoryEvent(const BGSStoryEvent& aStoryEvent);

    unsigned char unknown0[0x10];
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> ImmediateEventsA;    // 0x10
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> StoryEventQueueA;    // 0x28
};

// src: PC_PDB_2019 0x1407f8d40
// Queues a story event, or files it with the immediate events when its type is handled immediately; allocations go
// under memory context 108.
void BGSStoryTeller::AddStoryEvent(const BGSStoryEvent& aStoryEvent)
{
    MemoryContextScope kContext(108);
    const unsigned int uiIndex = aStoryEvent.uiIndex;
    const BGSRegisteredStoryEvent* pEventData = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventData(uiIndex);
    if (pEventData && pEventData->bImmediate)
        ImmediateEventsA.Add(aStoryEvent);
    else
        StoryEventQueueA.Add(aStoryEvent);
}
}   // namespace ns_BGSStoryTeller_AddStoryEvent

// @f4 0x1407f9480
namespace ns_BGSStoryTeller_BeginStartUpQuest {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context
extern BSSpinLock QuestArrayLock_2;                     // QuestArrayLock

struct ScopedMemoryContext
{
    uint32_t saved;
    ScopedMemoryContext(uint32_t v) throw() { saved = etMemContextS_2; etMemContextS_2 = v; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }
};

class TESQuest
{
public:
    void ResetQuest();
    void StartUp();
};

struct QuestArray : BSTArrayHeapAllocator
{
    BSTArrayBase base;      // 0x10
};

class BGSStoryTeller
{
public:
    void BeginStartUpQuest(TESQuest* apQuest);

    char pad00[0x40];
    QuestArray QueuedStartQuestsA;    // 0x40
};

// src: PC_PDB_2019 0x1407f9480
void BGSStoryTeller::BeginStartUpQuest(TESQuest* apQuest)
{
    ScopedMemoryContext scope(0x6c);
    if (apQuest)
    {
        BSAutoLock<BSSpinLock> guard(&QuestArrayLock_2);
        apQuest->ResetQuest();
        apQuest->StartUp();
        QuestArray& arr = QueuedStartQuestsA;
        uint32_t capacity = arr.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arr);
        uint32_t index = arr.base.AddUninitialized(functor, capacity, sizeof(TESQuest*));
        if (index != 0xffffffff)
            new (&((TESQuest**)arr.data)[index]) TESQuest*(apQuest);
    }
}
}   // namespace ns_BGSStoryTeller_BeginStartUpQuest

// @f4 0x1407f9570
namespace ns_BGSStoryTeller_BeginShutDownQuest {
class TESQuest;

struct QuestArr : public BSTArrayHeapAllocator, public BSTArrayBase {
    TESQuest** Elements() const {
        return reinterpret_cast<TESQuest**>(data);
    }
    uint32_t Find(TESQuest* item) const {
        uint32_t found = 0xffffffffu;
        for (uint32_t i = 0; i < size && found == 0xffffffffu; ++i) {
            if (Elements()[i] == item) {
                found = i;
            }
        }
        return found;
    }
    void RemoveFast(uint32_t idx) {
        uint32_t rem = size - idx - 1;
        uint32_t n = (rem < 1) ? rem : 1;
        MoveItems(data, idx, size - n, n, sizeof(TESQuest*));
        --size;
    }
};

class BGSStoryTeller {
public:
    uint8_t unk00[0x40];
    QuestArr QueuedStartQuestsA;
    QuestArr RunningQuestsA;

    void BeginShutDownQuest(TESQuest* apQuest);
};

extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" BSSpinLock QuestArrayLock_2;
extern "C" void BGSStoryTeller_ShutDownQuestHelper(BGSStoryTeller* self, TESQuest* quest);
extern "C" void BSTArray_TESQuest_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(QuestArr* arr, uint32_t idx, uint32_t count);

struct AutoMemContext {
    explicit AutoMemContext(uint32_t id) : prev(etMemContextS_2) {
        etMemContextS_2 = id;
    }
    ~AutoMemContext() {
        etMemContextS_2 = prev;
    }
    uint32_t prev;
};

// src: PC_PDB_2019 0x1407f9570
void BGSStoryTeller::BeginShutDownQuest(TESQuest* apQuest) {
    AutoMemContext ctx(0x6c);
    if (apQuest) {
        QuestArrayLock_2.Lock();
        BGSStoryTeller_ShutDownQuestHelper(this, apQuest);
        uint32_t found = RunningQuestsA.Find(apQuest);
        if (found != 0xffffffffu) {
            RunningQuestsA.RemoveFast(found);
        } else {
            QuestArr* q = &QueuedStartQuestsA;
            uint32_t found2 = q->Find(apQuest);
            if (found2 != 0xffffffffu) {
                BSTArray_TESQuest_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(q, found2, 1);
            }
        }
        QuestArrayLock_2.Unlock();
    }
}
}   // namespace ns_BGSStoryTeller_BeginShutDownQuest

// @f4 0x1407fa8e0
namespace ns_BGSStoryTeller_GetRunningQuestTopicInfo {
enum DIALOGUE_TYPE
{
    DIALOGUE_TYPE_MISC = 7,
    DIALOGUE_TYPE_NONE = 8
};

enum DIALOGUE_SUBTYPE
{
    DIALOGUE_SUBTYPE_HELLO = 0x58,
    DIALOGUE_SUBTYPE_GOODBYE = 0x68,
    DIALOGUE_SUBTYPE_GREETING = 0x76,
    DIALOGUE_SUBTYPE_NONE = 0x7d
};

class BGSKeyword;
class BGSDialogueBranch;
class TESTopic;
class TESTopicInfo;
class TESObjectREFR;
class TESQuest;

extern "C"
{
    extern uint32_t BSUntypedPointerHandle_21_5_hNull;
    extern BGSKeyword* HelloTopicSubtypeKeyword_DO_pForm;
    extern BGSKeyword* IdleSubtypeKeyword_DO_pForm;

    void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAlloc);
    void BSTArrayBase_ctor(BSTArrayBase* apBase);
    void BSTArrayBase_dtor(BSTArrayBase* apBase);
    void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAlloc);
    void BSTArray_ForEach_GetRunningQuestTopicInfoFunctor(void* apQuestArray, void* apFunctor);
    void GetRunningQuestTopicInfoFunctor_PickRandomTopic(void* apFunctor);
}

template <unsigned int BITS, unsigned int GEN>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : m_uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    uint32_t m_uiHandle;
};

template <typename T, typename Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
};

template <typename T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }

    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class TESTopic
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint8_t cTopicFlags;
};

class TESTopicInfo
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    TESTopic* pParentTopic;
    uint64_t unk28, unk30, unk38;
    uint32_t unk40;
    uint16_t usDataFlags;
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t unk00, unk08, unk10;
    uint16_t unk18;
    uint8_t cFormType;
};

class TESQuest
{
public:
    class GetAllMatchingInfosFunctor
    {
    public:
        GetAllMatchingInfosFunctor(
            BSTArray<TESTopicInfo*>* apMatchingInfos,
            BGSDialogueBranch* apBranch)
            : hActor()
            , hTarget()
        {
            pMatchingInfos = apMatchingInfos;
            bUnk10 = false;
            pPrevTopic = 0;
            pUnk20 = 0;
            bUnk28 = false;
            eType = DIALOGUE_TYPE_NONE;
            eSubtype = DIALOGUE_SUBTYPE_NONE;
            pBranch = apBranch;
            pKeyword = 0;
            bUnk48 = false;
        }

        BSTArray<TESTopicInfo*>* pMatchingInfos;
        BSPointerHandle<TESObjectREFR> hActor;
        BSPointerHandle<TESObjectREFR> hTarget;
        bool bUnk10;
        TESTopic* pPrevTopic;
        void* pUnk20;
        bool bUnk28;
        DIALOGUE_TYPE eType;
        DIALOGUE_SUBTYPE eSubtype;
        BGSDialogueBranch* pBranch;
        BGSKeyword* pKeyword;
        bool bUnk48;
    };

    bool GetAllMatchingInfos(GetAllMatchingInfosFunctor& arFunctor);
};

class AIProcess
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608;
    TESQuest* pExclusiveQuest;
};

class Actor : public TESObjectREFR
{
public:
    uint64_t unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410;
    AIProcess* pCurrentProcess;
};

class GetRunningQuestTopicInfoFunctor
{
public:
    explicit GetRunningQuestTopicInfoFunctor(BGSDialogueBranch* apBranch)
        : MatchingInfosA()
        , pSelectedInfo(0)
        , Functor(&MatchingInfosA, apBranch)
    {
    }

    BSTArray<TESTopicInfo*> MatchingInfosA;
    TESTopicInfo* pSelectedInfo;
    TESQuest::GetAllMatchingInfosFunctor Functor;
};

class BGSStoryTeller
{
public:
    TESTopicInfo* GetRunningQuestTopicInfo(
        DIALOGUE_TYPE aeType,
        DIALOGUE_SUBTYPE aeSubtype,
        TESObjectREFR* apActor,
        TESObjectREFR* apTarget,
        TESTopic* apPrevTopic,
        BGSDialogueBranch* apBranch,
        BGSKeyword* apKeyword);

    uint64_t unk00, unk08;
    uint64_t ImmediateEventsA[3];
    uint64_t StoryEventQueueA[3];
    uint64_t QueuedStartQuestsA[3];
    uint64_t RunningQuestsA[3];
    uint64_t QueuedStopQuestsA[3];
    uint64_t InfoClearQuestsA[3];
    uint64_t HelloTopicQuestsA[3];
    uint64_t GreetingTopicQuestsA[3];
};

// src: PC_PDB_2019 0x1407fa8e0
TESTopicInfo* BGSStoryTeller::GetRunningQuestTopicInfo(
    DIALOGUE_TYPE aeType,
    DIALOGUE_SUBTYPE aeSubtype,
    TESObjectREFR* apActor,
    TESObjectREFR* apTarget,
    TESTopic* apPrevTopic,
    BGSDialogueBranch* apBranch,
    BGSKeyword* apKeyword)
{
    BGSKeyword* pHelloKw = HelloTopicSubtypeKeyword_DO_pForm;
    BGSKeyword* pGoodbyeKw = IdleSubtypeKeyword_DO_pForm;

    GetRunningQuestTopicInfoFunctor dos(apBranch);
    dos.Functor.hActor = apActor->GetHandle();
    dos.Functor.hTarget = apTarget->GetHandle();
    dos.Functor.pPrevTopic = apPrevTopic;

    if (pHelloKw && apKeyword == pHelloKw)
    {
        dos.Functor.eSubtype = DIALOGUE_SUBTYPE_HELLO;
        dos.Functor.eType = DIALOGUE_TYPE_MISC;
        dos.Functor.pKeyword = 0;
    }
    else if (pGoodbyeKw && apKeyword == pGoodbyeKw)
    {
        dos.Functor.eSubtype = DIALOGUE_SUBTYPE_GOODBYE;
        dos.Functor.eType = DIALOGUE_TYPE_MISC;
        dos.Functor.pKeyword = 0;
    }
    else
    {
        dos.Functor.eSubtype = aeSubtype;
        dos.Functor.eType = aeType;
        dos.Functor.pKeyword = apKeyword;
    }

    Actor* pActor = (apActor->cFormType == 0x41) ? static_cast<Actor*>(apActor) : 0;
    if (pActor && pActor->pCurrentProcess->pExclusiveQuest)
    {
        pActor->pCurrentProcess->pExclusiveQuest->GetAllMatchingInfos(dos.Functor);
    }
    else
    {
        if (aeSubtype == DIALOGUE_SUBTYPE_HELLO)
        {
            BSTArray_ForEach_GetRunningQuestTopicInfoFunctor(HelloTopicQuestsA, &dos);
        }
        else if (aeSubtype == DIALOGUE_SUBTYPE_GREETING)
        {
            BSTArray_ForEach_GetRunningQuestTopicInfoFunctor(GreetingTopicQuestsA, &dos);
        }
        else
        {
            BSTArray_ForEach_GetRunningQuestTopicInfoFunctor(RunningQuestsA, &dos);
        }
    }

    GetRunningQuestTopicInfoFunctor_PickRandomTopic(&dos);

    if (dos.pSelectedInfo && (dos.pSelectedInfo->pParentTopic->cTopicFlags & 1))
    {
        dos.pSelectedInfo->usDataFlags |= 0x8000;
    }

    return dos.pSelectedInfo;
}
}   // namespace ns_BGSStoryTeller_GetRunningQuestTopicInfo

// @f4 0x1407fc240
namespace ns_BSTArray_ConstructItems_u_int_u_int_BGSStoryEvent {
struct PackedRecord;
void BGSStoryEvent_ctor_BGSStoryEvent(PackedRecord* record, const PackedRecord* other);

struct PackedRecord {
    PackedRecord(const PackedRecord& other) { BGSStoryEvent_ctor_BGSStoryEvent(this, &other); }

    uint8_t unk00[0x38];
};

struct PackedRecordArray {
    PackedRecord* data;
};

// Copy-constructs count records from value starting at index.
void BSTArray_ConstructItems_u_int_u_int_BGSStoryEvent(PackedRecordArray* array, uint32_t index, uint32_t count, const PackedRecord* value) {
    PackedRecord* record = &array->data[index];
    for (uint32_t i = 0; i < count; ++i, ++record) {
        if (record) {
            new (record) PackedRecord(*value);
        }
    }
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BGSStoryEvent

// @f4 0x1407fc350
namespace ns_BSTArray_ForEach_BGSStoryTeller_CompleteQuestSceneActionsforReferenceFunctor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~ScopedMemoryContext() { etMemContextS_2 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class TESObjectREFR;

// src: PC_PDB_2019 (class and member names).  Reasoned field: the running flag.
class TESQuest {
public:
    bool IsRunning() const { return ((usFlags >> 15) & 1) != 0; }
    void CompleteREFSceneAction(TESObjectREFR* apRef);

    uint8_t unk000[0xf4];
    uint16_t usFlags;
};

// src: PC_PDB_2019 (class and field names)
class BGSStoryTeller {
public:
    class CompleteQuestSceneActionsforReferenceFunctor {
    public:
        BSContainer::ForEachResult operator()(TESQuest* apQuest)
        {
            ScopedMemoryContext context(114);
            if (apQuest && apQuest->IsRunning()) {
                apQuest->CompleteREFSceneAction(pRef);
            }
            return BSContainer::Continue;
        }

        TESObjectREFR* pRef;
    };
};

// src: PC_PDB_2019 0x1407fc350
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<TESQuest*, BSTArrayHeapAllocator>::ForEach(BGSStoryTeller::CompleteQuestSceneActionsforReferenceFunctor&);
}   // namespace ns_BSTArray_ForEach_BGSStoryTeller_CompleteQuestSceneActionsforReferenceFunctor

// @f4 0x1407fcdc0
namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_Add {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BGSStoryEvent {
public:
    // src: PC_PDB_2019
    BGSStoryEvent(const BGSStoryEvent& other);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

// src: PC_PDB_2019 0x1407fcdc0
template <>
uint32_t BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::Add(const BGSStoryEvent& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEvent));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BGSStoryEvent*>(data) + index) BGSStoryEvent(value);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_Add

// @f4 0x1407fd040
namespace ns_GetRunningQuestTopicInfoFunctor_PickRandomTopic {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
struct TESFileContainer {
    const class TESFileArray* pSourceFiles;
};
class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class TESTopic;
class TESGlobal;
class DialogueItem;
struct TESConditionItem;
class TESCondition { TESConditionItem* head; };

// Partial layout. Private member names describe their observed uses.
class TESTopicInfo : public TESForm {
public:
    bool IsInfoGroup() const { return (iFormFlags & (1 << 6)) != 0; }
    bool CanResetGroup() const { return (infoFlags & (1 << 11)) == 0; }
    void ClearChildInfoSaidData();

    TESTopic* parentTopic;
    TESGlobal* resetGlobal;
    TESTopicInfo* sharedInfo;
    TESCondition conditions;
    uint16_t infoIndex;
    uint8_t uiUnknown42;  // meaning unknown
    uint16_t infoFlags;
};

class TESTopic {
public:
    TESTopicInfo* GetMatchingInfo(bool&, TESObjectREFR*, TESObjectREFR*, bool, TESTopic*,
        BSSimpleList<DialogueItem*>*, TESTopicInfo*) const;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
    void Remove(unsigned int index, unsigned int count);
};

class TESQuest {
public:
    class GetAllMatchingInfosFunctor {
    public:
        BSTArray<TESTopicInfo*>* candidates;
        BSPointerHandle<TESObjectREFR> actor;
        BSPointerHandle<TESObjectREFR> target;
        bool checkSaid;
        TESTopic* topic;
        uint64_t uiUnknown20;  // meaning unknown
        bool matched;
    };
};

namespace BSRandom {
    unsigned int UnsignedInt(unsigned int minimum, unsigned int maximum);
}

namespace {
class GetRunningQuestTopicInfoFunctor {
public:
    void PickRandomTopic();
    BSTArray<TESTopicInfo*> candidates;
    TESTopicInfo* selectedInfo;
    TESQuest::GetAllMatchingInfosFunctor query;
};

// src: PC_PDB_2019 0x1407fd040
void GetRunningQuestTopicInfoFunctor::PickRandomTopic()
{
    if (!candidates.size)
        return;

    const unsigned int index = BSRandom::UnsignedInt(0, candidates.size);
    TESTopicInfo* group = candidates[index];
    selectedInfo = group;
    if (!group || !group->IsInfoGroup())
        return;

    TESTopic* topic = group->parentTopic;
    typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> HandleInterface;
    NiPointer<TESObjectREFR> spactor;
    HandleInterface::GetSmartPointer(query.actor, spactor);
    NiPointer<TESObjectREFR> sptarget;
    HandleInterface::GetSmartPointer(query.target, sptarget);
    selectedInfo = topic->GetMatchingInfo(query.matched, spactor, sptarget, query.checkSaid,
        0, 0, group);
    if (!selectedInfo) {
        if (group->CanResetGroup()) {
            group->ClearChildInfoSaidData();
            selectedInfo = topic->GetMatchingInfo(query.matched, spactor, sptarget, query.checkSaid,
                0, 0, group);
        }
        if (!selectedInfo) {
            candidates.Remove(index, 1);
            PickRandomTopic();
        }
    }
}
}
}   // namespace ns_GetRunningQuestTopicInfoFunctor_PickRandomTopic
