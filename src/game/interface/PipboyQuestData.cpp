// Functions of game/interface/PipboyQuestData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <string.h>
#include <stddef.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include <type_traits>
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x140c35000
namespace ns_PipboyQuestData_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyQuestData_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PipboyQuestData_lambda_3917b636_operator_call

// @f4 0x140c35050
namespace ns_PipboyQuestData_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyQuestData_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PipboyQuestData_lambda_4b841932_operator_call

// @f4 0x140c350a0
namespace ns_PipboyQuestData_ctor {
// addr: 0x140c350a0
// src: reasoned constructor of the pipboy quest data group (class layout and vtables from the symbol map)

extern void PipboyDataGroup_ctor(void* self, void* arThrottleManager, void* arValue);
extern void* PipboyQuestData_vftable_PipboyDataGroup[];
extern void* PipboyQuestData_vftable_PlayerCharacterQuestEvent[];
extern void* PipboyQuestData_vftable_TESQuestEvent[];
extern char BSTScatterTableKernel_deadbeef_BGSInstancedQuestObjective[];

struct PipboyDataGroup
{
    PipboyDataGroup(void* arThrottleManager, void* arValue, void** apVtable)
    {
        PipboyDataGroup_ctor(this, arThrottleManager, arValue);
        vftable = apVtable;
    }
    void* vftable;
    uint8_t pad08[0x90];
};

struct ObjectiveMap
{
    ObjectiveMap() : uiSize(0), uiFree(0), uiAvail(0), pSentinel(BSTScatterTableKernel_deadbeef_BGSInstancedQuestObjective), pEntries(0) {}

    uint8_t pad00[0xc];
    uint32_t uiSize;     // 0C
    uint32_t uiFree;     // 10
    uint32_t uiAvail;    // 14
    void* pSentinel;     // 18
    uint8_t pad20[0x8];
    void* pEntries;      // 28
};

struct PipboyQuestData : public PipboyDataGroup
{
    PipboyQuestData(void* arThrottleManager, void* arQuestArray);

    void* vftablePlayerQuestEventSink;        // 98
    void* vftableQuestEventSink;              // A0
    unsigned int uiSortIndex;                 // A8
    void* pQuestArray;                        // B0
    ObjectiveMap ObjectivesByQuest; // B8
};

PipboyQuestData::PipboyQuestData(void* arThrottleManager, void* arQuestArray)
    : PipboyDataGroup(arThrottleManager, arQuestArray, PipboyQuestData_vftable_PipboyDataGroup), vftablePlayerQuestEventSink(PipboyQuestData_vftable_PlayerCharacterQuestEvent), vftableQuestEventSink(PipboyQuestData_vftable_TESQuestEvent), uiSortIndex(0), pQuestArray(arQuestArray)
{
}
}   // namespace ns_PipboyQuestData_ctor

// @f4 0x140c35300
namespace ns_PipboyQuestData_DoClearData {
extern "C" void PipboyArray_Clear(void* self);
extern "C" void BSTScatterTableBase_ForEachImpl_BGSInstancedQuestObjective(void* self, void* out);
extern "C" void BSTScatterTableKernel_NoOpFunctor_BGSInstancedQuestObjective(void* self, void* out);

struct Cls {
    uint8_t unk00[0xa8];
    uint32_t unk_a8;
    uint8_t unk_ac[4];
    void* unk_b0;
    uint8_t unk_b8[8];
    uint8_t unk_c0[0x20];
    void* unk_e0;
};

struct Sub {
    uint8_t unk00[4];
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Node {
    uint8_t unk00[0x10];
    uint8_t unk10[8];
    void* unk18;
};

extern "C" void PipboyQuestData_DoClearData(Cls* self)
{
    PipboyArray_Clear(self->unk_b0);
    Sub* sub = reinterpret_cast<Sub*>(reinterpret_cast<uint8_t*>(self) + 0xc0);
    self->unk_a8 = 0xfffffffeU;
    uint8_t out[8];
    BSTScatterTableBase_ForEachImpl_BGSInstancedQuestObjective(sub, out);
    Node* node = static_cast<Node*>(sub->unk20);
    if (node != nullptr) {
        uint32_t count = sub->unk04;
        if (count != 0) {
            void* zero = nullptr;
            do {
                --count;
                if (node->unk18 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_BGSInstancedQuestObjective(node, &node->unk10);
                    node->unk18 = zero;
                }
                node = reinterpret_cast<Node*>(reinterpret_cast<uint8_t*>(node) + 0x20);
            } while (count != 0);
        }
    } else {
        sub->unk04 = 0;
    }
    uint32_t n = sub->unk04;
    sub->unk08 = n;
    sub->unk0c = n;
}
}   // namespace ns_PipboyQuestData_DoClearData

// @f4 0x140c353a0
namespace ns_PipboyQuestData_DoClearSink {
extern "C" void PlayerCharacterQuestEvent_UnregisterSink(void* self);
extern "C" void TESQuestEvent_UnregisterSink(void* self);

extern "C" void PipboyQuestData_DoClearSink(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* first = (p != nullptr) ? p + 0x98 : (uint8_t*)nullptr;
    PlayerCharacterQuestEvent_UnregisterSink(first);
    void* second = (p != nullptr) ? p + 0xA0 : (uint8_t*)nullptr;
    TESQuestEvent_UnregisterSink(second);
}
}   // namespace ns_PipboyQuestData_DoClearSink

// @f4 0x140c353f0
namespace ns_PipboyQuestData_GetQuestFromInfo {
struct PipboyQuestData_GetQuestFromInfo_Form
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

PipboyQuestData_GetQuestFromInfo_Form* TESForm_GetFormByNumericID(uint32_t id); // looks a form up by id

// Reasoned: the form with the id when it is of type 0x50, else NULL.
PipboyQuestData_GetQuestFromInfo_Form* PipboyQuestData_GetQuestFromInfo(uint32_t id)
{
    PipboyQuestData_GetQuestFromInfo_Form* form = TESForm_GetFormByNumericID(id);
    if (form && form->formType == 0x50)
        return form;
    return NULL;
}
}   // namespace ns_PipboyQuestData_GetQuestFromInfo

// @f4 0x140c35420
namespace ns_PipboyQuestData_ProcessEvent_PlayerCharacterQuestEvent {
class TESQuest : public TESForm {
public:
  unsigned char questState[0xd7];
  unsigned char ucQuestType;
};
class BGSQuestObjective {
public:
  BSFixedString displayText;
  TESQuest *pOwningQuest;
};
class BGSInstancedQuestObjective {
public:
  BGSQuestObjective *pObjective;
  unsigned uiInstanceID;
  bool IsMisc() const {
    TESQuest *quest = pObjective->pOwningQuest;
    return quest && quest->ucQuestType == 6;
  }
};
namespace PlayerCharacterQuestEvent {
struct Event {
  enum Type { Added, Updated, Removed, TargetAdded, TargetRemoved } ChangeType;
  BGSInstancedQuestObjective *pQuestObjective;
};
} // namespace PlayerCharacterQuestEvent
namespace TESQuestEvent {
struct Event;
}
enum BSEventNotifyControl { Continue };
template <class T> class BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class PipboyDataGroup {
public:
  virtual ~PipboyDataGroup();
  unsigned char groupData[0x90];
};
class PipboyObject;
class PipboyArray;
template <class T, class U> struct BSTTuple {
  T first;
  U second;
  BSTTuple(T a, U b) : first(a), second(b) {}
  BSTTuple(const BSTTuple &rhs) : first(rhs.first), second(rhs.second) {}
};
typedef BSTTuple<TESQuest *, uint64_t> QuestKey;
extern QuestKey PipboyQuestData_MiscQuestKeySC;
extern BSFixedString PipboyQuestData_ObjectiveArrayKeySC;
extern void PipboyDataGroup_LockDataGroup(PipboyDataGroup *);
extern void PipboyDataGroup_UnlockDataGroup(PipboyDataGroup *);
extern PipboyArray *PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(PipboyObject *, const BSFixedString &);
class QuestMenuUtils {
public:
  static bool IsValidForJournal(const BGSInstancedQuestObjective &);
};
class PipboyQuestData : public PipboyDataGroup,
                        public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                        public BSTEventSink<TESQuestEvent::Event> {
  PipboyObject *GetQuest(const QuestKey &);
  PipboyObject *GetObjective(const BGSInstancedQuestObjective *,
                             PipboyObject *);
  void UpdateObjective(const BGSInstancedQuestObjective &, PipboyObject &);
  void RemoveQuestObjective(const BGSInstancedQuestObjective *, PipboyObject *);
  void AddObjectiveToQuest(const BGSInstancedQuestObjective &, PipboyArray *);
  PipboyObject *GenerateMiscQuest();
  PipboyObject *GenerateStandardQuest(const BGSInstancedQuestObjective *);
  void RemoveQuest(const BGSInstancedQuestObjective *);
  void UpdateQuestTarget(const BGSInstancedQuestObjective *);
  QuestKey GetKey(const BGSInstancedQuestObjective *obj) {
    return obj && obj->IsMisc()
               ? PipboyQuestData_MiscQuestKeySC
               : QuestKey(obj->pObjective->pOwningQuest, obj->uiInstanceID);
  }

protected:
  virtual BSEventNotifyControl
  ProcessEvent(const PlayerCharacterQuestEvent::Event &,
               BSTEventSource<PlayerCharacterQuestEvent::Event> *);
};

// src: PC_PDB_2019 0x140c35420
BSEventNotifyControl PipboyQuestData::ProcessEvent(
    const PlayerCharacterQuestEvent::Event &arEvent,
    BSTEventSource<PlayerCharacterQuestEvent::Event> *) {
  typedef PlayerCharacterQuestEvent::Event Event;
  PipboyDataGroup_LockDataGroup(this);
  switch (arEvent.ChangeType) {
  case Event::Added:
    if (QuestMenuUtils::IsValidForJournal(*arEvent.pQuestObjective)) {
      QuestKey key = GetKey(arEvent.pQuestObjective);
      PipboyObject *quest = GetQuest(key);
      if (!quest) {
        if (arEvent.pQuestObjective->IsMisc())
          GenerateMiscQuest();
        else
          GenerateStandardQuest(arEvent.pQuestObjective);
      } else
        AddObjectiveToQuest(*arEvent.pQuestObjective,
                            PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(quest, PipboyQuestData_ObjectiveArrayKeySC));
    }
    break;
  case Event::Updated: {
    QuestKey key = GetKey(arEvent.pQuestObjective);
    PipboyObject *quest = GetQuest(key);
    if (QuestMenuUtils::IsValidForJournal(*arEvent.pQuestObjective)) {
      if (quest) {
        PipboyObject *obj = GetObjective(arEvent.pQuestObjective, quest);
        if (!obj)
          AddObjectiveToQuest(*arEvent.pQuestObjective,
                              PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(quest, PipboyQuestData_ObjectiveArrayKeySC));
        else
          UpdateObjective(*arEvent.pQuestObjective, *obj);
      } else if (arEvent.pQuestObjective->IsMisc())
        GenerateMiscQuest();
      else
        GenerateStandardQuest(arEvent.pQuestObjective);
    } else if (quest)
      RemoveQuestObjective(arEvent.pQuestObjective, quest);
    break;
  }
  case Event::Removed:
    RemoveQuest(arEvent.pQuestObjective);
    break;
  case Event::TargetAdded:
  case Event::TargetRemoved:
    UpdateQuestTarget(arEvent.pQuestObjective);
    break;
  }
  PipboyDataGroup_UnlockDataGroup(this);
  return Continue;
}
}   // namespace ns_PipboyQuestData_ProcessEvent_PlayerCharacterQuestEvent

// @f4 0x140c36480
namespace ns_PipboyQuestData_PopulateObjectivesData {
extern uint64_t pPlayer_2;
extern uint64_t TESForm_GetFormByNumericID(uint32_t);
extern void PipboyQuestData_AddObjectiveToQuest(uint64_t, uint64_t, uint64_t);
extern uint64_t QuestMenuUtils_IsValidForJournal(uint64_t);

void PipboyQuestData_PopulateObjectivesData(uint64_t argument1,int argument2,int argument3,uint64_t argument4)
{
  bool value1;
  char value2;
  int64_t value3;
  int64_t *value4;
  int64_t *value5;
  int64_t frame28[2];

  value3 = 0;
  if ((argument2 == 0) && (argument3 == 0)) {
    value1 = true;
  }
  else {
    value1 = false;
    value3 = TESForm_GetFormByNumericID((uint32_t)(argument2));
    if (value3 == 0) {
      return;
    }
    if (*(char *)(value3 + 0x1a) != 'P') {
      return;
    }
  }
  if (*(int *)(pPlayer_2 + 0x7e8) == 0) {
    value5 = (int64_t *)0x0;
  }
  else {
    value5 = *(int64_t **)(pPlayer_2 + 0x7d8);
  }
  while( true ) {
    if (*(uint32_t *)(pPlayer_2 + 0x7e8) == 0) {
      value4 = (int64_t *)0x0;
    }
    else {
      value4 = (int64_t *)
               ((uint64_t)*(uint32_t *)(pPlayer_2 + 0x7e8) * 0x10 +
               *(int64_t *)(pPlayer_2 + 0x7d8));
    }
    if (value5 == value4) break;
    frame28[0] = *value5;
    frame28[1] = value5[1];
    value2 = (char)QuestMenuUtils_IsValidForJournal((uint64_t)(frame28));
    if ((value2 != '\0') &&
       (((*(int64_t *)(frame28[0] + 8) == value3 && ((int)frame28[1] == argument3)) ||
        ((value1 && (*(char *)(*(int64_t *)(frame28[0] + 8) + 0xf7) == '\x06')))))) {
      PipboyQuestData_AddObjectiveToQuest((uint64_t)(argument1), (uint64_t)(frame28), (uint64_t)(argument4));
    }
    value5 = value5 + 2;
  }
  return;
}
}   // namespace ns_PipboyQuestData_PopulateObjectivesData

// @f4 0x140c36590
namespace ns_PipboyQuestData_GetQuest {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

class TESQuest {
public:
    unsigned int GetFormID() const { return formID; }

private:
    char formState[0x14];
    unsigned int formID;
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;

