// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"

// @f4 0x140dbe170
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Actor_ProcessEvent_Actor_5 {
#define NIPOINT3_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
extern void BSFixedString_ctor_void(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
struct ActionEventName : BSFixedString {
  ActionEventName() throw() { BSFixedString_ctor_void(this); }
  ~ActionEventName() throw() { BSFixedString_dtor(this); }
};
class TESIdleForm;
class BGSAction;
class TESObjectREFR;

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value = 0) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  ActionEventName AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
public:
  char formData[32];
  BGSAction *objects[394];
};
extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();

enum BSEventNotifyControl { kContinue };
template <class T> class BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class NiAVObject;
class TESObjectCELL : public TESForm { public: bool Flag(unsigned bit) const { return (iFormFlags >> bit) & 1; } };
class TESObjectREFR : public TESForm {
public:
  char referenceBases[0xb8 - sizeof(TESForm)];
  TESObjectCELL* pParentCell;
  char rotation[16];
  NiPoint3 Location;
  char referenceState[0x110 - 0xdc];
  struct Methods {
    void* formMethods[140];
    NiAVObject* (*Get3D)(TESObjectREFR*);
  };
  NiAVObject* Get3D() { return (*reinterpret_cast<Methods**>(this))->Get3D(this); }
};
class MagicTarget {
  public:
  virtual ~MagicTarget();
  char magicData[0x18 - 8];
};
class ActorState {
  public:
  virtual ~ActorState();
  char movementState[0x10 - 8];
};
class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent { public: const NiPoint3 PosNiC; };
class hknpCharacterContext {};
class bhkCharacterController {
public:
  char controllerState[0x160];
  hkVector4f OutVelocity;
  char movementState[0x2a0 - 0x170];
  hknpCharacterContext Context;
  char contextState[0x300 - 0x2a1];
  unsigned iFlags;
  bool Flag(unsigned bit) const { return (iFlags >> bit) & 1; }
  char airState[0x442 - 0x304];
  bool bInAirPreMove;
  float GetFallDistance() const;
};
class AIProcess { public: bhkCharacterController* GetCharController(); };
class TESRace {
public:
  char raceData[0x1a0];
  unsigned uiFlags;
  bool Flag(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent> {
public:
  char processState[0x300 - 0x158];
  AIProcess* pCurrentProcess;
  char actorData[0x418 - 0x308];
  TESRace* pRace;
  bhkCharacterController* GetCharController() const { return pCurrentProcess ? pCurrentProcess->GetCharController() : 0; }
  bool DoDamage(float, Actor*);
protected:
  virtual BSEventNotifyControl ProcessEvent(const bhkCharacterMoveFinishEvent&, BSTEventSource<bhkCharacterMoveFinishEvent>*);
};
extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_16_Actor[4];
extern float fHk2BSScaleSC_Actor, fHardLandingDamageThreshold_uValue_str, fFallLegDamageMult_uValue_str;
extern unsigned iFallLegDamageChance_uValue_str;
extern Actor* TESObjectREFR_pPlayerRefr;
class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  BSSoundHandle() : iSoundID(-1), bAssumeSuccess(false), eState(0) {}
  bool Play();
};
class BSAudioManager {
public:
  float GetListenerDistance(const NiPoint3&) const;
};
class BSAudio : public BSAudioManager {};
class ActorValueInfo;
class ActorValue {
public:
  char values[0x128];
  ActorValueInfo* pLEFT_MOBILITY_CONDITION;
  char mobilityValues[0x208-0x130];
  ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
};
class TaskQueueInterface;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern int hknpCharacterContext_getState(hknpCharacterContext const *self);
namespace Workshop { bool IsNewWorkshopItem(TESObjectREFR&); }
namespace FootIKUtils { void SetPositionUsingCastResults(Actor&, const NiPoint3&); }
extern float CalcFallingDamage(class Actor & arActor, float afFallDistance, float afMinFallHeightMult);
namespace TESObjectREFR_Events { void SendOnPlayerFallLongDistance(float); }
extern class BSAudio & BSAudioManager_QInstance();
extern void BSAudioManager_GetSoundHandleByName(BSAudioManager *self, class BSSoundHandle & arHandle, char const * apSoundName, float afDistance, unsigned int auiUsageFlags, void * apData);
namespace BSRandom { int Int(int, int); }
extern class ActorValue & BSTSingletonImplicit_ActorValue_QInstance();
extern void Actor_ModActorValue_ACTOR_VALUE_MODIFIER_ActorValueInfo_float_Actor(Actor *self, int aeModifier, class ActorValueInfo const & arInfo, float afDelta, class Actor * apSource);
extern void TaskQueueInterface_QueueActorTriggerPain(TaskQueueInterface *self, class Actor * apActor, bool abVoice, bool abBlur);

inline float VerticalVelocity(const bhkCharacterController& controller) {
  __m128 height = _mm_and_ps(_mm_load_ps(hkVector4fComparison_maskToComparison_16_Actor), controller.OutVelocity.m_quad);
  height = _mm_or_ps(_mm_shuffle_ps(height, height, 0x4e), height);
  return _mm_cvtss_f32(_mm_or_ps(_mm_shuffle_ps(height, height, 0xb1), height)) * fHk2BSScaleSC_Actor;
}
// src: PC_PDB_2019 0x140dbe170
BSEventNotifyControl Actor::ProcessEvent(const bhkCharacterMoveFinishEvent& arEventC,
                                         BSTEventSource<bhkCharacterMoveFinishEvent>*) {
  if (Get3D() && pParentCell) {
    bhkCharacterController* controller = GetCharController();
    if (controller && controller->bInAirPreMove &&
        (hknpCharacterContext_getState(&controller->Context) == 2 || hknpCharacterContext_getState(&controller->Context) == 1) &&
        VerticalVelocity(*controller) < 0) {
      BGSDefaultObjectManager& defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
      TESActionData actionData(ActionInput::Normal, this, defaults.objects[45], 0, ActionInput::Data());
      actionData.DoIt();
    }
    if (!Workshop::IsNewWorkshopItem(*this)) FootIKUtils::SetPositionUsingCastResults(*this, arEventC.PosNiC);
    if (controller && controller->Flag(7)) {
      if (!pRace->Flag(7) && !(pParentCell && pParentCell->Flag(4))) {
        float damage = CalcFallingDamage(*this, controller->GetFallDistance(), 1.0f);
        if (damage > 0.0f) {
          DoDamage(damage, 0);
          if (this == TESObjectREFR_pPlayerRefr) {
            TESObjectREFR_Events::SendOnPlayerFallLongDistance(damage);
            float distance = BSAudioManager_QInstance().GetListenerDistance(Location);
            BSSoundHandle fallHandle;
            if (!(fHardLandingDamageThreshold_uValue_str >= damage))
              BSAudioManager_GetSoundHandleByName(&BSAudioManager_QInstance(), fallHandle, "FSTLandHardHeavy", distance, 0x12, 0);
            else
              BSAudioManager_GetSoundHandleByName(&BSAudioManager_QInstance(), fallHandle, "FSTLandHardLight", distance, 0x12, 0);
            fallHandle.Play();
          }
          float limbDamage = fFallLegDamageMult_uValue_str * damage;
          if (static_cast<unsigned>(BSRandom::Int(0, 100)) < iFallLegDamageChance_uValue_str) {
            ActorValueInfo& leg = *BSTSingletonImplicit_ActorValue_QInstance().pLEFT_MOBILITY_CONDITION;
            Actor_ModActorValue_ACTOR_VALUE_MODIFIER_ActorValueInfo_float_Actor(this, 2, leg, -limbDamage, this);
          }
          if (static_cast<unsigned>(BSRandom::Int(0, 100)) < iFallLegDamageChance_uValue_str) {
            ActorValueInfo& leg = *BSTSingletonImplicit_ActorValue_QInstance().pRIGHT_MOBILITY_CONDITION;
            Actor_ModActorValue_ACTOR_VALUE_MODIFIER_ActorValueInfo_float_Actor(this, 2, leg, -limbDamage, this);
          }
          TaskQueueInterface_QueueActorTriggerPain(TaskQueueInterface_pInstance, this, true, true);
        }
      }
      controller->iFlags &= ~0x80;
    }
  }
  return kContinue;
}
}   // namespace ns_Actor_ProcessEvent_Actor_5
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
