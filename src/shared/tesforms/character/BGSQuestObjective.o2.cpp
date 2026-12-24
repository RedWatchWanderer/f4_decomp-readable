// Functions of shared/tesforms/character/BGSQuestObjective in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x140577150
namespace ns_lambda_3917b636_operator_call_BGSQuestObjective {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_BGSQuestObjective(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSQuestObjective

// @f4 0x1405771a0
namespace ns_lambda_4b841932_operator_call_BGSQuestObjective {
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

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(DispatchSink* sink, Record* record);

bool lambda_4b841932_operator_call_BGSQuestObjective(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BGSQuestObjective

// @f4 0x140577210
namespace ns_lambda_b4f61d57_operator_call_BGSQuestObjective {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_operator_call_BGSQuestObjective(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_lambda_b4f61d57_operator_call_BGSQuestObjective

// @f4 0x140577270
namespace ns_lambda_8070c6ed_operator_call_BGSQuestObjective {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_operator_call_BGSQuestObjective(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace ns_lambda_8070c6ed_operator_call_BGSQuestObjective

// @f4 0x1405772b0
namespace ns_QuestTargetArray_ctor {
uint64_t BSTArray_TESQuestTarget_BSTArrayHeapAllocator_ctor();

extern uint32_t uQuestTargetRepathInterval_uValue_str;

uint64_t QuestTargetArray_ctor(uint64_t arg1)
{
    BSTArray_TESQuestTarget_BSTArrayHeapAllocator_ctor();
    const uint64_t callResult2 = GetTickCount64();
    const uint32_t value3 = uQuestTargetRepathInterval_uValue_str;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = (static_cast<uint64_t>((value3 * 0x3e8)) + callResult2);
    return arg1;
}
}   // namespace ns_QuestTargetArray_ctor

// @f4 0x1405772f0
namespace ns_QuestTargetArray_CheckRepath {
extern uint32_t uQuestTargetRepathInterval_uValue_str;

uint8_t QuestTargetArray_CheckRepath(uint64_t arg1)
{
    const uint64_t callResult1 = GetTickCount64();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(callResult1 < value2)) {
        const uint32_t value3 = uQuestTargetRepathInterval_uValue_str;
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = (static_cast<uint64_t>((value3 * 0x3e8)) + callResult1);
        return 1;
    }
    return 0;
}
}   // namespace ns_QuestTargetArray_CheckRepath

// @f4 0x140577330
namespace ns_BGSQuestObjective_ctor {
// Constructors/helpers called by this initializer.
extern "C" {
void BGSLocalizedString_ctor_void(void* p);
void BGSLocalizedString_SetString(void* p, const char* name);
extern const char string_2[];
}

// Stand-in layout for the object this initializer resets.
struct Obj {
    uint64_t unk00;   // 0x00
    uint64_t unk08;   // 0x08
    uint64_t unk10;   // 0x10
    uint32_t unk18;   // 0x18
    uint16_t unk1c;   // 0x1c
    uint16_t unk1e;   // 0x1e
    uint32_t unk20;   // 0x20
};

Obj* BGSQuestObjective_ctor(Obj* self) {
    BGSLocalizedString_ctor_void(self);
    self->unk1c = 0;
    BGSLocalizedString_SetString(self, string_2);
    self->unk1e = 0;
    self->unk08 = 0;
    self->unk20 = 0;
    self->unk18 = 0;
    self->unk10 = 0;
    return self;
}
}   // namespace ns_BGSQuestObjective_ctor

// @f4 0x140577380
namespace ns_BGSQuestObjective_dtor {
void BGSQuestObjective_ClearTargetList(void*);
void BSFixedStringCS_dtor(void*);

void BGSQuestObjective_dtor(void* apArg1)
{
    BGSQuestObjective_ClearTargetList(apArg1);
    BSFixedStringCS_dtor(apArg1);
}
}   // namespace ns_BGSQuestObjective_dtor

// @f4 0x1405773b0
namespace ns_BGSQuestObjective_InitializeData {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	unsigned short u1c;
	unsigned short u1e;
	unsigned int u20;
};

extern char string_2[];
unsigned __int64 BGSLocalizedString_SetString(Object*, void*);

void BGSQuestObjective_InitializeData(Object* apThis)
{
	apThis->u1c = 0;
	unsigned __int64 r0 = BGSLocalizedString_SetString(apThis, string_2);
	unsigned __int64 v0 = r0;
	apThis->u1e = 0;
	apThis->u8 = 0;
	apThis->u20 = 0;
	apThis->u18 = 0;
	apThis->u10 = 0;
}
}   // namespace ns_BGSQuestObjective_InitializeData

// @f4 0x140577410
namespace ns_BGSQuestObjective_InitItem {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void** items;
    uint32_t count;
    uint8_t unknown01c[0x2];
    uint8_t unknown01e;
};

void TESQuestTarget_InitItem(void* item, void* value);

void BGSQuestObjective_InitItem(Object* object, void* value)
{
    if (object->unknown01e == 0)
    {
        object->unknown008 = value;
        for (uint32_t i = 0; i < object->count; ++i)
            TESQuestTarget_InitItem(object->items[i], value);
        object->unknown01e = 1;
    }
}
}   // namespace ns_BGSQuestObjective_InitItem

// @f4 0x140577480
namespace ns_BGSQuestObjective_Load {
struct Reader {
    uint8_t unk00[0x2b8];
    uint32_t unk2b8;
};

struct Target {
    uint8_t unk00[0x1c];
    uint16_t unk1c;
    uint32_t unk20;
};

uint32_t TESFile_GetTESChunk(Reader* reader);
void TESFile_GetChunkData_void_u_int(Reader* reader, void* buffer, uint32_t size);
bool TESFile_NextChunk(Reader* reader);
void BGSLocalizedString_LoadChunk(Target* target, Reader* reader);

void BGSQuestObjective_Load(Target* target, Reader* reader)
{
    uint32_t tag = TESFile_GetTESChunk(reader);
    if (tag == 0)
        return;

    for (;;) {
        switch (tag) {
        case 0x4A424F51u:
            if (reader->unk2b8 == 4) {
                uint32_t buffer = 0;
                TESFile_GetChunkData_void_u_int(reader, &buffer, 4);
                target->unk1c = (uint16_t)buffer;
            } else {
                TESFile_GetChunkData_void_u_int(reader, &target->unk1c, 2);
            }
            break;
        case 0x4D414E46u:
            TESFile_GetChunkData_void_u_int(reader, &target->unk20, 4);
            break;
        case 0x4D414E4Eu:
            BGSLocalizedString_LoadChunk(target, reader);
            return;
        }
        if (!TESFile_NextChunk(reader))
            return;
        tag = TESFile_GetTESChunk(reader);
        if (tag == 0)
            return;
    }
}
}   // namespace ns_BGSQuestObjective_Load

// @f4 0x140577650
namespace ns_BGSQuestObjective_RemoveTarget {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

struct ListItem {
    void TESQuestTarget_dtor();
};

struct ItemList {
    void* unk00;
    void* unk08;
    ListItem** items;
    uint32_t count;

    void BGSQuestObjective_RemoveTarget(ListItem* item);
};

// Removes the item from the list, destroys it, and frees the list storage once it is empty.
void ItemList::BGSQuestObjective_RemoveTarget(ListItem* item)
{
    if (count == 0)
        return;
    bool notFound = true;
    uint32_t i = 0;
    for (i = 0; i < count && notFound; ++i)
        notFound = item != items[i];
    if (!notFound) {
        for (; i < count; ++i)
            items[i - 1] = items[i];
        if (item) {
            item->TESQuestTarget_dtor();
            FreeMemory(item);
        }
        if (--count == 0) {
            FreeMemory(items);
            items = 0;
        }
    }
}
}   // namespace ns_BGSQuestObjective_RemoveTarget

// @f4 0x140577760
namespace ns_BGSQuestObjective_ClearTargetList {
struct BGSQuestObjective
{
    uint8_t pad0[0x10];
    void* pTargetsA;
    unsigned int uiNumTargets;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void TESQuestTarget_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BGSQuestObjective_ClearTargetList(BGSQuestObjective* apThis)
{
    if (apThis->pTargetsA != 0)
    {
        unsigned int i = 0;
        if (i < apThis->uiNumTargets)
        {
            do
            {
                void* target = ((void**)apThis->pTargetsA)[i];
                if (target != 0)
                {
                    TESQuestTarget_dtor(target);
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, target, 0);
                }
                ++i;
            } while (i < apThis->uiNumTargets);
        }
        void* targets = apThis->pTargetsA;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, targets, 0);
        apThis->pTargetsA = 0;
        apThis->uiNumTargets = 0;
    }
}
}   // namespace ns_BGSQuestObjective_ClearTargetList

// @f4 0x140577840
namespace ns_BGSQuestObjective_SetState {
class StateTarget
{
public:
    virtual ~StateTarget();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13(uint32_t flags);

    uint32_t GetID() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x50); }
    uint16_t GetFlags() const { return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const uint8_t*>(this) + 0xF4); }
    uint8_t GetKind() const { return *(reinterpret_cast<const uint8_t*>(this) + 0xF7); }
    bool IsFlag0() const { return GetFlags() & 1; }
    bool IsFlag1() const { return (GetFlags() >> 1) & 1; }
    bool IsFlag7() const { return (GetFlags() >> 7) & 1; }
};

class StateOwner;

struct StateChangeEvent
{
    int32_t oldState;
    int32_t newState;
    StateOwner* owner;
};

class BSTEventSource_140577cd0;
BSTEventSource_140577cd0* GetEventSource();
void BSTEventSource_ObjectiveState_Event_Notify(BSTEventSource_140577cd0* source, const StateChangeEvent* event);
void TESQuest_OnObjectiveDisplayed(StateTarget* target);
void PlayerCharacter_UpdateInstancedQuestObjective(void* manager, StateOwner* owner, uint32_t id);
extern void* pPlayer_2;

class StateOwner
{
public:
    void* unk00;
    StateTarget* target;
    void* unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1A;
    uint8_t unk1B;
    uint8_t unk1C;
    uint8_t unk1D;
    uint8_t unk1E;
    int8_t state;

    void BGSQuestObjective_SetState(uint32_t newState);
    void BGSQuestObjective_SetORedObjectiveStates(uint32_t newState);
    void SendHUDMessage_DisplayObjectiveStarted();
    void SendHUDMessage_DisplayObjectiveComplete();
    void SendHUDMessage_DisplayObjectiveFailed();
};

// Switches the owner to a new state, runs the per-state hooks and sends the change event.
void StateOwner::BGSQuestObjective_SetState(uint32_t newState)
{
    StateTarget* current = target;
    if (current && (current->IsFlag0() || current->IsFlag7()))
    {
        current->V13(0x20000000);
        if (newState != 1)
        {
            if (newState - 2 <= 3)
                BGSQuestObjective_SetORedObjectiveStates(newState);
        }
        else
        {
            TESQuest_OnObjectiveDisplayed(current);
            SendHUDMessage_DisplayObjectiveStarted();
        }
        if (state == 1 && (!current->IsFlag1() || current->GetKind() == 6))
        {
            if (newState == 3)
                SendHUDMessage_DisplayObjectiveComplete();
            else if (newState == 5)
                SendHUDMessage_DisplayObjectiveFailed();
        }
        StateChangeEvent event = { state, static_cast<int32_t>(newState), this };
        BSTEventSource_ObjectiveState_Event_Notify(GetEventSource(), &event);
        state = static_cast<int8_t>(newState);
        PlayerCharacter_UpdateInstancedQuestObjective(pPlayer_2, this, current->GetID());
    }
}
}   // namespace ns_BGSQuestObjective_SetState

// @f4 0x140577940
namespace ns_BGSQuestObjective_UpdateCurrentTargetList_QuestTargetArray_bool {
struct Scratch_BGSQuestObjective_UpdateCurrentTargetList {
    void* field0;
    void* field8;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    uint32_t field60;
    uint32_t field64;
};

uint8_t* ConditionCheckParams_ctor_void(uint8_t* buf);
void ConditionCheckParams_InitFromForm(uint8_t* buf, void* arg);

struct Job_BGSQuestObjective_UpdateCurrentTargetList {
    void* source;
    void* target;
    uint8_t* buffer;
    uint8_t flag;
};

struct Holder_BGSQuestObjective_UpdateCurrentTargetList {
    void* field0;
    void* field8;
    void* field10;
    uint32_t field18;
    uint16_t field1c;
    uint8_t field1e;
    uint8_t mode;
    void BGSQuestObjective_UpdateCurrentTargetList(void* source, uint8_t flag);
};

void BGSQuestObjective_VisitTargets_TargetListUpdater_TESQuestTarget_BSTArrayHeapAllocator(Holder_BGSQuestObjective_UpdateCurrentTargetList* self, Job_BGSQuestObjective_UpdateCurrentTargetList* job);

void Holder_BGSQuestObjective_UpdateCurrentTargetList::BGSQuestObjective_UpdateCurrentTargetList(void* source, uint8_t flag)
{
    if (mode == 1) {
        Scratch_BGSQuestObjective_UpdateCurrentTargetList scratch;
        uint8_t* buf = (uint8_t*)&scratch;
        ConditionCheckParams_ctor_void(buf);
        ConditionCheckParams_InitFromForm(buf, field8);
        Job_BGSQuestObjective_UpdateCurrentTargetList job;
        job.source = source;
        job.target = field8;
        job.buffer = buf;
        job.flag = flag;
        BGSQuestObjective_VisitTargets_TargetListUpdater_TESQuestTarget_BSTArrayHeapAllocator(this, &job);
    }
}
}   // namespace ns_BGSQuestObjective_UpdateCurrentTargetList_QuestTargetArray_bool

// @f4 0x1405779c0
namespace ns_BGSQuestObjective_UpdateCurrentTargetList_BSScrapArray_TESQuestTarget_bool {
struct TESQuest {};
struct TESQuestTarget {};

template <class T>
struct BSScrapArray
{
    void* elems;
    unsigned int count;
    unsigned int capacity;
};

struct ConditionCheckParams
{
    unsigned char data[0x70];
};

struct TargetListUpdater
{
    BSScrapArray<TESQuestTarget*>* ArrayToFill; // 0x00
    TESQuest* pOwnerQuest;                     // 0x08
    ConditionCheckParams* ParamData;           // 0x10
    bool bPath;                                // 0x18
};

extern "C" void ConditionCheckParams_ctor_void(ConditionCheckParams* params);
extern "C" void ConditionCheckParams_InitFromForm(ConditionCheckParams* params, TESQuest* quest);
extern "C" void BGSQuestObjective_VisitTargets_TargetListUpdater_TESQuestTarget_BSScrapArrayAllocator(void* self, TargetListUpdater* updater);

struct BGSQuestObjective
{
    unsigned char strDisplayText[8]; // 0x00
    TESQuest* pOwnerQuest;           // 0x08
    TESQuestTarget** pTargetsA;      // 0x10
    unsigned int uiNumTargets;       // 0x18
    unsigned short usIndex;          // 0x1c
    bool bInitialized;               // 0x1e
    char cState;                     // 0x1f
    unsigned int uiFlags;            // 0x20

