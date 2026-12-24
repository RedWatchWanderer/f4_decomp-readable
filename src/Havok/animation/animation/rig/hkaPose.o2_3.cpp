// Functions of Havok/animation/animation/rig/hkaPose in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1418be050
namespace ns_hkaPose_checkPoseTransformsValidity {
// src: PC_PDB_2019 0x1418be050
// Havok/Animation/Animation/Rig/hkaPose.cpp: a pose is valid when no bone is dirty in both spaces and
// every clean transform (model or local) is finite and normalized.

// src: PC_PDB_2019 (hkBool)
class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

// src: Havok (hkArray, reduced)
template <typename T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 (hkQsTransformf, 48 bytes)
class hkQsTransformf
{
public:
    bool isOk(const float epsilon = 1e-3f) const;

    float m_translation[4];
    float m_rotation[4];
    float m_scale[4];
};

// src: PC_PDB_2019 (hkaBone)
struct hkaBone;

// src: PC_PDB_2019 (hkaSkeleton, reduced)
class hkaSkeleton
{
public:
    char m_pad[0x28];
    hkArray<hkaBone> m_bones;       // 0x28
};

// src: PC_PDB_2019 (hkaPose, reduced)
class hkaPose
{
public:
    enum PoseFlags
    {
        F_BONE_LOCAL_DIRTY = 0x1,
        F_BONE_MODEL_DIRTY = 0x2
    };

    hkBool checkPoseTransformsValidity() const;

    const hkaSkeleton* m_skeleton;          // 0x00
    hkArray<hkQsTransformf> m_localPose;    // 0x08
    hkArray<hkQsTransformf> m_modelPose;    // 0x18
    hkArray<unsigned int> m_boneFlags;      // 0x28
    bool m_modelInSync;                     // 0x38
    bool m_localInSync;                     // 0x39
    hkArray<float> m_floatSlotValues;       // 0x40
};

hkBool hkaPose::checkPoseTransformsValidity() const
{
    const int numBones = m_skeleton->m_bones.getSize();
    for (int i = 0; i < numBones; i++)
    {
        const unsigned int flags = m_boneFlags[i];
        if ((flags & F_BONE_MODEL_DIRTY) && (flags & F_BONE_LOCAL_DIRTY))
        {
            return false;
        }
        if (!(flags & F_BONE_MODEL_DIRTY))
        {
            if (!m_modelPose[i].isOk())
            {
                return false;
            }
        }
        if (!(m_boneFlags[i] & F_BONE_LOCAL_DIRTY))
        {
            if (!m_localPose[i].isOk())
            {
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_hkaPose_checkPoseTransformsValidity

// @f4 0x1418be120
namespace ns_hkArrayBase_float_reserveExactly {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h
// src: PC_PDB_2019 0x1418be120 (struct hkResult hkArrayBase<float>::_reserveExactly(class hkMemoryAllocator &,int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserveExactly(hkMemoryAllocator& alloc, int n);

    uint8_t unknown000[0xc];
    int m_capacityAndFlags;
};

template <typename T>
hkResult hkArrayBase<T>::_reserveExactly(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n)
    {
        return hkArrayUtil::_reserve(alloc, this, n, sizeof(T));
    }

    return HK_SUCCESS;
}

template hkResult hkArrayBase<float>::_reserveExactly(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_float_reserveExactly

// @f4 0x1418be1c0
namespace ns_hkaPose_makeFirstChildrenModelSpace {
extern void hkaPose_calculateBoneModelSpace(uint64_t, uint32_t);

void hkaPose_makeFirstChildrenModelSpace(int64_t *argument1,int argument2)
{
  int value1;
  int64_t value2;
  int value3;

  value3 = argument2 + 1;
  value1 = *(int *)(*argument1 + 0x30);
  for (value2 = (int64_t)value3; value2 < value1; value2 = value2 + 1) {
    if (*(short *)(*(int64_t *)(*argument1 + 0x18) + value2 * 2) == argument2) {
      if ((*(uint8_t *)(argument1[5] + value2 * 4) & 2) != 0) {
        hkaPose_calculateBoneModelSpace((uint64_t)(argument1), (uint32_t)(value3));
      }
      *(uint32_t *)(argument1[5] + value2 * 4) = 1;
      *(uint8_t *)((int64_t)argument1 + 0x39) = 0;
    }
    value3 = value3 + 1;
  }
  return;
}
}   // namespace ns_hkaPose_makeFirstChildrenModelSpace

// @f4 0x1418be260
namespace ns_hkArray_float_hkContainerHeapAllocator_reserveExactly {
// The static member hkContainerHeapAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1418be260 (struct hkResult hkArray<float,struct hkContainerHeapAllocator>::reserveExactly(int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserveExactly(hkMemoryAllocator& alloc, int n);

    uint8_t unknown000[0xc];
    int m_capacityAndFlags;
};

template <typename T>
hkResult hkArrayBase<T>::_reserveExactly(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n)
    {
        return hkArrayUtil::_reserve(alloc, this, n, sizeof(T));
    }

    return HK_SUCCESS;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    hkResult reserveExactly(int size);
};

template <typename T, typename Allocator>
hkResult hkArray<T, Allocator>::reserveExactly(int size)
{
    return hkArrayBase<T>::_reserveExactly(AllocatorType().get(this), size);
}

template hkResult hkArray<float, hkContainerHeapAllocator>::reserveExactly(int size);
}   // namespace ns_hkArray_float_hkContainerHeapAllocator_reserveExactly
