// Functions of bsaudio/xaudio2/BSXAudio2AudioEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141b04da0
namespace ns_BSOverdrive_XAPO_Process {
struct ProcessBuffer {
  float *samples;
  unsigned flags;
  unsigned frames;
};

struct BSOverdrive_XAPO {
  void *effectState[6];
  unsigned channels;
  float inputGain, outputGain, lower, upper, curvature, linearGain;
  void Process(unsigned inputs, const ProcessBuffer *input, unsigned outputs,
               ProcessBuffer *output, int enabled);
};

// src: RTTI BSOverdrive_XAPO and its XAPO processing slot
void BSOverdrive_XAPO::Process(unsigned inputs, const ProcessBuffer *input,
                               unsigned outputs, ProcessBuffer *output,
                               int enabled) {
  if (!enabled || !inputs || !input || input->flags != 1)
    return;
  float *sample = input->samples;
  unsigned count = input->frames * channels;
  for (unsigned i = 0; i < count; ++i, ++sample) {
    float &current = *sample;
    float x = *sample; x *= inputGain;
    float magnitude = fabsf(x);
    float y;
    if (magnitude < lower) {
      y = x * linearGain;
    } else if (magnitude > upper) {
      y = x < 0.0f ? -1.0f : 1.0f;
    } else {
      magnitude -= lower;
      float curve = (magnitude * curvature - 2.0f) * magnitude - upper;
      y = x < 0.0f ? curve : -curve;
    }
    current = y * outputGain;
  }
}
}   // namespace ns_BSOverdrive_XAPO_Process
