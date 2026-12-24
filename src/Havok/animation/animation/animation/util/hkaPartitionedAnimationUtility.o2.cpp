// Functions of Havok/animation/animation/animation/util/hkaPartitionedAnimationUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14198a010
namespace ns_hkAlgorithm_insertionSort_short {
void hkAlgorithm_insertionSort_short(int64_t argument1,int argument2)
{
  short value1;
  short value2;
  int64_t value3;
  int64_t value4;
  int value5;
  int value6;

  value6 = 0;
  value4 = 0;
  if (0 < argument2) {
    do {
      value1 = *(short *)(argument1 + value4 * 2);
      value5 = value6;
      for (value3 = value4;
          (0 < value5 && (value2 = *(short *)(argument1 + -2 + value3 * 2), value1 < value2));
          value3 = value3 + -1) {
        value5 = value5 + -1;
        *(short *)(argument1 + value3 * 2) = value2;
      }
      value6 = value6 + 1;
      value4 = value4 + 1;
      *(short *)(argument1 + value3 * 2) = value1;
    } while (value6 < argument2);
  }
  return;
}
}   // namespace ns_hkAlgorithm_insertionSort_short

// @f4 0x14198a080
namespace ns_hkAlgorithm_insertionSort_short_hkAlgorithm_less_short {
void hkAlgorithm_insertionSort_short_hkAlgorithm_less_short(int64_t argument1,int argument2)
{
  short value1;
  short value2;
  int64_t value3;
  int64_t value4;
  int value5;
  int value6;

  value6 = 0;
  value4 = 0;
  if (0 < argument2) {
    do {
      value1 = *(short *)(argument1 + value4 * 2);
      value5 = value6;
      for (value3 = value4;
          (0 < value5 && (value2 = *(short *)(argument1 + -2 + value3 * 2), value1 < value2));
          value3 = value3 + -1) {
        value5 = value5 + -1;
        *(short *)(argument1 + value3 * 2) = value2;
      }
      value6 = value6 + 1;
      value4 = value4 + 1;
      *(short *)(argument1 + value3 * 2) = value1;
    } while (value6 < argument2);
  }
  return;
}
}   // namespace ns_hkAlgorithm_insertionSort_short_hkAlgorithm_less_short

// @f4 0x14198a350
namespace ns_hkaSkeleton_getPartitionIndexFromName {
typedef int16_t hkInt16;

namespace hkString
{
    int strCmp(const char* string1, const char* string2);
}

class hkStringPtr
{
public:
    enum { OWNED_FLAG = 0x1 };

    const char* cString() const
    {
        return reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(m_stringAndFlag) & ~uintptr_t(OWNED_FLAG));
    }

    operator const char*() const { return cString(); }

    const char* m_stringAndFlag;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

struct hkaBone;
struct hkQsTransformf;

class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;

    struct Partition
    {
        hkStringPtr m_name;
        hkInt16     m_startBoneIndex;
        hkInt16     m_numBones;
    };

    hkInt16 getPartitionIndexFromName(const char* partitionName) const;

    hkStringPtr                                         m_name;
    hkArray<hkInt16, hkContainerHeapAllocator>          m_parentIndices;
    hkArray<hkaBone, hkContainerHeapAllocator>          m_bones;
    hkArray<hkQsTransformf, hkContainerHeapAllocator>   m_referencePose;
    hkArray<float, hkContainerHeapAllocator>            m_referenceFloats;
    hkArray<hkStringPtr, hkContainerHeapAllocator>      m_floatSlots;
    hkArray<LocalFrameOnBone, hkContainerHeapAllocator> m_localFrames;
    hkArray<Partition, hkContainerHeapAllocator>        m_partitions;
};

// src: PC_PDB_2019 0x14198a350
hkInt16 hkaSkeleton::getPartitionIndexFromName(const char* partitionName) const
{
    const int numPartitions = m_partitions.getSize();
    for (hkInt16 i = 0; i < numPartitions; i++)
    {
        if (hkString::strCmp(partitionName, m_partitions[i].m_name) == 0)
        {
            return i;
        }
    }
    return -1;
}
}   // namespace ns_hkaSkeleton_getPartitionIndexFromName
