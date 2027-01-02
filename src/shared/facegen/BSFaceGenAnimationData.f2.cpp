// Functions of shared/facegen/BSFaceGenAnimationData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSFixedString.h"
#include <math.h>
#include <string.h>
#include "SEX.h"
#include "types/LipSynchAnim.h"

// @f4 0x140667e50  shared/facegen/BSFaceGenAnimationData.cpp:611
struct LipResourceEntry {
  unsigned NameID[3];
  volatile unsigned Ctrl;
  void *pStream;
  LipResourceEntry *pNext;
  LipSynchAnim *Data;
};
struct LipResourceHandle {
  LipResourceEntry *pEntry;
  bool IsReady() const {
    if (!pEntry)
      return false;
    unsigned state = pEntry->Ctrl & 0x70000000;
    return state == 0x30000000 || state == 0x40000000;
  }
  LipSynchAnim *operator->() const { return pEntry->Data; }
};
namespace FaceEmotionalIdles {
struct InstanceData {
  unsigned uiInstanceHandle;
};
enum TransitionRequestResult { TransitionQueuedSuccessfully };
TransitionRequestResult TransitionToState(const BSFixedString &arState,
                                          const InstanceData &arData,
                                          float afTransitionTime) throw();
}
namespace BSFaceGenAnimationUtils {
struct UpdateChannelsFromLipFile {
  const LipResourceHandle &hLip;
  BSSoundHandle hSound;
  float *pSpeechChannelData;
  float *pEmotionalData;
  unsigned uiNumChannels;
  float fCurrentTime;
  const float fBlendInTime;
  const float fBlendOutTime;
  SEX eSex;
};
enum UpdateFromLipResult { LipFileNotAvailable = -1, ChannelsChanged, ChannelsUnchanged };
UpdateFromLipResult UpdateChannelsFromLip(UpdateChannelsFromLipFile &arData,
                                          float afDeltaTime,
                                          const FaceEmotionalIdles::InstanceData &arEmotionalData) throw();
}
class BSAudio {
public:
  char pad[0x20c];
  unsigned uiFlags;
  bool QSoundIgnoresLip() const { return ((uiFlags >> 5) & 1) != 0; }
};
extern BSAudio &BSAudioManager_QInstance() throw();
extern float fBlendInTimeAtStartOfLine_uValue_str, fBlendOutTimeAtEndOfLine_uValue_str, fAllowedBlendLipMorphOutSpeedPerSecond_uValue_str, fDefaultEmotionTransitionTime_uValue_str;

class BSFaceGenAnimationData {
public:
  enum LIP_SYNC_STATE { LIP_SYNC_STATE_NONE = 0, LIP_SYNC_STATE_PLAYING = 1, LIP_SYNC_STATE_ENDING = 2, LIP_SYNC_STATE_NO_LIP = 3 };
  char NiExtraData[0x18];
  float CurrentMorphData[54];
  float CurrentSpeechMorphData[54];
  float CurrentEmotionalStateData[54];
  float fCurrentSpeechTime;
  FaceEmotionalIdles::InstanceData EmotionalIdleHandle;
  unsigned eBlinkState;
  float fBlinkTime;
  float fLidsFollowingEyes;
  char AnimLock[0xc];
  LipResourceHandle hLipSynchAnim;
  BSSoundHandle hCurrentSound;
  BSFixedString sExpression;
  bool bChangedLastUpdate;
  bool bMustUpdate;
  bool bDoNotUpdateNextTime;
  bool bDead;
  SEX eSex;
  LIP_SYNC_STATE ucLipSynchState;

protected:
  bool UpdateMorphsFromLip(float afDeltaTime);
};

// src: PC_PDB_2019 0x140667e50
bool BSFaceGenAnimationData::UpdateMorphsFromLip(float afDeltaTime) {
  float *pEmotionalData = 0;
  if (hLipSynchAnim.IsReady() && !hLipSynchAnim->IsOldVersion())
    pEmotionalData = CurrentEmotionalStateData;
  BSFaceGenAnimationUtils::UpdateChannelsFromLipFile data = {
      hLipSynchAnim,  hCurrentSound,       CurrentSpeechMorphData,
      pEmotionalData, 54,                  fCurrentSpeechTime,
      fBlendInTimeAtStartOfLine_uValue_str,  fBlendOutTimeAtEndOfLine_uValue_str,       eSex};
  BSFaceGenAnimationUtils::UpdateFromLipResult result =
      BSFaceGenAnimationUtils::UpdateChannelsFromLip(data, afDeltaTime, EmotionalIdleHandle);
  bool bChanged;
  float *pcspRaw = CurrentSpeechMorphData;
  if (result == BSFaceGenAnimationUtils::ChannelsChanged || BSAudioManager_QInstance().QSoundIgnoresLip()) {
    fCurrentSpeechTime = data.fCurrentTime;
    bChanged = true;
  } else {
    bChanged = false;
  }
  if (result == BSFaceGenAnimationUtils::LipFileNotAvailable) {
    if (ucLipSynchState == LIP_SYNC_STATE_ENDING) {
      float fDecay = fAllowedBlendLipMorphOutSpeedPerSecond_uValue_str * afDeltaTime;
      bool bAny = false;
      for (unsigned i = 0; i < 54; ++i) {
        float fValue = pcspRaw[i];
        bAny = bAny || fValue != 0.0f;
        if (fabsf(fValue) < fDecay)
          pcspRaw[i] = 0.0f;
        else
          pcspRaw[i] = fValue > 0.0f ? fValue - fDecay : fValue + fDecay;
      }
      if (!bAny) {
        ucLipSynchState = LIP_SYNC_STATE_NO_LIP;
        FaceEmotionalIdles::TransitionToState(sExpression, EmotionalIdleHandle, fDefaultEmotionTransitionTime_uValue_str);
      }
      bChanged = bAny;
    } else {
      for (unsigned i = 0; i < 54; ++i) {
        bChanged = CurrentMorphData[i] != pcspRaw[i];
        if (bChanged)
          i = 54;
      }
    }
  }
  return bChanged;
}

// @f4 0x140669840  shared/facegen/BSFaceGenAnimationData.cpp:443
namespace ns_BlendOutLipFile {
// src: PC_PDB_2019 0x140669840
namespace
{
    bool BlendOutLipFile(float afBlendOutTime, float afCurrentTimeAfterBlendOutStarts, float* apModify, unsigned int auiNumValues)
    {
        if (afCurrentTimeAfterBlendOutStarts < afBlendOutTime)
        {
            float fscale = 1.0f - afCurrentTimeAfterBlendOutStarts / afBlendOutTime;
            for (unsigned int i = 0; i < auiNumValues; i++)
                apModify[i] *= fscale;
        }
        else
        {
            memset(apModify, 0, auiNumValues * sizeof(float));
        }
        return true;
    }
}
}   // namespace ns_BlendOutLipFile
