// Functions of shared/tesforms/character/BGSSceneActionRadio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <intrin.h>
#include "Actor.h"
#include "BSPointerHandle.h"
#include "types/BGSKeyword.h"
#include "types/BGSSoundOutput.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/ExtraSayToTopicInfo.h"
#include "shared/HandleManager.h"
#include "types/TESTopic.h"

// @f4 0x1402c77e0  shared/tesforms/character/BGSSceneActionRadio.cpp:285
namespace ns_BGSSceneActionRadio_UpdateAction {
class BGSScene;
class ExtraDataList;
class MenuTopicManager;
class TESObjectREFR;
class TESQuest;

extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

class TESQuest {
public:
  ObjectHandle GetAliasedRef(unsigned) const throw();
};
class TESForm {
public:
  bool TestFormFlag(unsigned bit) const { return (formFlags >> bit) & 1; }
  virtual ~TESForm();
  char formData[8];
  unsigned formFlags, formID;
  unsigned short inGameFlags;
  unsigned char formType;
  char tail[5];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void release() throw() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x100 - 0x30];
  ExtraDataList *spExtraList;
};
class BGSScene : public TESForm {
public:
  char sceneData[0xa8 - 0x20];
  TESQuest *pParentQuest;
  BGSScene *pTemplateScene;
  unsigned uiFlags;
  bool flag(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
class MenuTopicManager {
public:
  char dialogueState[0xa48];
  BSSoundHandle dialogueSound;
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() throw() : m_pObject(0) {}
  explicit NiPointer(ObjectHandle &h) throw();
  void Set(T *value) throw() {
      if (m_pObject != value) {
          T *old = m_pObject;
          if (value)
              _InterlockedIncrement(&value->refCount);
          m_pObject = value;
          if (old)
              old->release();
      }
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->release();
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(H &h, NiPointer<T> &out) throw()
  {
      const unsigned int bits = h.value;
      if (bits)
      {
          const unsigned int index = bits & 0x1fffff;
          const unsigned int age = bits & 0x3e00000;
          HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
          out.Set(static_cast<T*>(entry.object));
          if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age || (static_cast<unsigned int>(out.m_pObject->refCount) >> 11) != index)
          {
              h.value = 0;
              out.Set(0);
          }
      }
      else
      {
          out.Set(0);
      }
      return out.m_pObject != 0;
  }
};

template <class T> NiPointer<T>::NiPointer(ObjectHandle &h) throw() : m_pObject(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}
extern unsigned hPlayer;
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern MenuTopicManager *pPlayer;
extern float appTimer_fDelta;
extern bool RadioManager_GetIsAnyoneListening(class TESObjectREFR &arTransmitterRef) throw();
extern bool RadioManager_GetIsSceneSoundPlayingNow(unsigned int auiSceneID,
                          class TESObjectREFR &arTransmitterRef) throw();
extern unsigned int
RadioManager_GetSceneSoundID(unsigned int auiSceneID,
              class TESObjectREFR &arTransmitterRef) throw();
extern unsigned int RadioManager_RadioSound(unsigned int auiSceneID,
                                  class TESObjectREFR &arTransmitterRef,
                                  class BGSSoundDescriptorForm &arSound,
                                  float afDurationRemaining) throw();
extern void RadioManager_GetSceneSoundState(unsigned int auiSceneID,
                          class TESObjectREFR &arTransmitterRef,
                          bool &arbHasSoundToPlay, bool &arbPaused) throw();
extern unsigned __int64
RadioManager_GetSceneSoundDuration(unsigned int auiSceneID,
              class TESObjectREFR &arTransmitterRef) throw();
extern unsigned int BSSoundHandle_IsValid(BSSoundHandle const *self) throw();
extern class ExtraSayToTopicInfo *
ExtraDataList_GetSayToExtra(ExtraDataList const *self) throw();
extern void TESObjectREFR_UpdateSoundCallBack(TESObjectREFR *self, bool abEndSceneAction) throw();
class BGSSceneAction {
public:
  bool FlagClear(unsigned bit) const { return ((~(iFlags >> bit)) & 1) != 0; }
  bool TestFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
  virtual ~BGSSceneAction();
  virtual bool Load(class TESFile *);
  virtual void InitItem(BGSScene *);
  virtual void OnDelete();
  virtual void ClearData();
  virtual void Copy(BGSSceneAction *);
  virtual bool QIsLooping() const;
  virtual bool QFaceHeadTrackTarget(const BGSScene *) const;
  virtual int GetActionType() const;
  virtual bool QActionCanEnd() const;
  virtual bool IsPackageActive(BGSScene *, class TESPackage *, Actor *) const;
  virtual void LoadGame(BGSScene *, class BGSLoadFormBuffer *);
  virtual void SaveGame(class BGSSaveFormBuffer *);
  virtual void Revert(class BGSLoadFormBuffer *);
  virtual void InitLoadGame(BGSScene *, class BGSLoadFormBuffer *);
  virtual void ResetActionData(BGSScene *);
  virtual void SetInput();
  virtual float GetActionPercentDone(const BGSScene *);
  virtual void StartAction(BGSScene *);
  virtual void EndAction(BGSScene *) throw();
  unsigned iActorID;
  unsigned short iStartPhase, iEndPhase;
  unsigned iFlags;
  unsigned char bActive : 1;
  unsigned char bActionComplete : 1;
  unsigned iUniqueID;
};

class BGSSceneActionRadio : public BGSSceneAction {
public:
  TESTopic *pTopic;
  BGSSoundDescriptorForm *pSound;
  BGSSoundOutput *pOutputModel;
  BGSKeyword *pSubtypeKeyword;
  BGSSoundDescriptorForm *pTopicSound;
  float fSoundDuration;
  unsigned uiSoundID;
  bool bSoundDone;
  TESTopic *pCurrentTopic;
  float fFailTimer;
  virtual void UpdateAction(BGSScene *) throw();
};
// src: PC_PDB_2019 0x1402c77e0
void BGSSceneActionRadio::UpdateAction(BGSScene *apParentScene) throw() {
  ObjectHandle hquestRef = apParentScene->pParentQuest->GetAliasedRef(iActorID);
  NiPointer<TESObjectREFR> spref(hquestRef);
  TESObjectREFR *ref = spref.m_pObject;
  if (hquestRef.value == hPlayer || (ref && RadioManager_GetIsAnyoneListening(*ref))) {
    if (!apParentScene->flag(7)) {
      BGSSoundDescriptorForm *psound = pSound ? pSound : pTopicSound;
      if (ref && psound && !bSoundDone &&
          (!RadioManager_GetIsSceneSoundPlayingNow(apParentScene->formID, *ref) ||
           RadioManager_GetSceneSoundID(apParentScene->formID, *ref) != uiSoundID))
        RadioManager_RadioSound(apParentScene->formID, *ref, *psound, fSoundDuration);
      else {
        bSoundDone = true;
        EndAction(apParentScene);
        return;
      }
    }
    apParentScene->uiFlags |= 128;
  } else
    apParentScene->uiFlags &= ~128u;
  if ((ref && ref == TESObjectREFR_pPlayerRefr) ||
      (!bSoundDone && (pSound || pTopicSound))) {
    if (fSoundDuration > 0.0f) {
      bool bplaying = false, bpaused = false;
      RadioManager_GetSceneSoundState(apParentScene->formID, *ref, bplaying, bpaused);
      if (!bpaused)
        fSoundDuration -= appTimer_fDelta;
      if (apParentScene->flag(7) && !bplaying)
        fSoundDuration = 0.0f;
    } else if (fSoundDuration == -1.0f) {
      if (RadioManager_GetIsSceneSoundPlayingNow(apParentScene->formID, *ref))
        fSoundDuration =
            float(RadioManager_GetSceneSoundDuration(apParentScene->formID, *ref)) * 0.001f;
      else if (fFailTimer > 1.0f && !static_cast<unsigned char>(BSSoundHandle_IsValid(
                                        &pPlayer->dialogueSound)))
        fSoundDuration = 0.0f;
      else
        fFailTimer += appTimer_fDelta;
    } else {
      bSoundDone = true;
      if (!TestFlag(14) || !pTopic)
        EndAction(apParentScene);
    }
  } else if (!TestFlag(10) && (!pTopic || pTopic->uiNumTopicInfos < 1)) {
    bSoundDone = true;
    EndAction(apParentScene);
  }
  if (ref &&
      !static_cast<unsigned char>(
          BSSoundHandle_IsValid(&pPlayer->dialogueSound)) &&
      (uiSoundID == ~0u || bSoundDone)) {
    if (ExtraDataList_GetSayToExtra(ref->spExtraList))
      TESObjectREFR_UpdateSoundCallBack(ref, true);
    else
      EndAction(apParentScene);
  }
}
}   // namespace ns_BGSSceneActionRadio_UpdateAction