    bool operator==(const BSTTuple& other) const {
        return first == other.first && second == other.second;
    }
};

class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    unsigned int uiId;
    bool dirtyToGame;
    bool dirtyToCompanion;
    PipboyValue* parent;
};

class PipboyMemberMap {
    struct MemberEntry {
        BSFixedString name;
        PipboyValue* value;
        MemberEntry* next;
    };

    MemberEntry* FindMember(const BSFixedString& name) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uintptr_t>(name.pData), 0);
        MemberEntry* match = nullptr;
        if (entries) {
            MemberEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->name.pData == name.pData) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return match;
    }

public:
    template <class T>
    bool GetAt(const BSFixedString& name, T*& value) const {
        if (MemberEntry* entry = FindMember(name)) {
            value = static_cast<T*>(entry->value);
            return true;
        }
        return false;
    }

private:
    unsigned int tableState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    MemberEntry* endOfChain;
    uint64_t allocatorState;
    MemberEntry* entries;
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    T* GetMember(const BSFixedString& name) const {
        T* value = nullptr;
        members.GetAt(name, value);
        return value;
    }

private:
    uint64_t objectState;
    PipboyMemberMap members;
};

class PipboyUInt : public PipboyValue {
public:
    unsigned int GetValue() const { return value; }

private:
    unsigned int value;
};

class PipboyArray : public PipboyValue {
public:
    unsigned int GetSize() const;
    PipboyValue* operator[](unsigned int index) const { return values[index]; }

private:
    PipboyValue** values;
    unsigned int capacity;
    unsigned int size;
};

typedef BSTTuple<TESQuest*, uint64_t> QuestKey;
extern const QuestKey PipboyQuestData_MiscQuestKeySC;
extern const BSFixedString PipboyQuestData_FormIDKeySC;
extern const BSFixedString PipboyQuestData_InstanceKeySC;

class PipboyQuestData {
    PipboyObject* GetQuest(const QuestKey& quest);

    char dataGroup[0xb0];
    PipboyArray* quests;
};

// src: PC_PDB_2019 0x140c36590
PipboyObject* PipboyQuestData::GetQuest(const QuestKey& quest) {
    const unsigned int formID = quest == PipboyQuestData_MiscQuestKeySC ? 0 : quest.first->GetFormID();
    for (unsigned int index = 0; index < quests->GetSize(); ++index) {
        const PipboyObject* entry = static_cast<PipboyObject*>((*quests)[index]);
        const unsigned int entryFormID = entry->GetMember<PipboyUInt>(PipboyQuestData_FormIDKeySC)->GetValue();
        const PipboyUInt* entryInstance = entry->GetMember<PipboyUInt>(PipboyQuestData_InstanceKeySC);
        if (formID == entryFormID && quest.second == entryInstance->GetValue())
            return static_cast<PipboyObject*>((*quests)[index]);
    }
    return nullptr;
}
}   // namespace ns_PipboyQuestData_GetQuest

// @f4 0x140c36730
namespace ns_PipboyQuestData_GetObjective {
class TESQuest {
public:
    unsigned char unknown[0xf7];
    unsigned char questType;
};

class BGSQuestObjective {
public:
    void* unknown;
    TESQuest* quest;
};

class BGSInstancedQuestObjective {
public:
    bool operator==(const BGSInstancedQuestObjective& other) const;

    BGSQuestObjective* objective;
    uint32_t instanceID;
    uint32_t state;
};

class BGSInstancedQuestObjectiveArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const BGSInstancedQuestObjective& operator[](uint32_t index) const {
        return static_cast<const BGSInstancedQuestObjective*>(data)[index];
    }
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& crc, const void* __restrict bytes, uint32_t count, uint32_t seed);
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

struct QuestInstanceKey {
    QuestInstanceKey(TESQuest* quest, uint64_t instanceID) : quest(quest), instanceID(instanceID) {}
    QuestInstanceKey(const QuestInstanceKey& other) : quest(other.quest), instanceID(other.instanceID) {}

    bool operator==(const QuestInstanceKey& other) const {
        return quest == other.quest && instanceID == other.instanceID;
    }

    TESQuest* quest;
    uint64_t instanceID;
};

extern const QuestInstanceKey PipboyQuestData_MiscQuestKeySC;
extern uint64_t PipboyQuestData_ObjectiveArrayKeySC;

inline QuestInstanceKey GetQuestInstanceKey(const BGSInstancedQuestObjective* objective) {
    return objective && objective->objective->quest && objective->objective->quest->questType == 6
        ? PipboyQuestData_MiscQuestKeySC
        : QuestInstanceKey(objective->objective->quest, objective->instanceID);
}

inline void HashKey(uint32_t& crc, const QuestInstanceKey& key) {
    BSCRC32::GenerateCRC(crc, &key, sizeof(key), 0);
}

inline void HashKey(uint32_t& crc, uint64_t key) {
    BSCRC32::GenerateCRC(crc, key, 0);
}

template <class Key, class Value>
class QuestScatterTable {
public:
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

    const Entry* Find(const Key& key) const {
        uint32_t hash;
        HashKey(hash, key);
        const Entry* entry = entries ? entries + ((capacity - 1) & hash) : nullptr;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    break;
                }
                entry = entry->next;
                if (entry && entry == sentinel) {
                    return nullptr;
                }
            } while (entry);
            return entry;
        }
        return nullptr;
    }

    bool GetAt(const Key& key, Value& value) const {
        const Entry* entry = Find(key);
        if (!entry) {
            return false;
        }
        value = entry->value;
        return true;
    }

    char unknown00[0xc];
    uint32_t capacity;
    char unknown10[8];
    const Entry* sentinel;
    char unknown20[8];
    Entry* entries;
};

class PipboyObject {
public:
    char unknown00[0x18];
    QuestScatterTable<uint64_t, class PipboyArray*> members;
};

class PipboyArray {
public:
    char unknown00[0x18];
    PipboyObject** values;
};

class PipboyQuestData {
    PipboyObject* GetObjective(const BGSInstancedQuestObjective* objective, PipboyObject* quest);

    char unknown00[0xb8];
    QuestScatterTable<QuestInstanceKey, BGSInstancedQuestObjectiveArray*> objectives;
};

// src: PC_PDB_2019 0x140c36730
PipboyObject* PipboyQuestData::GetObjective(const BGSInstancedQuestObjective* objective, PipboyObject* quest) {
    const QuestInstanceKey key = GetQuestInstanceKey(objective);
    BGSInstancedQuestObjectiveArray* instances = nullptr;
    objectives.GetAt(key, instances);
    if (instances) {
        for (uint32_t index = 0; index < instances->size; ++index) {
            if (*objective == (*instances)[index]) {
                PipboyArray* children = nullptr;
                quest->members.GetAt(PipboyQuestData_ObjectiveArrayKeySC, children);
                return children->values[index];
            }
        }
    }
    return nullptr;
}
}   // namespace ns_PipboyQuestData_GetObjective

