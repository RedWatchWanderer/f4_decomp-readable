// Functions of game/magic/MagicTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "NiAVObject.h"
#include "shared/BGSLocalizedString.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/EffectItem.h"
#include "types/TESFullName.h"

// @f4 0x140c6cd10  game/magic/MagicTarget.cpp:1429
#pragma push_macro("GetFormByNumericID")
class Actor;
class TESBoundObject : public TESForm {
public:
  char boundsAndModel[0x48];
};
class MagicItem : public TESBoundObject, public TESFullName {
public:
  EffectItem *GetUsageMonitorEffect();
};
class AlchemyItem : public MagicItem {
public:
  char itemComponents[0x138];
  MagicItem *pAddictionItem;
  float fAddictionChance;
  MagicItem *GetAddiction(float &chance) const {
    chance = fAddictionChance;
    return pAddictionItem;
  }
  BGSSoundDescriptorForm* pConsumptionSound;
  BGSLocalizedString strAddictionName;
};
class MagicTarget {
public:
  virtual ~MagicTarget();
  struct AddTargetData;
  virtual bool AddTarget(AddTargetData &);
  virtual class TESObjectREFR *GetTargetStatsObject();
  virtual bool MagicTargetIsActor();
  void *pPostUpdateDispelList;
  unsigned char ucFlags;
  bool CheckAddiction(AlchemyItem *) throw();
  float GetUsageMonitorEffectMagnitude(MagicItem *);
  bool IsAddicted(AlchemyItem *);
  void EvaluateSpellConditions();
  void Dispel(EffectItem *, MagicItem *, Actor *, bool);
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long uiRefCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    TBO_InstanceData *ptr = spInstanceData;
    if (ptr && !_InterlockedDecrement(&ptr->uiRefCount))
      delete ptr;
  }
};
class MagicCaster {
public:
  void CastAddiction(MagicItem *, bool);
};
template <int Index, int Age> class BSUntypedPointerHandle {
public:
  unsigned bits;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(const BSPointerHandle &other) { this->bits = other.bits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class Actor : public TESObjectREFR, public MagicTarget {
public:
  ActorHandle GetActorHandle();
  struct Methods {
    void *preceding[124];
    MagicCaster *(*GetMagicCaster)(Actor *, unsigned);
  };
  MagicCaster *GetCaster(unsigned source) {
    return (*reinterpret_cast<Methods **>(this))->GetMagicCaster(this, source);
  }
};
class TaskQueueInterface {
public:
  void QueueSetDisplacementSpell(ActorHandle, AlchemyItem *);
};
extern Actor *TESObjectREFR_pPlayerRefr;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern float fAddictionUsageMonitorThreshold_uValue_str;
extern const char *sChemsAddicted_uValue_str;
class TESImageSpaceModifier : public TESForm {};
namespace PlayerAddicted {
void NotifyOfPlayerAddicted(const AlchemyItem *);
}
class ImageSpaceModifierInstanceForm {
public:
  static ImageSpaceModifierInstanceForm *Trigger(TESImageSpaceModifier *, float,
                                                 NiAVObject *);
};
#define GetFormByNumericID TESForm_GetFormByNumericID
extern TESForm *GetFormByNumericID(unsigned);
namespace SendHUDMessage {
void ShowHUDMessage(const char *, const char *, bool, bool);
}
namespace UIUtils {
void PlayMenuSound(const char *);
}
namespace BSRandom {
unsigned UnsignedInt(unsigned);
}
class BGSEntryPoint {
public:
  enum ENTRY_POINT { MODIFY_ADDICTION_CHANCE = 11 };
  static bool HandleEntryPoint(ENTRY_POINT, Actor *, ...);
};
extern int BSsprintf(char *, size_t, const char *, ...);

// src: PC_PDB_2019 0x140c6cd10
bool MagicTarget::CheckAddiction(AlchemyItem *apSpell) throw() {
  float faddictionChance;
  if (!apSpell || !apSpell->GetAddiction(faddictionChance) || !faddictionChance)
    return false;
  Actor *pactor = MagicTargetIsActor() ? static_cast<Actor *>(this) : 0;
  if (!pactor)
    return false;
  EffectItem *pusageMonitor = apSpell->GetUsageMonitorEffect();
  if (pusageMonitor) {
    float fusageMonitor = GetUsageMonitorEffectMagnitude(apSpell);
    if (fusageMonitor <= fAddictionUsageMonitorThreshold_uValue_str)
      return false;
    faddictionChance = (fusageMonitor - fAddictionUsageMonitorThreshold_uValue_str) * 0.01f;
  }
  BGSObjectInstance spellInstance(apSpell, 0);
  BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MODIFY_ADDICTION_CHANCE, pactor,
                                  &spellInstance, &faddictionChance);
  int idieRoll = BSRandom::UnsignedInt(~0u) % 100;
  if (faddictionChance * 100.0f <= idieRoll) {
    EvaluateSpellConditions();
    return false;
  }
  bool notify = pactor == TESObjectREFR_pPlayerRefr && !pactor->IsAddicted(apSpell);
  if (pusageMonitor)
    Dispel(pusageMonitor, apSpell, 0, false);
  MagicCaster *pcaster = pactor->GetCaster(3);
  if (pcaster)
    pcaster->CastAddiction(apSpell->pAddictionItem, false);
  TaskQueueInterface *queue = TaskQueueInterface_pInstance;
  queue->QueueSetDisplacementSpell(pactor->GetActorHandle(), apSpell);
  if (notify) {
    PlayerAddicted::NotifyOfPlayerAddicted(apSpell);
    ImageSpaceModifierInstanceForm::Trigger(
        dynamic_cast<TESImageSpaceModifier *>(GetFormByNumericID(0x19482)),
        1.0f, 0);
    char cbuffer[1024] = "";
    const char *paddictionName = apSpell->strAddictionName.QString();
    if (!paddictionName || !*paddictionName)
      paddictionName = apSpell->GetFullName();
    BSsprintf(cbuffer, sizeof(cbuffer), sChemsAddicted_uValue_str, paddictionName);
    SendHUDMessage::ShowHUDMessage(cbuffer, 0, true, true);
    UIUtils::PlayMenuSound("UIHealthChemsAddicted");
    return true;
  }
  return false;
}
#pragma pop_macro("GetFormByNumericID")
