// Functions of Havok/animation/animation/animation/util/hkaPartitionedAnimationUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>

// @f4 0x1419891d0
namespace ns_hkaPartitionedAnimationUtility_getPartitionIndices {
class hkaSkeleton : public hkReferencedObject {
public:
  struct Partition {
    hkStringPtr m_name;
    short m_startBoneIndex, m_numBones;
  };
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<class hkaBone> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
  hkArray<float> m_referenceFloats;
  hkArray<hkStringPtr> m_floatSlots;
  struct LocalFrameOnBone;
  hkArray<LocalFrameOnBone> m_localFrames;
  hkArray<Partition> m_partitions;
  short findPartition(const char *name) const {
    const int count = m_partitions.getSize();
    for (short i = 0; i < count; ++i) {
      if (hkString::strCmp(name, m_partitions[i].m_name.cString()) == 0)
        return i;
    }
    return -1;
  }
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  explicit __forceinline hkLocalArray(int count) : m_initialCapacity(count) {
    this->m_data = count ? hkAllocateStack<T>(count) : 0;
    this->m_capacityAndFlags = count | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
class hkaPartitionedAnimationUtility {
  static void sortPartitionNames(hkStringPtr *, int, const hkaSkeleton *,
                                 hkStringPtr *);
public:
  static void getPartitionIndices(hkStringPtr *, int, const hkaSkeleton *, short *);
};
// src: PC_PDB_2019 0x1419891d0
void hkaPartitionedAnimationUtility::getPartitionIndices(
    hkStringPtr *partitionNames, int numPartitionNames,
    const hkaSkeleton *skeleton, short *partitionIndicesOut) {
  hkLocalArray<hkStringPtr> sortedNames(numPartitionNames);
  sortedNames.setSize(numPartitionNames);
  sortPartitionNames(partitionNames, numPartitionNames, skeleton, sortedNames.begin());
  for (int i = 0; i < numPartitionNames; ++i)
    partitionIndicesOut[i] = skeleton->findPartition(sortedNames[i].cString());
}
}   // namespace ns_hkaPartitionedAnimationUtility_getPartitionIndices

// @f4 0x141989630
namespace ns_hkaPartitionedAnimationUtility_getPartitionsFromIndices {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

class hkStringPtr {
public:
    hkStringPtr(const hkStringPtr& other);
    const char* m_stringAndFlag;
};

struct hkContainerHeapAllocator {};

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        new (m_data + m_size) T(e);
        m_size++;
    }
};

class hkaSkeleton
{
public:
    struct Partition
    {
        Partition(const Partition& o) : m_name(o.m_name), m_startBoneIndex(o.m_startBoneIndex), m_numBones(o.m_numBones) {}
        hkStringPtr m_name;
        short m_startBoneIndex;
        short m_numBones;
    };

    char pad[0x78];
    hkArray<Partition, hkContainerHeapAllocator> m_partitions;
};

class hkaPartitionedAnimationUtility
{
public:
    static void getPartitionsFromIndices(const hkaSkeleton* skeleton, const hkArray<short, hkContainerHeapAllocator>& partitionIndices, hkArray<hkaSkeleton::Partition, hkContainerHeapAllocator>& partitionsOut);
};

// src: PC_PDB_2019 0x141989630
void hkaPartitionedAnimationUtility::getPartitionsFromIndices(const hkaSkeleton* skeleton, const hkArray<short, hkContainerHeapAllocator>& partitionIndices, hkArray<hkaSkeleton::Partition, hkContainerHeapAllocator>& partitionsOut)
{
    for (int i = 0; i < partitionIndices.m_size; ++i)
        partitionsOut.pushBack(skeleton->m_partitions.m_data[partitionIndices.m_data[i]]);
}
}   // namespace ns_hkaPartitionedAnimationUtility_getPartitionsFromIndices

// @f4 0x141989c20
namespace ns_hkaPartitionedAnimationUtility_sortPartitionNames {
class hkaSkeleton : public hkReferencedObject {
public:
  struct Partition {
    hkStringPtr m_name;
    short m_startBoneIndex, m_numBones;
  };
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<class hkaBone> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
  hkArray<float> m_referenceFloats;
  hkArray<hkStringPtr> m_floatSlots;
  struct LocalFrameOnBone;
  hkArray<LocalFrameOnBone> m_localFrames;
  hkArray<Partition> m_partitions;
  short findPartition(const char *name) const {
    const int count = m_partitions.getSize();
    for (short i = 0; i < count; ++i) {
      if (hkString::strCmp(name, m_partitions[i].m_name.cString()) == 0)
        return i;
    }
    return -1;
  }
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  explicit __forceinline hkLocalArray(int count) : m_initialCapacity(count) {
    this->m_data = count ? hkAllocateStack<T>(count) : 0;
    this->m_capacityAndFlags = count | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
class hkaPartitionedAnimationUtility {
  static void sortPartitionNames(hkStringPtr *, int, const hkaSkeleton *,
                                 hkStringPtr *);
};
// src: PC_PDB_2019 0x141989c20
void hkaPartitionedAnimationUtility::sortPartitionNames(
    hkStringPtr *partitionNames, int numParitionNames,
    const hkaSkeleton *skeleton, hkStringPtr *partitionNamesOut) {
  const int count = skeleton->m_partitions.getSize();
  hkLocalArray<hkStringPtr> sortedPartitionList(count);
  sortedPartitionList.setSize(count);
  for (int i = 0; i < numParitionNames; ++i) {
    const int index = skeleton->findPartition(partitionNames[i].cString());
    if (index >= 0)
      sortedPartitionList[index] = partitionNames[i];
  }
  int written = 0;
  for (int i = 0; i < count; ++i) {
    if (sortedPartitionList[i].cString()) {
      partitionNamesOut[written] = sortedPartitionList[i];
      ++written;
    }
  }
}
}   // namespace ns_hkaPartitionedAnimationUtility_sortPartitionNames
