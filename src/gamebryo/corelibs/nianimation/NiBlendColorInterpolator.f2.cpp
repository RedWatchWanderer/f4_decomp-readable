// Functions of gamebryo/corelibs/nianimation/NiBlendColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "shared/NiColorA.h"
#include "NiObjectNET.h"
#include "types/NiInterpolator.h"
#include "types/NiStream.h"

// @f4 0x141c31b00  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.cpp:160
namespace ns_NiBlendColorInterpolator_LoadBinary {
// src: modding community (NiPoint3 with its inline equality)
struct BlendPoint3Value {
    float x;
    float y;
    float z;

    bool operator==(const BlendPoint3Value& other) const
    {
        return x == other.x && y == other.y && z == other.z;
    }
};

extern BlendPoint3Value NiInterpolator_INVALID_POINT3;  // NiPoint3 INVALID_POINT3 (modding-community name)

// src: RTTI (.?AVNiBlendPoint3Interpolator@@); fields from this function, names from the modding community (Gamebryo)
struct BlendPoint3InterpolatorView {
    uint8_t unk00[0x48];
    BlendPoint3Value point3Value;  // 48
    bool validValue;               // 54
};

void NiBlendInterpolator_LoadBinary(BlendPoint3InterpolatorView* interpolator, NiStream& stream);  // NiBlendInterpolator::LoadBinary

// src: modding community (NiColorA with its inline equality)
struct NiColorA {
    float r;
    float g;
    float b;
    float a;

    bool operator==(const NiColorA& other) const
    {
        return r == other.r && g == other.g && b == other.b && a == other.a;
    }
};

extern NiColorA NiInterpolator_INVALID_COLORA;  // NiColorA INVALID_COLORA (modding-community name)

// src: RTTI (.?AVNiBlendColorInterpolator@@); fields from this function, names from the modding community (Gamebryo)
struct NiBlendColorInterpolator {
    uint8_t unk00[0x48];
    NiColorA m_kColorValue;  // 48
    bool m_bValidValue;             // 58
};

void NiColorA_LoadBinary(NiColorA* color, NiStream& stream);  // NiColorA::LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiBlendColorInterpolator) and RTTI. Loads the
// base part (through the NiBlendInterpolator declaration this unit already has) and the stored color, which counts as
// valid unless it is the invalid color.
void LoadBinary(NiBlendColorInterpolator* interpolator, NiStream& kStream)
{
    NiBlendInterpolator_LoadBinary(reinterpret_cast<BlendPoint3InterpolatorView*>(interpolator), kStream);
    NiColorA_LoadBinary(&interpolator->m_kColorValue, kStream);
    if (!(interpolator->m_kColorValue == NiInterpolator_INVALID_COLORA)) {
        interpolator->m_bValidValue = true;
    }
}
}   // namespace ns_NiBlendColorInterpolator_LoadBinary

// @f4 0x141c31be0  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.cpp:188
namespace ns_NiBlendColorInterpolator_IsEqual {
// src: RTTI (.?AVNiBlendColorInterpolator@@); compared fields from this function
class NiBlendColorInterpolator {
public:
    virtual ~NiBlendColorInterpolator();

    uint32_t m_uiRefCount;
    uint32_t unkC;
    uint32_t m_fLastTime;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t m_fWeightThreshold;
    uint32_t m_fSingleTime;
    uint32_t m_fHighSumOfWeights;
    uint32_t m_fNextHighSumOfWeights;
    uint32_t m_fHighEaseSpinner;
    uint32_t unk44;
    float m_kColorValue_r;  // 48
    float m_kColorValue_g;  // 4C
    float m_kColorValue_b;  // 50
    float m_kColorValue_a;  // 54
};

bool NiBlendInterpolator_IsEqual(NiBlendColorInterpolator* object, NiBlendColorInterpolator* other);  // the base class's IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiBlendColorInterpolator) and RTTI. Equal when the base class part is
// equal and each of the class's own compared fields match.
bool IsEqual(NiBlendColorInterpolator* object, NiBlendColorInterpolator* pkObject)
{
    if (!NiBlendInterpolator_IsEqual(object, pkObject)) {
        return false;
    }
    if (object->m_kColorValue_r != pkObject->m_kColorValue_r ||
        object->m_kColorValue_g != pkObject->m_kColorValue_g ||
        object->m_kColorValue_b != pkObject->m_kColorValue_b ||
        object->m_kColorValue_a != pkObject->m_kColorValue_a) {
        return false;
    }
    return true;
}
}   // namespace ns_NiBlendColorInterpolator_IsEqual

// @f4 0x141c31e80  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.cpp:49
namespace ns_NiBlendColorInterpolator_StoreSingleValue {
// src: PC_PDB_2019 0x141c31e80 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)

// NiInterpolator::INVALID_COLORA and NiBlendInterpolator::INVALID_TIME (src: PDB 1.10.155), static members the
// shared map does not name
extern const NiColorA NiInterpolator_INVALID_COLORA;
extern const float NiBlendInterpolator_INVALID_TIME;

// src: PDB 1.10.155 (member, GetBit)
template <class T, class Owner>
class NiTFlags
{
public:
    bool GetBit(T uMask) const { return (Flags & uMask) != 0; }

    T Flags;
};


// src: PDB 1.10.155 (members, GetManagerControlled, GetSingleUpdateTime)
class NiBlendInterpolator : public NiInterpolator
{
public:
    // 0x01: the flag for an interpolator whose time the controller manager sets
    bool GetManagerControlled() const { return m_uFlags.GetBit(0x01); }

    // the time to update the single interpolator at, or false when it has not been set
    bool GetSingleUpdateTime(float& fTime)
    {
        if (GetManagerControlled())
        {
            fTime = m_fSingleTime;
        }

        if (fTime == NiBlendInterpolator_INVALID_TIME)
        {
            return false;
        }
        return true;
    }

protected:
    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;
    uint8_t unknown019[0xF];
    NiInterpolator* m_pkSingleInterpolator;
    uint8_t m_fWeightThreshold[0x4];
    float m_fSingleTime;
    uint8_t IsMultiBoundNode[0x10];
};

// src: PDB 1.10.155 (base, members, StoreSingleValue and its parameters)
class NiBlendColorInterpolator : public NiBlendInterpolator
{
public:
    bool StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue);

private:
    NiColorA m_kColorValue;
    bool m_bValidValue;
};

// The colour of the one interpolator this blends, at its own update time: kept and returned when it gives one,
// otherwise the invalid colour is kept and returned. False when the time is not set or the update fails.
bool NiBlendColorInterpolator::StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue)
{
    if (!GetSingleUpdateTime(fTime))
        return false;

    if (m_pkSingleInterpolator->Update(fTime, pkInterpTarget, m_kColorValue))
    {
        kValue = m_kColorValue;
        return true;
    }
    else
    {
        m_kColorValue = kValue = NiInterpolator_INVALID_COLORA;
        return false;
    }
}
}   // namespace ns_NiBlendColorInterpolator_StoreSingleValue

// @f4 0x141c31f30  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.cpp:68
namespace ns_NiBlendColorInterpolator_BlendValues {
struct NiColorA {
  float r, g, b, a;
  NiColorA(float red = 0.0f, float green = 0.0f, float blue = 0.0f,
           float alpha = 0.0f)
      : r(red), g(green), b(blue), a(alpha) {}
  NiColorA &operator*=(float s) {
    r *= s;
    g *= s;
    b *= s;
    a *= s;
    return *this;
  }
  NiColorA operator*(float s) const {
    NiColorA result(*this);
    result *= s;
    return result;
  }
  NiColorA &operator+=(const NiColorA &p) {
    r += p.r;
    g += p.g;
    b += p.b;
    a += p.a;
    return *this;
  }
};
struct NiInterpolator;
struct InterpolatorMethods {
  void *objectMethods[41];
  bool (*Update)(NiInterpolator *, float, NiObjectNET *, NiColorA &);
};
struct NiInterpolator {
  InterpolatorMethods *methods;
  unsigned refCount;
  unsigned refObjectState;

  float lastTime;
};
struct InterpArrayItem {
  NiInterpolator *m_spInterpolator;
  float m_fWeight, m_fNormalizedWeight;
  int priority;
  float m_fEaseSpinner, m_fUpdateTime;
};
extern const float NiBlendInterpolator_INVALID_TIME;
extern const NiColorA NiInterpolator_INVALID_COLORA;
struct NiBlendColorInterpolator {
  NiInterpolator interpolator;
  unsigned char flags, arraySize, activeCount, singleIndex;
  float weightThreshold;
  InterpArrayItem *items;
  NiInterpolator *singleInterpolator;
  unsigned priorityState;
  float singleTime, highSum, nextHighSum, highEase;
  unsigned blendState;
  NiColorA value;
  bool valid;
  bool updateTime(unsigned char i, float &t) const {
    const InterpArrayItem &entry = items[i];
    if (!entry.m_spInterpolator || 0.0f == entry.m_fNormalizedWeight)
      return false;
    if (flags & 1)
      t = items[i].m_fUpdateTime;
    return t != NiBlendInterpolator_INVALID_TIME;
  }
  bool BlendValues(float time, NiObjectNET *target, NiColorA &result);
};
// src: RTTI identifies the color interpolator and its update dispatches here
// for multiple inputs.
bool NiBlendColorInterpolator::BlendValues(float fTime, NiObjectNET *pkInterpTarget,
                                           NiColorA &kValue) {
  value = NiColorA();
  valid = false;
  float fTotalNormalizedWeight = 1.0f;
  for (unsigned char uc = 0; uc < arraySize; ++uc) {
    NiInterpolator *pkInterpolator = items[uc].m_spInterpolator;
    if (pkInterpolator && items[uc].m_fNormalizedWeight > 0.0f) {
      NiColorA kvalue2;
      float fUpdateTime = fTime;
      if (!updateTime(uc, fUpdateTime)) {
        fTotalNormalizedWeight -= items[uc].m_fNormalizedWeight;
        continue;
      }
      if (pkInterpolator->methods->Update(pkInterpolator, fUpdateTime, pkInterpTarget, kvalue2)) {
        value += kvalue2 * items[uc].m_fNormalizedWeight;
        valid = true;
      } else {
        fTotalNormalizedWeight -= items[uc].m_fNormalizedWeight;
      }
    }
  }
  if (!valid) {
    value = NiInterpolator_INVALID_COLORA;
    kValue = value;
    return false;
  }
  value *= 1.0f / fTotalNormalizedWeight;
  kValue = value;
  return true;
}
}   // namespace ns_NiBlendColorInterpolator_BlendValues