    void UpdateCurrentTargetList(BSScrapArray<TESQuestTarget*>& arTargetArray, bool abPath);
};

// src: PC_PDB_2019 0x1405779c0
void BGSQuestObjective::UpdateCurrentTargetList(BSScrapArray<TESQuestTarget*>& arTargetArray, bool abPath)
{
    if (cState == 1)
    {
        ConditionCheckParams paramdata;
        ConditionCheckParams_ctor_void(&paramdata);
        ConditionCheckParams_InitFromForm(&paramdata, pOwnerQuest);

        TargetListUpdater updater;
        updater.pOwnerQuest = pOwnerQuest;
        updater.ArrayToFill = &arTargetArray;
        updater.bPath = abPath;
        updater.ParamData = &paramdata;
        BGSQuestObjective_VisitTargets_TargetListUpdater_TESQuestTarget_BSScrapArrayAllocator(this, &updater);
    }
}
}   // namespace ns_BGSQuestObjective_UpdateCurrentTargetList_BSScrapArray_TESQuestTarget_bool

// @f4 0x140577a40
namespace ns_BGSQuestObjective_SetORedObjectiveStates {
class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : private Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  T *endPos;
  T *beginPos;
  unsigned size;
  BSTObjectArena()
      : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  ~BSTObjectArena() throw();
  struct Iterator {
    T *value;
    Page *page;
    Iterator(T *value, Page *page) : value(value), page(page) {}
    void advance() {
      ++value;
      if (value >= page->entries + N) {
        page = page->next;
        if (page)
          value = page->entries;
      }
    }
  };
  Iterator end() const {
    T *current = endPos;
    if (tail && current >= tail->entries + N && tail->next)
      current = tail->next->entries;
    return Iterator(current, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head);
  }
};

class BGSQuestObjective;
class TESQuest {
public:
  char pad0[0x50];
  unsigned int uiInstanceID;
  void GetObjectiveORBlock(
      BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32> &arArray,
      BGSQuestObjective *apObjective) throw();
};
class PlayerCharacter {
public:
  void UpdateInstancedQuestObjective(BGSQuestObjective *apObj,
                                     unsigned int auiInstanceID) throw();
};
extern PlayerCharacter *pPlayer_2;

enum QUEST_OBJECTIVE_STATE {
  QOS_DORMANT = 0,
  QOS_DISPLAYED = 1,
  QOS_COMPLETED = 2,
  QOS_COMPLETED_DISPLAYED = 3,
  QOS_FAILED = 4,
  QOS_FAILED_DISPLAYED = 5,
  QOS_DISPLAYED_ALL = 7
};

class BGSQuestObjective {
public:
  const char *strDisplayText;
  TESQuest *pOwnerQuest;
  void **pTargetsA;
  unsigned int uiNumTargets;
  unsigned short usIndex;
  bool bInitialized;
  char cState;
  unsigned int uiFlags;

