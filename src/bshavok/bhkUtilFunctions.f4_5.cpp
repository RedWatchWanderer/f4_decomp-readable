// Functions of bshavok/bhkUtilFunctions in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d8bf10
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_bhkUtilFunctions_RemoveAllPhysicsSubSystemsFromWorld {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class NiAVObject;
class bhkPhysicsSystem;
class bhkNPCollisionObject;
class bhkWorld;
class hknpBSWorld {
public:
  char worldState[0x6d0];
  bhkWorld *m_userData;
};
class bhkWorld {
public:
  char worldState[0x60];
  hknpBSWorld *spWorldNP;
};
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForWrite(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);
class WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;

public:
  WorldLock(bhkWorld *wrapper, Mode access = Write) : mode(access) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = wrapper ? wrapper->spWorldNP : 0;
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      mode = None;
      world = 0;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  explicit hkLocalArray(int count) : m_initialCapacity(count) {
    this->m_data = count ? hkAllocateStack<T>(count) : 0;
    m_localMemory = this->m_data;
    this->m_capacityAndFlags = count | this->DONT_DEALLOCATE_FLAG;
  }
  ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
struct SystemVTable {
  void *precedingMethods[41];
  void (*removeBodies)(bhkPhysicsSystem *, hkArray<unsigned> &);
};
class bhkPhysicsSystem {
public:
  SystemVTable *methods;
};
class bhkNPCollisionObject {
public:
  char collisionState[0x20];
  bhkPhysicsSystem *spSystem;
};
class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return current != other.current;
  }
};

struct SystemArray : BSScrapArrayAllocator, BSTArrayBase {
  SystemArray() {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> alloc(this);
    InitialReserve(alloc, 8, sizeof(bhkPhysicsSystem *));
  }
  ~SystemArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  typedef BSTArrayIterator<bhkPhysicsSystem *> Iterator;
  Iterator begin() {
    return Iterator(size == 0 ? 0 : static_cast<bhkPhysicsSystem **>(data));
  }
  Iterator end() {
    return Iterator(size == 0 ? 0
                              : static_cast<bhkPhysicsSystem **>(data) + size);
  }
};
struct GatherSystems {
  SystemArray &systems;
};
struct GatherBodies {
  bhkPhysicsSystem *&system;
  bhkNPCollisionObject *&first;
  hkLocalArray<unsigned> &bodies;
};
extern void BSVisit_TraverseScenegraphNPCollision_lambda_4187f77e(NiAVObject &, const GatherSystems &);
extern void BSVisit_TraverseScenegraphNPCollision_lambda_e0a6c0a9(NiAVObject &, const GatherBodies &);
extern unsigned bhkPhysicsSystem_GetNumBodies(const bhkPhysicsSystem *);
extern hknpBSWorld *bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject *);
namespace bhkUtilFunctions {
// src: PC_PDB_2019 0x141d8bf10
bool RemoveAllPhysicsSubSystemsFromWorld(NiAVObject &ar3d) {
  bool removed = false;
  SystemArray systemA;
  {
    GatherSystems gather = {systemA};
    BSVisit_TraverseScenegraphNPCollision_lambda_4187f77e(ar3d, gather);
  }
  for (bhkPhysicsSystem *psystem : systemA) {
    hkLocalArray<unsigned> bodyIdA(bhkPhysicsSystem_GetNumBodies(psystem));
    bhkNPCollisionObject *pfirstCO = 0;
    GatherBodies visit = {psystem, pfirstCO, bodyIdA};
    BSVisit_TraverseScenegraphNPCollision_lambda_e0a6c0a9(ar3d, visit);
    if (bodyIdA.getSize() && pfirstCO) {
      removed = true;
      hknpBSWorld *world = bhkNPCollisionObject_GetWorld(pfirstCO);
      WorldLock lock(world ? world->m_userData : 0);
      pfirstCO->spSystem->methods->removeBodies(pfirstCO->spSystem, bodyIdA);
    }
  }
  return removed;
}
} // namespace bhkUtilFunctions
}   // namespace ns_bhkUtilFunctions_RemoveAllPhysicsSubSystemsFromWorld
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
