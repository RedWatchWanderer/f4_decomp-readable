// Functions of Havok/physics/physics/dynamics/motion/hknpMotionManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <atomic>
#include "hkPlanarPrelude.h"

// @f4 0x14175eb10
namespace ns_hknpMotionManager_MotionIterator_ctor {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct MotionEntry
{
    uint8_t unknown000[0x3f];
    uint8_t active;
    uint8_t unknown040[0x40];
};

struct hknpMotionManager
{
    uint8_t unknown000[8];
    MotionEntry* motions;
    uint8_t unknown010[0x1c];
    uint32_t count;
};

class MotionIterator
{
public:
    const hknpMotionManager* motionManager;
    uint32_t index;
};

MotionIterator* hknpMotionManager_MotionIterator_ctor(MotionIterator* object, const hknpMotionManager& manager)
{
    object->motionManager = &manager;
    object->index = 1;
    if (manager.count >= 1)
    {
        while (object->index <= manager.count)
        {
            int64_t slot = static_cast<int32_t>(object->index);
            if (manager.motions[slot].active != 0)
                return object;
            uint32_t next = static_cast<uint32_t>(slot + 1);
            object->index = next;
        }
    }
    object->index = 0x7fffffff;
    return object;
}
}   // namespace ns_hknpMotionManager_MotionIterator_ctor

// @f4 0x14175eb70
namespace ns_hknpMotionManager_ctor {
struct Bounds
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

Bounds* hknpMotionManager_ctor(Bounds* bounds)
{
    uint32_t zero = 0;
    bounds->unk14 = 0x80000000;
    memset(&bounds->unk08, zero, 12);
    bounds->unk1c = 0x7fffffff;
    bounds->unk20 = 0x7fffffff;
    memset(&bounds->unk28, zero, 20);
    bounds->unk3c = 0x80000000;
    return bounds;
}
}   // namespace ns_hknpMotionManager_ctor

// @f4 0x14175ece0
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpMotionManager_initialize {
#define g_vectorfConstants g_vectorfConstants_2

class hknpBodyManager;
struct hknpMotionId
    : hkHandle<unsigned int, 0x7fffffff, struct hknpMotionIdDiscriminant> {
  explicit hknpMotionId(unsigned int value) { m_value = value; }
};
struct hknpMotionPropertiesId
    : hkHandle<unsigned short, 65535,
               struct hknpMotionPropertiesIdBaseDiscriminant> {
  typedef hkHandle<unsigned short, 65535,
                   struct hknpMotionPropertiesIdBaseDiscriminant>
      Base;
  explicit hknpMotionPropertiesId(int v) : Base(v) {}
};
class hknpMotion {
public:
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
  unsigned m_firstAttachedBodyId, m_solverId;
  hkHalf m_linearVelocityCage[3], m_integrationFactor;
  hknpMotionPropertiesId m_motionPropertiesId;
  hkHalf m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
      m_previousStepAngularVelocity;
};
class hknpSpaceSplitter {
public:
  void *m_vtable;
  hkArray<unsigned> m_linksSortedForMultithreadedSolving;
  unsigned m_type;
  int m_numGridCells;
};
class hknpMotionManager {
public:
  struct CellData {
    hkArray<hknpMotionId> m_solverIdToMotionId;
  };
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
  hkBool m_motionBufferIsUserOwned;
  unsigned m_firstFreeMotionId, m_firstMarkedMotionId, m_numAllocatedMotions,
      m_numMarkedMotions, m_peakMotionIndex;
  hkArray<CellData> m_activeMotionGrid;
  hkBool m_isLocked;
  hkBool relocateMotionBuffer(hknpMotion *, unsigned);
  void initialize(hknpMotion *, int, hknpBodyManager *, hknpSpaceSplitter &);
};
// src: PC_PDB_2019 0x14175ece0
void hknpMotionManager::initialize(hknpMotion *userMotionBuffer, int capacity,
                                   hknpBodyManager *bodyManager,
                                   hknpSpaceSplitter &splitter) {
  m_bodyManager = bodyManager;
  relocateMotionBuffer(userMotionBuffer, capacity);
  hknpMotion &motion = m_motions[0];
  hkString::memClear16(&motion, sizeof(motion) / 16);
  motion.m_orientation.setIdentity();
  motion.m_cellIndex = 255;
  motion.m_motionPropertiesId = hknpMotionPropertiesId(0);
  m_motions[0].m_spaceSplitterWeight = 1;
  int cells = splitter.m_numGridCells;
  m_activeMotionGrid.setSize(cells);
  for (int i = 0; i < cells; ++i) {
    hkArray<hknpMotionId> &ids = m_activeMotionGrid[i].m_solverIdToMotionId;
    ids.reserve(4 * capacity / cells);
    ids.pushBack(hknpMotionId(0));
  }
  m_firstFreeMotionId = 1;
  m_numAllocatedMotions = 1;
  m_numMarkedMotions = 0;
  m_peakMotionIndex = 0;
  m_isLocked = false;
}
}   // namespace ns_hknpMotionManager_initialize
#pragma pop_macro("g_vectorfConstants")
