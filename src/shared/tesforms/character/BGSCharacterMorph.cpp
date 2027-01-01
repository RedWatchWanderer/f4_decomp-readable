// Functions of shared/tesforms/character/BGSCharacterMorph in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include "shared/ChainTarget.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/TableEntry.h"
#include "BSTScatterTable.h"

// @f4 0x1402a2c30  shared/tesforms/character/BGSCharacterMorph.cpp:69
namespace ns_BGSCharacterMorph_Transform_operator_assign {
namespace BGSCharacterMorph {
struct Transform { uint32_t kPosition_x,kPosition_y,kPosition_z,kRotation_x,kRotation_y,kRotation_z,kScale_x,kScale_y,kScale_z; };
}
void BGSCharacterMorph_Transform_operator_assign(BGSCharacterMorph::Transform* self, BGSCharacterMorph::Transform* arCopy)
{
    self->kPosition_x = arCopy->kPosition_x; self->kPosition_y = arCopy->kPosition_y; self->kPosition_z = arCopy->kPosition_z;
    self->kRotation_x = arCopy->kRotation_x; self->kRotation_y = arCopy->kRotation_y; self->kRotation_z = arCopy->kRotation_z;
    self->kScale_x = arCopy->kScale_x; self->kScale_y = arCopy->kScale_y; self->kScale_z = arCopy->kScale_z;
}
}   // namespace ns_BGSCharacterMorph_Transform_operator_assign

// @f4 0x1402a2ce0  shared/tesforms/character/BGSCharacterMorph.cpp:51
// Stand-ins (Q5 flagged until include/ has the types).
struct Row {
    float x;
    float y;
    float z;

    void operator+=(const Row& o) {
        x += o.x;
        y += o.y;
        z += o.z;
    }
};

namespace BGSCharacterMorph {
struct Transform {
    Row kPosition;
    Row kRotation;
    Row kScale;

    void BGSCharacterMorph_Transform_operator_add_assign(Transform* arAddend);
};
}

void BGSCharacterMorph::Transform::BGSCharacterMorph_Transform_operator_add_assign(BGSCharacterMorph::Transform* arAddend)
{
    kPosition += arAddend->kPosition;
    kRotation += arAddend->kRotation;
    kScale += arAddend->kScale;
}

// @f4 0x1402a2d70  shared/tesforms/character/BGSCharacterMorph.cpp:60
namespace ns_BGSCharacterMorph_Transform_operator_mul_assign {
// src: PC_PDB_2019 0x1402a2d70

struct NiPoint3
{
    float x; // +0x00
    float y; // +0x04
    float z; // +0x08

    NiPoint3& operator*=(float afScalar);
};

struct BGSCharacterMorph
{
    struct Transform
    {
        NiPoint3 kPosition; // +0x00
        NiPoint3 kRotation; // +0x0C
        NiPoint3 kScale;    // +0x18

        void operator*=(float afScalar);
    };
};

NiPoint3& NiPoint3::operator*=(float afScalar)
{
    x *= afScalar;
    y *= afScalar;
    z *= afScalar;
    return *this;
}

void BGSCharacterMorph::Transform::operator*=(float afScalar)
{
    kPosition *= afScalar;
    kRotation *= afScalar;
    kScale *= afScalar;
}
}   // namespace ns_BGSCharacterMorph_Transform_operator_mul_assign

// @f4 0x1402a2df0  shared/tesforms/character/BGSCharacterMorph.cpp:78
struct MorphPoint {
  float x, y, z;
};

struct BGSCharacterMorph_Transform {
  MorphPoint position, rotation;
  float scale;
  float extra[2];
};

struct BSStreamer_ScrapStreamer {
  unsigned char *BufferA;
  unsigned uiSize;
  unsigned char *pLoc;

  void write(float value) {
    const unsigned char *bytes = reinterpret_cast<const unsigned char *>(&value);
    for (unsigned i = 0; i < sizeof(value); ++i) {
      *pLoc = bytes[i];
      ++pLoc;
    }
  }
};

void BGSCharacterMorph_Transform_SaveTo(const BGSCharacterMorph_Transform &morph, BSStreamer_ScrapStreamer &writer) {
  writer.write(morph.position.x);
  writer.write(morph.position.y);
  writer.write(morph.position.z);
  writer.write(morph.rotation.x);
  writer.write(morph.rotation.y);
  writer.write(morph.rotation.z);
  writer.write(morph.scale);
  writer.write(morph.extra[0]);
  writer.write(morph.extra[1]);
}

// @f4 0x1402a3300  shared/tesforms/character/BGSCharacterMorph.cpp:120
namespace ns_BGSCharacterMorph_TransformMinMax_CalcWeightedTransform {
// src: PC_PDB_2019 0x1402a3300

namespace BGSCharacterMorph
{

struct Transform
{
    NiPoint3 kPosition;
    NiPoint3 kRotation;
    NiPoint3 kScale;
};

struct TransformMinMax
{
    Transform Minima;
    Transform Maxima;

    void CalcWeightedTransform(Transform& arResult, Transform const& arWeights, float aIntensity) const;
};

}

extern "C"
{

    extern const float DEG_TO_RAD_BGSCharacterMorph;  // DEG_TO_RAD
}

static inline void ScaleRad(NiPoint3& p, float f) throw()
{
    p.x = p.x * f;
    p.y = p.y * f;
    p.z = p.z * f;
}

// A positive weight selects the maximum, otherwise the minimum is used with
// its sign flipped.
static inline float Weighted(float aWeight, float aMin, float aMax)
{
    if (aWeight > 0.0f)
        return aWeight * aMax;
    return -(aWeight * aMin);
}

void BGSCharacterMorph::TransformMinMax::CalcWeightedTransform(BGSCharacterMorph::Transform& arResult, BGSCharacterMorph::Transform const& arWeights, float aIntensity) const
{
    arResult.kPosition.x = Weighted(arWeights.kPosition.x, Minima.kPosition.x, Maxima.kPosition.x) * aIntensity;
    arResult.kPosition.y = Weighted(arWeights.kPosition.y, Minima.kPosition.y, Maxima.kPosition.y) * aIntensity;
    arResult.kPosition.z = Weighted(arWeights.kPosition.z, Minima.kPosition.z, Maxima.kPosition.z) * aIntensity;

    arResult.kRotation.x = Weighted(arWeights.kRotation.x, Minima.kRotation.x, Maxima.kRotation.x) * aIntensity;
    arResult.kRotation.y = Weighted(arWeights.kRotation.y, Minima.kRotation.y, Maxima.kRotation.y) * aIntensity;
    float rotationZ = Weighted(arWeights.kRotation.z, Minima.kRotation.z, Maxima.kRotation.z);
    float degreesToRadians = DEG_TO_RAD_BGSCharacterMorph;
    arResult.kRotation.z = rotationZ * aIntensity;

    ScaleRad(arResult.kRotation, degreesToRadians);

    arResult.kScale.x = Weighted(arWeights.kScale.x, Minima.kScale.x, Maxima.kScale.x) * aIntensity;
    arResult.kScale.y = Weighted(arWeights.kScale.x, Minima.kScale.y, Maxima.kScale.y) * aIntensity;
    arResult.kScale.z = Weighted(arWeights.kScale.x, Minima.kScale.z, Maxima.kScale.z) * aIntensity;
}
}   // namespace ns_BGSCharacterMorph_TransformMinMax_CalcWeightedTransform

// @f4 0x1402a35e0  shared/tesforms/character/BGSCharacterMorph.cpp:153
namespace ns_BGSCharacterMorph_FacialBoneRegion_GetEffectiveAxes {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::TransformMinMax: the minimum and maximum transforms, nine floats each)
    struct TransformMinMax
    {
        float fMin[9];   // 0x00
        float fMax[9];   // 0x24
    };
}

// A hash map: 24-byte entries (key, value, next); a free entry has no next pointer.
// src: PC_PDB_2019 (BSTHashMap; layout from its use)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key kKey;          // 0x00
        Value kValue;      // 0x08
        Entry* pNext;      // 0x10
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    // Visits the entries until the functor stops.
    template <class F>
    __forceinline BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        iterator it = begin();
        const iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (; it != itEnd && eResult == BSContainer::Continue; ++it)
            eResult = arFunctor(it->kKey, it->kValue);
        return eResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
    unsigned __int64 uiPad18;   // 0x18
    Entry* pEntries;            // 0x20
};

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::FacialBoneRegion: its bones at 0x48; layout from its use)
    class FacialBoneRegion
    {
    public:
        unsigned int GetEffectiveAxes() const;

        char cData00[0x40];
        unsigned __int64 uiMapPad40;                                  // 0x40 (the map's first 8 bytes)
        BSTHashMap<BSFixedString, TransformMinMax*> BoneMinMaxMap;    // 0x48 (the map's scatter table; the PDB map starts at 0x40)
    };

    namespace
    {
        // The captures of the lambda that adds the axes each bone moves to the result.
        struct AxesCollector;
    }
}

