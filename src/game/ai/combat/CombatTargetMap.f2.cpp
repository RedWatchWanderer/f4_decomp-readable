#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
// Functions of game/ai/combat/CombatTargetMap in the original source (src: PDB 1.10.155).
#include <float.h>
#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <type_traits>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include <cmath>
#include "Setting.h"
#include "shared/NavMeshInfo.h"
#include "shared/PathPoint.h"
#include "shared/SearchLimits.h"
#include "shared/SearchSettings.h"
#include "shared/CombatTargetLocationAngle.h"
#include "Actor.h"
#include "MemoryManager.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "BSScrapArray.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "types/ScrapHeap.h"
#include "types/CombatPathingGoalPolicyFindTargetLocation.h"
#include "enums/BSContainer.h"
#include "types/CombatNavmeshSearch.h"

// @f4 0x141092190  game/ai/combat/CombatTargetMap.cpp:94
namespace ns_CombatTargetLocation_CheckPoint {
// addr: 0x141092190
// src: public symbol PC_PDB_2019 0x141092190
// CombatTargetLocation::CheckPoint(arTargetLocation, arPoint, afAngleMult)

class CombatTargetLocation
{
public:
    // CombatTargetLocation::CheckPoint
    bool CombatTargetLocation_CheckPoint(const NiPoint3& arTargetLocation, const NiPoint3& arPoint, float afAngleMult) const;
    // CombatTargetLocation::CheckAngle
    bool CombatTargetLocation_CheckAngle(const NiPoint3& arTargetLocation, const NiPoint3& arPoint, float afAngleMult) const;

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned int hOwner;
    unsigned int uiTargetID;
    CombatTargetLocationAngle Angle;
    NiPoint3 LocationOffset;
    unsigned int unk34;
};

bool CombatTargetLocation::CombatTargetLocation_CheckPoint(const NiPoint3& arTargetLocation, const NiPoint3& arPoint, float afAngleMult) const
{
    if ((arPoint - arTargetLocation).SqrLength() <= LocationOffset.SqrLength())
        return CombatTargetLocation_CheckAngle(arTargetLocation, arPoint, afAngleMult);
    return false;
}
}   // namespace ns_CombatTargetLocation_CheckPoint

// @f4 0x141092220  game/ai/combat/CombatTargetMap.cpp:110
namespace ns_CombatTargetLocation_CheckAngle {
// src: PC_PDB_2019 0x141092220
// CombatTargetLocation::CheckAngle

float GetAngleDelta(float afAngle1, float afAngle2);

class CombatObject {
public:
    virtual ~CombatObject();
    unsigned int m_uiRefCount;
    unsigned int unk0C;
};

class CombatTargetLocation : public CombatObject {
public:
    unsigned long long unk10;
    float fAngle;
    float Angle_fWidth;

    bool CheckAngle(const NiPoint3& arTargetLocation, const NiPoint3& arPoint, float afAngleMult) const;
};

bool CombatTargetLocation::CheckAngle(const NiPoint3& arTargetLocation, const NiPoint3& arPoint, float afAngleMult) const
{
    bool bresult = false;
    NiPoint3 vec;
    vec = arPoint - arTargetLocation;
    float fangle;
    if (vec.x == 0.0f && vec.y == 0.0f)
        fangle = fAngle;
    else
        fangle = vec.GetZAngleFromVector();
    float fDelta = GetAngleDelta(fangle, fAngle);
    if (Angle_fWidth * 0.5f * afAngleMult > fabsf(fDelta))
        bresult = true;
    return bresult;
}
}   // namespace ns_CombatTargetLocation_CheckAngle

// @f4 0x141093540  game/ai/combat/CombatTargetMap.cpp:402
extern const float fCombatTargetLocationWidthMax_uValue_str; // upper factor
extern const float fCombatTargetLocationWidthMin_uValue_str; // lower factor
extern float       DEG_1_CombatTargetMap; // scale

// The ratio a / b clamped to [lower * scale, upper * scale].
float CombatTargetLocationSearch_CalculateActorWidth(float afActorSize, float afDistance)
{
    float ratio = afActorSize / afDistance;
    float upper = DEG_1_CombatTargetMap * fCombatTargetLocationWidthMax_uValue_str;
    float lower = DEG_1_CombatTargetMap * fCombatTargetLocationWidthMin_uValue_str;
    if (ratio > upper)
    {
        return upper;
    }
    if (ratio < lower)
    {
        return lower;
    }
    return ratio;
}

