// Functions of game/ai/combat/CombatPathBuilder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x1411e3cf0
namespace ns_CombatPathBuilder_FindCloseLocation_CombatPathBuilder {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T, class Allocator> class BSTArray;
class BSNavmeshInfo;
class BSPathingCell;

// Field names and offsets are from the PDB.
class BSPathingLocation {
public:
    BSPathingLocation(const NiPoint3& arLocation, const BSNavmeshInfo* apNavMesh, unsigned short ausTriangle);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arRhs);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// 0x28 bytes; the navmesh, triangle and point are what this function passes to BSPathingLocation (names are guesses).
struct BSNavmeshEdgeLocation {
    const BSNavmeshInfo* pNavMesh;
    unsigned short usTriangle;
    uint16_t uiUnknown0A;   // meaning unknown
    uint32_t uiUnknown0C;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    NiPoint3 Location;
};

class BSScrapArrayAllocator {
public:
    void* pScrapHeap;   // name guessed
    void* data;
    uint32_t capacity;
};

template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator(const T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayConstIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayConstIterator& operator++() { ++pEntry; return *this; }
    const T& operator*() const { return *pEntry; }

    const T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;

    const T* GetData() const { return static_cast<const T*>(this->data); }
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : GetData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : GetData() + size); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// 0x20 bytes; only the float at +4 is read here (passed as the first height to the pathing distance).
struct BSPathingActorAttributes {
    uint32_t uiUnknown00;   // meaning unknown
    float fUnknown04;       // meaning unknown; used as the actor's height
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

// Field offsets are from the PDB; the members before ActorAttributes are not used here.
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();

    uint64_t uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38;   // Start
    uint64_t uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68;   // Start, Goal
    uint64_t uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98;   // Goal
    uint64_t uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;   // Restrictions, SearchParameters
    BSPathingActorAttributes ActorAttributes;
    uint64_t uiUnknownE0, uiUnknownE8, uiUnknownF0, uiUnknownF8;   // ActorAvoidanceParameters
    uint64_t uiUnknown100;   // spDefaultParameters
    uint64_t uiUnknown108, uiUnknown110, uiUnknown118;   // MeanderSettings
    uint64_t uiUnknown120, uiUnknown128, uiUnknown130;   // OptionalStartArray
    uint64_t uiUnknown138;   // the three path idle flags
};

// Field names and offsets are from the PDB; the members before fTargetHeight are not used here.
class CombatPathingRequest : public BSPathingRequest {
public:
    uint32_t uiUnknown140;   // hActor
    int32_t iUnknown144;     // Flags
    float fTargetHeight;
};

// Field names and offsets are from the PDB.
class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    uint64_t uiUnknown08;   // VirtualPathingNodes capacity
    uint64_t uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40;
    uint64_t uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78;
    uint64_t uiUnknown80;   // VirtualPathingNodes size
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    uint64_t uiUnknown90, uiUnknown98, uiUnknownA0;   // CurrentPathingNodes
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

class CombatUtilities {
public:
    static float CalculatePathingDistanceSquared(const NiPoint3& arFrom, const NiPoint3& arTo, float afFromHeight, float afToHeight);
};

class IPathBuilder {
public:
    virtual ~IPathBuilder();
};

class CombatPathBuilder : public IPathBuilder {
public:
    bool FindCloseLocation(const NiPoint3& arLocation, float afRadius, const NiPoint3& arStartLocation,
        const BSScrapArray<BSNavmeshEdgeLocation>& arEdgeArray, BSPathingLocation& arCloseLocation) const;

    BSTSmartPointer<CombatPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
};

extern const float real_7f7fffff;   // read-only float constant FLT_MAX (real name unknown); read from memory each time
extern const float real_41200000;   // read-only float constant 10.0 (real name unknown); used as the goal height

// src: PC_PDB_2019 0x1411e3cf0
bool CombatPathBuilder::FindCloseLocation(const NiPoint3& arLocation, float afRadius, const NiPoint3& arStartLocation,
    const BSScrapArray<BSNavmeshEdgeLocation>& arEdgeArray, BSPathingLocation& arCloseLocation) const
{
    float fBestDistance = real_7f7fffff;
    for (const BSNavmeshEdgeLocation& rEdge : arEdgeArray) {
        float fDeltaX = arStartLocation.x - rEdge.Location.x;
        float fDeltaY = arStartLocation.y - rEdge.Location.y;
        float fDeltaZ = arStartLocation.z - rEdge.Location.z;
        float fDistance = fDeltaX * fDeltaX + fDeltaY * fDeltaY + fDeltaZ * fDeltaZ;
        if (fDistance < fBestDistance) {
            float fGoalHeight = spSolution->bRequestGoalUnused ? real_41200000 : spRequest->fTargetHeight;
            if (CombatUtilities::CalculatePathingDistanceSquared(rEdge.Location, arLocation,
                    spRequest->ActorAttributes.fUnknown04, fGoalHeight) < afRadius * afRadius) {
                arCloseLocation = BSPathingLocation(rEdge.Location, rEdge.pNavMesh, rEdge.usTriangle);
                fBestDistance = fDistance;
            }
        }
    }
    // true when some edge point was accepted
    return !(fBestDistance >= real_7f7fffff);
}
}   // namespace ns_CombatPathBuilder_FindCloseLocation_CombatPathBuilder