// The body of that lambda (the game's lambda operator()), compiled as its own function: marks each axis that the
// minimum or the maximum moves.
static BSContainer::ForEachResult BGSCharacterMorph_lambda_8bf1454f_operator_call(const BGSCharacterMorph::AxesCollector* apClosure, const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax);

namespace BGSCharacterMorph
{
    namespace
    {
        struct AxesCollector
        {
            BSContainer::ForEachResult operator()(const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax) const
            {
                return BGSCharacterMorph_lambda_8bf1454f_operator_call(this, arBoneName, apMinMax);
            }

            unsigned int* puiAxes;
        };
    }
}

static BSContainer::ForEachResult BGSCharacterMorph_lambda_8bf1454f_operator_call(const BGSCharacterMorph::AxesCollector* apClosure, const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax)
{
    if (apMinMax)
    {
        if (apMinMax->fMin[0] != 0.0f)
            *apClosure->puiAxes |= 0x1;
        if (apMinMax->fMax[0] != 0.0f)
            *apClosure->puiAxes |= 0x1;
        if (apMinMax->fMin[1] != 0.0f)
            *apClosure->puiAxes |= 0x2;
        if (apMinMax->fMax[1] != 0.0f)
            *apClosure->puiAxes |= 0x2;
        if (apMinMax->fMin[2] != 0.0f)
            *apClosure->puiAxes |= 0x4;
        if (apMinMax->fMax[2] != 0.0f)
            *apClosure->puiAxes |= 0x4;
        if (apMinMax->fMin[3] != 0.0f)
            *apClosure->puiAxes |= 0x8;
        if (apMinMax->fMax[3] != 0.0f)
            *apClosure->puiAxes |= 0x8;
        if (apMinMax->fMin[4] != 0.0f)
            *apClosure->puiAxes |= 0x10;
        if (apMinMax->fMax[4] != 0.0f)
            *apClosure->puiAxes |= 0x10;
        if (apMinMax->fMin[5] != 0.0f)
            *apClosure->puiAxes |= 0x20;
        if (apMinMax->fMax[5] != 0.0f)
            *apClosure->puiAxes |= 0x20;
        if (apMinMax->fMin[6] != 0.0f)
            *apClosure->puiAxes |= 0x40;
        if (apMinMax->fMax[6] != 0.0f)
            *apClosure->puiAxes |= 0x40;
        if (apMinMax->fMin[7] != 0.0f)
            *apClosure->puiAxes |= 0x80;
        if (apMinMax->fMax[7] != 0.0f)
            *apClosure->puiAxes |= 0x80;
        if (apMinMax->fMin[8] != 0.0f)
            *apClosure->puiAxes |= 0x100;
        if (apMinMax->fMax[8] != 0.0f)
            *apClosure->puiAxes |= 0x100;
    }
    return BSContainer::Continue;
}

// src: PC_PDB_2019 0x1402a35e0
unsigned int BGSCharacterMorph::FacialBoneRegion::GetEffectiveAxes() const
{
    unsigned int uiaxes = 0;
    const AxesCollector kCollector = { &uiaxes };
    BoneMinMaxMap.ForEach(kCollector);
    return uiaxes;
}
}   // namespace ns_BGSCharacterMorph_FacialBoneRegion_GetEffectiveAxes

// @f4 0x1402a3690  shared/tesforms/character/BGSCharacterMorph.cpp:31
// src: PDB 1.10.155 name BGSCharacterMorph::GetWeightComponentName.
extern const char* const ppWeightComponentNamesA[];

// src: Thin, Muscular and Fat entries used in character bone-scale filenames.
const char* BGSCharacterMorph_GetWeightComponentName(int aeComponent)
{
    return ppWeightComponentNamesA[aeComponent];
}

// @f4 0x1402a36b0  shared/tesforms/character/BGSCharacterMorph.cpp:21
extern void* ppBodyMorphRegionNamesA[];

void* BGSCharacterMorph_QBodyMorphRegionName(int32_t aeRegion)
{
    return ppBodyMorphRegionNamesA[aeRegion];
}

// @f4 0x1402a36d0  shared/tesforms/character/BGSCharacterMorph.cpp:124
void* BGSCharacterMorph_lambda_6527b89e_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1402a36e0  shared/tesforms/character/BGSCharacterMorph.cpp:122
// Holds a pointer to a scale factor.
struct ScaledRate
{
	float* m_scale;  // 00