// @f4 0x141093f40  game/ai/combat/CombatTargetMap.cpp:564
namespace ns_CombatTargetReservation_FindTargetReservations {
template <unsigned int Bits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {
public:
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};

extern const float DEG_360_CombatTargetMap;
extern const float TWOPI_CombatTargetMap;

extern const float real_40490fdb;
static inline float WrapAngle(float angle) {
  float result = fmodf(angle, DEG_360_CombatTargetMap);
  if (result < 0.0f)
    result += DEG_360_CombatTargetMap;
  return result;
}

class CombatTargetLocationAngle {
public:
  float fAngle, fWidth, fStart, fEnd;
  float AngularDistance(float angle, float &direction) const {
    float difference = angle - fAngle;
    direction = 0.0f;
    if (difference != 0.0f) {
      direction = 1.0f;
      if (difference < 0.0f) {
        if (difference > -3.14159265f) {
          direction = -1.0f;
          difference = -difference;
        } else {
          difference += TWOPI_CombatTargetMap;
        }
      } else if (difference > real_40490fdb) {
        direction = -1.0f;
        difference = TWOPI_CombatTargetMap - difference;
      }
    }
    return difference;
  }
};

struct CombatTargetLocation {
  CombatTargetLocationAngle angle;
  BSPointerHandle<Actor> hOwner;
};
class CombatTargetArc : public CombatTargetLocationAngle {
public:
  CombatTargetLocation *pTargetLocation;
};
class ScrapHeap;
class BSScrapArrayAllocator {
public:
  ScrapHeap* pScrapHeap;
  CombatTargetArc *pBuffer;
  unsigned uiAllocSize;
  BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
struct ArcScratchArray : BSScrapArrayAllocator, BSTArrayBase {
  ArcScratchArray() { BSTArrayBase_ctor(this); }
  void Destroy() {
    if (pBuffer) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

struct CombatArcArray : BSTArrayHeapAllocator, BSTArrayBase {};

struct ArrayFunctor {
  const void *vtable;
  BSScrapArrayAllocator *allocator;
};
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[];
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase &, void *, unsigned, unsigned, unsigned);
extern void BSTArray_ConstructItems_CombatTargetLocationAngle(void *, unsigned, unsigned, float, float);
template <class T> class BSScrapArray : public BSScrapArrayAllocator {
public:
  BSTArrayBase contents;
  void Prepare(unsigned count) {
    ArrayFunctor func = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_SetAllocSize(contents, &func, uiAllocSize, count, sizeof(T));
    if (pBuffer)
      contents.size = 0;
  }
  unsigned AddAngle() {
    ArrayFunctor func = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    unsigned index = contents.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(func), uiAllocSize,
        sizeof(T));
    func.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    return index;
  }
  void Append(float angle, float width) {
    unsigned index = AddAngle();
    if (index != ~0u)
      BSTArray_ConstructItems_CombatTargetLocationAngle(this, index, 1, angle, width);
  }
};
class CombatTargetReservation {
public:
  unsigned uiTargetID;
  CombatArcArray ArcArray;
  bool FindTargetReservations(BSPointerHandle<Actor>, unsigned,
                              BSScrapArray<CombatTargetLocationAngle> &) const;
};
extern bool BSTArray_CopyTo_CombatTargetArc_BSScrapArrayAllocator_CombatTargetMap(const void *, void *);
extern void CombatTargetReservationUtilities_ClearReservation_BSScrapArray(void *, unsigned);
inline float CeilAngleIndex(float value) {
  float whole = float(int(value));
  return whole - value < 0.0f ? whole + 1.0f : whole;
}
inline float FloorAngleIndex(float value) {
  float whole = float(int(value));
  return value - whole < 0.0f ? whole - 1.0f : whole;
}
// src: PC_PDB_2019 0x141093f40
bool CombatTargetReservation::FindTargetReservations(
    BSPointerHandle<Actor> ahActor, unsigned auiCount,
    BSScrapArray<CombatTargetLocationAngle> &arAngleArray) const {
  float step = DEG_360_CombatTargetMap / auiCount;
  arAngleArray.Prepare(auiCount);
  ArcScratchArray tempArray;
  BSTArray_CopyTo_CombatTargetArc_BSScrapArrayAllocator_CombatTargetMap(&ArcArray, &tempArray);
  const BSPointerHandle<Actor> actor = ahActor;
  for (unsigned i = 0; i < tempArray.size; ++i) {
    CombatTargetArc &arc = tempArray.pBuffer[static_cast<int>(i)];
    if (arc.pTargetLocation && arc.pTargetLocation->hOwner.value == actor.value) {
      CombatTargetReservationUtilities_ClearReservation_BSScrapArray(&tempArray, i);
      break;
    }
  }
  if (!tempArray.size) {
    for (unsigned i = 0; i < auiCount; ++i)
      arAngleArray.Append(i * step, DEG_360_CombatTargetMap);
  } else {
    for (unsigned i = 0; i < tempArray.size; ++i) {
      const CombatTargetArc &arc = tempArray.pBuffer[i];
      if (arc.pTargetLocation)
        continue;
      int start = int(CeilAngleIndex(arc.fStart * auiCount / DEG_360_CombatTargetMap));
      int iend = int(FloorAngleIndex(arc.fEnd * auiCount / DEG_360_CombatTargetMap));
      if (arc.fStart >= arc.fEnd)
        start -= auiCount;
      for (int j = start; j <= iend; ++j) {
        float angle = WrapAngle(j * step);
        float width = arc.fWidth;
        float direction;
        float distance = arc.AngularDistance(angle, direction);
        unsigned index = arAngleArray.AddAngle();
        if (index != ~0u)
          BSTArray_ConstructItems_CombatTargetLocationAngle(&arAngleArray, index, 1, angle,
                        width - 2.0f * fabsf(distance * direction));
      }
    }
  }
  bool result = arAngleArray.contents.size != 0;
  tempArray.Destroy();
  return result;
}
}   // namespace ns_CombatTargetReservation_FindTargetReservations

// @f4 0x1410943b0  game/ai/combat/CombatTargetMap.cpp:612
namespace ns_CombatTargetReservation_CanReserveTarget {
template <unsigned int Bits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {
public:
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};

extern const float DEG_360_CombatTargetMap;
extern const float TWOPI_CombatTargetMap;

extern const float real_40490fdb;
static inline float WrapAngle(float angle) {
  float result = fmodf(angle, DEG_360_CombatTargetMap);
  if (result < 0.0f)
    result += DEG_360_CombatTargetMap;
  return result;
}

class CombatTargetLocationAngle {
public:
  float fAngle, fWidth, fStart, fEnd;
  CombatTargetLocationAngle(float angle, float width)
      : fAngle(angle), fWidth(width), fStart(WrapAngle(angle - 0.5f * width)),
        fEnd(WrapAngle(0.5f * width + angle)) {}
  float AngularDistance(float angle, float &direction) const {
    float difference = angle - fAngle;
    direction = 0.0f;
    if (difference != 0.0f) {
      direction = 1.0f;
      if (difference < 0.0f) {
        if (difference > -3.14159265f) {
          direction = -1.0f;
          difference = -difference;
        } else {
          difference += TWOPI_CombatTargetMap;
        }
      } else if (difference > real_40490fdb) {
        direction = -1.0f;
        difference = TWOPI_CombatTargetMap - difference;
      }
    }
    return difference;
  }
  bool Contains(float angle) const {
    float direction;
    float difference = AngularDistance(angle, direction);
    return fabsf(difference * direction) < 0.5f * fWidth;
  }
};

struct CombatTargetLocation {
  CombatTargetLocationAngle angle;
  BSPointerHandle<Actor> hOwner;
};
class CombatTargetArc : public CombatTargetLocationAngle {
public:
  CombatTargetLocation *pTargetLocation;
};
class BSScrapArrayAllocator {
public:
  ScrapHeap* pScrapHeap;
  CombatTargetArc *pBuffer;
  unsigned uiAllocSize;
  BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
struct ArcScratchArray : BSScrapArrayAllocator, BSTArrayBase {
  ArcScratchArray() { BSTArrayBase_ctor(this); }
  void Destroy() {
    if (pBuffer) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

struct CombatArcArray : BSTArrayHeapAllocator, BSTArrayBase {};
class CombatTargetReservation {
public:
  unsigned uiTargetID;
  CombatArcArray ArcArray;
  bool CanReserveTarget(BSPointerHandle<Actor> ahActor, const CombatTargetLocationAngle &arAngle) const;
};
extern bool BSTArray_CopyTo_CombatTargetArc_BSScrapArrayAllocator_CombatTargetMap(const void *self, void *arDestArray);
extern void CombatTargetReservationUtilities_ClearReservation_BSScrapArray(void *arArray, unsigned auiIndex);

// src: PC_PDB_2019 0x1410943b0
bool CombatTargetReservation::CanReserveTarget(
    BSPointerHandle<Actor> ahActor, const CombatTargetLocationAngle &arAngle) const {
  bool canReserve = false;
  ArcScratchArray tempArray;
  BSTArray_CopyTo_CombatTargetArc_BSScrapArrayAllocator_CombatTargetMap(&ArcArray, &tempArray);
  const BSPointerHandle<Actor> actor = ahActor;
  for (unsigned i = 0; i < tempArray.size; ++i) {
    const CombatTargetArc &arc = tempArray.pBuffer[static_cast<int>(i)];
    const CombatTargetLocation *reservation = arc.pTargetLocation;
    if (reservation && reservation->hOwner.value == actor.value) {
      CombatTargetReservationUtilities_ClearReservation_BSScrapArray(&tempArray, i);
      break;
    }
  }
  if (!tempArray.size) {
    canReserve = true;
  } else {
    for (unsigned i = 0; i < tempArray.size; ++i) {
      const CombatTargetArc &arc = tempArray.pBuffer[static_cast<int>(i)];
      float direction;
      if (arc.pTargetLocation) continue;
      float distance = arc.AngularDistance(arAngle.fAngle, direction);
      if (arc.fWidth - 2.0f * fabsf(distance * direction) > arAngle.fWidth) {
        canReserve = true;
        break;
      }
    }
  }
  tempArray.Destroy();
  return canReserve;
}
}   // namespace ns_CombatTargetReservation_CanReserveTarget

// @f4 0x1410945c0  game/ai/combat/CombatTargetMap.cpp:644
namespace ns_CombatTargetReservation_ReserveTarget_BSPointerHandle {
template <unsigned, unsigned> class BSUntypedPointerHandle {};
template <class T, class H> class BSPointerHandle {
public:
  unsigned iBits;
  BSPointerHandle(const BSPointerHandle &rhs) : iBits(rhs.iBits) {}
  bool operator==(const BSPointerHandle &rhs) const { return iBits == rhs.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
extern const float DEG_360_CombatTargetMap, TWOPI_CombatTargetMap, real_40490fdb;
class CombatTargetLocationAngle {
public:
  float fAngle, fWidth, fStart, fEnd;
  static float normalize(float angle, float total) {
    float value = fmodf(angle, total);
    return value < 0.0f ? value + total : value;
  }
  CombatTargetLocationAngle(float angle, float width) : fAngle(angle), fWidth(width) {
    fStart = normalize(angle - width * 0.5f, width);
    fEnd = normalize(angle + width * 0.5f, width);
  }

  float AngularDistance(float angle, float &direction) const {
    float difference = angle - fAngle;
    direction = 0.0f;
    if (difference != 0.0f) {
      direction = 1.0f;
      if (difference < 0.0f) {
        if (difference > -3.14159265f) {
          direction = -1.0f;
          difference = -difference;
        } else {
          difference += TWOPI_CombatTargetMap;
        }
      } else if (difference > real_40490fdb) {
        direction = -1.0f;
        difference = TWOPI_CombatTargetMap - difference;
      }
    }
    return difference;
  }
  bool contains(const CombatTargetLocationAngle &other) const {
    float sign;
    float delta = AngularDistance(other.fAngle, sign);
    return fWidth - fabsf(delta * sign) * 2 > other.fWidth;
  }
};
extern long NiRefObject_ms_uiObjects;
class NiRefObject {
public:
  NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
  virtual ~NiRefObject();
  unsigned refCount;
};
class CombatTargetLocation : public NiRefObject {
public:
  ActorHandle hOwner;
  unsigned uiTargetID;
  CombatTargetLocationAngle Angle;
  NiPoint3 LocationOffset;
  virtual ~CombatTargetLocation();
  CombatTargetLocation(ActorHandle owner, unsigned id, const CombatTargetLocationAngle &angle,
                       const NiPoint3 &offset)
      : hOwner(owner), uiTargetID(id), Angle(angle), LocationOffset(offset) {}
};
class CombatTargetArc : public CombatTargetLocationAngle {
public:
  CombatTargetLocation *pTargetLocation;
  CombatTargetArc(float angle, float width)
      : CombatTargetLocationAngle(angle, width), pTargetLocation(0) {}
};
class BSScrapArrayAllocator {
public:
  ScrapHeap* pScrapHeap;
  CombatTargetArc *pBuffer;
  unsigned uiAllocSize;
  BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
};
class CombatTargetReservation {
public:
  unsigned uiTargetID;
  struct ArcStorage : BSTArrayHeapAllocator, BSTArrayBase {
  } ArcArray;
  CombatTargetLocation *ReserveTarget(ActorHandle, const CombatTargetLocationAngle &,
                                      const NiPoint3 &);
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern bool BSTArray_CopyTo_CombatTargetArc_BSScrapArrayAllocator_CombatTargetMap(void *self, void *arDestArray);
extern void CombatTargetReservationUtilities_ClearReservation_BSScrapArray(void *arArray, unsigned int auiIndex);
extern bool BSTArray_CopyTo_CombatTargetArc_BSScrapArrayAllocator_CombatTargetMap_2(void *self, void *arDestArray);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment,
                           bool abAlignmentRequired);
extern void CombatTargetReservation_ReserveArc(CombatTargetReservation *self,
                          class CombatTargetLocation *apTargetLocation, unsigned int auiArc);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self);
struct ScrapArcs : BSScrapArrayAllocator, BSTArrayBase {
  ScrapArcs() { BSTArrayBase_ctor(this); }
  void Destroy() {
    if (pBuffer) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
static inline void ClearOwner(ScrapArcs &tempArray, ActorHandle owner) {
  const unsigned count = tempArray.size;
  for (unsigned i = 0; i < count; ++i) {
    CombatTargetLocation *location = tempArray.pBuffer[i].pTargetLocation;
    if (location && location->hOwner == owner) {
      CombatTargetReservationUtilities_ClearReservation_BSScrapArray(&tempArray, i);
      break;
    }
  }
}
// src: PC_PDB_2019 0x1410945c0
CombatTargetLocation *
CombatTargetReservation::ReserveTarget(ActorHandle ahActor,
                                       const CombatTargetLocationAngle &arAngle,
                                       const NiPoint3 &arLocationOffset) {
  ScrapArcs tempArray;
  BSTArray_CopyTo_CombatTargetArc_BSScrapArrayAllocator_CombatTargetMap(&ArcArray, &tempArray);
  ClearOwner(tempArray, ahActor);
  if (!tempArray.size) {
    CombatTargetArc arc(arAngle.fAngle, DEG_360_CombatTargetMap);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> alloc(&tempArray);
    unsigned index = tempArray.AddUninitialized(alloc, tempArray.uiAllocSize, sizeof(arc));
    CombatTargetArc *slot = tempArray.pBuffer + index;
    if (slot)
      new (slot) CombatTargetArc(arc);
  }
  CombatTargetLocation *location = 0;
  const CombatTargetArc *next = tempArray.pBuffer;
  for (unsigned i = 0; i < tempArray.size; ++i, ++next) {
    const CombatTargetArc &arc = *next;
    if (!arc.pTargetLocation && arc.contains(arAngle)) {
      BSTArray_CopyTo_CombatTargetArc_BSScrapArrayAllocator_CombatTargetMap_2(&tempArray, &ArcArray);
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
      void *memory = MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                                   sizeof(CombatTargetLocation), 0, false);
      location = memory ? new (memory)
                              CombatTargetLocation(ahActor, uiTargetID, arAngle, arLocationOffset)
                        : 0;
      CombatTargetReservation_ReserveArc(this, location, i);
      break;
    }
  }
  tempArray.Destroy();
  return location;
}
}   // namespace ns_CombatTargetReservation_ReserveTarget_BSPointerHandle

// @f4 0x1410949d0  game/ai/combat/CombatTargetMap.cpp:691
namespace ns_CombatTargetReservation_ReserveTarget_CombatTargetLocation {
extern const float DEG_360_CombatTargetMap, TWOPI_CombatTargetMap, real_40490fdb;
class CombatTargetLocationAngle {
public:
  float fAngle, fWidth, fStart, fEnd;
  static __forceinline float normalize(float angle, float total) {
    float value = fmodf(angle, total);
    if (value < 0.0f) value += total;
    return value;
  }
  __forceinline CombatTargetLocationAngle(float angle, float width) : fAngle(angle), fWidth(width) {
    const float halfWidth = width * 0.5f;
    fStart = normalize(angle - halfWidth, width);
    fEnd = normalize(angle + halfWidth, width);
  }

  __forceinline float AngularDistance(float angle, float &direction) const {
    float difference = angle - fAngle;
    direction = 0.0f;
    if (difference != 0.0f) {
      direction = 1.0f;
      if (difference < 0.0f) {
        if (difference > -3.14159265f) {
          direction = -1.0f;
          difference = -difference;
        } else {
          difference += TWOPI_CombatTargetMap;
        }
      } else if (difference > real_40490fdb) {
        direction = -1.0f;
        difference = TWOPI_CombatTargetMap - difference;
      }
    }
    return difference;
  }
  __forceinline bool contains(const CombatTargetLocationAngle &other) const {
    float sign;
    float delta = AngularDistance(other.fAngle, sign);
    return fWidth - fabsf(delta * sign) * 2 > other.fWidth;
  }
};
class CombatTargetLocation : public NiRefObject {
public:
    unsigned hOwner, uiTargetID;
    CombatTargetLocationAngle Angle;
    NiPoint3 LocationOffset;
};
class CombatTargetArc : public CombatTargetLocationAngle {
public:
  CombatTargetLocation *pTargetLocation;
  CombatTargetArc(float angle, float width)
      : CombatTargetLocationAngle(angle, width), pTargetLocation(0) {}
};

class CombatArcArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    CombatTargetArc* entries() const { return static_cast<CombatTargetArc*>(data); }
    __forceinline void Append(const CombatTargetArc& arc) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        unsigned index = AddUninitialized(allocator, capacity, sizeof(arc));
        new (entries() + index) CombatTargetArc(arc);
    }
};

class CombatTargetReservation {
    unsigned uiTargetID;
    CombatArcArray ArcArray;
protected:
    void ReserveArc(CombatTargetLocation*, unsigned);
public:
    bool ReserveTarget(CombatTargetLocation* apTargetLocation);
};

// src: PC_PDB_2019 0x1410949d0
bool CombatTargetReservation::ReserveTarget(CombatTargetLocation* apTargetLocation) {
    if (!ArcArray.size)
        ArcArray.Append(CombatTargetArc(0.0f, DEG_360_CombatTargetMap));
    unsigned i = 0;
    const unsigned count = ArcArray.size;
    if (count) {
        const CombatTargetArc* arc = ArcArray.entries();
        do {
            if (!arc->pTargetLocation && arc->contains(apTargetLocation->Angle)) {
                ReserveArc(apTargetLocation, i);
                return true;
            }
            ++arc;
        } while (++i < count);
        return false;
    }
    return false;
}
}   // namespace ns_CombatTargetReservation_ReserveTarget_CombatTargetLocation

// @f4 0x141094c50  game/ai/combat/CombatTargetMap.cpp:740
namespace ns_CombatTargetReservation_GetUnreservedAngle {
template <unsigned int Bits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {
public:
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};

extern const float DEG_360_CombatTargetMap;
extern const float TWOPI_CombatTargetMap;

extern const float real_40490fdb;
static inline float WrapAngle(float angle) {
  float result = fmodf(angle, DEG_360_CombatTargetMap);
  if (result < 0.0f)
    result += DEG_360_CombatTargetMap;
  return result;
}

class CombatTargetLocationAngle {
public:
  float fAngle, fWidth, fStart, fEnd;
  CombatTargetLocationAngle(float angle, float width)
      : fAngle(angle), fWidth(width), fStart(WrapAngle(angle - 0.5f * width)),
        fEnd(WrapAngle(0.5f * width + angle)) {}
  float AngularDistance(float angle, float &direction) const {
    float difference = angle - fAngle;
    direction = 0.0f;
    if (difference != 0.0f) {
      direction = 1.0f;
      if (difference < 0.0f) {
        if (difference > -3.14159265f) {
          direction = -1.0f;
          difference = -difference;
        } else {
          difference += TWOPI_CombatTargetMap;
        }
      } else if (difference > real_40490fdb) {
        direction = -1.0f;
        difference = TWOPI_CombatTargetMap - difference;
      }
    }
    return difference;
  }
  bool Contains(float angle) const {
    float direction;
    float difference = AngularDistance(angle, direction);
    return fabsf(difference * direction) < 0.5f * fWidth;
  }
};

struct CombatTargetLocation {
  CombatTargetLocationAngle angle;
  BSPointerHandle<Actor> hOwner;
};
class CombatTargetArc : public CombatTargetLocationAngle {
public:
  CombatTargetLocation *pTargetLocation;
};
class BSScrapArrayAllocator {
public:
  ScrapHeap* pScrapHeap;
  CombatTargetArc *pBuffer;
  unsigned uiAllocSize;
  BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
struct ArcScratchArray : BSScrapArrayAllocator, BSTArrayBase {
  ArcScratchArray() { BSTArrayBase_ctor(this); }
  void Destroy() {
    if (pBuffer) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

struct CombatArcArray : BSTArrayHeapAllocator, BSTArrayBase {};
class CombatTargetReservation {
public:
  unsigned uiTargetID;
  CombatArcArray ArcArray;
  bool GetUnreservedAngle(BSPointerHandle<Actor> ahActor, float afAngle,
                          CombatTargetLocationAngle &arAngle) const;
};
extern bool BSTArray_CopyTo_CombatTargetArc_BSScrapArrayAllocator_CombatTargetMap(const void *self, void *arDestArray);
extern void CombatTargetReservationUtilities_ClearReservation_BSScrapArray(void *arArray, unsigned auiIndex);

// src: PC_PDB_2019 0x141094c50
bool CombatTargetReservation::GetUnreservedAngle(
    BSPointerHandle<Actor> ahActor, float afAngle,
    CombatTargetLocationAngle &arAngle) const {
  ArcScratchArray tempArray;
  BSTArray_CopyTo_CombatTargetArc_BSScrapArrayAllocator_CombatTargetMap(&ArcArray, &tempArray);
  const BSPointerHandle<Actor> actor = ahActor;
  for (unsigned i = 0; i < tempArray.size; ++i) {
    const CombatTargetArc &arc = tempArray.pBuffer[static_cast<int>(i)];
    const CombatTargetLocation *reservation = arc.pTargetLocation;
    if (reservation && reservation->hOwner.value == actor.value) {
      CombatTargetReservationUtilities_ClearReservation_BSScrapArray(&tempArray, i);
      break;
    }
  }
  if (!tempArray.size) {
    arAngle = CombatTargetLocationAngle(afAngle, DEG_360_CombatTargetMap);
  } else {
    for (unsigned i = 0; i < tempArray.size; ++i) {
      const CombatTargetArc &arc = tempArray.pBuffer[static_cast<int>(i)];
      if (!arc.pTargetLocation && arc.Contains(afAngle)) {
        arAngle = CombatTargetLocationAngle(arc);
        break;
      }
    }
  }
  tempArray.Destroy();
  return true;
}
}   // namespace ns_CombatTargetReservation_GetUnreservedAngle

// @f4 0x141095da0  game/ai/combat/CombatTargetMap.cpp:1084
namespace ns_CombatTargetMapUtilities_ReserveCurrentLocation {

// src: reasoned from the aligned reference position and its SIMD subtraction.
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3 operator-(const NiPoint3A& other) const
    {
        const __m128 difference = _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
        NiPoint3 result = {difference.m128_f32[0], difference.m128_f32[1], difference.m128_f32[2]};
        return result;
    }

private:
    float w;
};

// src: PC_PDB_2019 BSPointerHandle<Actor>; the handle is copied by value.
template <int IndexBits, int VersionBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) throw() : bits(other.bits) {}

private:
    unsigned int bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& other) throw() : Handle(other) {}
};

// src: PC_PDB_2019 TESObjectREFR base of Actor; form ID and aligned position.
class TESForm
{
public:
    std::aligned_storage<0x14, 4>::type formHeader;
    unsigned int formID;
    std::aligned_storage<0x8, 8>::type formMetadata;
};

class TESObjectREFR : public TESForm
{
public:
    std::aligned_storage<0xa0, 8>::type referenceState;
    NiPoint3A rotation;
    NiPoint3A position;
};

// src: PC_PDB_2019 Actor.
class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor> GetActorHandle();
    float GetAimHeading() const;
};

// src: reasoned from the intrusive reference count and virtual deletion.
class CombatTargetLocation
{
public:
    virtual ~CombatTargetLocation();
    virtual void DeleteThis() throw();

    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount() throw()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

private:
    long m_uiRefCount;
};

// src: PC_PDB_2019 NiPointer<CombatTargetLocation>.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object) throw()
    {
        T* previous = m_pObject;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    operator T*() const throw() { return m_pObject; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 pathing routines and location destructor.
class BSPathingLocation
{
public:
    ~BSPathingLocation() throw();
    bool HasNavMeshData() const throw();

private:
    std::aligned_storage<0x30, 8>::type locationState;
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* actor) throw();
};

class CombatUtilities
{
public:
    static bool CheckNavmeshLineOfSight(BSPathingLocation& location, const NiPoint3& point) throw();
};

extern const float DEG_360_CombatTargetMap;
extern const float DEG_180_CombatTargetMap;

// src: reasoned from wrapping headings to a full turn.
inline float NormalizeAngle(float angle)
{
    float wrapped = fmodf(angle, DEG_360_CombatTargetMap);
    if (wrapped < 0.0f)
        wrapped += DEG_360_CombatTargetMap;
    return wrapped;
}

// src: PC_PDB_2019 CombatTargetLocationAngle; center, width and wrapped bounds.
class CombatTargetLocationAngle
{
public:
    CombatTargetLocationAngle(float angle, float width)
    {
        fWidth = width;
        fAngle = angle;
        width *= 0.5f;
        fStart = NormalizeAngle(angle - width);
        fEnd = NormalizeAngle(width + angle);
    }

private:
    float fAngle;
    float fWidth;
    float fStart;
    float fEnd;
};

// src: PC_PDB_2019 combat reservation routines.
class CombatTargetMap
{
public:
    bool CanReserveTarget(unsigned int targetID, BSPointerHandle<Actor> actor,
                          const CombatTargetLocationAngle& angle) const;
    CombatTargetLocation* ReserveTarget(unsigned int targetID, BSPointerHandle<Actor> actor,
                                        const CombatTargetLocationAngle& angle, const NiPoint3& displacement) throw();
};

class CombatTargetLocationSearch
{
public:
    static float CalculateActorWidth(Actor* actor, float distance);
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern CombatTargetMap* BSTSingletonSDMBase_pinstanceS_CombatTargetMap;

class CombatTargetMapUtilities
{
public:
    static bool ReserveCurrentLocation(Actor* apActor, Actor* apTarget,
                                       NiPointer<CombatTargetLocation>& arspTargetLocation);
};

// src: PC_PDB_2019 0x141095da0
bool CombatTargetMapUtilities::ReserveCurrentLocation(Actor* apActor, Actor* apTarget,
                                                      NiPointer<CombatTargetLocation>& arspTargetLocation)
{
    bool reserved = false;
    NiPoint3 vec = apActor->position - apTarget->position;
    float factorWidth = CombatTargetLocationSearch::CalculateActorWidth(apActor, vec.Length());
    BSPointerHandle<Actor> hactor = apActor->GetActorHandle();

    float heading;
    if (vec.x == 0.0f && vec.y == 0.0f)
        heading = NormalizeAngle(apActor->GetAimHeading() - DEG_180_CombatTargetMap);
    else
        heading = vec.GetZAngleFromVector();

    CombatTargetLocationAngle angle(heading, factorWidth);
    if (BSTSingletonSDMBase_pinstanceS_CombatTargetMap->CanReserveTarget(apTarget->formID, hactor, angle))
    {
        BSPathingLocation targetPathingLocation = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(apTarget);
        if (CombatUtilities::CheckNavmeshLineOfSight(targetPathingLocation, apActor->position))
        {
            arspTargetLocation = BSTSingletonSDMBase_pinstanceS_CombatTargetMap->ReserveTarget(apTarget->formID, hactor, angle, vec);
            reserved = arspTargetLocation != 0;
        }
        else if (!targetPathingLocation.HasNavMeshData())
        {
            reserved = true;
        }
    }
    return reserved;
}
}   // namespace ns_CombatTargetMapUtilities_ReserveCurrentLocation

// @f4 0x141095ff0  game/ai/combat/CombatTargetMap.cpp:1119
namespace ns_CombatPathingGoalPolicyFindTargetLocation_Setup {
class BSPathingAvoidNode {
public:
  enum AVOID_NODE_TYPE { kAvoidTargetArc = 3 };
  NiPoint3 Point1, Point2;
  float fRadius, fCost;
  AVOID_NODE_TYPE eType;
};
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation {
public:
  NiPoint3 Location;
  BSNavmeshInfo* pNavMesh;
  void *pNavMeshes;
  BSPathingCell* spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
};
class BSPathingGoal {
public:
  void SetPointToFace(const NiPoint3 &, float);
  void switchFlags(unsigned char clear, unsigned char set) {
    Location.uiClientData &= ~clear;
    Location.uiClientData |= set;
  }
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
class BSPathingRequest {
public:
  void RemoveAvoidNodes(BSPathingAvoidNode::AVOID_NODE_TYPE);
  char header[16];
  BSPathingLocation Start;
  char startParameters[8];
  BSPathingGoal Goal;
  char restrictionsAndParameters[40];
  float ActorAttributes_fRadius;
};
class CombatPathingRequest : public BSPathingRequest {
public:
  void AddAvoidNode(const BSPathingAvoidNode &);
  BSPathingLocation &start() { return Start; }
  BSPathingLocation &goal() { return Goal.Location; }
};

class BSPathingSolution {
public:
  char pathData[0xad];
  bool bRequestGoalUnused;
};
class CombatPathBuilder {
public:
  void *dispatch;
  CombatPathingRequest *spRequest;
  BSPathingSolution *spSolution;
};
class CombatNavmeshSearch {
public:
  char searchData[0x168];
  CombatPathBuilder *pBuilder;
  CombatPathingRequest *spRequest;
  char nodeAndLinkData[0x50];
  int eState;
};
struct GoalArray : BSTArrayHeapAllocator, BSTArrayBase {
  void clear() {
    if (data)
      size = 0;
  }
};
class CombatTargetLocationSearchResult;
class CombatTargetLocationSearch {
public:
  bool CalculateGoalLocations(const CombatNavmeshSearch *);
  virtual ~CombatTargetLocationSearch();
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() {
    unsigned newCount = _InterlockedDecrement(&m_uiRefCount);
    if (!newCount)
      DeleteThis();
  }
  CombatTargetLocationSearchResult* pTargetLocationSearchResult;
  GoalArray GoalTriangleKeyArray, GoalLocationArray;
  unsigned hActor, hTarget, uiTargetID;
  NiPoint3 TargetLocation;
  float fDistance, fActorSize;
  int eState;
};
class Pathing {
public:
  bool CheckLocationsConnected(BSPathingLocation &, BSPathingLocation &) const;
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
class CombatTargetMap;
extern CombatTargetMap *BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
extern float fCombatTargetLocationMaxDistance_uValue_str, fCombatAngleTolerance_uValue_str, DEG_1_CombatTargetMap, fCombatTargetLocationAvoidNodeRadiusOffset_uValue_str;
class CombatPathingGoalPolicyStandard {
public:
  void Setup(CombatNavmeshSearch *);

protected:
  CombatNavmeshSearch *pSearch;
  char Goal[32];
};
class CombatPathingGoalPolicyFindTargetLocation
    : public CombatPathingGoalPolicyStandard {
public:
  CombatTargetLocationSearch *spTargetLocationSearch;
  void Setup(CombatNavmeshSearch *apSearch);
};
class CombatTargetArc;
struct VisitTarget {
  CombatPathingRequest *&request;
  CombatPathingGoalPolicyFindTargetLocation *__this;
  VisitTarget(CombatPathingRequest *&request,
              CombatPathingGoalPolicyFindTargetLocation *policy)
      : request(request), __this(policy) {}
  int operator()(const CombatTargetArc &) const;
};
class CombatTargetMap {
public:
  void ForEachTargetArc(unsigned, const VisitTarget &) const;
};

// src: PC_PDB_2019 0x141095ff0
void CombatPathingGoalPolicyFindTargetLocation::Setup(
    CombatNavmeshSearch *apSearch) {
  CombatPathingGoalPolicyStandard::Setup(apSearch);
  CombatPathingRequest *prequest = pSearch->spRequest;
  BSPathingLocation &start = prequest->Start;
  BSPathingLocation &goal = prequest->Goal.Location;
  goal.uiClientData &= ~12;
  prequest->Goal.switchFlags(1, 2);
  CombatTargetLocationSearch *search = spTargetLocationSearch;
  search->GoalTriangleKeyArray.clear();
  search->GoalLocationArray.clear();
  search->eState = ::CombatTargetLocationSearch::NONE;
  if ((start.Location - goal.Location).SqrLength() <
          fCombatTargetLocationMaxDistance_uValue_str * fCombatTargetLocationMaxDistance_uValue_str &&
      BSTSingletonSDMBase_pinstanceS_Pathing->CheckLocationsConnected(prequest->start(),
                                             prequest->goal())) {
    if (spTargetLocationSearch->CalculateGoalLocations(apSearch)) {
      prequest->Goal.switchFlags(2, 1);
      prequest->Goal.SetPointToFace(goal.Location,
                                    DEG_1_CombatTargetMap * fCombatAngleTolerance_uValue_str);
      pSearch->pBuilder->spSolution->bRequestGoalUnused = true;
      search = spTargetLocationSearch;
      float reach = search->fDistance;
      if ((start.Location - search->TargetLocation).SqrLength() >
          reach * reach) {
        prequest->RemoveAvoidNodes(BSPathingAvoidNode::kAvoidTargetArc);
        search = spTargetLocationSearch;
        float fradius =
            search->fDistance - prequest->ActorAttributes_fRadius + fCombatTargetLocationAvoidNodeRadiusOffset_uValue_str;
        fradius = fradius > 10.0f ? fradius : 10.0f;
        BSPathingAvoidNode node;
        node.Point1 = search->TargetLocation;
        node.fRadius = fradius;
        node.fCost = 1.0f;
        node.eType = BSPathingAvoidNode::kAvoidTargetArc;
        prequest->AddAvoidNode(node);
        unsigned targetID = spTargetLocationSearch->uiTargetID;
        BSTSingletonSDMBase_pinstanceS_CombatTargetMap->ForEachTargetArc(targetID, VisitTarget(prequest, this));
      }
      return;
    }
    if (spTargetLocationSearch->eState == ::CombatTargetLocationSearch::FULL)
      pSearch->eState = ::CombatNavmeshSearch::FAILED;
  }
  search = spTargetLocationSearch;
  if (search) {
    spTargetLocationSearch = 0;
    search->DecRefCount();
  }
}
}   // namespace ns_CombatPathingGoalPolicyFindTargetLocation_Setup

// @f4 0x1410963f0  game/ai/combat/CombatTargetMap.cpp:1157
namespace ns_CombatTargetMap_lambda_cbda6858_operator_call {

struct BSPathingAvoidNode
{
    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    uint32_t eType;
};

struct Listener
{
    uint32_t GetID() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x140); }
    void CombatPathingRequest_AddAvoidNode(BSPathingAvoidNode* request);
};

struct CombatTargetLocation
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t hOwner;
    uint32_t uiTargetID;
    uint64_t unk18;
    uint64_t unk20;
    NiPoint3 LocationOffset;
};

struct Anchor
{
    const NiPoint3& GetPosition() const { return *reinterpret_cast<const NiPoint3*>(reinterpret_cast<const uint8_t*>(this) + 0x54); }
};

struct CombatPathingGoalPolicyFindTargetLocation
{
    uint64_t pSearch;
    uint64_t Goal_pNavMesh;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Anchor* spTargetLocationSearch;
};

struct CombatTargetArc
{
    float fAngle;
    float fWidth;
    uint64_t unk08;
    CombatTargetLocation* pTargetLocation;
};

struct NoiseVisitor
{
    Listener** prequest;
    CombatPathingGoalPolicyFindTargetLocation* __this;
    int CombatTargetMap_lambda_cbda6858_operator_call(CombatTargetArc& event);
};

int NoiseVisitor::CombatTargetMap_lambda_cbda6858_operator_call(CombatTargetArc& arArc)
{
    CombatTargetLocation* source = arArc.pTargetLocation;
    if (source && source->hOwner != (*prequest)->GetID())
    {
        Listener* target = *prequest;
        const NiPoint3& offset = source->LocationOffset;
        float length = offset.Length();
        const Anchor* anchor = __this->spTargetLocationSearch;
        float x = anchor->GetPosition().x + source->LocationOffset.x;
        float y = anchor->GetPosition().y + source->LocationOffset.y;
        float z = anchor->GetPosition().z + source->LocationOffset.z;
        float radius = length * arArc.fWidth * 0.5f;
        if (radius <= 10.0f)
            radius = 10.0f;
        BSPathingAvoidNode request;
        request.Point1.x = x;
        request.Point1.y = y;
        request.Point1.z = z;
        request.fRadius = radius;
        request.fCost = 1.0f;
        request.eType = 3;
        target->CombatPathingRequest_AddAvoidNode(&request);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatTargetMap_lambda_cbda6858_operator_call

// @f4 0x141096b30  game/ai/combat/CombatTargetMap.cpp:524
namespace ns_CombatTargetReservationUtilities_ClearReservation_BSScrapArray {
extern const float DEG_360_CombatTargetMap;

static float wrapAngle(float angle);

struct CombatTargetArc {
    float fAngle, fWidth, fStart, fEnd;
    void* pTargetLocation;
    CombatTargetArc(float mid, float span)
        : fAngle(mid), fWidth(span), fStart(wrapAngle(mid - span * 0.5f)),
          fEnd(wrapAngle(span * 0.5f + mid)), pTargetLocation(0) {}

};

struct SectorList {
    void* context;
    CombatTargetArc* sectors;
    unsigned capacity;
    unsigned storage;
    unsigned count;
    void BSTArray_CombatTargetArc_BSScrapArrayAllocator_Remove(unsigned first, unsigned amount);
};

static float wrapAngle(float angle) {
    float result = fmodf(angle, DEG_360_CombatTargetMap);
    if (result < 0.0f)
        result += DEG_360_CombatTargetMap;
    return result;
}

void CombatTargetReservationUtilities_ClearReservation_BSScrapArray(SectorList* arArray, unsigned auiIndex) {
    if (arArray->count <= 2) {
        if (arArray->sectors)
            arArray->count = 0;
        return;
    }
    unsigned previous = auiIndex ? auiIndex - 1 : arArray->count - 1;
    unsigned next = auiIndex < arArray->count - 1 ? auiIndex + 1 : 0;
    CombatTargetArc* sectors = arArray->sectors;
    bool mergePrevious = sectors[previous].pTargetLocation == 0;
    bool mergeNext = sectors[next].pTargetLocation == 0;
    float start = mergePrevious ? sectors[previous].fStart : sectors[auiIndex].fStart;
    float end = mergeNext ? sectors[next].fEnd : sectors[auiIndex].fEnd;
    float width = wrapAngle(end - start);
    float halfWidth = 0.5f * width;
    float center = wrapAngle(start + halfWidth);
    CombatTargetArc merged(center, width);
    sectors[auiIndex] = merged;
    if (mergePrevious && mergeNext && previous > next) {
        unsigned swap = next;
        next = previous;
        previous = swap;
    }
    if (mergeNext)
        arArray->BSTArray_CombatTargetArc_BSScrapArrayAllocator_Remove(next, 1);
    if (mergePrevious)
        arArray->BSTArray_CombatTargetArc_BSScrapArrayAllocator_Remove(previous, 1);
}
}   // namespace ns_CombatTargetReservationUtilities_ClearReservation_BSScrapArray

// @f4 0x141096d70  game/ai/combat/CombatTargetMap.cpp:524
namespace ns_CombatTargetReservationUtilities_ClearReservation_BSTArray {
extern const float DEG_360_CombatTargetMap;

static float wrapAngle(float angle);

struct CombatTargetArc {
    float fAngle, fWidth, fStart, fEnd;
    void* pTargetLocation;
    CombatTargetArc(float mid, float span)
        : fAngle(mid), fWidth(span), fStart(wrapAngle(mid - span * 0.5f)),
          fEnd(wrapAngle(span * 0.5f + mid)), pTargetLocation(0) {}

};

struct SectorArray {
    CombatTargetArc* sectors;
    unsigned capacity;
    unsigned storage;
    unsigned count;
    void BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Remove(unsigned first, unsigned amount);
};

static float wrapAngle(float angle) {
    float result = fmodf(angle, DEG_360_CombatTargetMap);
    if (result < 0.0f)
        result += DEG_360_CombatTargetMap;
    return result;
}

void CombatTargetReservationUtilities_ClearReservation_BSTArray(SectorArray* arArray, unsigned auiIndex) {
    if (arArray->count <= 2) {
        if (arArray->sectors)
            arArray->count = 0;
        return;
    }
    unsigned previous = auiIndex ? auiIndex - 1 : arArray->count - 1;
    unsigned next = auiIndex < arArray->count - 1 ? auiIndex + 1 : 0;
    CombatTargetArc* sectors = arArray->sectors;
    bool mergePrevious = sectors[previous].pTargetLocation == 0;
    bool mergeNext = sectors[next].pTargetLocation == 0;
    float start = mergePrevious ? sectors[previous].fStart : sectors[auiIndex].fStart;
    float end = mergeNext ? sectors[next].fEnd : sectors[auiIndex].fEnd;
    float width = wrapAngle(end - start);
    float halfWidth = 0.5f * width;
    float center = wrapAngle(start + halfWidth);
    CombatTargetArc merged(center, width);
    sectors[auiIndex] = merged;
    if (mergePrevious && mergeNext && previous > next) {
        unsigned swap = next;
        next = previous;
        previous = swap;
    }
    if (mergeNext)
        arArray->BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Remove(next, 1);
    if (mergePrevious)
        arArray->BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Remove(previous, 1);
}
}   // namespace ns_CombatTargetReservationUtilities_ClearReservation_BSTArray

// @f4 0x14109d230  game/ai/combat/CombatTargetMap.h:128
namespace ns_CombatTargetLocationSearch_CalculateActorWidth_Actor {
// src: PC_PDB_2019 0x14109d230

extern SettingT<GameSettingCollection> fCombatTargetLocationRadiusSizeMult; // radius multiplier (1.25)
extern SettingT<GameSettingCollection> fCombatTargetLocationWidthSizeMult; // width multiplier (2.0)
extern SettingT<GameSettingCollection> fCombatTargetLocationWidthMin; // min angle, degrees (10)
extern SettingT<GameSettingCollection> fCombatTargetLocationWidthMax; // max angle, degrees (180)
extern const float DEG_1_CombatTargetMap; // DEG_1

class CombatTargetLocationSearch
{
public:
    static float CalculateActorWidth(Actor* apActor, float afDistance);
};

float CombatTargetLocationSearch::CalculateActorWidth(Actor* apActor, float afDistance)
{
    const float fRadiusMult = fCombatTargetLocationRadiusSizeMult.uValue.f;
    float fWidth = apActor->GetRadius() * 2.0f * fRadiusMult;
    const float fWidthMult = fCombatTargetLocationWidthSizeMult.uValue.f;
    float fDiameter = apActor->GetWidth() * fWidthMult;
    if (!(fWidth > fDiameter))
        fWidth = fDiameter;
    float fAngle = fWidth / afDistance;
    float fMax = fCombatTargetLocationWidthMax.uValue.f * DEG_1_CombatTargetMap;
    float fMin = fCombatTargetLocationWidthMin.uValue.f * DEG_1_CombatTargetMap;
    if (fAngle > fMax)
        return fMax;
    if (fAngle < fMin)
        return fMin;
    return fAngle;
}
}   // namespace ns_CombatTargetLocationSearch_CalculateActorWidth_Actor

// @f4 0x14109ee10  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : pNavMesh(m), usTriangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return pNavMesh == p.pNavMesh && usTriangle == p.usTriangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    pNavMesh = p.pNavMesh;
    usTriangle = p.usTriangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : pNavMesh(p.pNavMesh), usTriangle(p.usTriangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 Location;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), Location(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), iEdgeIndex(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && iEdgeIndex == e.iEdgeIndex;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float fCost, fHeuristic;
  Node NodeData;
  Edge ParentLink;
  unsigned __int64 iKey;
  AStarNode *pParentAStarNode;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *Vertices_pBuffer;
  char vertexStorage[16];
  BSNavmeshTriangle *Triangles_pBuffer;
  char triangleStorage[8];
  unsigned Triangles_iSize;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = Triangles_pBuffer[triangle];
    NiPoint3 center(Vertices_pBuffer[t.Vertices[0]]);
    center += Vertices_pBuffer[t.Vertices[1]];
    center += Vertices_pBuffer[t.Vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_a0ee68b5(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_a0ee68b5(this, visitor) == BSContainer::Continue;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float ActorAttributes_fRadius;
  char agentData[0x94];
  CombatPathingSearchArea *spSearchArea;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  char state[0x2f];
  unsigned char NodeData_Flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pLastSearchedNode;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatObject;
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
  CombatObject *pTarget;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
template <class S>
class CombatPathingSearchPolicyTunnel : public S {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x14109ee10
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyFindTargetLocation,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.pParentAStarNode ? source.pParentAStarNode->NodeData.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.NodeData.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.pNavMesh, hmatchingEdge.surface.usTriangle,
                    hmatchingEdge.iEdgeIndex, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float fvecSquaredLength = delta.dot(delta);
      float projection = (source.NodeData.position - point).dot(delta) /
                         (fvecSquaredLength > real_38d1b717 ? fvecSquaredLength : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.pNavMesh->GetCenter(dest.usTriangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->spSearchArea &&
          !spRequest->spSearchArea->Contains(point, spRequest->ActorAttributes_fRadius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.pNavMesh, dest.usTriangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel

// @f4 0x14109f400  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  class BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : pNavMesh(m), usTriangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return pNavMesh == p.pNavMesh && usTriangle == p.usTriangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    pNavMesh = p.pNavMesh;
    usTriangle = p.usTriangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : pNavMesh(p.pNavMesh), usTriangle(p.usTriangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 Location;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), Location(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), iEdgeIndex(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && iEdgeIndex == e.iEdgeIndex;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const PathTriangle &t, const NiPoint3 &p,
                          signed char f)
      : surface(t), position(p), distance(0), edge(0), depth(0), flags(f) {}
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float fCost, fHeuristic;
  Node NodeData;
  Edge ParentLink;
  unsigned __int64 iKey;
  AStarNode *pParentAStarNode;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
  AStarNode(const CombatNavmeshSearchNode &value)
      : fCost(0), fHeuristic(0), NodeData(value), iKey(0), pParentAStarNode(0), ppPrevNode(0),
        pNextNode(0) {}
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
  bool IsTunnel() const { return ((TriangleFlags >> 6) & 1) != 0; }
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *Vertices_pBuffer;
  char vertexStorage[16];
  BSNavmeshTriangle *Triangles_pBuffer;
  char triangleStorage[8];
  unsigned Triangles_iSize;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = Triangles_pBuffer[triangle];
    NiPoint3 center(Vertices_pBuffer[t.Vertices[0]]);
    center += Vertices_pBuffer[t.Vertices[1]];
    center += Vertices_pBuffer[t.Vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_a0ee68b5(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_a0ee68b5(this, visitor) == BSContainer::Continue;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float ActorAttributes_fRadius;
  char agentData[0x94];
  CombatPathingSearchArea *spSearchArea;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
class CombatNavmeshSearch;
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  char state[0x2f];
  unsigned char NodeData_Flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pLastSearchedNode;
  char searchData[0x48];
  CombatPathBuilder *pBuilder;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>);
};
class CombatPathingGoalPolicyFindTargetLocation {
  char policy[48];
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const;
};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &);
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *);
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned);
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  BSScrapArray() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  void ClearStorage() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle);
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = count.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &);
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x14109f400
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,
                          CombatPathingSearchPolicyStandard>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const CombatNavmeshSearchNode &location = apNode->NodeData;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1)) {
    const PathTriangle &parent = apNode->pParentAStarNode
                                     ? apNode->pParentAStarNode->NodeData.surface
                                     : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->pBuilder->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.pNavMesh, hmatchingEdge.surface.usTriangle,
                    hmatchingEdge.iEdgeIndex, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 delta = edgeVertexArray[1] - edgeVertexArray[0];
      float fvecSquaredLength = delta.dot(delta);
      float projection = (location.position - edgeVertexArray[0]).dot(delta) /
                         (fvecSquaredLength > real_38d1b717 ? fvecSquaredLength : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      NiPoint3 point = edgeVertexArray[0];
      delta *= projection;
      point += delta;
      point += (dest.pNavMesh->GetCenter(dest.usTriangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->spSearchArea &&
          !spRequest->spSearchArea->Contains(point, spRequest->ActorAttributes_fRadius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.pNavMesh, dest.usTriangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard(this, apNode, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  nodeArray.ClearStorage();
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard
