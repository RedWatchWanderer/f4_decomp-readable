// Functions of gamebryo/corelibs/nimain/NiTimeController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <float.h>
#include <math.h>
#include <cmath>
#include "NiObjectNET.h"
#include "NiObject.h"

// @f4 0x141ba6840  gamebryo/corelibs/nimain/NiTimeController.cpp:528
namespace ns_NiTimeController_IsEqual {
// Engine object-model types, declared with only what this translation unit needs.


class NiTimeController : public NiObject
{
public:
    unsigned short m_uFlags;            // NiTFlags<unsigned short, NiTimeController>
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext;         // NiPointer<NiTimeController>

    virtual bool IsEqual(NiObject* pkObject);
};

// Compares the object identity, the flags and the key timing range of two
// controllers; the target slot only has to agree on being set or not.
// src: PC_PDB_2019 0x141ba6840
bool NiTimeController::IsEqual(NiObject* pkObject)
{
    NiTimeController* pkOther = (NiTimeController*)pkObject;

    if (!NiObject::IsEqual(pkObject)
        || m_uFlags != pkOther->m_uFlags
        || m_fFrequency != pkOther->m_fFrequency
        || m_fPhase != pkOther->m_fPhase
        || m_fLoKeyTime != pkOther->m_fLoKeyTime
        || m_fHiKeyTime != pkOther->m_fHiKeyTime)
    {
        return false;
    }

    if (m_pkTarget && !pkOther->m_pkTarget)
        return false;
    if (!m_pkTarget && pkOther->m_pkTarget)
        return false;

    return true;
}
}   // namespace ns_NiTimeController_IsEqual

// @f4 0x141ba6d40  gamebryo/corelibs/nimain/NiTimeController.cpp:89
extern __declspec(thread) unsigned seLastCycle;
extern __declspec(thread) float sfLastHi, sfLastLo, sfLastTime,
    sfLastScaled;


struct NiTimeController : NiRefObject {
  enum Cycle { Loop, Reverse, Clamp };
  unsigned short m_uFlags;
  float m_fFrequency, m_fPhase, m_fLoKeyTime, m_fHiKeyTime;
  float m_fStartTime, m_fLastTime, m_fWeightedLastTime;
  float ComputeScaledTime(float time);
};

// src: NiTimeController virtual table slot 46 and public class layout.
float NiTimeController::ComputeScaledTime(float time) {
  if (m_fStartTime == -FLT_MAX)
    m_fStartTime = time;
  float delta;
  if (m_fLastTime == -FLT_MAX) {
    m_fWeightedLastTime = 0.0f;
    delta = m_uFlags & 1 ? 0.0f : time;
  } else {
    delta = time - m_fLastTime;
  }
  m_fLastTime = time;
  m_fWeightedLastTime += delta * m_fFrequency;
  float fScaledTime = m_fWeightedLastTime + m_fPhase;
  unsigned cycle = (m_uFlags >> 1) & 3;
  const unsigned short timeFlags = m_uFlags;
  if (m_fHiKeyTime == sfLastHi && sfLastLo == m_fLoKeyTime &&
      fScaledTime == sfLastTime && seLastCycle == cycle)
    return sfLastScaled;
  float high = m_fHiKeyTime;
  float low = m_fLoKeyTime;
  sfLastHi = high;
  sfLastLo = low;
  sfLastTime = fScaledTime;
  seLastCycle = cycle;
  if (high != -FLT_MAX && low != FLT_MAX) {

    switch (cycle) {
    case Loop: {
      float duration = high - low;
      if (duration != 0.0f) {
        fScaledTime = low + fmodf(fScaledTime - low, duration);
        if (fScaledTime < low)
          fScaledTime += duration;
      } else
        fScaledTime = low;
      break;
    }
    case Reverse: {
      float duration = high - low;
      if (duration != 0.0f) {
        float fDoubleSpan = 2.0f * duration;
        delta = fmodf(fScaledTime, fDoubleSpan);
        if (delta < 0.0f)
          delta += fDoubleSpan;
        fScaledTime = delta > duration ? (fDoubleSpan - delta) + low : low + delta;
      } else
        fScaledTime = low;
      break;
    }
    }
  }
  if (fScaledTime > high)
    fScaledTime = high;
  else if (fScaledTime < low)
    fScaledTime = low;
  if (static_cast<unsigned char>(timeFlags >> 4) & 1)
    fScaledTime = high - (fScaledTime - low);
  sfLastScaled = fScaledTime;
  return fScaledTime;
}

// @f4 0x142aeed60  gamebryo/corelibs/nimain/NiQuaternion.inl:220
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiTimeController {
extern float ISQRT_ADDITIVE_CONSTANT_NiTimeController;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_NiTimeController()
{
    float divisor = 0.959066f;
    float factor = 1.000311f;
    ISQRT_ADDITIVE_CONSTANT_NiTimeController = factor / sqrtf(divisor);
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiTimeController

// @f4 0x142aeed80  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern float       ISQRT_FACTOR_NiTimeController;

// Static initialiser: scale / (base * sqrt(base)) * factor.
void init_ISQRT_FACTOR_NiTimeController()
{
    ISQRT_FACTOR_NiTimeController = -0.5f / (sqrtf(0.959066f) * 0.959066f) * 1.000311f;
}
