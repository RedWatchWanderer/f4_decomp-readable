// Functions of gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"
#include <math.h>
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiObject.h"
#include <stddef.h>
#include <string.h>
#include <cmath>
#include "shared/NiQuaternion.h"
#include "NiObjectNET.h"
#include "NiMatrix3.h"
#include "shared/NiTFlags.h"
#include "types/NiQuatTransform.h"
#include "types/NiInterpolator.h"

// @f4 0x141c27cf0  gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator.cpp:341
namespace ns_NiBlendAccumTransformInterpolator_Update_NiQuatTransform {
extern const float NiBlendInterpolator_INVALID_TIME;   // INVALID_TIME (-FLT_MAX)
class NiBlendInterpolator {
public:
    enum { ONLY_USE_HIGHEST_WEIGHT_MASK = 1 };
    struct InterpArrayItem {
        NiInterpolator* m_spInterpolator;   // 00
        float m_fWeight;                    // 08
        float m_fNormalizedWeight;          // 0c
        uint8_t m_cPriority;                // 10
        float m_fEaseSpinner;               // 14
        float m_fUpdateTime;                // 18
    };
    bool GetOnlyUseHighestWeight() const { return (m_uFlags & ONLY_USE_HIGHEST_WEIGHT_MASK) != 0; }
    bool GetUpdateTimeForItem(float& fTime, InterpArrayItem& kItem) {
        if (GetOnlyUseHighestWeight())
            fTime = kItem.m_fUpdateTime;
        return fTime != NiBlendInterpolator_INVALID_TIME;
    }
    void ComputeNormalizedWeights();
    virtual ~NiBlendInterpolator();
    uint64_t unk08;
    float m_fLastTime;                  // 10
    uint32_t unk14;
    uint8_t m_uFlags;                   // 18
    uint8_t m_ucArraySize;              // 19
    uint8_t m_ucInterpCount;            // 1a
    InterpArrayItem* m_pkInterpArray;   // 20
};
class NiBlendAccumTransformInterpolator : public NiBlendInterpolator {
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);
protected:
    bool StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);
    void CalculateValue(uint8_t ucIndex, float fTime, NiObjectNET* pkInterpTarget);
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);
};