// @f4 0x140c368f0
namespace ns_PipboyQuestData_GetQuestTargetInfo {
// The lookup table the object is resolved in.  src: reasoned name
extern "C" void* pPlayer_2;

// Resolves the looked-up object.  src: traced callee
extern "C" void PlayerCharacter_GetQuestTargetArray(void* table, void* key, void** out);

// Reads the query result for the object.  src: traced callee
extern "C" void BGSQuestObjective_VisitTargets_nsQuestMenuUtils(void* object, void* result);

// The lookup key resolved for the object.  src: reasoned name
struct LookupKey {
    void* value;  // 0x00
};

// The query result: the object and the reported value.  src: reasoned name
struct QueryResult {
    void* object;    // 0x00
    uint8_t found;   // 0x08
    uint8_t pad09[0x03];
    uint32_t value;  // 0x0c
};

// The owner holding a state word at 0x0c.  src: reasoned name
struct QueryOwner {
    void* object;       // 0x00
    uint8_t pad08[0x04];
    int32_t state;      // 0x0c
};

// Queries the object's value when it is in a queryable state.
// src: reasoned name
bool QueryOwner_GetValue(QueryOwner* self, uint32_t* out)
{
    bool result = false;

    if ((uint32_t)(self->state - 2) > 3) {
        void* target = NULL;
        LookupKey key;
        key.value = *(void**)((char*)self->object + 8);

        PlayerCharacter_GetQuestTargetArray(pPlayer_2, &key, &target);
        if (target != NULL) {
            QueryResult query;
            query.object = target;
            query.found = 0;
            query.value = 0;
            BGSQuestObjective_VisitTargets_nsQuestMenuUtils(self->object, &query);

            if (query.found != 0) {
                *out = query.value;
                result = true;
            }
        }
    }

    return result;
}
}   // namespace ns_PipboyQuestData_GetQuestTargetInfo

// @f4 0x140c36990
namespace ns_PipboyQuestData_UpdateQuestTarget {
// PipboyQuestData_UpdateQuestTarget: finds the Pipboy entry for a reference, then for every child value either
// stores a new integer value (when the reference's count is known) or clears it.

struct PipboyKey
{
    PipboyKey() {}
    PipboyKey(void* o, uint64_t i) : object(o), index(i) {}
    PipboyKey(const PipboyKey& other) : object(other.object), index(other.index) {}
    void* object;                // 00
    uint64_t index;              // 08
};

struct RefForm
{
    uint8_t pad00[0xf7];
    uint8_t formType;            // F7
};

struct RefHolder
{
    uint8_t pad00[0x08];
    RefForm* form;               // 08
};

struct RefEntry
{
    RefHolder* holder;           // 00
    uint32_t index;              // 08
    uint32_t kind;               // 0C
};

struct CountQuery
{
    void* item;                  // 00
    bool found;                  // 08
    int32_t count;               // 0C
};

struct PipboyChildList
{
    uint8_t pad00[0x18];
    void** children;             // 18
};

struct PipboyIntValue
{
    void* vtable;                // 00
    uint8_t pad08[0x10];
    int32_t value;               // 18
};

extern PipboyKey PipboyQuestData_MiscQuestKeySC;
extern uint8_t PipboyQuestData_ObjectiveArrayKeySC;
extern uint8_t PipboyQuestData_TargetIDKeySC;
extern void* pPlayer_2;
extern void* PipboyPrimitiveValue_int_vftable;
extern void* MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void* PipboyQuestData_GetQuest(void* self, PipboyKey key);
PipboyChildList* PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(void* entry, void* name);
void PlayerCharacter_GetQuestTargetArray(void* map, RefForm** key, void** item);
void BGSQuestObjective_VisitTargets_nsQuestMenuUtils(RefHolder* holder, CountQuery* query);
uint32_t PipboyArray_GetSize(PipboyChildList* list);
void PipboyValue_ctor(PipboyIntValue* value, void* parent);
void PipboyObject_AddMember(void* child, void* name, PipboyIntValue* value);
void PipboyObject_RemoveMember(void* child, void* name);

inline void* Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

inline bool GetCount(RefEntry* entry, int32_t& value)
{
    if (entry->kind - 2 > 3)
    {
        void* item = 0;
        RefForm* form = entry->holder->form;
        PlayerCharacter_GetQuestTargetArray(pPlayer_2, &form, &item);
        if (item)
        {
            CountQuery query;
            query.item = item;
            query.found = false;
            query.count = 0;
            BGSQuestObjective_VisitTargets_nsQuestMenuUtils(entry->holder, &query);
            if (query.found)
            {
                value = query.count;
                return true;
            }
        }
    }
    return false;
}

void PipboyQuestData_UpdateQuestTarget(void* self, RefEntry* entry)
{
    void* found = PipboyQuestData_GetQuest(self, entry && entry->holder->form && entry->holder->form->formType == 6 ? PipboyQuestData_MiscQuestKeySC : PipboyKey(entry->holder->form, entry->index));
    if (!found)
        return;
    PipboyChildList* list = PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(found, &PipboyQuestData_ObjectiveArrayKeySC);
    int32_t count;
    bool hasCount = GetCount(entry, count);
    for (uint32_t i = 0; i < PipboyArray_GetSize(list); ++i)
    {
        void* child = list->children[i];
        if (hasCount)
        {
            PipboyIntValue* value = (PipboyIntValue*)Allocate(0x20);
            if (value)
            {
                PipboyValue_ctor(value, child);
                value->vtable = &PipboyPrimitiveValue_int_vftable;
                value->value = count;
            }
            else
            {
                value = 0;
            }
            PipboyObject_AddMember(child, &PipboyQuestData_TargetIDKeySC, value);
        }
        else
        {
            PipboyObject_RemoveMember(child, &PipboyQuestData_TargetIDKeySC);
        }
    }
}
}   // namespace ns_PipboyQuestData_UpdateQuestTarget

// @f4 0x140c36ba0
namespace ns_PipboyQuestData_RemoveQuestObjective {
class TESQuest {
public:
  char questState[0xf7];
  unsigned char type;
};
class BGSQuestObjective {
public:
  void *displayText;
  TESQuest *pOwningQuest;
};
class BGSInstancedQuestObjective {
public:
  BGSQuestObjective *pObjective;
  unsigned uiInstanceID;
  unsigned state;
};
extern bool BGSInstancedQuestObjective_operator_eq(const BGSInstancedQuestObjective *,
                          const BGSInstancedQuestObjective &);
struct QuestKey {
  TESQuest *quest;
  unsigned __int64 instance;
  QuestKey(TESQuest *q, unsigned i) : quest(q), instance(i) {}
  QuestKey(const QuestKey &k) : quest(k.quest), instance(k.instance) {}
  bool operator==(const QuestKey &k) const {
    return quest == k.quest && instance == k.instance;
  }
};
extern const QuestKey PipboyQuestData_MiscQuestKeySC;
extern const unsigned __int64 PipboyQuestData_ObjectiveArrayKeySC;
extern void BSCRC32_GenerateCRC(unsigned &, const void *, unsigned, unsigned);
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
static inline void Hash(unsigned &h, const QuestKey &k) {
  BSCRC32_GenerateCRC(h, &k, sizeof(k), 0);
}
static inline void Hash(unsigned &h, const unsigned __int64 &k) {
  BSCRC32_GenerateCRC_uint64(h, k, 0);
}
template <class K, class V> class ScatterMap {
public:
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  void *allocatorPolicy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool Get(const K &key, V &out) const {
    Entry *found = 0;
    unsigned hash;
    Hash(hash, key);
    if (entries) {
      Entry *entry = entries + (size_t(capacity - 1) & hash);
      if (entry && entry->next) {
        while (entry && !(entry->key == key)) {
          entry = entry->next;
          if (!entry)
            break;
          if (entry == sentinel) {
            entry = 0;
            break;
          }
        }
        found = entry;
      }
    }
    if (found) {
      out = found->value;
      return true;
    }
    return false;
  }
};
class ObjectiveArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  const BGSInstancedQuestObjective &operator[](unsigned i) const {
    return static_cast<BGSInstancedQuestObjective *>(data)[i];
  }
  void Erase(unsigned i) {
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, i, i + 1, size - i - 1,
                sizeof(BGSInstancedQuestObjective));
      --size;
    }
  }
};
class PipboyArray;
extern void PipboyArray_RemoveElement(PipboyArray *, unsigned);
class PipboyObject {
public:
  char valueState[0x18];
  ScatterMap<unsigned __int64, PipboyArray *> members;
};
class PipboyQuestData {
  char dataGroup[0xb8];
  ScatterMap<QuestKey, ObjectiveArray *> ObjectivesByQuest;
  void RemoveQuest(const BGSInstancedQuestObjective *);
  void RemoveQuestObjective(const BGSInstancedQuestObjective *, PipboyObject *);
  static QuestKey Key(const BGSInstancedQuestObjective *objective) {
    return objective && objective->pObjective->pOwningQuest &&
                   objective->pObjective->pOwningQuest->type == 6
               ? PipboyQuestData_MiscQuestKeySC
               : QuestKey(objective->pObjective->pOwningQuest,
                          objective->uiInstanceID);
  }
};
// src: PC_PDB_2019 0x140c36ba0
void PipboyQuestData::RemoveQuestObjective(
    const BGSInstancedQuestObjective *apQuestObjective,
    PipboyObject *apQuestData) {
  QuestKey key(Key(apQuestObjective));
  ObjectiveArray *objectives = 0;
  if (!ObjectivesByQuest.Get(key, objectives) || !objectives)
    return;
  if (objectives->size == 1) {
    if (BGSInstancedQuestObjective_operator_eq(apQuestObjective, (*objectives)[0]))
      RemoveQuest(apQuestObjective);
  } else {
    for (unsigned i = 0; i < objectives->size; ++i) {
      if (BGSInstancedQuestObjective_operator_eq(apQuestObjective, (*objectives)[i])) {
        PipboyArray *array = 0;
        apQuestData->members.Get(PipboyQuestData_ObjectiveArrayKeySC, array);
        PipboyArray_RemoveElement(array, i);
        objectives->Erase(i);
        break;
      }
    }
  }
}
}   // namespace ns_PipboyQuestData_RemoveQuestObjective

// @f4 0x140c38180
namespace ns_PipboyQuestData_GetQuestKey {
// addr: 0x140c38180
// src: PC_PDB_2019 0x140c38180
// src: public symbol name, PC_PDB_2019 0x140c38180

class TESQuest
{
public:
    char pad[0xf7];
    unsigned char eType; // 0xf7
};

class BGSQuestObjective
{
public:
    void* pad0;
    TESQuest* pOwnerQuest; // 0x08
};

class BGSInstancedQuestObjective
{
public:
    BGSQuestObjective* pObjective;
    unsigned int uiInstanceID;
    unsigned int eInstanceState;
};

struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const BSTTuple& o) : first(o.first), second(o.second) {}
    BSTTuple(TESQuest* a, unsigned __int64 b) : first(a), second(b) {}
    TESQuest* first;
    unsigned __int64 second;
};

extern BSTTuple PipboyQuestData_MiscQuestKeySC;

class PipboyQuestData
{
public:
    static BSTTuple PipboyQuestData_GetQuestKey(const BGSInstancedQuestObjective* apQuestObjective);
};

BSTTuple PipboyQuestData::PipboyQuestData_GetQuestKey(const BGSInstancedQuestObjective* apQuestObjective)
{
    return (apQuestObjective && apQuestObjective->pObjective->pOwnerQuest && apQuestObjective->pObjective->pOwnerQuest->eType == 6)
        ? PipboyQuestData_MiscQuestKeySC
        : BSTTuple(apQuestObjective->pObjective->pOwnerQuest, apQuestObjective->uiInstanceID);
}
}   // namespace ns_PipboyQuestData_GetQuestKey