  static bool IsDisplayed(QUEST_OBJECTIVE_STATE aeState) {
    return (aeState == QOS_DISPLAYED || aeState == QOS_COMPLETED_DISPLAYED ||
            aeState == QOS_FAILED_DISPLAYED);
  }
  bool IsStateDisplayed() const {
    return (cState == QOS_DISPLAYED || cState == QOS_COMPLETED_DISPLAYED ||
            cState == QOS_FAILED_DISPLAYED);
  }
  void SetORedObjectiveStates(QUEST_OBJECTIVE_STATE aeNewState);
};

// src: PC_PDB_2019 0x140577a40
void BGSQuestObjective::SetORedObjectiveStates(QUEST_OBJECTIVE_STATE aeNewState) {
  BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32> objectivesA;
  bool bDisplayed = IsDisplayed(aeNewState);
  pOwnerQuest->GetObjectiveORBlock(objectivesA, this);
  BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator it =
      objectivesA.begin();
  BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator end =
      objectivesA.end();
  for (; it.value != end.value; it.advance()) {
    BGSQuestObjective *pObjective = *it.value;
    if (pObjective && pObjective != this &&
        pObjective->IsStateDisplayed() == bDisplayed) {
      pObjective->cState = (char)aeNewState;
      pPlayer_2->UpdateInstancedQuestObjective(
          pObjective, pObjective->pOwnerQuest->uiInstanceID);
    }
  }
}
}   // namespace ns_BGSQuestObjective_SetORedObjectiveStates

