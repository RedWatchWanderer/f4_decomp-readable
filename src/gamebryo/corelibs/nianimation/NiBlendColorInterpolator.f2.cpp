// Functions of gamebryo/corelibs/nianimation/NiBlendColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"

// @f4 0x141c31b00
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

class NiStream;
void NiBlendInterpolator_LoadBinary(BlendPoint3InterpolatorView* interpolator, NiStream& stream);  // NiBlendInterpolator::LoadBinary

// src: modding community (NiColorA with its inline equality)
struct BlendColorValue {
    float r;
    float g;
    float b;
    float a;

    bool operator==(const BlendColorValue& other) const
    {
        return r == other.r && g == other.g && b == other.b && a == other.a;
    }
};

extern BlendColorValue NiInterpolator_INVALID_COLORA;  // NiColorA INVALID_COLORA (modding-community name)

// src: RTTI (.?AVNiBlendColorInterpolator@@); fields from this function, names from the modding community (Gamebryo)
struct BlendColorInterpolatorView {
    uint8_t unk00[0x48];
    BlendColorValue colorValue;  // 48
    bool validValue;             // 58
};

void NiColorA_LoadBinary_NiStream(BlendColorValue* color, NiStream& stream);  // NiColorA::LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiBlendColorInterpolator) and RTTI. Loads the
// base part (through the NiBlendInterpolator declaration this unit already has) and the stored color, which counts as
// valid unless it is the invalid color.
void LoadBinary(BlendColorInterpolatorView* interpolator, NiStream& stream)
{
    NiBlendInterpolator_LoadBinary(reinterpret_cast<BlendPoint3InterpolatorView*>(interpolator), stream);
    NiColorA_LoadBinary_NiStream(&interpolator->colorValue, stream);
    if (!(interpolator->colorValue == NiInterpolator_INVALID_COLORA)) {
        interpolator->validValue = true;
    }
}
}   // namespace ns_NiBlendColorInterpolator_LoadBinary

// @f4 0x141c31be0
namespace ns_NiBlendColorInterpolator_IsEqual {
// src: RTTI (.?AVNiBlendColorInterpolator@@); compared fields from this function
class NiBlendColorInterpolator {
public:
    virtual ~NiBlendColorInterpolator();

    uint32_t unk8;
    uint32_t unkC;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3C;
    uint32_t unk40;
    uint32_t unk44;
    float value48;  // 48
    float value4C;  // 4C
    float value50;  // 50
    float value54;  // 54
};

bool NiBlendInterpolator_IsEqual(NiBlendColorInterpolator* object, NiBlendColorInterpolator* other);  // the base class's IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiBlendColorInterpolator) and RTTI. Equal when the base class part is
// equal and each of the class's own compared fields match.
bool IsEqual(NiBlendColorInterpolator* object, NiBlendColorInterpolator* other)
{
    if (!NiBlendInterpolator_IsEqual(object, other)) {
        return false;
    }
    if (object->value48 != other->value48 ||
        object->value4C != other->value4C ||
        object->value50 != other->value50 ||
        object->value54 != other->value54) {
        return false;
    }
    return true;
}
}   // namespace ns_NiBlendColorInterpolator_IsEqual

// @f4 0x141c31e80
namespace ns_NiBlendColorInterpolator_StoreSingleValue {
// src: PC_PDB_2019 0x141c31e80 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)
class NiObjectNET;

// src: PDB 1.10.155 (members)
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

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

// src: PDB 1.10.155 (the destructor and slot 41, the colour Update, members); the slots this function does not call
// are named by their vtable offsets (the one at 0x008 as unknownVirtual008, beside the field of that name)
class NiInterpolator
{
public:
    virtual ~NiInterpolator();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue);

protected:
    uint8_t unknown008[0x8];
    float m_fLastTime;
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
    uint8_t unknown030[0x4];
    float m_fSingleTime;
    uint8_t unknown038[0x10];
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

// @f4 0x141c31f30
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
struct NiObjectNET;
struct NiInterpolator;
struct InterpolatorMethods {
  void *objectMethods[41];
  bool (*update)(NiInterpolator *, float, NiObjectNET *, NiColorA &);
};
struct NiInterpolator {
  InterpolatorMethods *methods;
  unsigned refCount;
  unsigned refObjectState;

  float lastTime;
};
struct InterpArrayItem {
  NiInterpolator *interpolator;
  float weight, normalizedWeight;
  int priority;
  float easeSpinner, updateTime;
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
    if (!entry.interpolator || 0.0f == entry.normalizedWeight)
      return false;
    if (flags & 1)
      t = items[i].updateTime;
    return t != NiBlendInterpolator_INVALID_TIME;
  }
  bool BlendValues(float time, NiObjectNET *target, NiColorA &result);
};
// src: RTTI identifies the color interpolator and its update dispatches here
// for multiple inputs.
bool NiBlendColorInterpolator::BlendValues(float time, NiObjectNET *target,
                                           NiColorA &result) {
  value = NiColorA();
  valid = false;
  float totalWeight = 1.0f;
  for (unsigned char i = 0; i < arraySize; ++i) {
    NiInterpolator *child = items[i].interpolator;
    if (child && items[i].normalizedWeight > 0.0f) {
      NiColorA sample;
      float sampleTime = time;
      if (!updateTime(i, sampleTime)) {
        totalWeight -= items[i].normalizedWeight;
        continue;
      }
      if (child->methods->update(child, sampleTime, target, sample)) {
        value += sample * items[i].normalizedWeight;
        valid = true;
      } else {
        totalWeight -= items[i].normalizedWeight;
      }
    }
  }
  if (!valid) {
    value = NiInterpolator_INVALID_COLORA;
    result = value;
    return false;
  }
  value *= 1.0f / totalWeight;
  result = value;
  return true;
}
}   // namespace ns_NiBlendColorInterpolator_BlendValues
