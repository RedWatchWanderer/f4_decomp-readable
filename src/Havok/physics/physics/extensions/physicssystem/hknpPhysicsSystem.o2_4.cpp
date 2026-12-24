// Functions of Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1414de050
namespace ns_hknpPhysicsSystemData_disableCollisionsBetweenConstraintBodies {
extern void updateConstraintBodiesCollisionFilters(uint64_t, uint64_t, uint32_t, uint64_t);

void hknpPhysicsSystemData_disableCollisionsBetweenConstraintBodies(int64_t argument1,uint32_t argument2)
{
  int value1;
  int64_t value2;
  uint32_t buffer8 [2];

  value1 = 0;
  buffer8[0] = 0;
  if (0 < *(int *)(argument1 + 0x58)) {
    value2 = 0;
    do {
      updateConstraintBodiesCollisionFilters((uint64_t)((int64_t)*(int *)(*(int64_t *)(argument1 + 0x50) + 8 + value2) * 0x60 +
                    *(int64_t *)(argument1 + 0x40) + 0x14), (uint64_t)(*(int64_t *)(argument1 + 0x40) + 0x14 +
                    (int64_t)*(int *)(*(int64_t *)(argument1 + 0x50) + 0xc + value2) * 0x60), (uint32_t)(argument2), (uint64_t)(buffer8));
      value1 = value1 + 1;
      value2 = value2 + 0x18;
    } while (value1 < *(int *)(argument1 + 0x58));
  }
  return;
}
}   // namespace ns_hknpPhysicsSystemData_disableCollisionsBetweenConstraintBodies

// @f4 0x1414de140
namespace ns_hknpPhysicsSystemData_addMotion {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator;

struct hknpMotionId
{
    unsigned int m_value;
};

struct hknpMotionCinfo
{
    __m128 m_data[7];
};

template <class T, class Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpPhysicsSystemData
{
public:
    hknpMotionId addMotion(const hknpMotionCinfo& newMotion);

private:
    unsigned char pad00[0x30];
    hkArray<hknpMotionCinfo, hkContainerHeapAllocator> m_motionCinfos;
    unsigned char pad40[0x40];
};

extern "C" void hkArrayUtil_reserveMore(void* allocator, void* array, int elementSize);

// src: PC_PDB_2019 0x1414de140
hknpMotionId hknpPhysicsSystemData::addMotion(const hknpMotionCinfo& newMotion)
{
    hknpMotionId id;
    id.m_value = (unsigned int)m_motionCinfos.m_size;

    hkArray<hknpMotionCinfo, hkContainerHeapAllocator>* motions = &m_motionCinfos;

    if (motions->m_size == (motions->m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, motions, 0x70);
    }

    hknpMotionCinfo* slot = &motions->m_data[motions->m_size];
    if (slot != 0)
    {
        *slot = newMotion;
    }
    ++motions->m_size;

    return id;
}
}   // namespace ns_hknpPhysicsSystemData_addMotion

// @f4 0x1414de1e0
namespace ns_hknpPhysicsSystemData_checkConsistency {
class hknpPhysicsSystemData
{
public:
    virtual void checkConsistency() const;
};

// src: PC_PDB_2019 0x1414de1e0
void hknpPhysicsSystemData::checkConsistency() const
{
}
}   // namespace ns_hknpPhysicsSystemData_checkConsistency