// @f4 0x140577bd0
namespace ns_ObjectiveState_RegisterSink {
struct Object;
struct Owner;
Owner* ObjectiveState_QEventSource(Object* object);
void BSTEventSource_ObjectiveState_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ObjectiveState_RegisterSink(Object* object)
{
    BSTEventSource_ObjectiveState_Event_RegisterSink(ObjectiveState_QEventSource(object), object);
}
}   // namespace ns_ObjectiveState_RegisterSink

// @f4 0x140577c00
namespace ns_ObjectiveState_UnregisterSink {
struct Object;
struct Owner;
Owner* ObjectiveState_QEventSource(Object* object);
void BSTEventSource_ObjectiveState_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ObjectiveState_UnregisterSink(Object* object)
{
    BSTEventSource_ObjectiveState_Event_UnregisterSink(ObjectiveState_QEventSource(object), object);
}
}   // namespace ns_ObjectiveState_UnregisterSink

// @f4 0x140577c30
namespace ns_ObjectiveState_NotifyOfObjectiveState {
uint64_t ObjectiveState_QEventSource();
uint64_t BSTEventSource_ObjectiveState_Event_Notify(uint64_t, uint64_t);

void ObjectiveState_NotifyOfObjectiveState(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    if (arg1 == 0) {
        return;
    }
    localState1.value1 = static_cast<uint32_t>(arg2);
    localState1.value2 = static_cast<uint32_t>(arg3);
    localState1.value3 = arg1;
    const uint64_t callResult1 = ObjectiveState_QEventSource();
    BSTEventSource_ObjectiveState_Event_Notify(callResult1, reinterpret_cast<uintptr_t>(&localState1));
    return;
}
}   // namespace ns_ObjectiveState_NotifyOfObjectiveState