// src: PC_PDB_2019 0x141c27cf0
bool NiBlendAccumTransformInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue) {
    bool bReturnValue = false;
    if (m_ucInterpCount == 1) {
        bReturnValue = StoreSingleValue(fTime, pkInterpTarget, kValue);
    } else if (m_ucInterpCount > 0) {
        ComputeNormalizedWeights();
        for (uint8_t uc = 0; uc < m_ucArraySize; uc++) {
            float fUpdateTime = fTime;
            InterpArrayItem& kItem = m_pkInterpArray[uc];
            if (kItem.m_spInterpolator && kItem.m_fNormalizedWeight != 0.0f) {
                if (!GetUpdateTimeForItem(fUpdateTime, kItem))
                    continue;
                CalculateValue(uc, fUpdateTime, pkInterpTarget);
            }
        }
        bReturnValue = BlendValues(fTime, pkInterpTarget, kValue);
    }
    m_fLastTime = fTime;
    return bReturnValue;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_Update_NiQuatTransform

// @f4 0x141c27de0  gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator.cpp:98
namespace ns_NiBlendAccumTransformInterpolator_GetValue {

class NiQuatTransform
{
public:
    NiQuatTransform HierApply(const NiQuatTransform& kAccum) const;

    bool IsTranslateValid() const { return -FLT_MAX != m_kTranslate[0]; }
    bool IsRotateValid() const { return -FLT_MAX != m_kRotate[1]; }
    bool IsScaleValid() const { return -FLT_MAX != m_fScale; }
    bool IsTransformInvalid() const
    {
        return !IsScaleValid() && !IsRotateValid() && !IsTranslateValid();
    }

    float m_kTranslate[3];
    float m_kRotate[4];
    float m_fScale;
};

class NiBlendInterpolator
{
public:
    virtual ~NiBlendInterpolator() {}

    char m_pad08[0x12];
    unsigned char m_ucInterpCount; // 0x1a
    unsigned char m_ucSingleIdx;  // 0x1b
    char m_pad1c[0x48 - 0x1c];
};

class NiBlendAccumTransformInterpolator : public NiBlendInterpolator
{
public:
    struct AccumArrayItem
    {
        float m_fLastTime;
        NiQuatTransform m_kLastValue;
        char m_pad24[128 - 4 - 32];
    };

    virtual bool GetValue(NiQuatTransform& kValue) const;

    NiQuatTransform m_kAccumulatedTransformValue; // 0x48
    AccumArrayItem* m_pkAccumArray;               // 0x68
    bool m_bReset;                                // 0x70
};

// src: PC_PDB_2019 0x141c27de0
bool NiBlendAccumTransformInterpolator::GetValue(NiQuatTransform& kValue) const
{
    if (m_kAccumulatedTransformValue.IsTransformInvalid())
    {
        return false;
    }

    if (m_ucInterpCount == 1)
    {
        kValue = m_kAccumulatedTransformValue.HierApply(
            m_pkAccumArray[m_ucSingleIdx].m_kLastValue);
    }
    else
    {
        kValue = m_kAccumulatedTransformValue;
    }

    return true;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_GetValue

// @f4 0x141c27ec0  gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator.cpp:31
namespace ns_NiBlendAccumTransformInterpolator_AddInterpInfo {
extern "C" {
    extern unsigned char NiBlendInterpolator_INVALID_INDEX;
}


class NiQuatTransform
{
public:
    NiQuatTransform HierApply(const NiQuatTransform& kAccum) const;

    bool IsTranslateValid() const { return -FLT_MAX != m_kTranslate[0]; }
    bool IsRotateValid() const { return -FLT_MAX != m_kRotate[1]; }
    bool IsScaleValid() const { return -FLT_MAX != m_fScale; }
    bool IsTransformInvalid() const
    {
        return !IsScaleValid() && !IsRotateValid() && !IsTranslateValid();
    }

    float m_kTranslate[3];
    float m_kRotate[4];
    float m_fScale;
};

class NiBlendInterpolator
{
public:
    virtual ~NiBlendInterpolator() {}
    virtual unsigned char AddInterpInfo(NiInterpolator* pkInterpolator, float fWeight, char cPriority, float fEaseSpinner);

    char m_pad08[0x12];
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_pad1c[0x48 - 0x1c];
};

class NiBlendAccumTransformInterpolator : public NiBlendInterpolator
{
public:
    struct AccumArrayItem
    {
        void ClearValues();

        float m_fLastTime;
        NiQuatTransform m_kLastValue;
        char m_pad24[128 - 4 - 32];
    };

    virtual unsigned char AddInterpInfo(NiInterpolator* pkInterpolator, float fWeight, char cPriority, float fEaseSpinner);

    NiQuatTransform m_kAccumulatedTransformValue;
    AccumArrayItem* m_pkAccumArray;
    bool m_bReset;
};

// src: PC_PDB_2019 0x141c27ec0
unsigned char NiBlendAccumTransformInterpolator::AddInterpInfo(
    NiInterpolator* pkInterpolator, float fWeight, char cPriority, float fEaseSpinner)
{
    unsigned char ucSingleIdx = m_ucSingleIdx;
    unsigned char ucIndex = NiBlendInterpolator::AddInterpInfo(
        pkInterpolator, fWeight, cPriority, fEaseSpinner);
    if (ucIndex != NiBlendInterpolator_INVALID_INDEX)
    {
        m_pkAccumArray[ucIndex].ClearValues();
        if (m_ucInterpCount == 1)
            m_bReset = true;
        else if (m_ucInterpCount == 2)
        {
            if (!m_kAccumulatedTransformValue.IsTransformInvalid() &&
                !m_pkAccumArray[ucSingleIdx].m_kLastValue.IsTransformInvalid())
            {
                m_kAccumulatedTransformValue = m_kAccumulatedTransformValue.HierApply(
                    m_pkAccumArray[ucSingleIdx].m_kLastValue);
            }
            m_pkAccumArray[ucSingleIdx].ClearValues();
        }
    }
    return ucIndex;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_AddInterpInfo

// @f4 0x141c27ff0  gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator.cpp:68
namespace ns_NiBlendAccumTransformInterpolator_RemoveInterpInfo {



struct NiQuatTransform {
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;

    bool IsValid() const
    {
        return -FLT_MAX != m_fScale || -FLT_MAX != m_kRotate.x || -FLT_MAX != m_kTranslate.x;
    }

    NiQuatTransform& operator=(const NiQuatTransform& source)
    {
        m_kTranslate = source.m_kTranslate;
        m_kRotate = source.m_kRotate;
        m_fScale = source.m_fScale;
        return *this;
    }

    NiQuatTransform& NiQuatTransform_HierApply(NiQuatTransform& result, const NiQuatTransform& other) const;
};

struct AccumArrayItem {
    float m_fLastTime;
    NiQuatTransform m_kLastValue;
    unsigned char accumulationState[0x5c];

    void NiBlendAccumTransformInterpolator_AccumArrayItem_ClearValues();
};

struct Interpolator;

struct InterpArrayItem {
    Interpolator* m_spInterpolator;
    unsigned char blendState[0x18];
};

struct NiBlendAccumTransformInterpolator {
    unsigned char interpolatorState[0x1a];
    uint8_t m_ucInterpCount;
    uint8_t m_ucSingleIdx;
    InterpArrayItem* m_pkInterpArray;
    unsigned char blendState[0x20];
    NiQuatTransform m_kAccumulatedTransformValue;
    AccumArrayItem* m_pkAccumArray;
    bool m_bReset;

    void NiBlendInterpolator_RemoveInterpInfo(uint8_t index);
    void RemoveInterpInfo(uint8_t index);
};

void NiBlendAccumTransformInterpolator::RemoveInterpInfo(uint8_t ucIndex)
{
    if (m_ucInterpCount == 1)
    {
        const uint8_t activeIndex = m_ucSingleIdx;
        if (ucIndex == activeIndex && m_kAccumulatedTransformValue.IsValid())
        {
            const NiQuatTransform& transform = m_pkAccumArray[activeIndex].m_kLastValue;
            if (transform.IsValid())
            {
                NiQuatTransform combined;
                m_kAccumulatedTransformValue = m_kAccumulatedTransformValue.NiQuatTransform_HierApply(combined, transform);
            }
        }
    }

    const bool bint = m_pkInterpArray[ucIndex].m_spInterpolator != 0;
    NiBlendInterpolator_RemoveInterpInfo(ucIndex);
    if (m_ucInterpCount == 1 && bint)
    {
        m_bReset = true;
        m_pkAccumArray[m_ucSingleIdx].NiBlendAccumTransformInterpolator_AccumArrayItem_ClearValues();
    }
}
}   // namespace ns_NiBlendAccumTransformInterpolator_RemoveInterpInfo

// @f4 0x141c28120  gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator.cpp:132
namespace ns_NiBlendAccumTransformInterpolator_StoreSingleValue {
class NiObjectNET;
extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern const float NiQuatTransform_INVALID_SCALE, NiBlendInterpolator_INVALID_TIME;
struct NiQuatTransform {
  NiPoint3 m_kTranslate;
  NiQuaternion m_kRotate;
  float m_fScale;
  NiQuatTransform() {
    m_kTranslate = NiQuatTransform_INVALID_TRANSLATE;
    m_kRotate = NiQuatTransform_INVALID_ROTATE;
    m_fScale = NiQuatTransform_INVALID_SCALE;
  }
  bool invalid() const {
    return m_fScale == -FLT_MAX && m_kRotate.x == -FLT_MAX &&
           m_kTranslate.x == -FLT_MAX;
  }
  void HierInvert(NiQuatTransform &) const;
  NiQuatTransform HierApply(const NiQuatTransform &) const;
};
struct AccumArrayItem {
  float m_fLastTime;
  NiQuatTransform m_kLastValue, m_kDeltaValue;
  float cachedMotion[15];
};
struct NiBlendAccumTransformInterpolator {
  unsigned char interpolatorState[0x18];
  unsigned char m_uFlags, m_ucArraySize, m_ucInterpCount, m_ucSingleIdx;
  void *m_pkInterpArray;
  float blendParameters[3];
  float m_fSingleTime;
  float blendWeights[4];
  NiQuatTransform m_kAccumulatedTransformValue;
  AccumArrayItem *m_pkAccumArray;
  bool m_bReset;
  void CalculateSingleValue(float, void *);
  bool StoreSingleValue(float, NiObjectNET*, NiQuatTransform &);
};
bool NiBlendAccumTransformInterpolator::StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget,
                                                      NiQuatTransform &kValue) {
  if (m_uFlags & 1)
    fTime = m_fSingleTime;
  if (fTime == NiBlendInterpolator_INVALID_TIME)
    return false;
  CalculateSingleValue(fTime, pkInterpTarget);
  if (m_bReset || m_kAccumulatedTransformValue.invalid()) {
    NiQuatTransform kLastInv;
    m_pkAccumArray[m_ucSingleIdx].m_kLastValue.HierInvert(kLastInv);
    if (m_kAccumulatedTransformValue.invalid())
      m_kAccumulatedTransformValue = kLastInv;
    else
      m_kAccumulatedTransformValue = m_kAccumulatedTransformValue.HierApply(kLastInv);
    m_bReset = false;
  }
  if (m_kAccumulatedTransformValue.invalid())
    return false;
  kValue = m_kAccumulatedTransformValue.HierApply(m_pkAccumArray[m_ucSingleIdx].m_kLastValue);
  return true;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_StoreSingleValue

// @f4 0x141c28360  gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator.cpp:173
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_NiBlendAccumTransformInterpolator_BlendValues {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


// Both zero initialization and weighting call the four-float constructor out of line.
class NiQuaternion;
extern void NiQuaternion_ctor(NiQuaternion *self, float w, float x, float y, float z);

class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion(float fW, float fX, float fY, float fZ) { NiQuaternion_ctor(this, fW, fX, fY, fZ); }
  NiQuaternion(const NiQuaternion &q) : m_fW(q.m_fW), m_fX(q.m_fX), m_fY(q.m_fY), m_fZ(q.m_fZ) {}
  NiQuaternion operator-() const;
  NiQuaternion operator*(float fScalar) const {
    return NiQuaternion(m_fW * fScalar, m_fX * fScalar, m_fY * fScalar, m_fZ * fScalar);
  }
  float Dot(const NiQuaternion &q) const {
    return m_fX * q.m_fX + m_fW * q.m_fW + m_fY * q.m_fY + m_fZ * q.m_fZ;
  }
  void operator+=(const NiQuaternion &q) {
    m_fW += q.m_fW;
    m_fX += q.m_fX;
    m_fY += q.m_fY;
    m_fZ += q.m_fZ;
  }
};

extern const NiQuaternion NiQuaternion_IDENTITY;   // NiQuaternion::IDENTITY
extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;       // NiQuatTransform::INVALID_TRANSLATE
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;   // NiQuatTransform::INVALID_ROTATE
extern const float NiQuatTransform_INVALID_SCALE;          // NiQuatTransform::INVALID_SCALE
extern const NiPoint3 NiPoint3_ZERO;       // NiPoint3::ZERO

class NiQuatTransform {
public:
  NiQuatTransform() : m_kTranslate(NiQuatTransform_INVALID_TRANSLATE), m_kRotate(NiQuatTransform_INVALID_ROTATE), m_fScale(NiQuatTransform_INVALID_SCALE) {}
  NiQuatTransform operator*(const NiQuatTransform &kTransform) const;
  bool IsTranslateValid() const { return m_kTranslate.x != -FLT_MAX; }
  bool IsRotateValid() const { return m_kRotate.m_fX != -FLT_MAX; }
  bool IsScaleValid() const { return m_fScale != -FLT_MAX; }
  bool IsTransformInvalid() const { return !IsScaleValid() && !IsRotateValid() && !IsTranslateValid(); }

  NiPoint3 m_kTranslate;
  NiQuaternion m_kRotate;
  float m_fScale;
};

// The selected transform starts at byte 4 or 36 of each 128-byte record.
class AccumArrayItem {
public:
  float m_fLastTime;
  NiQuatTransform m_kLastValue;
  NiQuatTransform m_kDeltaValue;
  char remainingState[0x80 - 0x44];
};


class NiBlendInterpolator : public NiInterpolator {
public:
  struct InterpArrayItem {
    NiPointer<NiInterpolator> m_spInterpolator;
    float m_fWeight;
    float m_fNormalizedWeight;
    char m_cPriority;
    float m_fEaseSpinner;
    float m_fUpdateTime;
  };
  unsigned char m_uFlags;
  unsigned char m_ucArraySize;
  unsigned char m_ucInterpCount;
  unsigned char m_ucSingleIdx;
  char m_cHighPriority;
  char m_cNextHighPriority;
  InterpArrayItem *m_pkInterpArray;
  NiInterpolator *m_pkSingleInterpolator;
  float m_fWeightThreshold;
  float m_fSingleTime;
  float m_fHighSumOfWeights;
  float m_fNextHighSumOfWeights;
  float m_fHighEaseSpinner;
};

class NiBlendAccumTransformInterpolator : public NiBlendInterpolator {
protected:
  bool BlendValues(float, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);

  NiQuatTransform m_kAccumulatedTransformValue;
  AccumArrayItem *m_pkAccumArray;
  bool m_bReset;
};

// src: PC_PDB_2019 0x141c28360
bool NiBlendAccumTransformInterpolator::BlendValues(float, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue) {
  float fTotalTransWeight = 1.0f;
  float fTotalScaleWeight = 1.0f;
  NiPoint3 kFinalTranslate = NiPoint3_ZERO;
  NiQuaternion kFinalRotate(0.0f, 0.0f, 0.0f, 0.0f);
  float fFinalScale = 0.0f;
  bool bTransChanged = false;
  bool bRotChanged = false;
  bool bScaleChanged = false;
  NiQuatTransform &kAccum = m_kAccumulatedTransformValue;
  bool bReset = kAccum.IsTransformInvalid();
  if (bReset) {
    kAccum.m_kTranslate = NiPoint3_ZERO;
    kAccum.m_kRotate = NiQuaternion_IDENTITY;
    m_kAccumulatedTransformValue.m_fScale = 1.0f;
  }
  bool bFirstRotation = true;
  for (unsigned char uc = 0; uc < m_ucArraySize; uc++) {
    InterpArrayItem &kItem = m_pkInterpArray[uc];
    AccumArrayItem &kAccumItem = m_pkAccumArray[uc];
    if (kItem.m_spInterpolator && kItem.m_fNormalizedWeight > 1e-5f) {
      NiQuatTransform kTransform;
      if (bReset)
        kTransform = kAccumItem.m_kLastValue;
      else
        kTransform = kAccumItem.m_kDeltaValue;
      if (kTransform.IsTranslateValid()) {
        kFinalTranslate += kTransform.m_kTranslate * kItem.m_fNormalizedWeight;
        bTransChanged = true;
      } else {
        fTotalTransWeight -= kItem.m_fNormalizedWeight;
      }
      if (kTransform.IsRotateValid()) {
        NiQuaternion kRotValue = kTransform.m_kRotate;
        if (!bFirstRotation) {
          float fCos = kRotValue.Dot(kFinalRotate);
          if (fCos < 0.0f)
            kRotValue = -kRotValue;
        } else {
          bFirstRotation = false;
        }
        kFinalRotate += kRotValue * kItem.m_fNormalizedWeight;
        bRotChanged = true;
      }
      if (kTransform.IsScaleValid()) {
        kTransform.m_fScale *= kItem.m_fNormalizedWeight;
        fFinalScale += kTransform.m_fScale;
        bScaleChanged = true;
      } else {
        fTotalScaleWeight -= kItem.m_fNormalizedWeight;
      }
    }
  }
  if (bTransChanged || bRotChanged || bScaleChanged) {
    NiQuatTransform kFinalTransform;
    if (bTransChanged) {
      float fRecip = 1.0f / fTotalTransWeight;
      kFinalTranslate *= fRecip;
      kFinalTransform.m_kTranslate = kFinalTranslate;
    }
    if (bRotChanged) {
      float fRecip = 1.0f / sqrtf(kFinalRotate.m_fX * kFinalRotate.m_fX + kFinalRotate.m_fW * kFinalRotate.m_fW +
                                  kFinalRotate.m_fY * kFinalRotate.m_fY + kFinalRotate.m_fZ * kFinalRotate.m_fZ);
      kFinalRotate.m_fW *= fRecip;
      kFinalRotate.m_fX *= fRecip;
      kFinalRotate.m_fY *= fRecip;
      kFinalRotate.m_fZ *= fRecip;
      kFinalTransform.m_kRotate = kFinalRotate;
    }
    if (bScaleChanged && fTotalScaleWeight > 1e-5f)
      kFinalTransform.m_fScale = fFinalScale / fTotalScaleWeight;
    m_kAccumulatedTransformValue = m_kAccumulatedTransformValue * kFinalTransform;
    if (!m_kAccumulatedTransformValue.IsTransformInvalid()) {
      kValue = m_kAccumulatedTransformValue;
      return true;
    }
  }
  return false;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_BlendValues
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x141c28b00  gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator.cpp:395
namespace ns_NiBlendAccumTransformInterpolator_CalculateSingleValue {
class NiObjectNET;
extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern const float NiQuatTransform_INVALID_SCALE;
struct NiQuatTransform {
  NiPoint3 m_kTranslate;
  NiQuaternion m_kRotate;
  float m_fScale;
  NiQuatTransform() {
    m_kTranslate = NiQuatTransform_INVALID_TRANSLATE;
    m_kRotate = NiQuatTransform_INVALID_ROTATE;
    m_fScale = NiQuatTransform_INVALID_SCALE;
  }
  bool invalid() const {
    return m_fScale == -FLT_MAX && m_kRotate.x == -FLT_MAX &&
           m_kTranslate.x == -FLT_MAX;
  }
  void HierInvert(NiQuatTransform &) const;
  NiQuatTransform HierApply(const NiQuatTransform &) const;
};
struct NiInterpolator;
struct InterpolatorMethods {
  void *objectMethods[40];
  bool (*update)(NiInterpolator *, float, void *, NiQuatTransform &);
};
struct NiInterpolator {
  InterpolatorMethods *methods;
  void GetActiveTimeRange(float &begin, float &end, bool recursive);
  bool Update(float time, void *target, NiQuatTransform &result) {
    return methods->update(this, time, target, result);
  }
};
struct InterpArrayItem {
  NiInterpolator *m_spInterpolator;
  float m_fWeight, m_fNormalizedWeight;
  int priority;
  float m_fEaseSpinner, m_fUpdateTime;
};
struct AccumArrayItem {
  float m_fLastTime;
  NiQuatTransform m_kLastValue, m_kDeltaValue;
  float cachedMotion[15];
};
struct NiBlendAccumTransformInterpolator {
  unsigned char interpolatorState[0x18];
  unsigned char m_uFlags, m_ucArraySize, m_ucInterpCount, m_ucSingleIdx;
  InterpArrayItem *m_pkInterpArray;
  float blendParameters[3];
  float m_fSingleTime;
  float blendWeights[4];
  NiQuatTransform m_kAccumulatedTransformValue;
  AccumArrayItem *m_pkAccumArray;
  bool m_bReset;
  void CalculateSingleValue(float, NiObjectNET*);
};

void NiBlendAccumTransformInterpolator::CalculateSingleValue(float fTime, NiObjectNET* pkInterpTarget) {
  NiInterpolator *pkInterpolator = m_pkInterpArray[m_ucSingleIdx].m_spInterpolator;
  AccumArrayItem &kAccumItem = m_pkAccumArray[m_ucSingleIdx];
  if (kAccumItem.m_fLastTime != fTime) {
    if (fTime < kAccumItem.m_fLastTime) {
      if (kAccumItem.m_kDeltaValue.invalid()) {
        float fBeginTime, fEndTime;
        pkInterpolator->GetActiveTimeRange(fBeginTime, fEndTime, true);
        NiQuatTransform kBeginTransform;
        pkInterpolator->Update(fBeginTime, pkInterpTarget, kBeginTransform);
        NiQuatTransform kEndTransform;
        pkInterpolator->Update(fEndTime, pkInterpTarget, kEndTransform);
        NiQuatTransform kInvBegin;
        kBeginTransform.HierInvert(kInvBegin);
        kAccumItem.m_kDeltaValue = kEndTransform.HierApply(kInvBegin);
      }
      if (!m_kAccumulatedTransformValue.invalid())
        m_kAccumulatedTransformValue = m_kAccumulatedTransformValue.HierApply(kAccumItem.m_kDeltaValue);
    }
    pkInterpolator->Update(fTime, pkInterpTarget, kAccumItem.m_kLastValue);
  }
  kAccumItem.m_fLastTime = fTime;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_CalculateSingleValue

// @f4 0x141c28df0  gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator.cpp:466
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiBlendAccumTransformInterpolator_CalculateValue {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS



class NiQuaternion
{
public:
    NiQuaternion() {}
    static NiQuaternion UnitInverse(const NiQuaternion& rotation);
    NiQuaternion& operator*=(const NiQuaternion& rotation);
    void ToRotation(NiMatrix3& matrix) const;
    float components[4];
};

// Copy the four quaternion components without changing their bit patterns.
static inline void CopyRotation(NiQuaternion& dst, const NiQuaternion& rhs)
{
    memcpy(&dst.components[0], &rhs.components[0], sizeof(float));
    memcpy(&dst.components[1], &rhs.components[1], sizeof(float));
    float y;
    float z;
    memcpy(&y, &rhs.components[2], sizeof(y));
    memcpy(&z, &rhs.components[3], sizeof(z));
    memcpy(&dst.components[3], &z, sizeof(z));
    memcpy(&dst.components[2], &y, sizeof(y));
}


extern "C" const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern "C" const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern "C" const float NiQuatTransform_INVALID_SCALE;

class NiQuatTransform
{
public:
    NiQuatTransform() : m_kTranslate(NiQuatTransform_INVALID_TRANSLATE), m_kRotate(NiQuatTransform_INVALID_ROTATE), m_fScale(NiQuatTransform_INVALID_SCALE) {}
    bool IsInvalid(float invalid) const
    {
        return invalid == m_fScale && invalid == m_kRotate.components[1] && invalid == m_kTranslate.x;
    }
    const NiPoint3& GetTranslate() const { return m_kTranslate; }
    void SetTranslate(const NiPoint3& value) { m_kTranslate = value; }
    void Invert(NiQuatTransform& out) const;
    NiQuatTransform operator*(const NiQuatTransform& rhs) const;
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};


struct AccumArrayItem
{
    float m_fLastTime;
    NiQuatTransform m_kLastValue;
    NiQuatTransform m_kDeltaValue;
    unsigned char remainingFields[0x0c];
    NiMatrix3 m_kRefFrame;
};

static_assert(sizeof(NiQuatTransform) == 0x20, "transform size");
static_assert(offsetof(AccumArrayItem, m_kLastValue) == 0x04, "previous transform");
static_assert(offsetof(AccumArrayItem, m_kDeltaValue) == 0x24, "delta transform");
static_assert(offsetof(AccumArrayItem, m_kRefFrame) == 0x50, "reference frame");
static_assert(sizeof(AccumArrayItem) == 0x80, "accumulation stride");

extern "C" const NiPoint3 NiPoint3_ZERO;
extern "C" const NiQuaternion NiQuaternion_IDENTITY;

extern "C" const float real_ff7fffff;

static __forceinline void Sample(NiInterpolator* source, float time, NiObjectNET* target, NiQuatTransform& value)
{
    // NiInterpolator's transform Update overload occupies vtable slot 0x140.
    typedef bool (*Update)(NiInterpolator*, float, NiObjectNET*, NiQuatTransform&);
    (*reinterpret_cast<Update const* const*>(source))[0x140 / 8](source, time, target, value);
}

static __forceinline void SetFrame(const NiQuatTransform& accumulated, const NiQuatTransform& sampled, NiMatrix3& out, float invalid)
{
    NiQuaternion chosen = NiQuaternion_IDENTITY;
    if (invalid != accumulated.m_kRotate.components[1])
        chosen = accumulated.m_kRotate;
    NiQuaternion inverse = NiQuaternion_IDENTITY;
    if (sampled.m_kRotate.components[1] != invalid)
        CopyRotation(inverse, NiQuaternion::UnitInverse(sampled.m_kRotate));
    {
        NiQuaternion product(chosen);
        CopyRotation(inverse, product *= inverse);
    }
    inverse.ToRotation(out);
}



class NiBlendInterpolator : public NiInterpolator
{
protected:
    struct InterpArrayItem
    {
        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };
    static_assert(sizeof(InterpArrayItem) == 0x20, "interpolator stride");

    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    float m_fWeightThreshold;
    float m_fSingleTime;
    float m_fHighSumOfWeights;
    float m_fNextHighSumOfWeights;
    float m_fHighEaseSpinner;
};
static_assert(sizeof(NiBlendInterpolator) == 0x48, "blend base layout");

class NiBlendAccumTransformInterpolator : public NiBlendInterpolator
{
protected:
    void CalculateValue(unsigned char ucIndex, float fTime, NiObjectNET* pkInterpTarget);
    NiQuatTransform m_kAccumulatedTransformValue;
    AccumArrayItem* m_pkAccumArray;
    bool m_bReset;
};
static_assert(sizeof(NiBlendAccumTransformInterpolator) == 120, "blend layout");

// src: PC_PDB_2019 0x141c28df0
void NiBlendAccumTransformInterpolator::CalculateValue(unsigned char ucIndex, float fTime, NiObjectNET* pkInterpTarget)
{
    NiInterpolator* const pkInterpolator = m_pkInterpArray[ucIndex].m_spInterpolator;
    AccumArrayItem& kAccumItem = m_pkAccumArray[ucIndex];
    if (pkInterpolator && fTime != kAccumItem.m_fLastTime)
    {
        const float invalid = real_ff7fffff;
        if (m_bReset || kAccumItem.m_kLastValue.IsInvalid(invalid))
        {
            Sample(pkInterpolator, fTime, pkInterpTarget, kAccumItem.m_kLastValue);
            NiQuaternion chosen = NiQuaternion_IDENTITY;
            if (invalid != m_kAccumulatedTransformValue.m_kRotate.components[1])
                chosen = m_kAccumulatedTransformValue.m_kRotate;
            NiQuaternion kInvLast = NiQuaternion_IDENTITY;
            if (kAccumItem.m_kLastValue.m_kRotate.components[1] != invalid)
                CopyRotation(kInvLast, NiQuaternion::UnitInverse(kAccumItem.m_kLastValue.m_kRotate));
            {
                NiQuaternion product(chosen);
                CopyRotation(kInvLast, product *= kInvLast);
            }
            kInvLast.ToRotation(kAccumItem.m_kRefFrame);
        }

        if (!(fTime >= kAccumItem.m_fLastTime) && !m_bReset)
        {
            float fBeginTime, fEndTime;
            pkInterpolator->GetActiveTimeRange(fBeginTime, fEndTime, true);
            NiQuatTransform kEndTransform;
            Sample(pkInterpolator, fEndTime, pkInterpTarget, kEndTransform);
            NiQuatTransform kBeginTransform;
            Sample(pkInterpolator, fBeginTime, pkInterpTarget, kBeginTransform);
            NiQuatTransform kNowTransform;
            Sample(pkInterpolator, fTime, pkInterpTarget, kNowTransform);
            NiQuatTransform kInvLast;
            kAccumItem.m_kLastValue.Invert(kInvLast);
            kAccumItem.m_kDeltaValue = kInvLast * kEndTransform;
            if (kAccumItem.m_kDeltaValue.GetTranslate().x != invalid)
                kAccumItem.m_kDeltaValue.SetTranslate(kAccumItem.m_kRefFrame * kAccumItem.m_kDeltaValue.GetTranslate());
            SetFrame(m_kAccumulatedTransformValue, kBeginTransform, kAccumItem.m_kRefFrame, invalid);
            kBeginTransform.Invert(kInvLast);
            kAccumItem.m_kLastValue = kInvLast * kNowTransform;
            {
                const NiPoint3& point = kAccumItem.m_kLastValue.GetTranslate();
                if (point.x != invalid)
                    kAccumItem.m_kLastValue.SetTranslate(kAccumItem.m_kRefFrame * point);
            }
            kAccumItem.m_kDeltaValue = kAccumItem.m_kDeltaValue * kAccumItem.m_kLastValue;
            kAccumItem.m_kLastValue = kNowTransform;
        }
        else
        {
            NiQuatTransform kNowTransform;
            Sample(pkInterpolator, fTime, pkInterpTarget, kNowTransform);
            NiQuatTransform kInvLast;
            kAccumItem.m_kLastValue.Invert(kInvLast);
            kAccumItem.m_kDeltaValue = kInvLast * kNowTransform;
            if (kAccumItem.m_kDeltaValue.GetTranslate().x != invalid)
                kAccumItem.m_kDeltaValue.SetTranslate(kAccumItem.m_kRefFrame * kAccumItem.m_kDeltaValue.GetTranslate());
            kAccumItem.m_kLastValue = kNowTransform;
        }
        m_bReset = false;
    }
    else
    {
        NiQuatTransform& pose = kAccumItem.m_kDeltaValue;
        pose.m_kTranslate = NiPoint3_ZERO;
        for (unsigned int i = 0; i < 4; ++i)
            memcpy(&pose.m_kRotate.components[i], &NiQuaternion_IDENTITY.components[i], sizeof(float));
        pose.m_fScale = 1.0f;
    }
    kAccumItem.m_fLastTime = fTime;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_CalculateValue
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142af0f80  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiBlendAccumTransformInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_NiBlendAccumTransformInterpolator()
{
    float val1 = 0.959066f;
    float val2 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiBlendAccumTransformInterpolator = result;
}

// @f4 0x142af0fa0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_NiBlendAccumTransformInterpolator;

void init_ISQRT_FACTOR_NiBlendAccumTransformInterpolator()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiBlendAccumTransformInterpolator = result;
}