// @f4 0x1411e40f0
namespace ns_CombatPathBuilder_CheckNavmeshPath {
class BSNavmesh;
class CombatPathingRequest;

struct BSNavmeshTriangle {
  char geometry[0x14];
  unsigned char uiFlags;
  char tail[3];
};

class BSNavmeshData {
public:
  char header[0x28];
  BSNavmeshTriangle *pTriangles;
};

struct BSFastNavmeshTriHandle {
  BSNavmeshData *pNavMesh;
  unsigned short usTriangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
};

extern void BSPathingLocation_ctor_void(void *self) throw();
extern void BSPathingLocation_dtor(void *self) throw();

class BSPathingLocation {
public:
  NiPoint3 Location;
  float pad0c;
  char rest[0x20];
  BSPathingLocation() { BSPathingLocation_ctor_void(this); }
  ~BSPathingLocation() { BSPathingLocation_dtor(this); }
  bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation &arRetLocation) const
      throw();
};

struct CombatPathingSearchPolicyStandard {
  CombatPathingRequest *pRequest;
  void *pState;
  bool bReverse;
  bool bAllowExtraRaycasts;
  bool bUseCustomCost;
  bool bPad13;
  bool bAvoidEdges;
  CombatPathingSearchPolicyStandard()
      : pRequest(0), pState(0), bReverse(false), bAllowExtraRaycasts(false),
        bUseCustomCost(true), bPad13(false), bAvoidEdges(false) {}
  void Setup(CombatPathingRequest *apRequest) throw();
};

extern const void *CheckNavmeshPathFilter_vftable[];
extern const void *BSPathing_CheckLineOfSightFilter_vftable[];

class BSPathing {
public:
  struct CheckLineOfSightFilter {
    const void *const *vtable;
  };
  bool CheckLineOfSightRadius(class BSPathingLocation &arStartLocation,
                              class BSPathingLocation &arGoalLocation,
                              float afRadius,
                              class BSPathingLocation &arOutLocation,
                              CheckLineOfSightFilter *apCenterFilter,
                              CheckLineOfSightFilter *apSideFilter,
                              bool abAllowExtraRaycasts) throw();
};

struct CheckNavmeshPathFilterBase : BSPathing::CheckLineOfSightFilter {
  __forceinline CheckNavmeshPathFilterBase() { vtable = CheckNavmeshPathFilter_vftable; }
};

struct CheckNavmeshPathFilter : CheckNavmeshPathFilterBase {
  CombatPathingSearchPolicyStandard policy;
  ~CheckNavmeshPathFilter() { vtable = BSPathing_CheckLineOfSightFilter_vftable; }
};

class BSPathingCellManager {
public:
  virtual void Unk00();
  virtual void Unk01();
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Unk06();
  virtual void Unk07();
  virtual void Unk08();
  virtual float GetHeight(const BSPathingLocation &arLocation);
};

class CombatPathingRequestData {
public:
  char header[0xc0];
  float fRadius;
};

extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern BSPathingCellManager *BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;

class IPathBuilder {
public:
  virtual ~IPathBuilder();
};

class CombatPathBuilder : public IPathBuilder {
public:
  CombatPathingRequestData *spRequest;
  bool CheckNavmeshPath(BSPathingLocation &arStartLocation,
                        BSPathingLocation &arEndLocation);
};

// src: PC_PDB_2019 0x1411e40f0
bool CombatPathBuilder::CheckNavmeshPath(BSPathingLocation &arStartLocation,
                                         BSPathingLocation &arEndLocation) {
  bool bResult = false;
  BSPathingLocation endLocation;
  BSFastNavmeshTriLocation endPathingLocation;
  CheckNavmeshPathFilter filter;
  filter.policy.Setup(reinterpret_cast<CombatPathingRequest *>(spRequest));
  const bool bAllowExtraRaycasts = filter.policy.bAllowExtraRaycasts;
  const float fRadius = spRequest->fRadius;
  if (BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->CheckLineOfSightRadius(
          arStartLocation, arEndLocation, fRadius, endLocation,
          &filter, 0, bAllowExtraRaycasts)) {
    if (endLocation.GetFastNavMeshTriLocation(endPathingLocation)) {
      if (endPathingLocation.pNavMesh->pTriangles[endPathingLocation.usTriangle]
              .uiFlags & 4) {
        float fHeight = BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS->GetHeight(arEndLocation);
        float fMin = arEndLocation.Location.z;
        if (fMin >= fHeight)
          fMin = fHeight;
        if (endPathingLocation.Location.z <= fMin)
          endPathingLocation.Location.z = fMin;
      }
      float fDiff = arEndLocation.Location.z - endPathingLocation.Location.z;
      if (fabsf(fDiff) < 180.0f)
        bResult = true;
    }
  }
  return bResult;
}
}   // namespace ns_CombatPathBuilder_CheckNavmeshPath
