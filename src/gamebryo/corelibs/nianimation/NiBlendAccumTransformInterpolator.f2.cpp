// Functions of gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <cmath>
#include <math.h>

// @f4 0x141c27cf0
namespace ns_NiBlendAccumTransformInterpolator_Update_float_NiObjectNET_NiQuatTransform {
class NiObjectNET;
extern const float NiBlendInterpolator_INVALID_TIME;   // INVALID_TIME (-FLT_MAX)
class NiQuatTransform;
class NiInterpolator {
public:
    virtual ~NiInterpolator();
};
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
}   // namespace ns_NiBlendAccumTransformInterpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x141c27de0
namespace ns_NiBlendAccumTransformInterpolator_GetValue {
extern "C" { extern float real_ff7fffff; }

class NiQuatTransform
{
public:
    NiQuatTransform HierApply(const NiQuatTransform& kAccum) const;

    bool IsTranslateValid() const { return real_ff7fffff != m_kTranslate[0]; }
    bool IsRotateValid() const { return real_ff7fffff != m_kRotate[1]; }
    bool IsScaleValid() const { return real_ff7fffff != m_fScale; }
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
    unsigned char m_ucArrayCount; // 0x1a
    unsigned char m_ucSingleIdx;  // 0x1b
    char m_pad1c[0x48 - 0x1c];
};

class NiBlendAccumTransformInterpolator : public NiBlendInterpolator
{
public:
    struct AccumArrayItem
    {
        float m_fLastTime;
        NiQuatTransform m_kAccumTransform;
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

    if (m_ucArrayCount == 1)
    {
        kValue = m_kAccumulatedTransformValue.HierApply(
            m_pkAccumArray[m_ucSingleIdx].m_kAccumTransform);
    }
    else
    {
        kValue = m_kAccumulatedTransformValue;
    }

    return true;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_GetValue

// @f4 0x141c27ec0
namespace ns_NiBlendAccumTransformInterpolator_AddInterpInfo {
extern "C" {
    extern unsigned char NiBlendInterpolator_INVALID_INDEX;
    extern float real_ff7fffff;
}

class NiInterpolator
{
public:
    virtual ~NiInterpolator() {}
    char m_pad08[0x10];
};

class NiQuatTransform
{
public:
    NiQuatTransform HierApply(const NiQuatTransform& kAccum) const;

    bool IsTranslateValid() const { return real_ff7fffff != m_kTranslate[0]; }
    bool IsRotateValid() const { return real_ff7fffff != m_kRotate[1]; }
    bool IsScaleValid() const { return real_ff7fffff != m_fScale; }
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
    unsigned char m_ucArrayCount;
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
        NiQuatTransform m_kAccumTransform;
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
        if (m_ucArrayCount == 1)
            m_bReset = true;
        else if (m_ucArrayCount == 2)
        {
            if (!m_kAccumulatedTransformValue.IsTransformInvalid() &&
                !m_pkAccumArray[ucSingleIdx].m_kAccumTransform.IsTransformInvalid())
            {
                m_kAccumulatedTransformValue = m_kAccumulatedTransformValue.HierApply(
                    m_pkAccumArray[ucSingleIdx].m_kAccumTransform);
            }
            m_pkAccumArray[ucSingleIdx].ClearValues();
        }
    }
    return ucIndex;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_AddInterpInfo

// @f4 0x141c27ff0
namespace ns_NiBlendAccumTransformInterpolator_RemoveInterpInfo {
extern const float real_ff7fffff;

struct Point3 {
    float x;
    float y;
    float z;

    Point3& operator=(const Point3& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
        return *this;
    }
};

struct Quaternion {
    float w;
    float x;
    float y;
    float z;

    Quaternion& operator=(const Quaternion& source)
    {
        w = source.w;
        x = source.x;
        y = source.y;
        z = source.z;
        return *this;
    }
};

struct QuatTransform {
    Point3 translation;
    Quaternion rotation;
    float scale;

    bool IsValid() const
    {
        return real_ff7fffff != scale || real_ff7fffff != rotation.x || real_ff7fffff != translation.x;
    }

    QuatTransform& operator=(const QuatTransform& source)
    {
        translation = source.translation;
        rotation = source.rotation;
        scale = source.scale;
        return *this;
    }

    QuatTransform& NiQuatTransform_HierApply(QuatTransform& result, const QuatTransform& other) const;
};

struct AccumulatedBlend {
    float weight;
    QuatTransform transform;
    unsigned char accumulationState[0x5c];

    void NiBlendAccumTransformInterpolator_AccumArrayItem_ClearValues();
};

struct Interpolator;

struct BlendSlot {
    Interpolator* interpolator;
    unsigned char blendState[0x18];
};

struct NiBlendAccumTransformInterpolator {
    unsigned char interpolatorState[0x1a];
    uint8_t activeCount;
    uint8_t singleIndex;
    BlendSlot* slots;
    unsigned char blendState[0x20];
    QuatTransform accumulated;
    AccumulatedBlend* blends;
    bool resetAccumulation;

    void NiBlendInterpolator_RemoveInterpInfo(uint8_t index);
    void RemoveInterpInfo(uint8_t index);
};

void NiBlendAccumTransformInterpolator::RemoveInterpInfo(uint8_t index)
{
    if (activeCount == 1)
    {
        const uint8_t activeIndex = singleIndex;
        if (index == activeIndex && accumulated.IsValid())
        {
            const QuatTransform& transform = blends[activeIndex].transform;
            if (transform.IsValid())
            {
                QuatTransform combined;
                accumulated = accumulated.NiQuatTransform_HierApply(combined, transform);
            }
        }
    }

    const bool occupied = slots[index].interpolator != 0;
    NiBlendInterpolator_RemoveInterpInfo(index);
    if (activeCount == 1 && occupied)
    {
        resetAccumulation = true;
        blends[singleIndex].NiBlendAccumTransformInterpolator_AccumArrayItem_ClearValues();
    }
}
}   // namespace ns_NiBlendAccumTransformInterpolator_RemoveInterpInfo

// @f4 0x141c28120
namespace ns_NiBlendAccumTransformInterpolator_StoreSingleValue {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
struct NiQuaternion {
  float w, x, y, z;
};
extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern const float NiQuatTransform_INVALID_SCALE, NiBlendInterpolator_INVALID_TIME;
struct NiQuatTransform {
  NiPoint3 translation;
  NiQuaternion rotation;
  float scale;
  NiQuatTransform() {
    translation = NiQuatTransform_INVALID_TRANSLATE;
    rotation = NiQuatTransform_INVALID_ROTATE;
    scale = NiQuatTransform_INVALID_SCALE;
  }
  bool invalid() const {
    return scale == -FLT_MAX && rotation.x == -FLT_MAX &&
           translation.x == -FLT_MAX;
  }
  void HierInvert(NiQuatTransform &) const;
  NiQuatTransform HierApply(const NiQuatTransform &) const;
};
struct AccumulationEntry {
  float time;
  NiQuatTransform current, previous;
  float cachedMotion[15];
};
struct NiBlendAccumTransformInterpolator {
  unsigned char interpolatorState[0x18];
  unsigned char flags, capacity, activeCount, singleIndex;
  void *items;
  float blendParameters[3];
  float singleTime;
  float blendWeights[4];
  NiQuatTransform accumulated;
  AccumulationEntry *entries;
  bool reset;
  void CalculateSingleValue(float, void *);
  bool StoreSingleValue(float, void *, NiQuatTransform &);
};
bool NiBlendAccumTransformInterpolator::StoreSingleValue(float time, void *target,
                                                      NiQuatTransform &result) {
  if (flags & 1)
    time = singleTime;
  if (time == NiBlendInterpolator_INVALID_TIME)
    return false;
  CalculateSingleValue(time, target);
  if (reset || accumulated.invalid()) {
    NiQuatTransform inverse;
    entries[singleIndex].current.HierInvert(inverse);
    if (accumulated.invalid())
      accumulated = inverse;
    else
      accumulated = accumulated.HierApply(inverse);
    reset = false;
  }
  if (accumulated.invalid())
    return false;
  result = accumulated.HierApply(entries[singleIndex].current);
  return true;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_StoreSingleValue

// @f4 0x141c28b00
namespace ns_NiBlendAccumTransformInterpolator_CalculateSingleValue {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
struct NiQuaternion {
  float w, x, y, z;
};
extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern const float NiQuatTransform_INVALID_SCALE;
struct NiQuatTransform {
  NiPoint3 translation;
  NiQuaternion rotation;
  float scale;
  NiQuatTransform() {
    translation = NiQuatTransform_INVALID_TRANSLATE;
    rotation = NiQuatTransform_INVALID_ROTATE;
    scale = NiQuatTransform_INVALID_SCALE;
  }
  bool invalid() const {
    return scale == -FLT_MAX && rotation.x == -FLT_MAX &&
           translation.x == -FLT_MAX;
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
struct InterpItem {
  NiInterpolator *interpolator;
  float weight, normalizedWeight;
  int priority;
  float easeSpinner, updateTime;
};
struct AccumulationEntry {
  float time;
  NiQuatTransform current, previous;
  float cachedMotion[15];
};
struct NiBlendAccumTransformInterpolator {
  unsigned char interpolatorState[0x18];
  unsigned char flags, capacity, activeCount, singleIndex;
  InterpItem *items;
  float blendParameters[3];
  float singleTime;
  float blendWeights[4];
  NiQuatTransform accumulated;
  AccumulationEntry *entries;
  bool reset;
  void CalculateSingleValue(float, void *);
};

void NiBlendAccumTransformInterpolator::CalculateSingleValue(float time, void *target) {
  NiInterpolator *child = items[singleIndex].interpolator;
  AccumulationEntry &entry = entries[singleIndex];
  if (entry.time != time) {
    if (time < entry.time) {
      if (entry.previous.invalid()) {
        float begin, end;
        child->GetActiveTimeRange(begin, end, true);
        NiQuatTransform first;
        child->Update(begin, target, first);
        NiQuatTransform last;
        child->Update(end, target, last);
        NiQuatTransform inverse;
        first.HierInvert(inverse);
        entry.previous = last.HierApply(inverse);
      }
      if (!accumulated.invalid())
        accumulated = accumulated.HierApply(entry.previous);
    }
    child->Update(time, target, entry.current);
  }
  entry.time = time;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_CalculateSingleValue

// @f4 0x142af0f80
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiBlendAccumTransformInterpolator {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiBlendAccumTransformInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_NiBlendAccumTransformInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiBlendAccumTransformInterpolator = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiBlendAccumTransformInterpolator

// @f4 0x142af0fa0
namespace ns_init_ISQRT_FACTOR_NiBlendAccumTransformInterpolator {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiBlendAccumTransformInterpolator;

void init_ISQRT_FACTOR_NiBlendAccumTransformInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiBlendAccumTransformInterpolator = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiBlendAccumTransformInterpolator
