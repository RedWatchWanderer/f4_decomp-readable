// Functions of shared/tesforms/character/BGSScene in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14058e050
namespace ns_BGSScene_SetSceneRandomDialoguePack {
class Actor;
class TESObjectREFR;
class TESObjectCELL;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() { value = 0; }
  BSPointerHandle(const BSPointerHandle &other) { value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class TESForm {
public:
  virtual ~TESForm() throw();
  char formData[8];
  unsigned formFlags, formID;
  char formState[2];
  unsigned char formType;
  char formEnd[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  struct Methods {
    void *formMethods[192];
    bool (*IsDead)(TESObjectREFR *, bool);
  };
  bool IsDead(bool notInProcess) {
    return (*reinterpret_cast<Methods **>(this))->IsDead(this, notInProcess);
  }
  char referenceState[0x88];
  TESObjectCELL *pParentCell;
  char rotation[16];
  NiPoint3 location;
  char referenceTail[0x110 - 0xdc];
  bool HasFormFlag(unsigned bit) const { return ((formFlags >> bit) & 1) != 0; }
};
class AIProcess {
public:
  void SetQueuedDialogueTarget(ActorHandle) throw();
};
class Actor : public TESObjectREFR {
public:
  char magicTarget[0x18];
  void *movement;
  char processState[0x300 - 0x130];
  AIProcess *pCurrentProcess;
  char runtime[0x43c - 0x308];
  unsigned dialogueFlags;
  ActorHandle GetActorHandle() throw();
};

class TESQuest {
public:
  ObjectHandle GetAliasedRef(unsigned) const throw();
};
class BGSScene;
struct ActorMethods {
  void *beforeScene[0x2e0 / 8];
  BGSScene *(*GetScene)(Actor *);
  void *before3D[(0x460 - 0x2e8) / 8];
  void *(*Get3D)(Actor *);
};
template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  T *begin() const { return empty() ? 0 : static_cast<T *>(data); }
  T *end() const { return empty() ? 0 : static_cast<T *>(data) + size; }
};
class BGSScene {
public:
  char formAndKeywords[0x28];
  unsigned m_uFlags;
  SceneArray<void *> PhasesA;
  SceneArray<unsigned> ActorsA, ActorFlagsA, ActorProgressionFlagsA;
  SceneArray<void *> ActionsA;
  TESQuest *pParentQuest;
  BGSScene *pTemplateScene;
  unsigned uiFlags;
  void *RepeatConditions;
  unsigned iSpeakerID, iCurrentActivePhase, iStartPhase;
  float fRandomSceneTimer;
  void SetSceneRandomDialoguePack();
};
extern SceneArray<unsigned> const &BGSScene_GetActors(BGSScene const *) throw();
struct RefPtr {
  TESObjectREFR *ptr;
  RefPtr(ObjectHandle const &h);
  ~RefPtr() {
    if (ptr)
      ptr->Release();
  }
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ObjectHandle const &, RefPtr &) throw();
inline RefPtr::RefPtr(const ObjectHandle &handle) : ptr(0) {
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this);
}
extern bool Actor_IsinDialogue(Actor *) throw();
extern bool AIProcess_ComputeCanInitiateDialogueWithNPC(const AIProcess *, Actor *, Actor *, bool) throw();
extern bool AIProcess_GetStartedConversation(const AIProcess *) throw();
extern bool bRandomscenerunning_BGSScene;
extern float fAnotherRandomSceneTimer_BGSScene, appTimer_fDelta, fAIWalkAwayTimerForConversation_uValue_str;

// src: PC_PDB_2019 0x14058e050
void BGSScene::SetSceneRandomDialoguePack() {
  if (!(static_cast<unsigned char>(m_uFlags >> 5) & 1))
    return;
  Actor *speaker = 0, *target = 0;
  bool valid = true;
  const SceneArray<unsigned> &actors =
      pTemplateScene ? BGSScene_GetActors(pTemplateScene) : ActorsA;
  for (auto it = actors.begin(), end = actors.end(); it != end; ++it) {
    if (*it != ~0u) {
      RefPtr ref(pParentQuest->GetAliasedRef(*it));
      if (ref.ptr) {
        Actor *actor =
            ref.ptr->formType == 0x41 ? static_cast<Actor *>(ref.ptr) : 0;
        if (actor) {
          if (!speaker)
            speaker = actor;
          else if (!target)
            target = actor;
        } else
          valid = false;
      }
    }
    if (!valid)
      break;
  }
  if (!bRandomscenerunning_BGSScene)
    fAnotherRandomSceneTimer_BGSScene -= appTimer_fDelta;
  if (!speaker || !target) {
    m_uFlags |= 1u << 20;
    return;
  }
  AIProcess *speakerProcess = speaker->pCurrentProcess;
  if (!speakerProcess || !target->pCurrentProcess || Actor_IsinDialogue(speaker) ||
      !speaker->pCurrentProcess ||
      !(*reinterpret_cast<ActorMethods **>(speaker))->Get3D(speaker)) {
    m_uFlags |= 1u << 20;
    return;
  }
  if (fAnotherRandomSceneTimer_BGSScene > 0.0f)
    return;
  if ((*reinterpret_cast<ActorMethods **>(speaker))->GetScene(speaker) ||
      (*reinterpret_cast<ActorMethods **>(target))->GetScene(target)) {
    if (fAnotherRandomSceneTimer_BGSScene <= 0.0f)
      fAnotherRandomSceneTimer_BGSScene = 1.0f;
    return;
  }
  if (!AIProcess_ComputeCanInitiateDialogueWithNPC(speaker->pCurrentProcess, target, speaker, false)) {
    m_uFlags |= 1u << 20;
    return;
  }
  if (speaker->pCurrentProcess && AIProcess_GetStartedConversation(speaker->pCurrentProcess)) {
    AIProcess *process = speaker->pCurrentProcess;
    process->SetQueuedDialogueTarget(target->GetActorHandle());
  } else if (AIProcess *process = target->pCurrentProcess)
    process->SetQueuedDialogueTarget(speaker->GetActorHandle());
  else
    m_uFlags |= 1u << 20;
  fRandomSceneTimer = fAIWalkAwayTimerForConversation_uValue_str;
  speaker->dialogueFlags |= 1;
  target->dialogueFlags |= 1;
}
}   // namespace ns_BGSScene_SetSceneRandomDialoguePack