	float BGSCharacterMorph_lambda_6527b89e_operator_call(float afMin, float afMax, float afValue);
};

// For a positive amount, the positive rate times the amount; otherwise minus the negative rate times the amount;
// either way times the scale factor.
float ScaledRate::BGSCharacterMorph_lambda_6527b89e_operator_call(float afMin, float afMax, float afValue)
{
	return (afValue > 0.0f ? afMax * afValue : -(afMin * afValue)) * *m_scale;
}

// @f4 0x1402a3720  shared/tesforms/character/BGSCharacterMorph.cpp:196
void* BGSCharacterMorph_lambda_8bf1454f_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1402a3840  bssystem/BSBasicStreamer.h:141
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_float {
struct BSStreamer_BaseT_BSStreamer_ScrapAllocator { char pad0[0x10]; char* pLoc; };
BSStreamer_BaseT_BSStreamer_ScrapAllocator* BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_float(BSStreamer_BaseT_BSStreamer_ScrapAllocator* self, float aValue)
{
    char* b = (char*)&aValue;
    *self->pLoc++ = b[0];
    *self->pLoc++ = b[1];
    *self->pLoc++ = b[2];
    *self->pLoc++ = b[3];
    return self;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_float

// @f4 0x1402a3890  bscore/bsthashmap.h:332
namespace ns_BSTHashMapBase_ForEach_BSFixedString {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_ForEachImpl_lambda_8bf1454f(void*);

void BSTHashMapBase_ForEach_BSFixedString(Object* apArg1)
{
    BSTScatterTableBase_ForEachImpl_lambda_8bf1454f(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_ForEach_BSFixedString

// @f4 0x1402a38a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8bf1454f {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::TransformMinMax: the minimum and maximum transforms, nine floats each)
    struct TransformMinMax
    {
        float fMin[9];   // 0x00
        float fMax[9];   // 0x24
    };
}

// A hash map: 24-byte entries (key, value, next); a free entry has no next pointer.
// src: PC_PDB_2019 (BSTHashMap; layout from its use)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key kKey;          // 0x00
        Value kValue;      // 0x08
        Entry* pNext;      // 0x10
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    // Visits the entries until the functor stops.
    template <class F>
    __forceinline BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        iterator it = begin();
        const iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (; it != itEnd && eResult == BSContainer::Continue; ++it)
            eResult = arFunctor(it->kKey, it->kValue);
        return eResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
    unsigned __int64 uiPad18;   // 0x18
    Entry* pEntries;            // 0x20
};

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::FacialBoneRegion: its bones at 0x48; layout from its use)
    class FacialBoneRegion
    {
    public:
        unsigned int GetEffectiveAxes() const;

        char cData00[0x40];
        unsigned __int64 uiMapPad40;                                  // 0x40 (the map's first 8 bytes)
        BSTHashMap<BSFixedString, TransformMinMax*> BoneMinMaxMap;    // 0x48 (the map's scatter table; the PDB map starts at 0x40)
    };

    namespace
    {
        // The captures of the lambda that adds the axes each bone moves to the result.
        struct AxesCollector;
    }
}

// The body of that lambda (the game's lambda operator()), compiled as its own function: marks each axis that the
// minimum or the maximum moves.
static BSContainer::ForEachResult BGSCharacterMorph_lambda_8bf1454f_operator_call(const BGSCharacterMorph::AxesCollector* apClosure, const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax);

namespace BGSCharacterMorph
{
    namespace
    {
        struct AxesCollector
        {
            BSContainer::ForEachResult operator()(const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax) const
            {
                return BGSCharacterMorph_lambda_8bf1454f_operator_call(this, arBoneName, apMinMax);
            }

            unsigned int* puiAxes;
        };
    }
}

static BSContainer::ForEachResult BGSCharacterMorph_lambda_8bf1454f_operator_call(const BGSCharacterMorph::AxesCollector* apClosure, const BSFixedString& arBoneName, BGSCharacterMorph::TransformMinMax* apMinMax)
{
    if (apMinMax)
    {
        if (apMinMax->fMin[0] != 0.0f)
            *apClosure->puiAxes |= 0x1;
        if (apMinMax->fMax[0] != 0.0f)
            *apClosure->puiAxes |= 0x1;
        if (apMinMax->fMin[1] != 0.0f)
            *apClosure->puiAxes |= 0x2;
        if (apMinMax->fMax[1] != 0.0f)
            *apClosure->puiAxes |= 0x2;
        if (apMinMax->fMin[2] != 0.0f)
            *apClosure->puiAxes |= 0x4;
        if (apMinMax->fMax[2] != 0.0f)
            *apClosure->puiAxes |= 0x4;
        if (apMinMax->fMin[3] != 0.0f)
            *apClosure->puiAxes |= 0x8;
        if (apMinMax->fMax[3] != 0.0f)
            *apClosure->puiAxes |= 0x8;
        if (apMinMax->fMin[4] != 0.0f)
            *apClosure->puiAxes |= 0x10;
        if (apMinMax->fMax[4] != 0.0f)
            *apClosure->puiAxes |= 0x10;
        if (apMinMax->fMin[5] != 0.0f)
            *apClosure->puiAxes |= 0x20;
        if (apMinMax->fMax[5] != 0.0f)
            *apClosure->puiAxes |= 0x20;
        if (apMinMax->fMin[6] != 0.0f)
            *apClosure->puiAxes |= 0x40;
        if (apMinMax->fMax[6] != 0.0f)
            *apClosure->puiAxes |= 0x40;
        if (apMinMax->fMin[7] != 0.0f)
            *apClosure->puiAxes |= 0x80;
        if (apMinMax->fMax[7] != 0.0f)
            *apClosure->puiAxes |= 0x80;
        if (apMinMax->fMin[8] != 0.0f)
            *apClosure->puiAxes |= 0x100;
        if (apMinMax->fMax[8] != 0.0f)
            *apClosure->puiAxes |= 0x100;
    }
    return BSContainer::Continue;
}

// The bone map's ForEachImpl with the effective-axes lambda, compiled out of line (in the original a member
// template, BSTScatterTableBase<...>::ForEachImpl<lambda>(const lambda& aFunctor) const; the map comes first here).
// src: PC_PDB_2019 0x1402a38a0
BSContainer::ForEachResult BSTScatterTableBase_ForEachImpl_lambda_8bf1454f(const BSTHashMap<BSFixedString, BGSCharacterMorph::TransformMinMax*>& arMap, const BGSCharacterMorph::AxesCollector& aFunctor)
{
    return arMap.ForEach(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8bf1454f

// @f4 0x1402a3930  bscore/BSTScatterTable.h:342
namespace BGSCharacterMorph { struct TransformMinMax; }
template bool BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableEntry*, unsigned int, const BSFixedString&, BGSCharacterMorph::TransformMinMax*&) const;

// @f4 0x1402a39a0  bscore/BSTScatterTable.h:438
namespace BGSCharacterMorph { struct TransformMinMax; }
template bool BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableEntry*, unsigned int, const BSFixedString&, BGSCharacterMorph::TransformMinMax* const&, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1402a3b10  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_TransformMinMax(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_TransformMinMax_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);
namespace BGSCharacterMorph { struct TransformMinMax; }
template bool BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableBase::SetAtImpl(const BSFixedString&, BGSCharacterMorph::TransformMinMax* const&, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1402a3ba0  bscore/BSTScatterTable.h:1611
void BSFixedString_ctor_2(void*, void*, void*);
namespace BGSCharacterMorph { struct TransformMinMax; }
template BSTScatterTableDefaultKVStorage<BSFixedString, BGSCharacterMorph::TransformMinMax*>::BSTScatterTableDefaultKVStorage(const BSFixedString&, BGSCharacterMorph::TransformMinMax* const&);

// @f4 0x1402a3bd0  bscore/BSTScatterTable.h:70
namespace BGSCharacterMorph { struct TransformMinMax; }
template BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax*, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry*, const BSFixedString&, BGSCharacterMorph::TransformMinMax* const&);

// @f4 0x1402a3ca0
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
namespace BGSCharacterMorph {
struct TransformMinMax { float f[18]; };
}
BGSCharacterMorph::TransformMinMax* BGSCharacterMorph_TransformMinMax_ctor(BGSCharacterMorph::TransformMinMax* self)
{
    self->f[0] = NiPoint3_ZERO; self->f[1] = NiPoint3_ZERO_y; self->f[2] = NiPoint3_ZERO_z;
    self->f[3] = NiPoint3_ZERO; self->f[4] = NiPoint3_ZERO_y; self->f[5] = NiPoint3_ZERO_z;
    self->f[6] = NiPoint3_ZERO; self->f[7] = NiPoint3_ZERO_y; self->f[8] = NiPoint3_ZERO_z;
    self->f[9] = NiPoint3_ZERO; self->f[10] = NiPoint3_ZERO_y; self->f[11] = NiPoint3_ZERO_z;
    self->f[12] = NiPoint3_ZERO; self->f[13] = NiPoint3_ZERO_y; self->f[14] = NiPoint3_ZERO_z;
    self->f[15] = NiPoint3_ZERO; self->f[16] = NiPoint3_ZERO_y; self->f[17] = NiPoint3_ZERO_z;
    return self;
}

// @f4 0x1402a3d90
namespace BGSCharacterMorph { struct TransformMinMax; }
template BSTScatterTableDefaultKVStorage<BSFixedString, BGSCharacterMorph::TransformMinMax*>::~BSTScatterTableDefaultKVStorage();

// @f4 0x1402a3da0  bscore/BSTScatterTable.h:807
namespace BGSCharacterMorph { struct TransformMinMax; }
template BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableBase::ConstIterator::~ConstIterator();

// @f4 0x1402a3db0  bscore/BSTScatterTable.h:122
namespace BGSCharacterMorph { struct TransformMinMax; }
template void BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableKernel::NoOpPreviousValueFunctor::operator=(BGSCharacterMorph::TransformMinMax* const&);

// @f4 0x1402a3dc0  bscore/BSTScatterTable.h:825
namespace BGSCharacterMorph { struct TransformMinMax; }
template bool BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableBase::ConstIterator::operator!=(const BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableBase::ConstIterator&) const;

// @f4 0x1402a3dd0  bscore/BSTScatterTable.h:829
namespace BGSCharacterMorph { struct TransformMinMax; }
template const BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableBase::ConstIterator& BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableBase::ConstIterator::operator++();

// @f4 0x1402a3df0  bscore/BSTScatterTable.h:1665
namespace BGSCharacterMorph { struct TransformMinMax; }
template BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x1402a3e80  bscore/BSTScatterTable.h:209
void BSFixedString_ctor_2(ChainTarget* target, void* key);
void BSTScatterTableKernel_ConstructEntry_TransformMinMax(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_2(target, key);
    target->unk08 = *link;
    target->pNext = payload;
}
namespace BGSCharacterMorph { struct TransformMinMax; }
template void BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableKernel::ConstructEntry(BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableEntry*, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableEntry*, const BSFixedString&, BGSCharacterMorph::TransformMinMax* const&);

// @f4 0x1402a3ed0  bscore/BSTScatterTable.h:1666
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);
namespace BGSCharacterMorph { struct TransformMinMax; }
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, BGSCharacterMorph::TransformMinMax*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x1402a3f50  bscore/BSTScatterTable.h:301
namespace BGSCharacterMorph { struct TransformMinMax; }
template const BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableEntry* BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableEntry*, unsigned int, const BSFixedString&) const;

