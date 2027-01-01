// Functions of bsaudio/xaudio2/BSXAudio2AudioEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "enums/XAPO_BUFFER_FLAGS.h"

// @f4 0x141b04da0  bsaudio/xaudio2/BSXAudio2AudioEffect.cpp:67
struct XAPO_PROCESS_BUFFER_PARAMETERS {
  float *pBuffer;
  unsigned BufferFlags;
  unsigned ValidFrameCount;
};

struct BSOverdrive_XAPO {
  void *effectState[6];
  unsigned uiChannelCount;
  float fInputGain, fOutputGain, fLowThreshold, fHighThreshold, fInverseThresholdDelta, fThresholdRatio;
  void Process(unsigned inputs, const XAPO_PROCESS_BUFFER_PARAMETERS *input, unsigned outputs,
               XAPO_PROCESS_BUFFER_PARAMETERS *output, int enabled);
};

// src: RTTI BSOverdrive_XAPO and its XAPO processing slot
void BSOverdrive_XAPO::Process(unsigned auiInputParamCount, const XAPO_PROCESS_BUFFER_PARAMETERS *apInputParams,
                               unsigned auiOutputParamCount, XAPO_PROCESS_BUFFER_PARAMETERS *apOutputParams,
                               int abIsEnabled) {
  if (!abIsEnabled || !auiInputParamCount || !apInputParams || apInputParams->BufferFlags != XAPO_BUFFER_VALID)
    return;
  float *pdata = apInputParams->pBuffer;
  unsigned uisampleCount = apInputParams->ValidFrameCount * uiChannelCount;
  for (unsigned ui = 0; ui < uisampleCount; ++ui, ++pdata) {
    float &current = *pdata;
    float x = *pdata; x *= fInputGain;
    float magnitude = fabsf(x);
    float y;
    if (magnitude < fLowThreshold) {
      y = x * fThresholdRatio;
    } else if (magnitude > fHighThreshold) {
      y = x < 0.0f ? -1.0f : 1.0f;
    } else {
      magnitude -= fLowThreshold;
      float curve = (magnitude * fInverseThresholdDelta - 2.0f) * magnitude - fHighThreshold;
      y = x < 0.0f ? curve : -curve;
    }
    current = y * fOutputGain;
  }
}