// @f4 0x140c381f0
namespace ns_PipboyQuestData_lambda_66d059c1_operator_call {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// PipboyQuestData_lambda_66d059c1_operator_call: notify the optional object, then report success.
int PipboyQuestData_lambda_66d059c1_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace ns_PipboyQuestData_lambda_66d059c1_operator_call

// @f4 0x140c38220
namespace ns_PipboyQuestData_lambda_66d059c1_helper_func_cdecl {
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
int PipboyQuestData_lambda_66d059c1_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_PipboyQuestData_lambda_66d059c1_helper_func_cdecl

// @f4 0x140c38250
namespace ns_PipboyQuestData_lambda_4a972eba_operator_call {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Alloc {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
    uint32_t unk14;
};

extern "C" int PipboyQuestData_lambda_4a972eba_operator_call(Alloc* self, void* unused, Alloc* obj)
{
    if (obj != nullptr) {
        if (obj->data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(obj));
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x10) = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
        BSTArrayHeapAllocator_dtor(obj);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
    }
    return 1;
}
}   // namespace ns_PipboyQuestData_lambda_4a972eba_operator_call

// @f4 0x140c382d0
namespace ns_PipboyQuestData_lambda_4a972eba_helper_func_cdecl {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArrayHeapAllocator_Deallocate(char*);
void BSTArrayBase_dtor(char*);
void BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyQuestData_lambda_4a972eba_helper_func_cdecl(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg1);
        if (value1 != 0) {
            BSTArrayHeapAllocator_Deallocate(arg1);
            *reinterpret_cast<uint32_t*>((arg1 + 0x10)) = 0;
        }
        BSTArrayBase_dtor((arg1 + 0x10));
        BSTArrayHeapAllocator_dtor(arg1);
        int value5 = MemoryManager_Instance_uiinitFence;
        if (value5 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(arg1, false);
    }
    return 1;
}
}   // namespace ns_PipboyQuestData_lambda_4a972eba_helper_func_cdecl

// @f4 0x140c384f0
namespace ns_PipboyQuestData_lambda_8e574ebf_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyQuestData_lambda_8e574ebf_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PipboyQuestData_lambda_8e574ebf_operator_call

// @f4 0x140c38570
namespace ns_PipboyQuestData_lambda_6b2b2052_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyQuestData_lambda_6b2b2052_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PipboyQuestData_lambda_6b2b2052_operator_call

// @f4 0x140c38600
namespace ns_PipboyQuestData_lambda_5520b104_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyQuestData_lambda_5520b104_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_PipboyQuestData_lambda_5520b104_operator_call

// @f4 0x140c38620
namespace ns_PipboyQuestData_lambda_5520b104_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyQuestData_lambda_5520b104_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_PipboyQuestData_lambda_5520b104_helper_func_cdecl

// @f4 0x140c38670
namespace ns_PipboyQuestData_lambda_f4960b50_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboyQuestData_lambda_f4960b50_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_PipboyQuestData_lambda_f4960b50_operator_call

// @f4 0x140c386c0
namespace ns_PipboyQuestData_lambda_f4960b50_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyQuestData_lambda_f4960b50_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_PipboyQuestData_lambda_f4960b50_helper_func_cdecl

// @f4 0x140c38760
namespace ns_BSCRC32_CRC_BSTTuple_TESQuest_unsigned_int64 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void BSCRC32_GenerateCRC(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-16 handle for the object and value.
uint32_t BSCRC32_CRC_BSTTuple_TESQuest_unsigned_int64(Object* object, uint32_t value)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, object, 16, value);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_BSTTuple_TESQuest_unsigned_int64

// @f4 0x140c38790
namespace ns_BSCRC32_CRC_BSTTuple_TESQuest_unsigned_int64_BSIntToType_16 {
// src: modding community (Buffout 4 PDB)
template <uint32_t N>
struct BSIntToType {
};

// BSTTuple<TESQuest*,unsigned___int64> (stand-in)
struct BSTTupleTESQuestUInt64;

// CRC-32 checksums of objects.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, void*, uint, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& result, void* data, uint32_t size, uint32_t seed);

    template <class T, uint32_t N>
    static uint32_t CRC(T& data, uint32_t seed, BSIntToType<N>);
};

// The checksum of the 16 bytes of data, continuing from seed.  src: modding community (Buffout 4 PDB)
template <>
uint32_t BSCRC32::CRC<BSTTupleTESQuestUInt64, 16>(BSTTupleTESQuestUInt64& data, uint32_t seed, BSIntToType<16>)
{
    uint32_t result;
    BSCRC32_GenerateCRC(result, &data, 16, seed);
    return result;
}
}   // namespace ns_BSCRC32_CRC_BSTTuple_TESQuest_unsigned_int64_BSIntToType_16

// @f4 0x140c387c0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSInstancedQuestObjective {
struct EntryKey
{
    const void* owner;
    const void* name;
};

struct Entry
{
    EntryKey key;
    void* value;
    Entry* next;
};

struct LookupTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
};

uint32_t BSTScatterTableKernel_ConditionalRemoveAt_BGSInstancedQuestObjective(LookupTable* table, Entry* entries, uint32_t hash,
    const EntryKey& key, void** const& removedValue)
{
    bool removed = false;
    if (entries)
    {
        Entry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next)
        {
            const void* owner = key.owner;
            Entry* previous = 0;
            do
            {
                if (entry->key.owner == owner && entry->key.name == key.name)
                {
                    removed = true;
                    *removedValue = entry->value;
                    Entry* next = entry->next;
                    Entry* chainEnd = table->chainEnd;
                    if (next == chainEnd)
                    {
                        if (previous)
                            previous->next = chainEnd;
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                        next->next = 0;
                    }
                    ++table->freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->chainEnd);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSInstancedQuestObjective

// @f4 0x140c38900
namespace ns_PipboyArray_CreateElementAt_PipboyObject {
class PipboyArray;
class PipboyObject;
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* heap, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* heap, size_t size, uint32_t alignment, bool aligned);
PipboyObject* PipboyObject_ctor(void* storage, PipboyArray* parent);
void PipboyArray_SetElement(PipboyArray* parent, uint32_t index, PipboyObject* object);
void PipboyArray_InsertElement(PipboyArray* parent, PipboyObject* object, uint32_t index);

// src: reasoned name from the PipboyObject vtable installed by the constructor and the two array update paths.
PipboyObject* CreatePipboyArrayObject(PipboyArray* parent, uint32_t index, bool replaceExisting)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x98;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    PipboyObject* object = storage ? PipboyObject_ctor(storage, parent) : nullptr;
    if (replaceExisting) {
        PipboyArray_SetElement(parent, index, object);
    } else {
        PipboyArray_InsertElement(parent, object, index);
    }

    return object;
}
}   // namespace ns_PipboyArray_CreateElementAt_PipboyObject

// @f4 0x140c389b0
namespace ns_PipboyObject_CreateMember_BSFixedString {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char PipboyPrimitiveValue_BSFixedString_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* PipboyObject_AddMember(void*, void*, Object*);
void* PipboyValue_ctor(Object*, void*);
Object* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*, void*);
void* BSFixedString_ctor_2(void*, void*);
void* BSFixedString_dtor(void*);

Object* PipboyObject_CreateMember_BSFixedString(void* arName, void* aValue, void* apArg1)
{
    int tmp;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence, apArg1);
    }
    Object* result2 = (Object*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x20, 0, 0));
    Object* value8;
    if (result2 != 0)
    {
        void* result3 = BSFixedString_ctor_2(&tmp, apArg1);
        PipboyValue_ctor(result2, arName);
        result2->m0 = PipboyPrimitiveValue_BSFixedString_vftable;
        BSFixedString_ctor_2(&result2->m18, result3);
        BSFixedString_dtor(result3);
        value8 = result2;
    }
    else
    {
        value8 = 0;
    }
    PipboyObject_AddMember(arName, aValue, value8);
    return value8;
}
}   // namespace ns_PipboyObject_CreateMember_BSFixedString

