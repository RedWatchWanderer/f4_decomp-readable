// Functions of Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1416d6360
namespace ns_StreamContactSolver_skipContact {
class hknpCsUint8Reader;
extern const void *hkBlockStreamBase_Reader_advanceToNewBlock(hknpCsUint8Reader *);
class hknpCsUint8Reader {
public:
  const void *m_currentBlock;
  const char *m_currentByteLocation;
  int m_numElementsToReadInOtherBlocks;
  int m_numElementsToReadInThisBlock;
  void advance(int size) {
    if (--m_numElementsToReadInThisBlock > 0)
      m_currentByteLocation += size;
    else
      hkBlockStreamBase_Reader_advanceToNewBlock(this);
  }
};
struct hknpStreamContactJacobian {
  unsigned char flags, solverFlags, numContactPoints, frictionType,
      modifierFlags;
  unsigned char bodyFlags, surfaceFlags, quality;
  unsigned bodyA, bodyB, motionA, motionB;
  float friction;
  unsigned material;
  __m128 normal;
  unsigned manifoldId;
  unsigned short indexA, indexB;
  const void *cache;
  void copyFrom(const hknpStreamContactJacobian &s) {
    flags = s.flags;
    solverFlags = s.solverFlags;
    numContactPoints = s.numContactPoints;
    frictionType = s.frictionType;
    modifierFlags = s.modifierFlags;
    bodyFlags = s.bodyFlags;
    surfaceFlags = s.surfaceFlags;
    quality = s.quality;
    bodyA = s.bodyA;
    bodyB = s.bodyB;
    motionA = s.motionA;
    motionB = s.motionB;
    friction = s.friction;
    material = s.material;
    normal = s.normal;
    manifoldId = s.manifoldId;
    indexA = s.indexA;
    indexB = s.indexB;
    cache = s.cache;
  }
  int modifierSize() const {
    unsigned char f = modifierFlags;
    if (!f)
      return 0;
    const int firstVectorBytes = int((size_t(f) << 4) & 16);
    const int secondVectorBytes = int((size_t(f) << 3) & 16);
    return 16 + ((f & 28) ? 16 : 0) + firstVectorBytes + secondVectorBytes;
  }
};
extern const int StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];
namespace StreamContactSolver {
struct Stats;
// src: PC_PDB_2019 0x1416d6360
void skipContact(hknpCsUint8Reader &reader,
                 const hknpStreamContactJacobian *jac, Stats &) {
  const bool contiguous = !(jac->flags & 2);
  hknpStreamContactJacobian local;
  if (!contiguous) {
    local.copyFrom(*jac);
    reader.advance(sizeof(local));
  }
  const hknpStreamContactJacobian *header = contiguous ? jac : &local;
  for (int i = 0; i < jac->numContactPoints; ++i)
    if (!contiguous)
      reader.advance(32);
  if (header->frictionType && !contiguous)
    reader.advance(144);
  if (!contiguous) {
    if (header->modifierFlags)
      reader.advance(header->modifierSize());
  } else {
    int modifierSize = 0;
    int frictionSize = StreamContactSolver_sizeoOfJacFriction_frictionDataSize[header->frictionType];
    modifierSize = header->modifierSize();
    reader.advance((header->numContactPoints + 2) * 32 + frictionSize +
                   modifierSize);
  }
}
} // namespace StreamContactSolver
}   // namespace ns_StreamContactSolver_skipContact
