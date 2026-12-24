// Functions of gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <stddef.h>
#include <string.h>

// @f4 0x141c28df0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiBlendAccumTransformInterpolator_CalculateValue {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiInterpolator : public NiObject
{
public:
    void GetActiveTimeRange(float& begin, float& end, bool) const;
protected:
    float m_fLastTime;
};
class NiObjectNET;

class NiMatrix3;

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
    NiQuatTransform() : translation(NiQuatTransform_INVALID_TRANSLATE), rotation(NiQuatTransform_INVALID_ROTATE), scale(NiQuatTransform_INVALID_SCALE) {}
    bool IsInvalid(float invalid) const
    {
        return invalid == scale && invalid == rotation.components[1] && invalid == translation.x;
    }
    const NiPoint3& GetTranslate() const { return translation; }
    void SetTranslate(const NiPoint3& value) { translation = value; }
    void Invert(NiQuatTransform& out) const;
    NiQuatTransform operator*(const NiQuatTransform& rhs) const;
    NiPoint3 translation;
    NiQuaternion rotation;
    float scale;
};

class __declspec(align(16)) NiMatrix3
{
public:
    NiPoint3 operator*(const NiPoint3& p) const
    {
        return NiPoint3(
            rows[0][0] * p.x + rows[1][0] * p.y + rows[2][0] * p.z,
            rows[0][1] * p.x + rows[1][1] * p.y + rows[2][1] * p.z,
            rows[0][2] * p.x + rows[1][2] * p.y + rows[2][2] * p.z);
    }
    float rows[3][4];
};

struct AccumArrayItem
{
    float lastTime;
    NiQuatTransform previous;
    NiQuatTransform delta;
    unsigned char remainingFields[0x0c];
    NiMatrix3 referenceFrame;
};

static_assert(sizeof(NiQuatTransform) == 0x20, "transform size");
static_assert(offsetof(AccumArrayItem, previous) == 0x04, "previous transform");
static_assert(offsetof(AccumArrayItem, delta) == 0x24, "delta transform");
static_assert(offsetof(AccumArrayItem, referenceFrame) == 0x50, "reference frame");
static_assert(sizeof(AccumArrayItem) == 0x80, "accumulation stride");

extern "C" const NiPoint3 NiPoint3_ZERO_2;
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
    if (invalid != accumulated.rotation.components[1])
        chosen = accumulated.rotation;
    NiQuaternion inverse = NiQuaternion_IDENTITY;
    if (sampled.rotation.components[1] != invalid)
        CopyRotation(inverse, NiQuaternion::UnitInverse(sampled.rotation));
    {
        NiQuaternion product(chosen);
        CopyRotation(inverse, product *= inverse);
    }
    inverse.ToRotation(out);
}

template<class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
private:
    T* m_pObject;
};

template<class Storage, class Owner> struct NiTFlags { Storage bits; };

class NiBlendInterpolator : public NiInterpolator
{
protected:
    struct InterpArrayItem
    {
        NiPointer<NiInterpolator> interpolator;
        float weight;
        float normalizedWeight;
        char priority;
        float easeSpinner;
        float updateTime;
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
    void CalculateValue(unsigned char index, float time, NiObjectNET* target);
    NiQuatTransform accumulated;
    AccumArrayItem* items;
    bool reset;
};
static_assert(sizeof(NiBlendAccumTransformInterpolator) == 120, "blend layout");

// src: PC_PDB_2019 0x141c28df0
void NiBlendAccumTransformInterpolator::CalculateValue(unsigned char index, float time, NiObjectNET* target)
{
    NiInterpolator* const source = m_pkInterpArray[index].interpolator;
    AccumArrayItem& item = items[index];
    if (source && time != item.lastTime)
    {
        const float invalid = real_ff7fffff;
        if (reset || item.previous.IsInvalid(invalid))
        {
            Sample(source, time, target, item.previous);
            NiQuaternion chosen = NiQuaternion_IDENTITY;
            if (invalid != accumulated.rotation.components[1])
                chosen = accumulated.rotation;
            NiQuaternion inverse = NiQuaternion_IDENTITY;
            if (item.previous.rotation.components[1] != invalid)
                CopyRotation(inverse, NiQuaternion::UnitInverse(item.previous.rotation));
            {
                NiQuaternion product(chosen);
                CopyRotation(inverse, product *= inverse);
            }
            inverse.ToRotation(item.referenceFrame);
        }

        if (!(time >= item.lastTime) && !reset)
        {
            float beginTime, endTime;
            source->GetActiveTimeRange(beginTime, endTime, true);
            NiQuatTransform endPose;
            Sample(source, endTime, target, endPose);
            NiQuatTransform beginPose;
            Sample(source, beginTime, target, beginPose);
            NiQuatTransform now;
            Sample(source, time, target, now);
            NiQuatTransform inverse;
            item.previous.Invert(inverse);
            item.delta = inverse * endPose;
            if (item.delta.GetTranslate().x != invalid)
                item.delta.SetTranslate(item.referenceFrame * item.delta.GetTranslate());
            SetFrame(accumulated, beginPose, item.referenceFrame, invalid);
            beginPose.Invert(inverse);
            item.previous = inverse * now;
            {
                const NiPoint3& point = item.previous.GetTranslate();
                if (point.x != invalid)
                    item.previous.SetTranslate(item.referenceFrame * point);
            }
            item.delta = item.delta * item.previous;
            item.previous = now;
        }
        else
        {
            NiQuatTransform now;
            Sample(source, time, target, now);
            NiQuatTransform inverse;
            item.previous.Invert(inverse);
            item.delta = inverse * now;
            if (item.delta.GetTranslate().x != invalid)
                item.delta.SetTranslate(item.referenceFrame * item.delta.GetTranslate());
            item.previous = now;
        }
        reset = false;
    }
    else
    {
        NiQuatTransform& pose = item.delta;
        pose.translation = NiPoint3_ZERO_2;
        for (unsigned int i = 0; i < 4; ++i)
            memcpy(&pose.rotation.components[i], &NiQuaternion_IDENTITY.components[i], sizeof(float));
        pose.scale = 1.0f;
    }
    item.lastTime = time;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_CalculateValue
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
