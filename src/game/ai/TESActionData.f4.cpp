// Functions of game/ai/TESActionData in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include <intrin.h>
#include "types/BGSAction.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"

// @f4 0x140f1e760  game/ai/TESActionData.cpp:58
class ActionQueue;
class ActorState;
class BGSAnimationSequencer;
namespace ns_TESActionData_CreateCopy {
class ActionInput {
public:
    virtual ~ActionInput();
    virtual ActorState* GetActorState() const;
    virtual ActionQueue* GetActionQueue() const;
    virtual BGSAnimationSequencer* GetAnimationSequencer() const;
protected:
    void CopyTo(ActionInput&) const;
public:
    TESObjectREFR* source;
    TESObjectREFR* target;
    BGSAction* action;
    uint64_t priority;
};
class TESIdleForm;
class ActionOutput {
public:
    BSFixedString animationEvent;
    BSFixedString targetAnimationEvent;
    int result;
    TESIdleForm* animationSequence;
    TESIdleForm* targetAnimationSequence;
    uint32_t sequenceIndex;
    void CopyTo(ActionOutput* output) const {
        output->animationEvent = animationEvent;
        output->result = result;
        uint32_t index = sequenceIndex;
        TESIdleForm* sequence = animationSequence;
        output->animationSequence = sequence;
        output->sequenceIndex = index;
    }
};
class BGSActionData : public ActionInput, public ActionOutput {
protected:
    BGSActionData();
public:
    virtual BGSActionData* CreateCopy() const;
    uint32_t flags;
};
class TESActionData : public BGSActionData {
public:
    virtual ActorState* GetActorState() const;
    virtual ActionQueue* GetActionQueue() const;
    virtual BGSAnimationSequencer* GetAnimationSequencer() const;
    virtual BGSActionData* CreateCopy() const;
};
// src: PC_PDB_2019 0x140f1e760
BGSActionData* TESActionData::CreateCopy() const {
    void* memory = MemoryManager::Instance().Allocate(sizeof(TESActionData), 0, false);
    TESActionData* copy = memory ? new (memory) TESActionData : 0;
    ActionInput::CopyTo(*copy);
    ActionOutput::CopyTo(copy);
    return copy;
}
}   // namespace ns_TESActionData_CreateCopy