// @f4 0x1402a3fb0  bscore/BSTScatterTable.h:1133
namespace BGSCharacterMorph { struct TransformMinMax; }
template bool BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableBase::GetAtImpl(const BSFixedString&, BGSCharacterMorph::TransformMinMax*&) const;

// @f4 0x1402a4050  bscore/BSTScatterTable.h:236
namespace BGSCharacterMorph { struct TransformMinMax; }
template BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableEntry* BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableEntry*);

// @f4 0x1402a4180  bscore/BSTScatterTable.h:916
namespace BGSCharacterMorph { struct TransformMinMax; }
template void BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableBase::Rehash();

// @f4 0x1402a42a0  bscore/BSTScatterTable.h:370
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TransformMinMax(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BGSCharacterMorph_TransformMinMax(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(hash) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), entry, sizeof(*entry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TransformMinMax(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = phead->next;
                phead->next = freeEntry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
                pcoll->next = freeEntry;
                memcpy_s(phead, sizeof(*phead), entry, sizeof(*entry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
namespace BGSCharacterMorph { struct TransformMinMax; }
template bool BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableEntry*);

// @f4 0x1402a43f0  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_TransformMinMax_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TransformMinMax(HashMap* map);
namespace BGSCharacterMorph { struct TransformMinMax; }
template bool BSTDefaultScatterTable<BSFixedString, BGSCharacterMorph::TransformMinMax*>::TableBase::SetAtImpl(const BSFixedString&, BGSCharacterMorph::TransformMinMax* const&);
