// Functions of Havok/animation/animation/animation/hkaAnimationBinding in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419ab660
namespace ns_hkaAnimationBinding_findTrackIndexFromBoneIndex {
// src: PC_PDB_2019 0x1419ab660 (hkaAnimationBinding::findTrackIndexFromBoneIndex)
// The track that drives boneIndex: the bone itself without a mapping, the same index when it maps to itself,
// otherwise the first track mapped to it, or -1.
short hkaAnimationBinding_findTrackIndexFromBoneIndex(short boneIndex, int numTracks, const short* trackToBoneIndices)
{
    if (!trackToBoneIndices) {
        return boneIndex;
    }
    if (boneIndex < numTracks && trackToBoneIndices[boneIndex] == boneIndex) {
        return boneIndex;
    }
    for (short i = 0; i < numTracks; i++) {
        if (trackToBoneIndices[i] == boneIndex) {
            return i;
        }
    }
    return -1;
}
}   // namespace ns_hkaAnimationBinding_findTrackIndexFromBoneIndex

// @f4 0x1419ab6c0
namespace ns_hkaAnimationBinding_isMonotonic {
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

class hkaAnimation;

template<typename T>
class hkRefPtr
{
public:
    T* m_pntr;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    enum BlendHint {};

    bool isMonotonic() const;

    hkStringPtr m_originalSkeletonName;
    hkRefPtr<hkaAnimation> m_animation;
    hkArray<short, hkContainerHeapAllocator> m_transformTrackToBoneIndices;
    hkArray<short, hkContainerHeapAllocator> m_floatTrackToFloatSlotIndices;
    hkArray<short, hkContainerHeapAllocator> m_partitionIndices;
    hkEnum<BlendHint, signed char> m_blendHint;
};

// True when both track-to-index maps are strictly increasing.
// src: PC_PDB_2019 0x1419ab6c0
bool hkaAnimationBinding::isMonotonic() const
{
    for (int i = 1; i < m_transformTrackToBoneIndices.getSize(); i++)
    {
        if (m_transformTrackToBoneIndices[i] <= m_transformTrackToBoneIndices[i - 1])
            return false;
    }
    for (int i = 1; i < m_floatTrackToFloatSlotIndices.getSize(); i++)
    {
        if (m_floatTrackToFloatSlotIndices[i] <= m_floatTrackToFloatSlotIndices[i - 1])
            return false;
    }
    return true;
}
}   // namespace ns_hkaAnimationBinding_isMonotonic

// @f4 0x1419ab740
namespace ns_hkaAnimationBinding_setIdentity {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    uint8_t pad2c[0xc];
    int m38; // +0x38
};


int hkaAnimationBinding_setIdentity(Object* apArg1)
{
    apArg1->m28 = 0;
    apArg1->m38 = 0;
    return 0;
}
}   // namespace ns_hkaAnimationBinding_setIdentity