// @f4 0x140577c70
namespace ns_lambda_76a9ebff_operator_call {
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
int lambda_76a9ebff_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_lambda_76a9ebff_operator_call

// @f4 0x140577ca0
namespace ns_lambda_76a9ebff_helper_func_cdecl {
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
int lambda_76a9ebff_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_lambda_76a9ebff_helper_func_cdecl

// @f4 0x140577cd0
namespace ns_ObjectiveState_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140577cd0 {
public:
    BSTEventSource_140577cd0() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S2_BGSQuestObjective;
extern BSTEventSource_140577cd0 evtSource_BGSQuestObjective;
void atexit_ObjectiveState_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140577cd0* GetEventSource()
{
    if (!(S2_BGSQuestObjective & 1)) {
        S2_BGSQuestObjective |= 1;
        evtSource_BGSQuestObjective.BSTEventSource_140577cd0::BSTEventSource_140577cd0();
        atexit_atonexit(atexit_ObjectiveState_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_BGSQuestObjective;
}
}   // namespace ns_ObjectiveState_QEventSource

// @f4 0x140577d80
namespace ns_lambda_d30750f9_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_d30750f9_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_d30750f9_operator_call

// @f4 0x140577e00
namespace ns_lambda_b6841fac_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b6841fac_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_b6841fac_operator_call

// @f4 0x140577e90
namespace ns_lambda_ef926fef_operator_call {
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

extern Dispatcher* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(DispatchSink* sink, Record* record);

bool lambda_ef926fef_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_ef926fef_operator_call

// @f4 0x140577ee0
namespace ns_lambda_ef926fef_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ef926fef_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_ef926fef_helper_func_cdecl

// @f4 0x140577f60
namespace ns_lambda_1415c2d6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_1415c2d6_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_1415c2d6_operator_call

// @f4 0x140577f80
namespace ns_lambda_1415c2d6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_1415c2d6_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_1415c2d6_helper_func_cdecl

// @f4 0x140577fb0
namespace ns_BSTArray_TESQuestTarget_BSTArrayHeapAllocator_ctor {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;
class TESQuestTarget;

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray<TESQuestTarget*, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x140577fb0
class Unknown_Source {
public:
    TESQuestTarget* const* begin() const
    {
        TESQuestTarget* const* first = nullptr;
        if (base.size) {
            first = static_cast<TESQuestTarget* const*>(allocator.data);
        }
        return first;
    }
    TESQuestTarget* const* end() const
    {
        TESQuestTarget* const* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESQuestTarget* const*>(allocator.data) + base.size;
        }
        return last;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray<TESQuestTarget*> on the heap allocator.  src: PC_PDB_2019 0x140577fb0
class Unknown {
public:
    // The copy constructor from a scrap array.  src: PC_PDB_2019 0x140577fb0
    Unknown* BSTArray_TESQuestTarget_BSTArrayHeapAllocator_ctor(const Unknown_Source& aCopy);

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(TESQuestTarget*));
    }

    void Add(TESQuestTarget* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(TESQuestTarget*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<TESQuestTarget**>(allocator.data) + index) TESQuestTarget*(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown* Unknown::BSTArray_TESQuestTarget_BSTArrayHeapAllocator_ctor(const Unknown_Source& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    TESQuestTarget* const* item = aCopy.begin();
    TESQuestTarget* const* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace ns_BSTArray_TESQuestTarget_BSTArrayHeapAllocator_ctor