// @f4 0x140c38a70
namespace ns_Find_BSTTuple_TESQuest_ArrayEqualFunctor_BSScrapArrayAllocator {
struct SearchEntry
{
    void* value;
    uint32_t key;
    uint8_t unknown00c[0x4];
};

struct SearchArray
{
    uint8_t unknown000[0x8];
    SearchEntry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
    uint32_t key;
};

int Find_BSTTuple_TESQuest_ArrayEqualFunctor_BSScrapArrayAllocator(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value &&
            object->entries[startIndex].key == target->key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace ns_Find_BSTTuple_TESQuest_ArrayEqualFunctor_BSScrapArrayAllocator

// @f4 0x140c38ad0
namespace ns_Find_BSTTuple_TESQuest_uint_BSScrapArrayAllocator {
struct HandleKey {
    void* object;
    uint32_t id;
};

struct HandleEntry {
    void* object;
    uint32_t id;
    uint32_t pad0c;
};

struct HandleTable {
    int32_t Find_BSTTuple_TESQuest_uint_BSScrapArrayAllocator(const HandleKey& key);

    uint64_t unk00;
    HandleEntry* entries;
    uint64_t unk10;
    uint32_t count;
};

// Index of the matching entry, or -1.
int32_t HandleTable::Find_BSTTuple_TESQuest_uint_BSScrapArrayAllocator(const HandleKey& key) {
    int32_t result = -1;
    for (uint32_t i = 0; i < count; ++i) {
        if (result != -1) {
            break;
        }
        if (entries[i].object == key.object && entries[i].id == key.id) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_BSTTuple_TESQuest_uint_BSScrapArrayAllocator

// @f4 0x140c38e40
namespace ns_BSTScatterTableBase_ForEachImpl_BGSInstancedQuestObjective {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

extern void MemoryManager_Deallocate(void* manager, void* allocation, bool isArray);
extern void MemoryManager_UpdateInitState(void* initialized, unsigned int* initFence);
extern void BSTArrayBase_dtor(BSTArrayBase* arrayBase);
extern void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A dynamically allocated array of instanced quest objectives.  src: PDB 1.10.155
struct QuestObjectiveArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

// A scatter-table entry: key, value and the next entry in the chain.  src: PDB 1.10.155
struct QuestScatterEntry {
    void* quest;
    unsigned __int64 objectiveId;
    QuestObjectiveArray* value;
    QuestScatterEntry* next;
};

//  src: PDB 1.10.155
struct BSTScatterTableBase {
    unsigned char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    QuestScatterEntry* pTerminator;
    unsigned char gap18[8];
    QuestScatterEntry* pTable;
};

static bool IsEmpty(const QuestScatterEntry* cur, const QuestScatterEntry* end)
{
    return cur < end && cur->next == 0;
}

void BSTScatterTableBase_ForEachImpl_BGSInstancedQuestObjective(BSTScatterTableBase* self, const void* functor)
{
    (void)functor;

    QuestScatterEntry* end;
    QuestScatterEntry* it = nullptr;
    QuestScatterEntry* pEnd = nullptr;
    if (self->pTable) {
        it = self->pTable;
        pEnd = self->pTable + self->uiSize;
        while (IsEmpty(it, pEnd))
            ++it;
    }
    if (self->pTable)
        end = self->pTable + self->uiSize;
    else
        end = nullptr;

    while (it != end) {
        QuestObjectiveArray* value = it->value;
        if (value != nullptr) {
            if (value->allocator.data != nullptr) {
                BSTArrayHeapAllocator_Deallocate(&value->allocator);
                value->elements.size = 0;
            }
            BSTArrayBase_dtor(&value->elements);
            BSTArrayHeapAllocator_dtor(&value->allocator);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, false);
        }
        do {
            ++it;
        } while (it < pEnd && !it->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSInstancedQuestObjective

// @f4 0x140c38fa0
namespace ns_IsInObjectArena_BGSQuestObjective {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock {
    void* items[32];
    PointerBlock* next;
};

struct SegmentIterator {
    void** current;
    PointerBlock* block;

    SegmentIterator(void** position, PointerBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray {
    void* unk00;
    PointerBlock* readBlock;
    void* unk10;
    PointerBlock* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (true when an element equal to *value is in the array)
bool SegmentedPointerArray_Contains(SegmentedPointerArray* array, void* const* value)
{
    SegmentIterator it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *value)
            return true;
        ++current;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return false;
}
}   // namespace ns_IsInObjectArena_BGSQuestObjective

// @f4 0x140c39220
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData {
// BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData: inserts a 16-byte key and its value into a scatter table, growing the table until the insertion
// succeeds. The key is hashed over its bytes (BSCRC32_GenerateCRC).

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

struct TableKey
{
    unsigned char unknown000[0x10];
};

void BSCRC32_GenerateCRC(uint32_t* hash, const void* data, uint32_t size, uint32_t seed);  // the engine's hash of a block

inline uint32_t HashKey(const TableKey& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, &key, sizeof(TableKey), 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        TableKey key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData(Entry* table, uint32_t hash, const TableKey& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash_BGSInstancedQuestObjective();  // grows the table
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData(const TableKey& key, const uint64_t& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData(const TableKey& key, const uint64_t& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash_BGSInstancedQuestObjective();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData

// @f4 0x140c39490
namespace ns_BSScrapArray_BSTTuple_TESQuest_unsigned_int_ctor {
extern void BSTArrayBase_ctor(void*);

// Record whose tail storage is handed to the allocator.
struct Rec {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec* BSScrapArray_BSTTuple_TESQuest_unsigned_int_ctor(Rec* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    BSTArrayBase_ctor(rec->slot18);
    return rec;
}
}   // namespace ns_BSScrapArray_BSTTuple_TESQuest_unsigned_int_ctor

// @f4 0x140c394c0
namespace ns_BSTArray_BSTTuple_TESQuest_unsigned_int_BSScrapArrayAllocator_ctor {
extern void BSTArrayBase_ctor(void*);

// Record whose tail storage is handed to the allocator.
struct Rec {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec* BSTArray_BSTTuple_TESQuest_unsigned_int_BSScrapArrayAllocator_ctor(Rec* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    BSTArrayBase_ctor(rec->slot18);
    return rec;
}
}   // namespace ns_BSTArray_BSTTuple_TESQuest_unsigned_int_BSScrapArrayAllocator_ctor

// @f4 0x140c394f0
namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_ctor

// @f4 0x140c39580
namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_ctor {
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

void* BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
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
}   // namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140c39700
namespace ns_PipboyPrimitiveValue_BSFixedString_ctor {
void PipboyValue_ctor(char*, void*);
void BSFixedString_ctor_2(char*, void*);
void BSFixedString_dtor(void*);
extern char PipboyPrimitiveValue_BSFixedString_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_BSFixedString_ctor(char* arg0, void* arg1, void* arg2)
{
    PipboyValue_ctor(arg0, arg2);
    *reinterpret_cast<char**>(arg0) = PipboyPrimitiveValue_BSFixedString_vftable;
    BSFixedString_ctor_2((arg0 + 0x18), arg1);
    BSFixedString_dtor(arg1);
    return arg0;
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedString_ctor

// @f4 0x140c397b0
namespace ns_BSScrapArray_BSTTuple_TESQuest_unsigned_int_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTTuple_TESQuest_unsigned_int_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTTuple_TESQuest_unsigned_int_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTTuple_TESQuest_unsigned_int_dtor

// @f4 0x140c397e0
namespace ns_BSTArray_BSTTuple_TESQuest_unsigned_int_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTTuple_TESQuest_unsigned_int_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_TESQuest_unsigned_int_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_TESQuest_unsigned_int_BSScrapArrayAllocator_dtor

// @f4 0x140c39810
namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_dtor {
struct BGSInstancedQuestObjective;  // BGSInstancedQuestObjective
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>
struct BGSInstancedQuestObjectiveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSInstancedQuestObjectiveArray::BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_dtor

// @f4 0x140c39850
namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_dtor {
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
void BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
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
}   // namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140c39970
namespace ns_PipboyPrimitiveValue_BSFixedString_dtor {
void PipboyValue_dtor(char*);
void BSFixedString_dtor(void*);
extern char PipboyPrimitiveValue_BSFixedString_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyPrimitiveValue_BSFixedString_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x18)) = PipboyPrimitiveValue_BSFixedString_vftable;
    BSFixedString_dtor((arg0 + 0x18));
    PipboyValue_dtor(arg0);
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedString_dtor

// @f4 0x140c39be4
namespace ns_PipboyQuestData_vector_deleting_dtor {
struct PipboyQuestDataPrimaryBase {
    virtual ~PipboyQuestDataPrimaryBase();
    char pad[0x90];
};

struct PipboyQuestDataSecondaryBase {
    virtual ~PipboyQuestDataSecondaryBase();
};

class PipboyQuestData : public PipboyQuestDataPrimaryBase, public PipboyQuestDataSecondaryBase {
public:
    // src: RTTI 0x140c39be4
    virtual ~PipboyQuestData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyQuestData>();
}   // namespace ns_PipboyQuestData_vector_deleting_dtor

// @f4 0x140c39bf0
namespace ns_PipboyQuestData_vector_deleting_dtor_2 {
// src: RTTI PipboyQuestData and its event sink bases
namespace PlayerCharacterQuestEvent
{
    struct Event;
}

class PipboyThrottleManager;
class PipboyArray;

// src: RTTI PipboyDataGroup
class PipboyDataGroup
{
public:
    PipboyDataGroup(PipboyThrottleManager&, PipboyArray&);
    virtual ~PipboyDataGroup();

private:
    // Only the extent of the group's state is known here.
    std::aligned_storage<0x98, 8>::type groupState;
};

// src: PC_PDB_2019 0x140c39d40
class PipboyQuestData :
    public PipboyDataGroup,
    public BSTEventSink<PlayerCharacterQuestEvent::Event>
{
public:
    template <class Root>
    PipboyQuestData(PipboyThrottleManager& manager, Root& root) :
        PipboyDataGroup(manager, root)
    {}
    virtual ~PipboyQuestData();
};

// Instantiate the virtual destructor adjustment for the quest event sink.
template PipboyQuestData::PipboyQuestData(PipboyThrottleManager&, PipboyArray&);
}   // namespace ns_PipboyQuestData_vector_deleting_dtor_2

// @f4 0x140c39c00
namespace ns_BSTArray_scalar_deleting_dtor_BGSInstancedQuestObjective {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_dtor_BGSInstancedQuestObjective(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_BGSInstancedQuestObjective

// @f4 0x140c39c80
namespace ns_PipboyPrimitiveValue_BSFixedString_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t PipboyPrimitiveValue_BSFixedString_vftable[];
void BSFixedString_dtor(void* ptr);
void PipboyValue_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* PipboyPrimitiveValue_BSFixedString_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = PipboyPrimitiveValue_BSFixedString_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 24);
    PipboyValue_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedString_scalar_deleting_dtor

// @f4 0x140c39cf0
namespace ns_BGSInstancedQuestObjective_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSInstancedQuestObjective_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSInstancedQuestObjective_scalar_deleting_dtor

// @f4 0x140c39d40
namespace ns_PipboyQuestData_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x57];
    unsigned char m60; // +0x60
    uint8_t pad61[0x37];
    void* m98; // +0x98
    void* ma0; // +0xa0
    uint8_t pada8[0x18];
    unsigned char mc0; // +0xc0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char PipboyDataGroup_vftable[];
extern unsigned char BSTEventSink_TESQuestEvent_Event_vftable[];
extern unsigned char BSTEventSink_PlayerCharacterQuestEvent_Event_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
void* BSTEventSource_PipboyValueChangedEvent_dtor(void*);
void* BSTScatterTableBase_dtor_BGSInstancedQuestObjective(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PipboyQuestData_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_BGSInstancedQuestObjective(&apArg1->mc0, apArg2);
    apArg1->ma0 = BSTEventSink_TESQuestEvent_Event_vftable;
    apArg1->m98 = BSTEventSink_PlayerCharacterQuestEvent_Event_vftable;
    apArg1->m0 = PipboyDataGroup_vftable;
    DeleteCriticalSection(&apArg1->m60);
    BSTEventSource_PipboyValueChangedEvent_dtor(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_PipboyQuestData_scalar_deleting_dtor

// @f4 0x140c39de0
namespace ns_BSTArray_BSTTuple_TESQuest_unsigned_int_BSScrapArrayAllocator_Add {
struct Entry
{
    Entry(const Entry& o) : first(o.first), second(o.second) {}
    void* first;                // 0x00
    uint32_t second;            // 0x08
};
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Entry* data;      // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    uint32_t BSTArray_BSTTuple_TESQuest_unsigned_int_BSScrapArrayAllocator_Add(const Entry& value);

    BSTArrayBase base;          // 0x18
};

uint32_t ScrapArray::BSTArray_BSTTuple_TESQuest_unsigned_int_BSScrapArrayAllocator_Add(const Entry& value)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != 0xffffffff)
        new (&data[index]) Entry(value);
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_TESQuest_unsigned_int_BSScrapArrayAllocator_Add

// @f4 0x140c39e50
namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_Add {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x140c39e80
namespace ns_BSTArray_AddUninitialized_TESQuest {
class BGSKeyword;
class ScrapHeap;

// BSTTuple<BGSKeyword*, uint>
struct BSTTupleBGSKeywordUint {
    BGSKeyword* first;   // 0x00
    uint32_t second;     // 0x08
};

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
};

// Makes room for one more item at the end, growing the block when needed;
// returns its index, or -1.
uint32_t BSTArray_AddUninitialized_TESQuest(BSTTupleBGSKeywordUintArrayScrap* array)
{
    uint32_t currentCapacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    return array->AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSKeywordUint));
}
}   // namespace ns_BSTArray_AddUninitialized_TESQuest

// @f4 0x140c39ec0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSInstancedQuestObjective {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSInstancedQuestObjective(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSInstancedQuestObjective

// @f4 0x140c39f50
namespace ns_BSTArray_BSTTuple_TESQuest_unsigned_int_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTTuple_TESQuest_unsigned_int_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTTuple_TESQuest_unsigned_int_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_TESQuest_unsigned_int_BSScrapArrayAllocator_Clear

// @f4 0x140c39f80
namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_Clear {
struct BGSInstancedQuestObjective;  // BGSInstancedQuestObjective

// BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>
struct BGSInstancedQuestObjectiveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSInstancedQuestObjectiveArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_Clear

// @f4 0x140c39fd0
namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_Clear {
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
void BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_Clear(BlockList* list, bool release)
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
}   // namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140c3a120
namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_ClearFront {
// BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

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

void SlotPool::BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock)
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
}   // namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x140c3a290
namespace ns_BSTScatterTableBase_GetAtImpl_BGSInstancedQuestObjective {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiSeed);
}  // namespace BSCRC32

class TESQuest;
class BGSInstancedQuestObjective;

template <class T, class Allocator>
class BSTArray;

template <class T1, class T2>
struct BSTTuple {
    bool operator==(const BSTTuple& arOther) const { return first == arOther.first && second == arOther.second; }

    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage {
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

// Hashes the key's bytes with BSCRC32.
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const Key& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &aKey, sizeof(Key), 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    void* pUnknown00;
    Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MinSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hasher;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& aKey, mapped_type& aValue) const;

    __forceinline entry_type* Find(const key_type& aKey) const
    {
        const unsigned int uiHash = typename Traits::hasher()(aKey);
        entry_type* pFound = nullptr;
        if (Allocator.pEntries) {
            entry_type* pEntry = &Allocator.pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == aKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    unsigned int uiUnknown00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pSentinel;
    typename Traits::allocator_type Allocator;
};

typedef BSTTuple<TESQuest*, unsigned __int64> QuestKey;
typedef BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>* QuestObjectives;
typedef BSTScatterTableTraits<QuestKey, QuestObjectives, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<QuestKey>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<QuestKey, QuestObjectives, BSTScatterTableDefaultKVStorage> >,
                              8>
    QuestObjectiveTraits;

// src: PC_PDB_2019 0x140c3a290
template <>
bool BSTScatterTableBase<QuestObjectiveTraits>::GetAtImpl(const key_type& aKey, mapped_type& aValue) const
{
    entry_type* pFound = Find(aKey);
    const bool bFound = pFound != nullptr;
    if (bFound)
        aValue = pFound->value;
    return bFound;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSInstancedQuestObjective

// @f4 0x140c3a340
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSInstancedQuestObjective {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry_BGSInstancedQuestObjective(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSInstancedQuestObjective

// @f4 0x140c3a390
namespace ns_BSTScatterTableKernel_GetOccupied_BGSInstancedQuestObjective {
// BSTScatterTableKernel_GetOccupied_BGSInstancedQuestObjective: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BGSInstancedQuestObjective(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BGSInstancedQuestObjective

// @f4 0x140c3a3b0
namespace ns_PipboyPrimitiveValue_BSFixedString_GetType {
// Type code reported by the fixed-string pipboy primitive value: the string
// kind is 6. The value is a compile-time constant, so no state is read.
unsigned char PipboyPrimitiveValue_BSFixedString_GetType()
{
    return 6;
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedString_GetType

// @f4 0x140c3a3c0
namespace ns_nsQuestMenuUtils_GetQuestTargetInfoFunctor_HasFoundFormId {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int nsQuestMenuUtils_GetQuestTargetInfoFunctor_HasFoundFormId(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_nsQuestMenuUtils_GetQuestTargetInfoFunctor_HasFoundFormId

// @f4 0x140c3a3d0
namespace ns_BSTScatterTableDefaultHashPolicy_BSTTuple_TESQuest_unsigned_int64_Hash {
uint64_t BSCRC32_GenerateCRC(uint64_t, uint64_t, uint32_t, uint32_t);

uint32_t BSTScatterTableDefaultHashPolicy_BSTTuple_TESQuest_unsigned_int64_Hash(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    BSCRC32_GenerateCRC(reinterpret_cast<uintptr_t>(&outputValue1), arg2, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10), 0);
    const uint32_t value2 = outputValue1;
    return value2;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSTTuple_TESQuest_unsigned_int64_Hash

// @f4 0x140c3a460
namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_Insert {
// BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_Insert: inserts a 16-byte element at a given index of an engine array.
// src: RTTI (?$BSTArrayAllocatorFunctor@VBSTArrayHeapAllocator@@@@6B@)

struct ArrayElement {
    void* first;
    void* second;
};

class ElementArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_Insert(ElementArray* array, uint32_t index, const ArrayElement& value)
{
    void* data = array->allocator.data;
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, &functor, data, capacity, index, sizeof(ArrayElement));
    if (inserted) {
        ArrayElement* slot = static_cast<ArrayElement*>(array->allocator.data) + index;
        if (slot)
            *slot = value;
    }
    return inserted;
}
}   // namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_Insert

// @f4 0x140c3a4e0
namespace ns_BSTArray_InsertUninitialized_BGSInstancedQuestObjective {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_BGSInstancedQuestObjective(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_BGSInstancedQuestObjective(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 16);
}
}   // namespace ns_BSTArray_InsertUninitialized_BGSInstancedQuestObjective

// @f4 0x140c3a520
namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_MoveItems {
struct BGSInstancedQuestObjective;  // BGSInstancedQuestObjective

// BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>
struct BGSInstancedQuestObjectiveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSInstancedQuestObjectiveArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BGSInstancedQuestObjective) */);
}
}   // namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_MoveItems

// @f4 0x140c3a550
namespace ns_PipboyPrimitiveValue_BSFixedString_OnValueChanged {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_BSFixedString_OnValueChanged(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedString_OnValueChanged

// @f4 0x140c3a560
namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_PageEnd {
void* BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x140c3a570
namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_PageEndT {
void* BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x140c3a580
namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_QEmpty {
class NiAVObject {
public:
    bool BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_QEmpty()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_QEmpty

// @f4 0x140c3a590
namespace ns_BGSInstancedQuestObjective_QFailed {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool BGSInstancedQuestObjective_QFailed(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0xC));
    uint32_t value2 = value1 - 4;
    bool value3 = value2 <= 1;
    return value3;
}
}   // namespace ns_BGSInstancedQuestObjective_QFailed

// @f4 0x140c3a5a0
namespace ns_BGSInstancedQuestObjective_QObjective {
// Stand-in for the object this accessor reads its first field from.
struct PointerObject
{
    void *unk00;
};

void *BGSInstancedQuestObjective_QObjective(PointerObject *self)
{
    return self->unk00;
}
}   // namespace ns_BGSInstancedQuestObjective_QObjective

// @f4 0x140c3a5b0
namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_QSize {
// Stand-in for the object this accessor reads a counter from.
struct SizedObject
{
    void *unk00;
    void *unk08;
    void *unk10;
    void *unk18;
    void *unk20;
    void *unk28;
    void *unk30;
    int unk38;
};

int BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_QSize(SizedObject *self)
{
    return self->unk38;
}
}   // namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_QSize

// @f4 0x140c3a5c0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSInstancedQuestObjective {
extern char BSTScatterTableKernel_deadbeef_BGSInstancedQuestObjective;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSInstancedQuestObjective() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSInstancedQuestObjective() const
{
    return &BSTScatterTableKernel_deadbeef_BGSInstancedQuestObjective;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSInstancedQuestObjective

// @f4 0x140c3a5d0
namespace ns_BSTScatterTableBase_Rehash_BGSInstancedQuestObjective {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BGSInstancedQuestObjective
{
    unsigned int key[4];
    void* value[1];
    Entry_BSTScatterTableBase_Rehash_BGSInstancedQuestObjective* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSInstancedQuestObjective
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BGSInstancedQuestObjective* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData_2(Table_BSTScatterTableBase_Rehash_BGSInstancedQuestObjective* table, Entry_BSTScatterTableBase_Rehash_BGSInstancedQuestObjective* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BGSInstancedQuestObjective* source);

void BSTScatterTableBase_Rehash_BGSInstancedQuestObjective(Table_BSTScatterTableBase_Rehash_BGSInstancedQuestObjective* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BGSInstancedQuestObjective* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BGSInstancedQuestObjective* entries = (Entry_BSTScatterTableBase_Rehash_BGSInstancedQuestObjective*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSInstancedQuestObjective), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BGSInstancedQuestObjective* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, sizeof(e->key), 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSInstancedQuestObjective

// @f4 0x140c3a6f0
namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_Remove {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

void BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_Remove(ArrayStorage* array, uint32_t first, uint32_t count)
{
    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_Remove

// @f4 0x140c3a750
namespace ns_BSTHashMapBase_RemoveAt_BGSInstancedQuestObjective {
void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t size, uint32_t seed);

struct Table {
    void BSTScatterTableKernel_ConditionalRemoveAt_BGSInstancedQuestObjective(void* buckets, uint32_t hash, const void* key, void** value);

    uint8_t unk00[0x20];
    void* buckets;
};

struct Registry {
    void BSTHashMapBase_RemoveAt_BGSInstancedQuestObjective(const void* key, void* value);

    uint64_t unk00;
    Table table;
};

// Inserts value under the 16-byte key.
void Registry::BSTHashMapBase_RemoveAt_BGSInstancedQuestObjective(const void* key, void* value) {
    Table* target = &table;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0x10, 0);
    void* stored = value;
    target->BSTScatterTableKernel_ConditionalRemoveAt_BGSInstancedQuestObjective(target->buckets, hash, key, &stored);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BGSInstancedQuestObjective

// @f4 0x140c3a7b0
namespace ns_BSTScatterTableKernel_RemoveAt_BGSInstancedQuestObjective {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BGSInstancedQuestObjective(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BGSInstancedQuestObjective(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSInstancedQuestObjective(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BGSInstancedQuestObjective

// @f4 0x140c3a7e0
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSInstancedQuestObjective {
uint64_t BSCRC32_GenerateCRC(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t BSTScatterTableKernel_ConditionalRemoveAt_BGSInstancedQuestObjective(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t BSTScatterTableBase_RemoveAtImpl_BGSInstancedQuestObjective(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    uint64_t outputValue2;
    BSCRC32_GenerateCRC(reinterpret_cast<uintptr_t>(&outputValue1), arg2, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10), 0);
    const uint32_t value2 = outputValue1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    outputValue2 = arg3;
    const uint64_t callResult2 = BSTScatterTableKernel_ConditionalRemoveAt_BGSInstancedQuestObjective(arg1, value3, value2, arg2, reinterpret_cast<uintptr_t>(&outputValue2));
    return callResult2;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSInstancedQuestObjective

// @f4 0x140c3a840
namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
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
void BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(NodeQueue* queue, bool release)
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
}   // namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x140c3a8c0
namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_Reserve {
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

void** BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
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
}   // namespace ns_BSTObjectArena_PipboyObject_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x140c3a950
namespace ns_PipboyPrimitiveValue_BSFixedString_SerialiseString_BSBinarySerializer {
struct ObjectData {
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

uint32_t BSFixedString_QLength(void* data);
void* BSFixedString_QString(void* data);
void BSBinarySerializer_Serialize(void* source, void* data, uint32_t count);

void PipboyPrimitiveValue_BSFixedString_SerialiseString_BSBinarySerializer(ObjectData* object, void* source)
{
    uint32_t count = BSFixedString_QLength(&object->unknown018);
    void* data = BSFixedString_QString(&object->unknown018);
    BSBinarySerializer_Serialize(source, data, count);
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedString_SerialiseString_BSBinarySerializer

// @f4 0x140c3a9a0
namespace ns_PipboyPrimitiveValue_BSFixedString_SerialiseString_Json {
// Resolves the owner's sub-object value.  src: reasoned name
extern "C" void* BSFixedString_QString(void* aSub);

// Builds the value record from the pointer.  src: reasoned name
extern "C" void* Json_Value_ctor_StaticString(void* aOut, void** aValue);

// Moves the record into the destination.  src: reasoned name
extern "C" void Json_Value_operator_assign(void* aDest, void* aValue);

// The value record.  src: reasoned name
struct Value
{
    char m_auData[0x30];
};

// Builds a value from the owner's sub-object and moves it to the destination.
// src: reasoned name
void PipboyPrimitiveValue_BSFixedString_SerialiseString_Json(void* self, void* a2)
{
    void* value = BSFixedString_QString((char*)self + 0x18);
    Value local;
    Value* record = (Value*)Json_Value_ctor_StaticString(&local, &value);
    Json_Value_operator_assign(a2, record);
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedString_SerialiseString_Json

// @f4 0x140c3a9e0
namespace ns_PipboyPrimitiveValue_BSFixedString_Serialize_BSBinarySerializer {
struct ObjectData {
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

uint32_t BSFixedString_QLength(void* data);
void* BSFixedString_QString(void* data);
void BSBinarySerializer_Serialize(void* source, void* data, uint32_t count);

void PipboyPrimitiveValue_BSFixedString_Serialize_BSBinarySerializer(ObjectData* object, void* source)
{
    uint32_t count = BSFixedString_QLength(&object->unknown018);
    void* data = BSFixedString_QString(&object->unknown018);
    BSBinarySerializer_Serialize(source, data, count);
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedString_Serialize_BSBinarySerializer

// @f4 0x140c3aa30
namespace ns_PipboyPrimitiveValue_BSFixedString_Serialize_Json {
// Resolves the owner's sub-object value.  src: reasoned name
extern "C" void* BSFixedString_QString(void* aSub);

// Builds the value record from the pointer.  src: reasoned name
extern "C" void* Json_Value_ctor_StaticString(void* aOut, void** aValue);

// Moves the record into the destination.  src: reasoned name
extern "C" void Json_Value_operator_assign(void* aDest, void* aValue);

// The value record.  src: reasoned name
struct Value
{
    char m_auData[0x30];
};

// Builds a value from the owner's sub-object and moves it to the destination.
// src: reasoned name
void PipboyPrimitiveValue_BSFixedString_Serialize_Json(void* self, void* a2)
{
    void* value = BSFixedString_QString((char*)self + 0x18);
    Value local;
    Value* record = (Value*)Json_Value_ctor_StaticString(&local, &value);
    Json_Value_operator_assign(a2, record);
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedString_Serialize_Json

// @f4 0x140c3aa70
namespace ns_PipboyPrimitiveValue_BSFixedString_SerializeChanges {
extern "C" void PipboyValue_SerializeChanges(void* self);
extern "C" uint32_t BSFixedString_QLength(void* self);
extern "C" void* BSFixedString_QString(void* self);
extern "C" void BSBinarySerializer_Serialize(void* dst, void* src, uint32_t size);

struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void PipboyPrimitiveValue_BSFixedString_SerializeChanges(Obj* self, void* dst)
{
    PipboyValue_SerializeChanges(self);
    uint32_t size = BSFixedString_QLength(&self->unk18);
    void* src = BSFixedString_QString(&self->unk18);
    BSBinarySerializer_Serialize(dst, src, size);
}
}   // namespace ns_PipboyPrimitiveValue_BSFixedString_SerializeChanges

// @f4 0x140c3aad0
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData_2 {
struct HashEntry
{
    uint32_t key;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, const HashEntry* key, uint32_t size, uint32_t seed);

// Inserts an entry into a chained scatter table that uses a free-slot cursor.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    if (entries) {
        uint32_t mask = table->capacity - 1;
        HashEntry* bucket = &entries[size_t(hash) & mask];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            return true;
        }
        HashEntry* freeEntry = 0;
        uint32_t count = table->freeCount;
        if (count) {
            do {
                table->freeCursor = (table->freeCursor - 1) & mask;
                HashEntry* candidate = &entries[table->freeCursor];
                if (!candidate->next)
                    freeEntry = candidate;
            } while (!freeEntry);
            table->freeCount = count - 1;
        }
        uint32_t residentHash;
        BSCRC32_GenerateCRC(&residentHash, bucket, 0x10, 0);
        HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
        if (bucket == home) {
            memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
            freeEntry->next = bucket->next;
            bucket->next = freeEntry;
        } else {
            while (home->next != bucket)
                home = home->next;
            memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
            home->next = freeEntry;
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData_2

// @f4 0x140c3ac70
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData_2 {
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, void* key, uint32_t size, void* extra);
extern void BSTScatterTableBase_Rehash_BGSInstancedQuestObjective(Owner* owner);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData(Owner* owner, void* link, uint32_t checksum, void* key, void* buffer, void* out);

// The transform fills a local checksum; the discarded out-value is a byte.
bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData_2(Owner* owner, void* key, void* buffer) {
    uint32_t checksum;
    BSCRC32_GenerateCRC(&checksum, key, 16, 0);
    const uint32_t value = checksum;
    uint8_t result;
    bool done = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData(owner, owner->field_20, value, key, buffer, &result);
    while (!done) {
        BSTScatterTableBase_Rehash_BGSInstancedQuestObjective(owner);
        done = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData(owner, owner->field_20, value, key, buffer, &result);
    }
    return done;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData_2

// @f4 0x142a920b0
namespace ns_init_PipboyQuestData_ActiveKeySC {
class BSFixedString;

extern BSFixedString PipboyQuestData_ActiveKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyQuestData_ActiveKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyQuestData_ActiveKeySC()
{
    BSFixedString_ctor_char(&PipboyQuestData_ActiveKeySC, "active");
    atexit_atonexit(atexit_PipboyQuestData_ActiveKeySC);
}
}   // namespace ns_init_PipboyQuestData_ActiveKeySC

// @f4 0x142a920e0
namespace ns_init_PipboyQuestData_CompleteKeySC {
class BSFixedString;

extern BSFixedString PipboyQuestData_CompleteKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyQuestData_CompleteKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCompletedFixedString()
{
    BSFixedString_ctor_char(&PipboyQuestData_CompleteKeySC, "completed");
    atexit_atonexit(atexit_PipboyQuestData_CompleteKeySC);
}
}   // namespace ns_init_PipboyQuestData_CompleteKeySC

// @f4 0x142a92110
namespace ns_init_PipboyQuestData_DescriptionKeySC {
class BSFixedString;

extern BSFixedString PipboyQuestData_DescriptionKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyQuestData_DescriptionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeDescFixedString()
{
    BSFixedString_ctor_char(&PipboyQuestData_DescriptionKeySC, "desc");
    atexit_atonexit(atexit_PipboyQuestData_DescriptionKeySC);
}
}   // namespace ns_init_PipboyQuestData_DescriptionKeySC

// @f4 0x142a92140
namespace ns_init_PipboyQuestData_EnableKeySC {
class BSFixedString;

extern BSFixedString PipboyQuestData_EnableKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyQuestData_EnableKeySC();

// src: The initializer's string literal supplies the name.
void InitializeEnabledFixedString()
{
    BSFixedString_ctor_char(&PipboyQuestData_EnableKeySC, "enabled");
    atexit_atonexit(atexit_PipboyQuestData_EnableKeySC);
}
}   // namespace ns_init_PipboyQuestData_EnableKeySC

// @f4 0x142a92170
namespace ns_init_PipboyQuestData_FailedKeySC {
class BSFixedString;

extern BSFixedString PipboyQuestData_FailedKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyQuestData_FailedKeySC();

// src: The initializer's string literal supplies the name.
void InitializeFailedFixedString()
{
    BSFixedString_ctor_char(&PipboyQuestData_FailedKeySC, "failed");
    atexit_atonexit(atexit_PipboyQuestData_FailedKeySC);
}
}   // namespace ns_init_PipboyQuestData_FailedKeySC

// @f4 0x142a921a0
namespace ns_init_PipboyQuestData_FormIDKeySC {
class BSFixedString;

extern BSFixedString PipboyQuestData_FormIDKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyQuestData_FormIDKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyQuestData_FormIDKeySC()
{
    BSFixedString_ctor_char(&PipboyQuestData_FormIDKeySC, "formID");
    atexit_atonexit(atexit_PipboyQuestData_FormIDKeySC);
}
}   // namespace ns_init_PipboyQuestData_FormIDKeySC

// @f4 0x142a92210
namespace ns_init_PipboyQuestData_InstanceKeySC {
class BSFixedString;

extern BSFixedString PipboyQuestData_InstanceKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyQuestData_InstanceKeySC();

// src: The initializer's string literal supplies the name.
void InitializeInstanceFixedString()
{
    BSFixedString_ctor_char(&PipboyQuestData_InstanceKeySC, "instance");
    atexit_atonexit(atexit_PipboyQuestData_InstanceKeySC);
}
}   // namespace ns_init_PipboyQuestData_InstanceKeySC

// @f4 0x142a92270
namespace ns_init_PipboyQuestData_ObjectiveArrayKeySC {
class BSFixedString;

extern BSFixedString PipboyQuestData_ObjectiveArrayKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyQuestData_ObjectiveArrayKeySC();

// src: The initializer's string literal supplies the name.
void InitializeObjectivesFixedString()
{
    BSFixedString_ctor_char(&PipboyQuestData_ObjectiveArrayKeySC, "objectives");
    atexit_atonexit(atexit_PipboyQuestData_ObjectiveArrayKeySC);
}
}   // namespace ns_init_PipboyQuestData_ObjectiveArrayKeySC

// @f4 0x142a922a0
namespace ns_init_PipboyQuestData_ObjectiveOrKeySC {
class BSFixedString;

extern BSFixedString PipboyQuestData_ObjectiveOrKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyQuestData_ObjectiveOrKeySC();

// src: The initializer's string literal supplies the name.
void InitializeOrFixedString()
{
    BSFixedString_ctor_char(&PipboyQuestData_ObjectiveOrKeySC, "or");
    atexit_atonexit(atexit_PipboyQuestData_ObjectiveOrKeySC);
}
}   // namespace ns_init_PipboyQuestData_ObjectiveOrKeySC

// @f4 0x142a922d0
namespace ns_init_PipboyQuestData_SWFFileKeySC {
class BSFixedString;

extern BSFixedString PipboyQuestData_SWFFileKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyQuestData_SWFFileKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyQuestData_SWFFileKeySC()
{
    BSFixedString_ctor_char(&PipboyQuestData_SWFFileKeySC, "SWFFile");
    atexit_atonexit(atexit_PipboyQuestData_SWFFileKeySC);
}
}   // namespace ns_init_PipboyQuestData_SWFFileKeySC

// @f4 0x142a92300
namespace ns_init_PipboyQuestData_SortValKeySC {
class BSFixedString;

extern BSFixedString PipboyQuestData_SortValKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyQuestData_SortValKeySC();

// src: The initializer's string literal supplies the name.
void InitializeSortvalFixedString()
{
    BSFixedString_ctor_char(&PipboyQuestData_SortValKeySC, "sortval");
    atexit_atonexit(atexit_PipboyQuestData_SortValKeySC);
}
}   // namespace ns_init_PipboyQuestData_SortValKeySC

// @f4 0x142a92330
namespace ns_init_PipboyQuestData_TargetIDKeySC {
class BSFixedString;

extern BSFixedString PipboyQuestData_TargetIDKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyQuestData_TargetIDKeySC();

// src: The initializer's string literal supplies the name.
void InitializeQuestTargetIDFixedString()
{
    BSFixedString_ctor_char(&PipboyQuestData_TargetIDKeySC, "questTargetID");
    atexit_atonexit(atexit_PipboyQuestData_TargetIDKeySC);
}
}   // namespace ns_init_PipboyQuestData_TargetIDKeySC

// @f4 0x142a92360
namespace ns_init_PipboyQuestData_TextKeySC {
class BSFixedString;

extern BSFixedString PipboyQuestData_TextKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyQuestData_TextKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyQuestData_TextKeySC()
{
    BSFixedString_ctor_char(&PipboyQuestData_TextKeySC, "text");
    atexit_atonexit(atexit_PipboyQuestData_TextKeySC);
}
}   // namespace ns_init_PipboyQuestData_TextKeySC

// @f4 0x142a92390
namespace ns_init_PipboyQuestData_TypeKeySC {
class BSFixedString;

extern BSFixedString PipboyQuestData_TypeKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyQuestData_TypeKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyQuestData_TypeKeySC()
{
    BSFixedString_ctor_char(&PipboyQuestData_TypeKeySC, "type");
    atexit_atonexit(atexit_PipboyQuestData_TypeKeySC);
}
}   // namespace ns_init_PipboyQuestData_TypeKeySC

// @f4 0x142a923c0
namespace ns_init_DEG_15_PipboyQuestData {
extern float DEG_1_PipboyQuestData;
extern float real_41700000;
extern float DEG_15_PipboyQuestData;

void init_DEG_15_PipboyQuestData()
{
	DEG_15_PipboyQuestData = real_41700000 * DEG_1_PipboyQuestData;
}
}   // namespace ns_init_DEG_15_PipboyQuestData

// @f4 0x142a923e0
namespace ns_init_DEG_1_PipboyQuestData {
extern float DEG_TO_RAD_PipboyQuestData;
extern float DEG_1_PipboyQuestData;

void init_DEG_1_PipboyQuestData()
{
    DEG_1_PipboyQuestData = DEG_TO_RAD_PipboyQuestData;
}
}   // namespace ns_init_DEG_1_PipboyQuestData

// @f4 0x142a92400
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyQuestData {
extern unsigned char EmptyIdentifierSC_PipboyQuestData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyQuestData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyQuestData, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyQuestData

// @f4 0x142a92410
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyQuestData {
extern float fHk2BSScaleSC_PipboyQuestData;
extern float fBS2HkScaleSC_PipboyQuestData;

float init_bhkConvert_fBS2HkScaleSC_PipboyQuestData()
{
    fBS2HkScaleSC_PipboyQuestData = 1.0f / fHk2BSScaleSC_PipboyQuestData;
    return 1.0f / fHk2BSScaleSC_PipboyQuestData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyQuestData

// @f4 0x142a92430
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyQuestData {
extern float DEG_15_PipboyQuestData;
extern float fMaxAngleToConsiderForwardC_PipboyQuestData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyQuestData()
{
    fMaxAngleToConsiderForwardC_PipboyQuestData = DEG_15_PipboyQuestData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyQuestData

// @f4 0x142a92450
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyQuestData {
extern float DEG_1_PipboyQuestData;
extern float fSmallAngleS_PipboyQuestData;

void init_Movement_Constants_fSmallAngleS_PipboyQuestData()
{
    fSmallAngleS_PipboyQuestData = DEG_1_PipboyQuestData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyQuestData

// @f4 0x142a92470
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyQuestData {
extern float DEG_1_PipboyQuestData;
extern float fSmallAngleSpeedS_PipboyQuestData;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyQuestData()
{
    fSmallAngleSpeedS_PipboyQuestData = DEG_1_PipboyQuestData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyQuestData

// @f4 0x142a92490
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyQuestData {
extern float fBS2HkScaleSC_PipboyQuestData;
extern float vBS2HkScaleSC_PipboyQuestData;
extern float vBS2HkScaleSC_m128_f32_1_PipboyQuestData;
extern float vBS2HkScaleSC_m128_f32_2_PipboyQuestData;

void init_bhkConvert_vBS2HkScaleSC_PipboyQuestData()
{
	vBS2HkScaleSC_PipboyQuestData = fBS2HkScaleSC_PipboyQuestData;
	vBS2HkScaleSC_m128_f32_1_PipboyQuestData = fBS2HkScaleSC_PipboyQuestData;
	vBS2HkScaleSC_m128_f32_2_PipboyQuestData = fBS2HkScaleSC_PipboyQuestData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyQuestData

// @f4 0x142a924c0
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyQuestData {
extern float fHk2BSScaleSC_PipboyQuestData;
extern float vHk2BSScaleSC_PipboyQuestData;
extern float vHk2BSScaleSC_m128_f32_1_PipboyQuestData;
extern float vHk2BSScaleSC_m128_f32_2_PipboyQuestData;

void init_bhkConvert_vHk2BSScaleSC_PipboyQuestData()
{
	vHk2BSScaleSC_PipboyQuestData = fHk2BSScaleSC_PipboyQuestData;
	vHk2BSScaleSC_m128_f32_1_PipboyQuestData = fHk2BSScaleSC_PipboyQuestData;
	vHk2BSScaleSC_m128_f32_2_PipboyQuestData = fHk2BSScaleSC_PipboyQuestData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyQuestData

// @f4 0x142bd3c30
namespace ns_atexit_PipboyQuestData_ActiveKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_ActiveKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyQuestData_ActiveKeySC() { BSFixedString_dtor(&PipboyQuestData_ActiveKeySC); }
}   // namespace ns_atexit_PipboyQuestData_ActiveKeySC

// @f4 0x142bd3c40
namespace ns_atexit_PipboyQuestData_CompleteKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_CompleteKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyQuestData_CompleteKeySC() { BSFixedString_dtor(&PipboyQuestData_CompleteKeySC); }
}   // namespace ns_atexit_PipboyQuestData_CompleteKeySC

// @f4 0x142bd3c50
namespace ns_atexit_PipboyQuestData_DescriptionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_DescriptionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyQuestData_DescriptionKeySC() { BSFixedString_dtor(&PipboyQuestData_DescriptionKeySC); }
}   // namespace ns_atexit_PipboyQuestData_DescriptionKeySC

// @f4 0x142bd3c60
namespace ns_atexit_PipboyQuestData_EnableKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_EnableKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyQuestData_EnableKeySC() { BSFixedString_dtor(&PipboyQuestData_EnableKeySC); }
}   // namespace ns_atexit_PipboyQuestData_EnableKeySC

// @f4 0x142bd3c70
namespace ns_atexit_PipboyQuestData_FailedKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_FailedKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyQuestData_FailedKeySC() { BSFixedString_dtor(&PipboyQuestData_FailedKeySC); }
}   // namespace ns_atexit_PipboyQuestData_FailedKeySC

// @f4 0x142bd3c80
namespace ns_atexit_PipboyQuestData_FormIDKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_FormIDKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyQuestData_FormIDKeySC() { BSFixedString_dtor(&PipboyQuestData_FormIDKeySC); }
}   // namespace ns_atexit_PipboyQuestData_FormIDKeySC

// @f4 0x142bd3c90
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyQuestData {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyQuestData()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyQuestData

// @f4 0x142bd3cf0
namespace ns_atexit_PipboyQuestData_InstanceKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_InstanceKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyQuestData_InstanceKeySC() { BSFixedString_dtor(&PipboyQuestData_InstanceKeySC); }
}   // namespace ns_atexit_PipboyQuestData_InstanceKeySC

// @f4 0x142bd3d30
namespace ns_atexit_PipboyQuestData_ObjectiveArrayKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_ObjectiveArrayKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyQuestData_ObjectiveArrayKeySC() { BSFixedString_dtor(&PipboyQuestData_ObjectiveArrayKeySC); }
}   // namespace ns_atexit_PipboyQuestData_ObjectiveArrayKeySC

// @f4 0x142bd3d40
namespace ns_atexit_PipboyQuestData_ObjectiveOrKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_ObjectiveOrKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyQuestData_ObjectiveOrKeySC() { BSFixedString_dtor(&PipboyQuestData_ObjectiveOrKeySC); }
}   // namespace ns_atexit_PipboyQuestData_ObjectiveOrKeySC

// @f4 0x142bd3d50
namespace ns_atexit_PipboyQuestData_SWFFileKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_SWFFileKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyQuestData_SWFFileKeySC() { BSFixedString_dtor(&PipboyQuestData_SWFFileKeySC); }
}   // namespace ns_atexit_PipboyQuestData_SWFFileKeySC

// @f4 0x142bd3d60
namespace ns_atexit_PipboyQuestData_SortValKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_SortValKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyQuestData_SortValKeySC() { BSFixedString_dtor(&PipboyQuestData_SortValKeySC); }
}   // namespace ns_atexit_PipboyQuestData_SortValKeySC

// @f4 0x142bd3d70
namespace ns_atexit_PipboyQuestData_TargetIDKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_TargetIDKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyQuestData_TargetIDKeySC() { BSFixedString_dtor(&PipboyQuestData_TargetIDKeySC); }
}   // namespace ns_atexit_PipboyQuestData_TargetIDKeySC

// @f4 0x142bd3d80
namespace ns_atexit_PipboyQuestData_TextKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_TextKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyQuestData_TextKeySC() { BSFixedString_dtor(&PipboyQuestData_TextKeySC); }
}   // namespace ns_atexit_PipboyQuestData_TextKeySC

// @f4 0x142bd3d90
namespace ns_atexit_PipboyQuestData_TypeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyQuestData_TypeKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyQuestData_TypeKeySC() { BSFixedString_dtor(&PipboyQuestData_TypeKeySC); }
}   // namespace ns_atexit_PipboyQuestData_TypeKeySC
