// Functions of game/ai/combat/CombatBehaviorSearch in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <math.h>
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <cstdint>
#include <cmath>
#include <emmintrin.h>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTSingletonSDM.h"
#include <float.h>
#include "shared/AStarSearchBase.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/CombatTargetLocationSearch.h"
#include "shared/NavMeshInfo.h"
#include "shared/PathPoint.h"
#include "shared/SearchLimits.h"
#include "shared/SearchSettings.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "Actor.h"
#include "BSScrapArray.h"
#include "NiPointer.h"
#include "shared/ActorStance.h"
#include "shared/CombatRange.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/CombatPathingGoalPolicySearch.h"
#include "shared/CombatPathingGoalPolicySearchWander.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"
#include "shared/CombatPathingSearchPolicyCovered.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/CombatPathingGoalPolicyInvestigateLocation.h"
#include "enums/BSContainer.h"
#include "types/CombatPath.h"

// @f4 0x141196970  game/ai/combat/CombatBehaviorSearch.cpp:417
namespace ns_CombatBehaviorSearch_Update {
class Actor;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned v = 0) { value = v; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class Actor : public TESObjectREFR {
public:
  char actorData[0x134 - sizeof(TESObjectREFR)];
  unsigned movementFlags : 11;
  unsigned nStance : 3;
  unsigned nGunState : 4;
  unsigned interactionFlags : 14;
  bool IsAttackReady() const throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Assign(T *p) {
    T *old = ptr;
    if (old != p) {
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
  }
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Assign(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Assign(0);
      }
    } else
      out.Assign(0);
    return out.ptr != 0;
  }
};

typedef BSPointerHandleManagerInterface<Actor, HandleManager>
    ActorHandleManager;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, ActorHandle h)
      : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct CombatHandlePtr_Actor {
  NiPointer<Actor> spObject;
  Actor *pObject;
  CombatHandlePtr_Actor(const ActorSource &source) {
    if (source.handle.value) {
      ActorHandleManager::GetSmartPointer(source.handle, spObject);
      pObject = spObject.ptr;
    } else
      pObject = source.direct;
  }
};
class BSPathingLocation;
class BSPathingLOSGridMap {
public:
  bool IsLocationSeen(const BSPathingLocation &) const throw();
};
struct CombatGroup {
  char groupState[0xa0];
  BSPathingLOSGridMap *spPathingLOSGridMap;
};
struct CombatController {
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  char inventoryState[0x68 - 0x48];
  ActorHandle hAttacker;
  char targetState[0x178 - 0x6c];
  Actor *spCachedAttacker;
};
struct CombatBehaviorController {
  char executionState[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char threadState[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool) throw();
  void Ascend() throw();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
  unsigned char edgeData[3];
};
class BSNavmesh {
public:
  virtual ~BSNavmesh() throw();
  long refCount;
  char vertices[0x28 - 12];
  BSNavmeshTriangle *Triangles;
  char GetNeighborCount(unsigned short) const throw();
};
// @f4-second-body 0x1411affc0
char BSNavmesh::GetNeighborCount(unsigned short apTriangle) const throw() {
  char count = 0;
  const unsigned short *side = Triangles[apTriangle].Triangles;
  size_t i = 3;
  do {
    if (*side != 0xffff)
      ++count;
    ++side;
  } while (--i);
  return count;
}
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    T *mesh = pPtr;
    if (mesh && !_InterlockedDecrement(&mesh->refCount))
      delete mesh;
  }
};
struct FindTriangleForLocationFilter {
  virtual ~FindTriangleForLocationFilter() throw() {}
  virtual bool Check() = 0;
};
struct FindTriangleForLocationFilterCheckDeltaZ
    : FindTriangleForLocationFilter {
  float fMinHeight, fMaxHeight;
};
struct FindTriangleForLocationTraversableFilter
    : FindTriangleForLocationFilterCheckDeltaZ {
  bool Check();
  unsigned char ucTraversalFlags;
  FindTriangleForLocationTraversableFilter(unsigned char, float, float) throw();
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  const void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation() throw();
  ~BSPathingLocation() throw();
  bool ForceResolveNavMeshInfo(FindTriangleForLocationFilter &) throw();
  bool HasNavMeshData() const throw();
  bool GetNavMesh(
      BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &) const
      throw();
};
class BSPathingRequest {
public:
  char requestData[0xdc];
  unsigned char ucTraversalFlags;
};
class CombatPath : public NiRefObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void Slot8();
  virtual bool GetDestination(BSPathingLocation &) const;
  virtual void GetPathDistance();
  virtual bool HasDestination() const;
  virtual void CalculatePathLocation();
  virtual void Slot13();
  virtual void Slot14();
  virtual void SetAccelerationDecelerationMult();
  virtual void GetPathRequest();
  virtual BSPathingRequest *GetRequest();
  unsigned hActor, eState;
  bool Failed() const { return eState == ::CombatPath::FAILED; }
  bool Active() const { return eState >= 1 && eState <= 4; }
};
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const NiPoint3 &) throw();
};
class CombatBehaviorSearch {
public:
  NiPointer<CombatPath> spPath;
  AITimer CheckTimer;
  void Update() throw();
};
extern float AITimer_fTimer;
extern float fCombatSearchCheckDestinationCoverDistance_uValue_str, fCombatSearchCheckDestinationDistanceMax_uValue_str, fCombatSearchCheckDestinationDistanceMid_uValue_str, fCombatSearchCheckDestinationDistanceMin_uValue_str,
    fCombatSearchCheckDestinationTime_uValue_str;
// src: PC_PDB_2019 0x141196970
void CombatBehaviorSearch::Update() throw() {
  spPath.ptr->Update();
  if (spPath.ptr->Failed()) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  } else if (!spPath.ptr->Active()) {
    CombatBehaviorController_pCurrentThread->Ascend();
  } else if (AITimer_fTimer - CheckTimer.fStartTime >= CheckTimer.fTargetTime) {
    BSPathingLocation destination;
    CombatController *controller = CurrentController();
    CombatHandlePtr_Actor spattacker(
        ActorSource(controller->spCachedAttacker, controller->hAttacker));
    CombatGroup *group = CurrentController()->pCombatGroup;
    Actor *attacker = spattacker.pObject;
    bool aiming = attacker->nStance >= 2 && attacker->nStance <= 5 &&
                  (attacker->nGunState == 6 || attacker->nGunState == 8) &&
                  attacker->IsAttackReady();
    if (group->spPathingLOSGridMap &&
        (aiming || spPath.ptr->HasDestination()) &&
        spPath.ptr->GetDestination(destination)) {
      float radius = aiming ? fCombatSearchCheckDestinationCoverDistance_uValue_str : fCombatSearchCheckDestinationDistanceMax_uValue_str;
      float fsquaredDistance = CombatUtilities::CalculateDistanceSquared(
          attacker, destination.Location);
      if (fsquaredDistance < radius * radius) {
        BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh;
        FindTriangleForLocationTraversableFilter filter(
            spPath.ptr->GetRequest()->ucTraversalFlags, 0, 64.0f);
        if (destination.ForceResolveNavMeshInfo(filter) &&
            destination.HasNavMeshData() && destination.GetNavMesh(spmesh) &&
            group->spPathingLOSGridMap->IsLocationSeen(destination)) {
          char cneighborCount = spmesh.pPtr->GetNeighborCount(destination.usTriangle);
          if (cneighborCount <= 2 && !aiming)
            radius = cneighborCount == 2 ? fCombatSearchCheckDestinationDistanceMid_uValue_str : fCombatSearchCheckDestinationDistanceMin_uValue_str;
          if (fsquaredDistance < radius * radius)
            CombatBehaviorController_pCurrentThread->Ascend();
        }
      }
    }
    float interval = fCombatSearchCheckDestinationTime_uValue_str;
    CheckTimer.fStartTime = AITimer_fTimer;
    CheckTimer.fTargetTime = interval;
  }
}
}   // namespace ns_CombatBehaviorSearch_Update

// @f4 0x141198580  game/ai/combat/CombatBehaviorSearch.cpp:918
struct CombatSearchLocation
{
    uint8_t unk00[0x20];
};


struct CombatBehaviorSearchLocation
{
    uint8_t unk00[0x30];
    CombatSearchLocation SearchLocation;
    uint8_t unk50[4];
    float SearchLocation_fRadius;
    uint8_t unk58[8];
    uint8_t unk60[0x20];
    bool CheckSearchLocationSeen(Actor* apAttacker);
};

extern float fCombatSearchLocationCheckDistance_uValue_str;

void TESObjectREFR_GetWorldLocation(const Actor* source, CombatSearchLocation* destination);
float BGSWorldLocation_GetDistanceSquared(const CombatSearchLocation* left, const CombatSearchLocation* right);
void BSPathingLocation_ClearTriangleData(uint8_t* entry);
bool CombatUtilities_CheckNavmeshLineOfSight(uint8_t* entry, const CombatSearchLocation* bounds);

bool CombatBehaviorSearchLocation::CheckSearchLocationSeen(Actor* apAttacker)
{
    bool bresult = false;
    CombatSearchLocation bounds;
    TESObjectREFR_GetWorldLocation(apAttacker, &bounds);
    float fminDistance = fCombatSearchLocationCheckDistance_uValue_str + SearchLocation_fRadius;
    float distance = BGSWorldLocation_GetDistanceSquared(&bounds, &SearchLocation);
    if (distance < fminDistance * fminDistance)
    {
        BSPathingLocation_ClearTriangleData(unk60);
        if (CombatUtilities_CheckNavmeshLineOfSight(unk60, &bounds))
            bresult = true;
    }
    return bresult;
}

// @f4 0x141198f90  game/ai/combat/CombatBehaviorSearch.cpp:1145
namespace ns_CombatBehaviorSearchInvestigateDoor_Exit {

// DEG_360 and DEG_180.

extern const float DEG_360_CombatBehaviorSearch;

extern const float DEG_180_CombatBehaviorSearch;

class NiRefObject {

public:

    virtual ~NiRefObject();

    virtual void DeleteThis();

    long uiRefCount;

};

// The low 10 bits of the count are references.

class BSHandleRefObject : public NiRefObject {

public:

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }

    void DecRefCount()

    {

        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0) {

            DeleteThis();

        }

    }

};

class BaseFormComponent {

public:

    virtual ~BaseFormComponent();

};

class TESFile;

class TESForm : public BaseFormComponent {

public:

    TESFile** SourceFiles;

    uint32_t iFormFlags;

    uint32_t iFormID;

    uint16_t sInGameFormFlags;

    uint8_t cFormType;

};

// The virtual functions before the heading getter are not named here.

class TESObjectREFR : public TESForm, public BSHandleRefObject {

public:

    virtual void Unk000();

    virtual void Unk001();

    virtual void Unk002();

    virtual void Unk003();

    virtual void Unk004();

    virtual void Unk005();

    virtual void Unk006();

    virtual void Unk007();

    virtual void Unk008();

    virtual void Unk009();

    virtual void Unk00A();

    virtual void Unk00B();

    virtual void Unk00C();

    virtual void Unk00D();

    virtual void Unk00E();

    virtual void Unk00F();

    virtual void Unk010();

    virtual void Unk011();

    virtual void Unk012();

    virtual void Unk013();

    virtual void Unk014();

    virtual void Unk015();

    virtual void Unk016();

    virtual void Unk017();

    virtual void Unk018();

    virtual void Unk019();

    virtual void Unk01A();

    virtual void Unk01B();

    virtual void Unk01C();

    virtual void Unk01D();

    virtual void Unk01E();

    virtual void Unk01F();

    virtual void Unk020();

    virtual void Unk021();

    virtual void Unk022();

    virtual void Unk023();

    virtual void Unk024();

    virtual void Unk025();

    virtual void Unk026();

    virtual void Unk027();

    virtual void Unk028();

    virtual void Unk029();

    virtual void Unk02A();

    virtual void Unk02B();

    virtual void Unk02C();

    virtual void Unk02D();

    virtual void Unk02E();

    virtual void Unk02F();

    virtual void Unk030();

    virtual void Unk031();

    virtual void Unk032();

    virtual void Unk033();

    virtual void Unk034();

    virtual void Unk035();

    virtual void Unk036();

    virtual void Unk037();

    virtual void Unk038();

    virtual void Unk039();

    virtual void Unk03A();

    virtual void Unk03B();

    virtual void Unk03C();

    virtual void Unk03D();

    virtual void Unk03E();

    virtual void Unk03F();

    virtual void Unk040();

    virtual void Unk041();

    virtual void Unk042();

    virtual void Unk043();

    virtual void Unk044();

    virtual void Unk045();

    virtual void Unk046();

    virtual void Unk047();

    virtual void Unk048();

    virtual void Unk049();

    virtual void Unk04A();

    virtual void Unk04B();

    virtual void Unk04C();

    virtual void Unk04D();

    virtual void Unk04E();

    virtual void Unk04F();

    virtual void Unk050();

    virtual void Unk051();

    virtual void Unk052();

    virtual void Unk053();

    virtual void Unk054();

    virtual void Unk055();

    virtual void Unk056();

    virtual void Unk057();

    virtual void Unk058();

    virtual void Unk059();

    virtual void Unk05A();

    virtual void Unk05B();

    virtual void Unk05C();

    virtual void Unk05D();

    virtual void Unk05E();

    virtual void Unk05F();

    virtual void Unk060();

    virtual void Unk061();

    virtual void Unk062();

    virtual void Unk063();

    virtual void Unk064();

    virtual void Unk065();

    virtual void Unk066();

    virtual void Unk067();

    virtual void Unk068();

    virtual void Unk069();

    virtual void Unk06A();

    virtual void Unk06B();

    virtual void Unk06C();

    virtual void Unk06D();

    virtual void Unk06E();

    virtual void Unk06F();

    virtual void Unk070();

    virtual void Unk071();

    virtual void Unk072();

    virtual void Unk073();

    virtual void Unk074();

    virtual void Unk075();

    virtual void Unk076();

    virtual void Unk077();

    virtual void Unk078();

    virtual void Unk079();

    virtual void Unk07A();

    virtual void Unk07B();

    virtual void Unk07C();

    virtual void Unk07D();

    virtual void Unk07E();

    virtual void Unk07F();

    virtual void Unk080();

    virtual void Unk081();

    virtual void Unk082();

    virtual void Unk083();

    virtual void Unk084();

    virtual void Unk085();

    virtual void Unk086();

    virtual void Unk087();

    virtual void Unk088();

    virtual void Unk089();

    virtual void Unk08A();

    virtual void Unk08B();

    virtual void Unk08C();

    virtual void Unk08D();

    virtual void Unk08E();

    virtual void Unk08F();

    virtual void Unk090();

    virtual void Unk091();

    virtual void Unk092();

    virtual void Unk093();

    virtual void Unk094();

    virtual void Unk095();

    virtual void Unk096();

    virtual void Unk097();

    virtual void Unk098();

    virtual void Unk099();

    virtual void Unk09A();

    virtual void Unk09B();

    virtual void Unk09C();

    virtual void Unk09D();

    virtual void Unk09E();

    virtual void Unk09F();

    virtual void Unk0A0();

    virtual void Unk0A1();

    virtual void Unk0A2();

    virtual void Unk0A3();

    virtual void Unk0A4();

    virtual void Unk0A5();

    virtual void Unk0A6();

    virtual void Unk0A7();

    virtual void Unk0A8();

    virtual void Unk0A9();

    virtual void Unk0AA();

    virtual void Unk0AB();

    virtual void Unk0AC();

    virtual void Unk0AD();

    virtual void Unk0AE();

    virtual void Unk0AF();

    virtual void Unk0B0();

    virtual void Unk0B1();

    virtual void Unk0B2();

    virtual void Unk0B3();

    virtual void Unk0B4();

    virtual void Unk0B5();

    virtual void Unk0B6();

    virtual void Unk0B7();

    virtual void Unk0B8();

    virtual void Unk0B9();

    virtual void Unk0BA();

    virtual void Unk0BB();

    virtual void Unk0BC();

    virtual void Unk0BD();

    virtual void Unk0BE();

    virtual void Unk0BF();

    virtual void Unk0C0();

    virtual void Unk0C1();

    virtual void Unk0C2();

    virtual void Unk0C3();

    virtual void Unk0C4();

    virtual void Unk0C5();

    virtual float GetHeading() const;

};

class Actor : public TESObjectREFR {

public:

    // src: PC_PDB_2019 0x140d720c0

    void SetHeading(float afAngle);

    // src: PC_PDB_2019 0x140d96fc0

    void FadeIn();

};

template <class T>

class NiPointer {

public:

    NiPointer() : m_pObject(nullptr) {}

    ~NiPointer()

    {

        if (m_pObject) {

            m_pObject->DecRefCount();

        }

    }

    NiPointer& operator=(T* apObject)

    {

        T* pOld = m_pObject;

        if (pOld != apObject) {

            if (apObject) {

                apObject->IncRefCount();

            }

            m_pObject = apObject;

            if (pOld) {

                pOld->DecRefCount();

            }

        }

        return *this;

    }

    T* m_pObject;

};

template <int I, int J>

class BSUntypedPointerHandle {

public:

    BSUntypedPointerHandle() : iBits(0) {}

    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    unsigned int iBits;

};

template <class T, class Handle>

class BSPointerHandle : public Handle {

public:

    BSPointerHandle() {}

    bool IsValid() const { return this->iBits != 0; }

};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// The handle that names no object.

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

template <class Handle>

class BSPointerHandleManager {

public:

    struct Entry {

        unsigned int iHandleEntryBits;

        NiPointer<BSHandleRefObject> spPointer;

    };

};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>

class BSPointerHandleManagerInterface {

public:

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);

};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.

// src: PC_PDB_2019 0x140023870 (Actor)

template <class T, class Manager>

bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)

{

    const unsigned int iBits = aHandle.iBits;

    if (iBits) {

        const unsigned int iIndex = iBits & 0x1fffff;

        const unsigned int iAge = iBits & 0x3e00000;

        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];

        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);

        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge

            || (static_cast<unsigned int>(spSmartPointerOut.m_pObject->uiRefCount) >> 11) != iIndex) {

            spSmartPointerOut = nullptr;

        }

    } else {

        spSmartPointerOut = nullptr;

    }

    return spSmartPointerOut.m_pObject != nullptr;

}

// A cached object, or a handle to look up when nothing is cached.

template <class T>

struct CombatHandlePtrProxy {

    T* pObject;

    ActorHandle handle;

    CombatHandlePtrProxy(T* pCached, const ActorHandle& aFallback)

        : pObject(pCached)

        , handle(pCached ? BSUntypedPointerHandle_21_5_hNull : aFallback) {}

};

template <class T>

class CombatHandlePtr {

public:

    NiPointer<T> spObject;

    T* pObject;

    CombatHandlePtr(const CombatHandlePtrProxy<T>& aProxy) : spObject()

    {

        if (aProxy.handle.IsValid()) {

            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aProxy.handle, spObject);

            pObject = spObject.m_pObject;

        } else {

            pObject = aProxy.pObject;

        }

    }

    operator T*() const { return pObject; }

    T* operator->() const { return pObject; }

};

class CombatController {

public:

    ActorHandle GetAttackerHandle() const { return hAttacker; }

    CombatHandlePtrProxy<Actor> GetAttacker() const

    {

        return CombatHandlePtrProxy<Actor>(spCachedAttacker, GetAttackerHandle());

    }

    uint64_t unk00[13];

    ActorHandle hAttacker;   // +0x68

    uint32_t hTarget_iBits;

    uint64_t unk70[33];

    Actor* spCachedAttacker;       // +0x178

};

class CombatBehaviorController {

public:

    uint64_t unk00[13];

    CombatController* pCombatController; // +0x68

};

class CombatBehaviorThread {

public:

    uint64_t unk00[43];

    CombatBehaviorController* pController; // +0x158

};

// The behavior thread being run on this thread.

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct AITimer {

    float fStartTime;

    float fTargetTime;

    bool IsActive() const { return -FLT_MAX < fTargetTime; }

};

class CombatPath;

class TESObjectREFR;

class CombatBehaviorSearchInvestigateDoor : public CombatBehaviorAction {

public:

    void Exit() throw();

    NiPointer<CombatPath> spPath;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSearchDoor;

    AITimer FadeTimer;

};

// An attacker still fading out is turned around and faded back in.

// src: PC_PDB_2019 0x141198f90

void CombatBehaviorSearchInvestigateDoor::Exit() throw()

{

    if (FadeTimer.IsActive()) {

        CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());

        if (spattacker) {

            float fHeading = fmodf(spattacker->GetHeading() + DEG_180_CombatBehaviorSearch, DEG_360_CombatBehaviorSearch);

            if (!(fHeading >= 0.0f)) {

                fHeading += DEG_360_CombatBehaviorSearch;

            }

            spattacker->SetHeading(fHeading);

            spattacker->FadeIn();

        }

    }

}
}   // namespace ns_CombatBehaviorSearchInvestigateDoor_Exit

// @f4 0x14119d170  game/ai/combat/CombatUtilities.h:139
extern "C" {
    float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_BGSWorldLocation(void* param);
}

extern "C" float CombatUtilities_CalculateDistance_CombatHandlePtr_Actor_BGSWorldLocation(void* arArg1)
{
    struct UnkStruct {
        uint64_t unk00;
        void* unk08;
    };

    UnkStruct* self = (UnkStruct*)arArg1;
    return sqrtf(CombatUtilities_CalculateDistanceSquared_TESObjectREFR_BGSWorldLocation(self->unk08));
}

// @f4 0x1411a88a0  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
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
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  unsigned __int64 iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(const CombatNavmeshSearchNode &value)
      : fCost(0), fHeuristic(0), NodeData(value), iKey(0), pParentAStarNode(0), ppPrevNode(0),
        pNextNode(0) {}
};
struct CombatPathingSearchPolicyTunnel {
  char state[0x18];
  float fTunnelCost;
  float price(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &location,
              const BSFastNavmeshEdgeHandle &edge, float length) const;
};
struct GoalPolicy {
  char state[0x40];
  float heuristic(const CombatNavmeshSearchNode &location) const;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *spRequest;
  char goalState[0x1d0 - 0x178];
  GoalPolicy goal;
  CombatPathingSearchPolicyTunnel policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyTunnel &,
                           const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &,
                           const BSFastNavmeshEdgeHandle &, float);
inline float CombatPathingSearchPolicyTunnel::price(const CombatNavmeshSearchNode &parent,
                                             const CombatNavmeshSearchNode &location,
                                             const BSFastNavmeshEdgeHandle &edge,
                                             float length) const {
  if (edge.surface.triangle == 0xffff)
    return fTunnelCost;
  return CombatPathingSearchPolicyStandard_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
extern const float fCombatSearchLocationLOSGoalHeuristic_uValue_str;
extern float CombatPathingGoalPolicyFindCover_GetGoalHeuristic(const GoalPolicy &, const CombatNavmeshSearchNode &);
inline float GoalPolicy::heuristic(const CombatNavmeshSearchNode &location) const {
  if (location.edge == 0xffff)
    return fCombatSearchLocationLOSGoalHeuristic_uValue_str;
  return CombatPathingGoalPolicyFindCover_GetGoalHeuristic(*this, location);
}
// src: RTTI identifies the InvestigateLocation goal and Standard tunnel policy.
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyInvestigateLocation(CombatNavmeshSearchT *search,
                          AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *arNode, const NiPoint3 &arLocation,
                          unsigned short ausUserData) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *result = 0;
  TraversalFlags flags(arNode->NodeData.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode->NodeData.depth;
  float lengthSoFar = arNode->NodeData.distance;
  Coverage covered = classify(*search->spRequest, arNode->NodeData.position);
  CombatNavmeshSearchNode goalNode(arNode->NodeData);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = covered.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  float cost = arNode->NodeData.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= search->goal.heuristic(goalNode);
  if (cost < real_7f7fffff) {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *previousNode = arNode->pParentAStarNode ? arNode->pParentAStarNode : arNode;
    // Tunnel pricing tests the default-constructed edge's triangle index.
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(goalNode.position.distanceSquared(previousNode->NodeData.position));
    float fgoalCost =
        search->policy.price(previousNode->NodeData, goalNode, segmentKey, length);
    if (fgoalCost < real_7f7fffff) {
      goalNode.distance = previousNode->NodeData.distance + length;
      ++goalNode.depth;
      float accumulated = previousNode->fCost;
      AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(goalNode);
      node->fCost = accumulated + fgoalCost;
      node->fHeuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
      node->pParentAStarNode = previousNode;
      node->ParentLink = arNode->ParentLink;
      result = node;
    }
  }
  return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1411a8b50  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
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
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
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
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template<class Node, class Edge> class AStarNode {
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
class CombatPathingSearchPolicyStandard {
public:
  char state[0x18];

  float price(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &location,
              const BSFastNavmeshEdgeHandle &edge, float length) const;
};
class CombatPathingGoalPolicyInvestigateLocation {
public:
  char state[0x40];
  float heuristic(const CombatNavmeshSearchNode &location) const;
};
class CombatNavmeshSearch {
public:
  virtual SearchNode *AddGoalNode(SearchNode &, const NiPoint3 &, unsigned short) = 0;
  char header[8];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x1d0 - 0x178];
};
template<class Goal, class Policy> class CombatNavmeshSearchT : public CombatNavmeshSearch, public Goal, public Policy {
public:
  virtual SearchNode *AddGoalNode(SearchNode &arNode, const NiPoint3 &arLocation, unsigned short ausUserData);
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyStandard &,
                           const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &,
                           const BSFastNavmeshEdgeHandle &, float);
inline float CombatPathingSearchPolicyStandard::price(const CombatNavmeshSearchNode &parent,
                                             const CombatNavmeshSearchNode &location,
                                             const BSFastNavmeshEdgeHandle &edge,
                                             float length) const {
  return CombatPathingSearchPolicyStandard_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, SearchNode *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
extern const float fCombatSearchLocationLOSGoalHeuristic_uValue_str;
extern float CombatPathingGoalPolicyFindCover_GetGoalHeuristic(const CombatPathingGoalPolicyInvestigateLocation &, const CombatNavmeshSearchNode &);
inline float CombatPathingGoalPolicyInvestigateLocation::heuristic(const CombatNavmeshSearchNode &location) const {
  if (location.edge == 0xffff)
    return fCombatSearchLocationLOSGoalHeuristic_uValue_str;
  return CombatPathingGoalPolicyFindCover_GetGoalHeuristic(*this, location);
}
// src: PC_PDB_2019 0x1411a8b50
template<> SearchNode *CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::AddGoalNode(
    SearchNode &arNode, const NiPoint3 &arLocation, unsigned short ausUserData) {
  SearchNode *goalNode = 0;
  TraversalFlags flags(arNode.NodeData.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode.NodeData.depth;
  float lengthSoFar = arNode.NodeData.distance;
  Coverage covered = classify(*this->settings, arNode.NodeData.position);
  CombatNavmeshSearchNode location(arNode.NodeData);
  location.edge = ausUserData;
  location.depth = level;
  location.flags = covered.flag() | flags;
  location.distance = lengthSoFar;
  location.position = arLocation;
  float cost = arNode.NodeData.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= this->heuristic(location);
  if (cost < FLT_MAX) {
    SearchNode *previousNode = arNode.pParentAStarNode ? arNode.pParentAStarNode : &arNode;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(location.position.distanceSquared(previousNode->NodeData.position));
    float fgoalCost =
        this->price(previousNode->NodeData, location, segmentKey, length);
    if (fgoalCost < real_7f7fffff) {
      location.distance = previousNode->NodeData.distance + length;
      ++location.depth;
      float accumulated = previousNode->fCost;
      SearchNode *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(this->pool)) SearchNode(location);
      node->fCost = accumulated + fgoalCost;
      node->fHeuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(this->openList, node);
      node->pParentAStarNode = previousNode;
      node->ParentLink = arNode.ParentLink;
      goalNode = node;
    }
  }
  return goalNode;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard

// @f4 0x1411a8df0  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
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
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  unsigned __int64 iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(const CombatNavmeshSearchNode &value)
      : fCost(0), fHeuristic(0), NodeData(value), iKey(0), pParentAStarNode(0), ppPrevNode(0),
        pNextNode(0) {}
};
struct CombatPathingSearchPolicyTunnel {
  char state[0x18];
  float fTunnelCost;
  float price(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &location,
              const BSFastNavmeshEdgeHandle &edge, float length) const;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *spRequest;
  char goalState[0x220 - 0x178];
  CombatPathingSearchPolicyTunnel policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyTunnel &,
                           const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &,
                           const BSFastNavmeshEdgeHandle &, float);
inline float CombatPathingSearchPolicyTunnel::price(const CombatNavmeshSearchNode &parent,
                                           const CombatNavmeshSearchNode &location,
                                           const BSFastNavmeshEdgeHandle &edge,
                                           float length) const {
  if (edge.surface.triangle == 0xffff)
    return fTunnelCost;
  return CombatPathingSearchPolicyStandard_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;

AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT *search, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *arNode,
                          const NiPoint3 &arLocation, unsigned short ausUserData) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *result = 0;
  TraversalFlags flags(arNode->NodeData.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode->NodeData.depth;
  float lengthSoFar = arNode->NodeData.distance;
  Coverage covered = classify(*search->spRequest, arNode->NodeData.position);
  CombatNavmeshSearchNode goalNode(arNode->NodeData);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = covered.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  const NiPoint3 candidatePoint = goalNode.position;
  float cost = arNode->NodeData.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= real_7f7fffff;
  if (cost < real_7f7fffff) {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *previousNode = arNode->pParentAStarNode ? arNode->pParentAStarNode : arNode;

    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(previousNode->NodeData.position));
    float fgoalCost =
        search->policy.price(previousNode->NodeData, goalNode, segmentKey, length);
    if (fgoalCost < real_7f7fffff) {
      goalNode.distance = previousNode->NodeData.distance + length;
      ++goalNode.depth;
      float accumulated = previousNode->fCost;
      AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(goalNode);
      node->fCost = accumulated + fgoalCost;
      node->fHeuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
      node->pParentAStarNode = previousNode;
      node->ParentLink = arNode->ParentLink;
      result = node;
    }
  }
  return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel

// @f4 0x1411a9070  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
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
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  unsigned __int64 iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(const CombatNavmeshSearchNode &value)
      : fCost(0), fHeuristic(0), NodeData(value), iKey(0), pParentAStarNode(0), ppPrevNode(0),
        pNextNode(0) {}
};
struct StandardCostPolicy {};
struct CombatNavmeshSearchT {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *spRequest;
  char goalState[0x220 - 0x178];
  StandardCostPolicy policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const StandardCostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
// src: RTTI identifies the Search goal and Standard search policy.
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard(CombatNavmeshSearchT *search, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *arNode,
                          const NiPoint3 &arLocation, unsigned short ausUserData) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *result = 0;
  TraversalFlags flags(arNode->NodeData.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode->NodeData.depth;
  float lengthSoFar = arNode->NodeData.distance;
  Coverage covered = classify(*search->spRequest, arNode->NodeData.position);
  CombatNavmeshSearchNode goalNode(arNode->NodeData);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = covered.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  const NiPoint3 candidatePoint = goalNode.position;
  float cost = arNode->NodeData.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= real_7f7fffff;
  if (cost < real_7f7fffff) {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *previousNode = arNode->pParentAStarNode ? arNode->pParentAStarNode : arNode;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(previousNode->NodeData.position));
    float fgoalCost = CombatPathingSearchPolicyStandard_CalculateCost(search->policy, previousNode->NodeData, goalNode,
                                  segmentKey, length);
    if (fgoalCost < FLT_MAX) {
      goalNode.distance = previousNode->NodeData.distance + length;
      ++goalNode.depth;
      float accumulated = previousNode->fCost;
      AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(goalNode);
      node->fCost = accumulated + fgoalCost;
      node->fHeuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
      node->pParentAStarNode = previousNode;
      node->ParentLink = arNode->ParentLink;
      result = node;
    }
  }
  return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard

// @f4 0x1411a92f0  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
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
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  unsigned __int64 iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(const CombatNavmeshSearchNode &value)
      : fCost(0), fHeuristic(0), NodeData(value), iKey(0), pParentAStarNode(0), ppPrevNode(0),
        pNextNode(0) {}
};
struct CombatPathingSearchPolicyTunnel {
  char state[0x18];
  float fTunnelCost;
  float price(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &location,
              const BSFastNavmeshEdgeHandle &edge, float length) const;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *spRequest;
  char goalState[0x200 - 0x178];
  CombatPathingSearchPolicyTunnel policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyTunnel &,
                           const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &,
                           const BSFastNavmeshEdgeHandle &, float);
inline float CombatPathingSearchPolicyTunnel::price(const CombatNavmeshSearchNode &parent,
                                             const CombatNavmeshSearchNode &location,
                                             const BSFastNavmeshEdgeHandle &edge,
                                             float length) const {
  if (edge.surface.triangle == 0xffff)
    return fTunnelCost;
  return CombatPathingSearchPolicyStandard_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
// src: RTTI identifies the FindTargetLocation goal and Standard tunnel policy.
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT *search,
                          AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *arNode, const NiPoint3 &arLocation,
                          unsigned short ausUserData) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *result = 0;
  TraversalFlags flags(arNode->NodeData.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode->NodeData.depth;
  float lengthSoFar = arNode->NodeData.distance;
  Coverage covered = classify(*search->spRequest, arNode->NodeData.position);
  CombatNavmeshSearchNode goalNode(arNode->NodeData);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = covered.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  const NiPoint3 candidatePoint = goalNode.position;
  float cost = arNode->NodeData.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= real_7f7fffff;
  if (cost < real_7f7fffff) {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *previousNode = arNode->pParentAStarNode ? arNode->pParentAStarNode : arNode;
    // Tunnel pricing tests the default-constructed edge's triangle index.
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(previousNode->NodeData.position));
    float fgoalCost =
        search->policy.price(previousNode->NodeData, goalNode, segmentKey, length);
    if (fgoalCost < real_7f7fffff) {
      goalNode.distance = previousNode->NodeData.distance + length;
      ++goalNode.depth;
      float accumulated = previousNode->fCost;
      AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(goalNode);
      node->fCost = accumulated + fgoalCost;
      node->fHeuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
      node->pParentAStarNode = previousNode;
      node->ParentLink = arNode->ParentLink;
      result = node;
    }
  }
  return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel

// @f4 0x1411a9570  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicySearchWander {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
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
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  unsigned __int64 iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(const CombatNavmeshSearchNode &value)
      : fCost(0), fHeuristic(0), NodeData(value), iKey(0), pParentAStarNode(0), ppPrevNode(0),
        pNextNode(0) {}
};
struct StandardCostPolicy {};
struct CombatNavmeshSearchT {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *spRequest;
  char goalState[0x200 - 0x178];
  StandardCostPolicy policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const StandardCostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
// src: RTTI identifies the SearchWander goal and Standard search policy.
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicySearchWander(CombatNavmeshSearchT *search,
                          AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *arNode, const NiPoint3 &arLocation,
                          unsigned short ausUserData) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *result = 0;
  TraversalFlags flags(arNode->NodeData.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode->NodeData.depth;
  float lengthSoFar = arNode->NodeData.distance;
  Coverage covered = classify(*search->spRequest, arNode->NodeData.position);
  CombatNavmeshSearchNode goalNode(arNode->NodeData);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = covered.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  const NiPoint3 candidatePoint = goalNode.position;
  float cost = arNode->NodeData.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= real_7f7fffff;
  if (cost < real_7f7fffff) {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *previousNode = arNode->pParentAStarNode ? arNode->pParentAStarNode : arNode;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(previousNode->NodeData.position));
    float fgoalCost = CombatPathingSearchPolicyStandard_CalculateCost(search->policy, previousNode->NodeData, goalNode,
                                  segmentKey, length);
    if (fgoalCost < FLT_MAX) {
      goalNode.distance = previousNode->NodeData.distance + length;
      ++goalNode.depth;
      float accumulated = previousNode->fCost;
      AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(goalNode);
      node->fCost = accumulated + fgoalCost;
      node->fHeuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
      node->pParentAStarNode = previousNode;
      node->ParentLink = arNode->ParentLink;
      result = node;
    }
  }
  return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicySearchWander

// @f4 0x1411a9800  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    __forceinline NiPoint3 operator-(const NiPoint3& o) const {
        NiPoint3 r = { x - o.x, y - o.y, z - o.z };
        return r;
    }
    __forceinline float Length() const {
        float sq = x * x;
        sq += y * y;
        sq += z * z;
        return sqrtf(sq);
    }
    __forceinline float LengthSq() const {
        return y * y + x * x + z * z;
    }
    __forceinline bool operator==(const NiPoint3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    __forceinline bool operator!=(const NiPoint3& o) const {
        return !(*this == o);
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t QNavmeshID() const;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t iEdgeIndex;
    __forceinline BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) {
        pNavMesh = o.pNavMesh;
        usTriangle = o.usTriangle;
        iEdgeIndex = o.iEdgeIndex;
        return *this;
    }
};

class CombatNavmeshSearchNode {
public:
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 Location;
    uint32_t unk1c;
};

template <class NodeT, class EdgeT>
class AStarNode {
public:
    float fCost;
    uint32_t fHeuristic;
    NodeT kNode;
    uint64_t unk28;
    EdgeT ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
};

template <class NodeT, class EdgeT, uint32_t N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    uint8_t unk00[0x1c8];
    AStarNode<NodeT, EdgeT>* AddNode(uint64_t auiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};


template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    __forceinline float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                                      const BSFastNavmeshEdgeHandle& arEdge, float afDist) const {
        if (arEdge.usTriangle == 0xFFFF) {
            return fTunnelCost;
        }
        return BasePolicy::CalculateCost(arFrom, arTo, arEdge, afDist);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    GoalPolicy kGoalPolicy;
    SearchPolicy kSearchPolicy;

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(
        const CombatNavmeshSearchNode& arNode,
        const BSFastNavmeshEdgeHandle& arEdge,
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
        float afCostMultiplier);
};


class CombatPathingGoalPolicyInvestigateLocation {
public:
    uint8_t unk00[0x40];
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;
};

// src: PC_PDB_2019 0x1411a9800
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode(
    const CombatNavmeshSearchNode& arNode,
    const BSFastNavmeshEdgeHandle& arLink,
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode,
    float afCostMult)
{
    const CombatNavmeshSearchNode& parentNode = apParentNode->kNode;
    NiPoint3 diff = parentNode.Location - arNode.Location;
    float fCost = kSearchPolicy.CalculateCost(parentNode, arNode, arLink, diff.Length());
    if (fCost > 1073741824.0f) {
        fCost = 1073741824.0f;
    } else if (fCost < 0.0f) {
        fCost = 0.0f;
    }
    float fParentCost = apParentNode->fCost;
    uint32_t uikey = (arNode.pNavMesh->QNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = kGoalPolicy.GetHeuristic(arNode);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pnode =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uikey, arNode, fCost * afCostMult + fParentCost, fHeur);
    if (pnode) {
        pnode->pParentAStarNode = apParentNode;
        pnode->ParentLink = arLink;
    }
    return pnode;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1411a9940  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    __forceinline NiPoint3 operator-(const NiPoint3& o) const {
        NiPoint3 r = { x - o.x, y - o.y, z - o.z };
        return r;
    }
    __forceinline float Length() const {
        float sq = x * x;
        sq += y * y;
        sq += z * z;
        return sqrtf(sq);
    }
    __forceinline float LengthSq() const {
        return y * y + x * x + z * z;
    }
    __forceinline bool operator==(const NiPoint3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    __forceinline bool operator!=(const NiPoint3& o) const {
        return !(*this == o);
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t QNavmeshID() const;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t iEdgeIndex;
    __forceinline BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) {
        pNavMesh = o.pNavMesh;
        usTriangle = o.usTriangle;
        iEdgeIndex = o.iEdgeIndex;
        return *this;
    }
};

class CombatNavmeshSearchNode {
public:
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 Location;
    uint32_t unk1c;
};

template <class NodeT, class EdgeT>
class AStarNode {
public:
    float fCost;
    uint32_t fHeuristic;
    NodeT kNode;
    uint64_t unk28;
    EdgeT ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
};

template <class NodeT, class EdgeT, uint32_t N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    uint8_t unk00[0x1c8];
    AStarNode<NodeT, EdgeT>* AddNode(uint64_t auiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};



template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    GoalPolicy kGoalPolicy;
    SearchPolicy kSearchPolicy;

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(
        const CombatNavmeshSearchNode& arNode,
        const BSFastNavmeshEdgeHandle& arEdge,
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
        float afCostMultiplier);
};


class CombatPathingGoalPolicyInvestigateLocation {
public:
    uint8_t unk00[0x40];
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;
};

// src: PC_PDB_2019 0x1411a9940
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >::AddNode(
    const CombatNavmeshSearchNode& arNode,
    const BSFastNavmeshEdgeHandle& arLink,
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode,
    float afCostMult)
{
    const CombatNavmeshSearchNode& parentNode = apParentNode->kNode;
    NiPoint3 diff = parentNode.Location - arNode.Location;
    float fCost = kSearchPolicy.CalculateCost(parentNode, arNode, arLink, diff.Length());
    if (fCost > 1073741824.0f) {
        fCost = 1073741824.0f;
    } else if (fCost < 0.0f) {
        fCost = 0.0f;
    }
    float fParentCost = apParentNode->fCost;
    uint32_t uikey = (arNode.pNavMesh->QNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = kGoalPolicy.GetHeuristic(arNode);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pnode =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uikey, arNode, fCost * afCostMult + fParentCost, fHeur);
    if (pnode) {
        pnode->pParentAStarNode = apParentNode;
        pnode->ParentLink = arLink;
    }
    return pnode;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard

// @f4 0x1411a9a70  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    __forceinline NiPoint3 operator-(const NiPoint3& o) const {
        NiPoint3 r = { x - o.x, y - o.y, z - o.z };
        return r;
    }
    __forceinline float Length() const {
        return sqrtf(y * y + x * x + z * z);
    }
    __forceinline float LengthSq() const {
        return y * y + x * x + z * z;
    }
    __forceinline bool operator==(const NiPoint3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    __forceinline bool operator!=(const NiPoint3& o) const {
        return !(*this == o);
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t QNavmeshID() const;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t iEdgeIndex;
    __forceinline BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) {
        pNavMesh = o.pNavMesh;
        usTriangle = o.usTriangle;
        iEdgeIndex = o.iEdgeIndex;
        return *this;
    }
};

class CombatNavmeshSearchNode {
public:
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 Location;
    uint32_t unk1c;
};

template <class NodeT, class EdgeT>
class AStarNode {
public:
    float fCost;
    uint32_t fHeuristic;
    NodeT kNode;
    uint64_t unk28;
    EdgeT ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
};

template <class NodeT, class EdgeT, uint32_t N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    uint8_t unk00[0x1c8];
    AStarNode<NodeT, EdgeT>* AddNode(uint64_t auiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};


template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    __forceinline float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                                      const BSFastNavmeshEdgeHandle& arEdge, float afDist) const {
        if (arEdge.usTriangle == 0xFFFF) {
            return fTunnelCost;
        }
        return BasePolicy::CalculateCost(arFrom, arTo, arEdge, afDist);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    GoalPolicy kGoalPolicy;
    SearchPolicy kSearchPolicy;

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(
        const CombatNavmeshSearchNode& arNode,
        const BSFastNavmeshEdgeHandle& arEdge,
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
        float afCostMultiplier);
};


extern "C" NiPoint3 NiPoint3_ZERO;
class CombatPathingGoalPolicySearch {
public:
    uint8_t unk00[0x30];
    NiPoint3 kTarget;
    uint8_t unk3c[0x14];
    __forceinline float GetHeuristic(const CombatNavmeshSearchNode& arNode) const {
        if (kTarget == NiPoint3_ZERO) return 0.0f; NiPoint3 d = arNode.Location - kTarget; return d.Length();
    }
};

// src: PC_PDB_2019 0x1411a9a70
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode(
    const CombatNavmeshSearchNode& arNode,
    const BSFastNavmeshEdgeHandle& arLink,
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode,
    float afCostMult)
{
    const CombatNavmeshSearchNode& parentNode = apParentNode->kNode;
    NiPoint3 diff = parentNode.Location - arNode.Location;
    float fCost = kSearchPolicy.CalculateCost(parentNode, arNode, arLink, diff.Length());
    if (fCost > 1073741824.0f) {
        fCost = 1073741824.0f;
    } else if (fCost < 0.0f) {
        fCost = 0.0f;
    }
    float fTotalCost = fCost * afCostMult + apParentNode->fCost;
    uint32_t uikey = (arNode.pNavMesh->QNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = kGoalPolicy.GetHeuristic(arNode);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pnode =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uikey, arNode, fTotalCost, fHeur);
    if (pnode) {
        pnode->pParentAStarNode = apParentNode;
        pnode->ParentLink = arLink;
    }
    return pnode;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel

// @f4 0x1411a9c10  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    __forceinline NiPoint3 operator-(const NiPoint3& o) const {
        NiPoint3 r = { x - o.x, y - o.y, z - o.z };
        return r;
    }
    __forceinline float Length() const {
        return sqrtf(y * y + x * x + z * z);
    }
    __forceinline float LengthSq() const {
        return y * y + x * x + z * z;
    }
    __forceinline bool operator==(const NiPoint3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    __forceinline bool operator!=(const NiPoint3& o) const {
        return !(*this == o);
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t QNavmeshID() const;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t iEdgeIndex;
    __forceinline BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) {
        pNavMesh = o.pNavMesh;
        usTriangle = o.usTriangle;
        iEdgeIndex = o.iEdgeIndex;
        return *this;
    }
};

class CombatNavmeshSearchNode {
public:
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 Location;
    uint32_t unk1c;
};

template <class NodeT, class EdgeT>
class AStarNode {
public:
    float fCost;
    uint32_t fHeuristic;
    NodeT kNode;
    uint64_t unk28;
    EdgeT ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
};

template <class NodeT, class EdgeT, uint32_t N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    uint8_t unk00[0x1c8];
    AStarNode<NodeT, EdgeT>* AddNode(uint64_t auiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};



template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    GoalPolicy kGoalPolicy;
    SearchPolicy kSearchPolicy;

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(
        const CombatNavmeshSearchNode& arNode,
        const BSFastNavmeshEdgeHandle& arEdge,
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
        float afCostMultiplier);
};


extern "C" NiPoint3 NiPoint3_ZERO;
class CombatPathingGoalPolicySearch {
public:
    uint8_t unk00[0x30];
    NiPoint3 kTarget;
    uint8_t unk3c[0x14];
    __forceinline float GetHeuristic(const CombatNavmeshSearchNode& arNode) const {
        if (kTarget.x == NiPoint3_ZERO.x && NiPoint3_ZERO.y == kTarget.y && NiPoint3_ZERO.z == kTarget.z) {
            return 0.0f;
        }
        float dx = arNode.Location.x - kTarget.x;
        float dy = arNode.Location.y - kTarget.y;
        float dz = arNode.Location.z - kTarget.z;
        return sqrtf(dy * dy + dx * dx + dz * dz);
    }
};

// src: PC_PDB_2019 0x1411a9c10
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >::AddNode(
    const CombatNavmeshSearchNode& arNode,
    const BSFastNavmeshEdgeHandle& arLink,
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode,
    float afCostMult)
{
    const CombatNavmeshSearchNode& parentNode = apParentNode->kNode;
    NiPoint3 diff = parentNode.Location - arNode.Location;
    float fCost = kSearchPolicy.CalculateCost(parentNode, arNode, arLink, diff.Length());
    if (fCost > 1073741824.0f) {
        fCost = 1073741824.0f;
    } else if (fCost < 0.0f) {
        fCost = 0.0f;
    }
    float fTotalCost = fCost * afCostMult + apParentNode->fCost;
    uint32_t uikey = (arNode.pNavMesh->QNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = kGoalPolicy.GetHeuristic(arNode);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pnode =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uikey, arNode, fTotalCost, fHeur);
    if (pnode) {
        pnode->pParentAStarNode = apParentNode;
        pnode->ParentLink = arLink;
    }
    return pnode;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard

// @f4 0x1411a9d90  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& other) const {
        NiPoint3 result = {x - other.x, y - other.y, z - other.z};
        return result;
    }
    float Length() const {
        return sqrtf(x * x + y * y + z * z);
    }
};

struct BSNavmesh {
    virtual void Unknown0();
    virtual uint32_t QNavmeshID();
};

struct CombatNavmeshSearchNode {
    BSNavmesh* pNavMesh;  // 0x00
    uint16_t usTriangle;           // 0x08
    uint16_t field_a;            // 0x0a
    uint32_t field_c;            // 0x0c
    NiPoint3 Location;           // 0x10
};

struct BSFastNavmeshEdgeHandle {
    uint64_t pNavMesh;    // 0x00
    uint16_t usTriangle;  // 0x08
    uint16_t field_a;   // 0x0a
    uint32_t field_c;   // 0x0c
    uint32_t iEdgeIndex;  // 0x10
};

struct PathingSearchNode {
    float fCost;                // 0x00
    float fHeuristic;          // 0x04
    CombatNavmeshSearchNode location;  // 0x08
};

struct GoalPolicy {
    uint64_t field_0;   // 0x00
    uint64_t field_8;   // 0x08
    uint64_t field_10;  // 0x10
    float defaultCost;  // 0x18
};

struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
    uint8_t header[0x30];       // 0x00
    uint64_t ParentLink_pNavMesh;        // 0x30
    uint16_t ParentLink_usTriangle;      // 0x38
    uint16_t field_3a;          // 0x3a
    uint32_t field_3c;          // 0x3c
    uint32_t ParentLink_iEdgeIndex;      // 0x40
    uint32_t field_44;          // 0x44
    uint64_t iKey;          // 0x48
    PathingSearchNode* pParentAStarNode;  // 0x50
};

struct CombatNavmeshSearch {
    uint8_t header[0x1e8];  // 0x000
    NiPoint3 WanderLocation;          // 0x1e8
    uint32_t field_1f4;     // 0x1f4
    uint64_t spLOSMap;     // 0x1f8
    GoalPolicy goalPolicy;  // 0x200
};

extern float fCombatPathingAddNodeMaxCost_uValue_str;

float CombatPathingSearchPolicyStandard_CalculateCost(GoalPolicy* policy, CombatNavmeshSearchNode* from, CombatNavmeshSearchNode* to, BSFastNavmeshEdgeHandle* edge,
                    float distance);
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(CombatNavmeshSearch* search, uint32_t key, CombatNavmeshSearchNode* location, float cost,
                               float distance);

AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicySearchWander(CombatNavmeshSearch* search, CombatNavmeshSearchNode* arNode, BSFastNavmeshEdgeHandle* arLink,
                               PathingSearchNode* apParentNode, float afCostMult) {
    GoalPolicy* policy = &search->goalPolicy;
    CombatNavmeshSearchNode* parentNode = &apParentNode->location;
    NiPoint3 step = parentNode->Location - arNode->Location;
    float stepCost;
    if (arLink->usTriangle == 0xffff) {
        stepCost = policy->defaultCost;
    } else {
        stepCost = CombatPathingSearchPolicyStandard_CalculateCost(policy, parentNode, arNode, arLink, step.Length());
    }
    if (stepCost > fCombatPathingAddNodeMaxCost_uValue_str) {
        stepCost = fCombatPathingAddNodeMaxCost_uValue_str;
    } else if (stepCost < 0.0f) {
        stepCost = 0.0f;
    }
    float parentCost = apParentNode->fCost;
    uint32_t navmeshIndex = arNode->pNavMesh->QNavmeshID();
    uint32_t uikey = arNode->usTriangle | (navmeshIndex << 16);
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* pnode = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(search, uikey, arNode, parentCost + stepCost * afCostMult,
                                          (arNode->Location - search->WanderLocation).Length());
    if (pnode) {
        pnode->pParentAStarNode = apParentNode;
        pnode->ParentLink_pNavMesh = arLink->pNavMesh;
        pnode->ParentLink_usTriangle = arLink->usTriangle;
        pnode->ParentLink_iEdgeIndex = arLink->iEdgeIndex;
    }
    return pnode;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel

// @f4 0x1411a9ef0  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    __forceinline NiPoint3 operator-(const NiPoint3& o) const {
        NiPoint3 r = { x - o.x, y - o.y, z - o.z };
        return r;
    }
    __forceinline float Length() const {
        return sqrtf(y * y + x * x + z * z);
    }
    __forceinline float LengthSq() const {
        return y * y + x * x + z * z;
    }
    __forceinline bool operator==(const NiPoint3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    __forceinline bool operator!=(const NiPoint3& o) const {
        return !(*this == o);
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t QNavmeshID() const;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t iEdgeIndex;
    __forceinline BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) {
        pNavMesh = o.pNavMesh;
        usTriangle = o.usTriangle;
        iEdgeIndex = o.iEdgeIndex;
        return *this;
    }
};

class CombatNavmeshSearchNode {
public:
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 Location;
    uint32_t unk1c;
};

template <class NodeT, class EdgeT>
class AStarNode {
public:
    float fCost;
    uint32_t fHeuristic;
    NodeT kNode;
    uint64_t unk28;
    EdgeT ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
};

template <class NodeT, class EdgeT, uint32_t N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    uint8_t unk00[0x1c8];
    AStarNode<NodeT, EdgeT>* AddNode(uint64_t auiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};



template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    GoalPolicy kGoalPolicy;
    SearchPolicy kSearchPolicy;

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(
        const CombatNavmeshSearchNode& arNode,
        const BSFastNavmeshEdgeHandle& arEdge,
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
        float afCostMultiplier);
};


class CombatPathingGoalPolicySearchWander {
public:
    uint8_t unk00[0x18];
    NiPoint3 kTarget;
    uint8_t unk24[0xc];
    __forceinline float GetHeuristic(const CombatNavmeshSearchNode& arNode) const {
        NiPoint3 d = arNode.Location - kTarget;
        return d.Length();
    }
};

// src: PC_PDB_2019 0x1411a9ef0
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >::AddNode(
    const CombatNavmeshSearchNode& arNode,
    const BSFastNavmeshEdgeHandle& arLink,
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode,
    float afCostMult)
{
    const CombatNavmeshSearchNode& parentNode = apParentNode->kNode;
    NiPoint3 diff = parentNode.Location - arNode.Location;
    float fCost = kSearchPolicy.CalculateCost(parentNode, arNode, arLink, diff.Length());
    if (fCost > 1073741824.0f) {
        fCost = 1073741824.0f;
    } else if (fCost < 0.0f) {
        fCost = 0.0f;
    }
    float fParentCost = apParentNode->fCost;
    uint32_t uikey = (arNode.pNavMesh->QNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = kGoalPolicy.GetHeuristic(arNode);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pnode =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uikey, arNode, fCost * afCostMult + fParentCost, fHeur);
    if (pnode) {
        pnode->pParentAStarNode = apParentNode;
        pnode->ParentLink = arLink;
    }
    return pnode;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard

// @f4 0x1411aa040  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel {
struct NiPoint3 { float x, y, z; };
struct NavVt { void* f0; uint32_t (*GetType)(void*); };
struct BSNavmesh { NavVt* vtbl; };
struct BSFastNavmeshTriLocation { BSNavmesh* pNavMesh; uint16_t usTriangle; uint8_t pad0a[6]; NiPoint3 Location; };
struct CombatNavmeshSearchNode {
    BSNavmesh* pNavMesh; uint16_t usTriangle, pad0a; uint32_t pad0c;
    NiPoint3 Location; uint32_t pad1c; float fDistance; uint16_t usUserData; uint8_t ucGoalIndex; uint8_t Flags;
};
class CombatPathingSearchArea;
struct CombatPathingRequest {
    uint8_t pad00[0xc0];
    float ActorAttributes_fRadius;
    uint8_t padc4[0x94];
    CombatPathingSearchArea* spSearchArea;
};
struct CombatCoverSearch {
    uint8_t pad00[0x1c];
    float SearchData_OptimalRange_fMaxRange;
};

extern "C" {
bool __fastcall CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* __fastcall AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(void* self, uint64_t packed, const CombatNavmeshSearchNode* st, float farg, float dist);
}

struct CombatNavmeshSearchT {
    uint8_t pad00[0x120];
    void* pStartAStarNode;
    uint8_t pad128[0x48];
    CombatPathingRequest* spRequest;
    uint8_t pad178[0x60];
    CombatCoverSearch* spCoverSearch;
    uint8_t pad1e0[0x18];
    NiPoint3 GoalLocation_Goal_Location;
    float pad204;
    float fLOSDistance;

    // src: PC_PDB_2019 0x1411aa040
    void* AddStartNode(const BSFastNavmeshTriLocation* src, float arg3);
};

void* CombatNavmeshSearchT::AddStartNode(const BSFastNavmeshTriLocation* arStartNode, float afCost) {
    CombatPathingRequest* sub = this->spRequest;
    uint32_t hit = (sub->spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(sub->spSearchArea, const_cast<NiPoint3*>(&arStartNode->Location), sub->ActorAttributes_fRadius)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    BSNavmesh* obj = arStartNode->pNavMesh;
    uint16_t w = arStartNode->usTriangle;
    CombatNavmeshSearchNode node;
    float x = arStartNode->Location.x; float y = arStartNode->Location.y; float z = arStartNode->Location.z;
    node.fDistance = 0.0f; node.usUserData = 0;
    node.Location.x = x; node.Location.y = y; node.Location.z = z;
    node.pNavMesh = obj; node.usTriangle = w;
    node.Flags = fl;
    NavVt* vt = obj->vtbl;
    node.ucGoalIndex = 0;
    uint32_t hi = vt->GetType(obj);
    float dx = x - this->GoalLocation_Goal_Location.x;
    float dy = y - this->GoalLocation_Goal_Location.y;
    float dz = z - this->GoalLocation_Goal_Location.z;
    uint32_t packed = (hi << 16) | w;
    float d2 = dx * dx + dy * dy + dz * dz;
    float f1C2 = this->spCoverSearch->SearchData_OptimalRange_fMaxRange;
    float f2082 = this->fLOSDistance;
    float r = (f1C2 > f2082) ? f1C2 : f2082;
    float dist = 0.0f;
    if (d2 < 0.0f) {
        dist = -sqrtf(d2);
    } else if (d2 > r * r) {
        dist = sqrtf(d2) - r;
    }
    void* res = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(this, packed, &node, afCost, dist);
    if (!this->pStartAStarNode) this->pStartAStarNode = res;
    return res;
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1411aa1e0  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard {
struct NavVt { void* f0; uint32_t (*GetType)(void*); };
struct BSNavmesh { NavVt* vtbl; };
struct BSFastNavmeshTriLocation { BSNavmesh* pNavMesh; uint16_t usTriangle; uint8_t pad0a[6]; NiPoint3 Location; };
struct CombatNavmeshSearchNode {
    BSNavmesh* pNavMesh; uint16_t usTriangle, pad0a; uint32_t pad0c;
    NiPoint3 Location; uint32_t pad1c; float fDistance; uint16_t usUserData; uint8_t ucGoalIndex; uint8_t Flags;
};
class CombatPathingSearchArea;
struct CombatPathingRequest {
    uint8_t pad00[0xc0];
    float ActorAttributes_fRadius;
    uint8_t padc4[0x94];
    CombatPathingSearchArea* spSearchArea;
};
struct CombatCoverSearch {
    uint8_t pad00[0x1c];
    float SearchData_OptimalRange_fMaxRange;
};

extern "C" {
bool __fastcall CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* __fastcall AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(void* self, uint64_t packed, const CombatNavmeshSearchNode* st, float farg, float dist);
}

struct CombatNavmeshSearchT {
    uint8_t pad00[0x120];
    void* pStartAStarNode;
    uint8_t pad128[0x48];
    CombatPathingRequest* spRequest;
    uint8_t pad178[0x60];
    CombatCoverSearch* spCoverSearch;
    uint8_t pad1e0[0x18];
    NiPoint3 GoalLocation_Goal_Location;
    float pad204;
    float fLOSDistance;

    // src: PC_PDB_2019 0x1411aa1e0
    void* CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyInvestigateLocation(const BSFastNavmeshTriLocation* src, float arg3);
};

void* CombatNavmeshSearchT::CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyInvestigateLocation(const BSFastNavmeshTriLocation* arStartNode, float afCost) {
    CombatPathingRequest* sub = this->spRequest;
    uint32_t hit = (sub->spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(sub->spSearchArea, const_cast<NiPoint3*>(&arStartNode->Location), sub->ActorAttributes_fRadius)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    BSNavmesh* obj = arStartNode->pNavMesh;
    uint16_t w = arStartNode->usTriangle;
    CombatNavmeshSearchNode node;
    float x = arStartNode->Location.x; float y = arStartNode->Location.y; float z = arStartNode->Location.z;
    node.fDistance = 0.0f; node.usUserData = 0;
    node.Location.x = x; node.Location.y = y; node.Location.z = z;
    node.pNavMesh = obj; node.usTriangle = w;
    node.Flags = fl;
    NavVt* vt = obj->vtbl;
    node.ucGoalIndex = 0;
    uint32_t hi = vt->GetType(obj);
    float dx = x - this->GoalLocation_Goal_Location.x;
    float dy = y - this->GoalLocation_Goal_Location.y;
    float dz = z - this->GoalLocation_Goal_Location.z;
    uint32_t packed = (hi << 16) | w;
    float d2 = dx * dx + dy * dy + dz * dz;
    float f1C2 = this->spCoverSearch->SearchData_OptimalRange_fMaxRange;
    float f2082 = this->fLOSDistance;
    float r = (f1C2 > f2082) ? f1C2 : f2082;
    float dist = 0.0f;
    if (d2 < 0.0f) {
        dist = -sqrtf(d2);
    } else if (d2 > r * r) {
        dist = sqrtf(d2) - r;
    }
    void* res = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(this, packed, &node, afCost, dist);
    if (!this->pStartAStarNode) this->pStartAStarNode = res;
    return res;
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard

// @f4 0x1411aa380  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel {
struct NiPoint3 { float x, y, z; };
struct NavVt { void* f0; uint32_t (*GetType)(void*); };
struct NavObj { NavVt* vtbl; };
struct BSFastNavmeshTriLocation { NavObj* pNavMesh; uint16_t usTriangle; uint8_t pad0a[6]; NiPoint3 Location; };
struct CombatNavmeshSearchNode {
    NavObj* pNavMesh; uint16_t usTriangle, pad0a; uint32_t pad0c;
    NiPoint3 Location; uint32_t pad1c; float fDistance; uint16_t usUserData; uint8_t ucGoalIndex; uint8_t Flags;
};
struct CombatPathingRequest {
    uint8_t pad00[0xc0];
    float ActorAttributes_fRadius;
    uint8_t padc4[0x94];
    void* spSearchArea;
};

extern "C" {
bool __fastcall CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* __fastcall AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(void* self, uint64_t packed, const CombatNavmeshSearchNode* st, float farg, float dist);
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
}

struct CombatNavmeshSearchT {
    uint8_t pad00[0x120];
    void* pStartAStarNode;
    uint8_t pad128[0x48];
    CombatPathingRequest* spRequest;
    uint8_t pad178[0x88];
    float SearchLocation_x;
    float SearchLocation_y;
    float SearchLocation_z;

    void* AddStartNode(const BSFastNavmeshTriLocation* src, float arg3);
};

// Adds the start triangle node to the combat navmesh A* search, computing distance to goal.
// src: PC_PDB_2019 0x1411aa380
void* CombatNavmeshSearchT::AddStartNode(const BSFastNavmeshTriLocation* arStartNode, float afCost) {
    CombatPathingRequest* sub = this->spRequest;
    uint32_t hit = (sub->spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(sub->spSearchArea, const_cast<NiPoint3*>(&arStartNode->Location), sub->ActorAttributes_fRadius)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    NavObj* obj = arStartNode->pNavMesh;
    uint16_t w = arStartNode->usTriangle;
    float x = arStartNode->Location.x;
    float y = arStartNode->Location.y;
    float z = arStartNode->Location.z;
    CombatNavmeshSearchNode node;
    node.fDistance = 0.0f;
    node.usUserData = 0;
    node.Location.x = x; node.Location.y = y; node.Location.z = z;
    node.pNavMesh = obj; node.usTriangle = w;
    node.Flags = fl;
    NavVt* vt = obj->vtbl;
    node.ucGoalIndex = 0;
    uint32_t hi = vt->GetType(obj);
    uint32_t packed = (hi << 16) | w;
    float dist = 0.0f;
    if (this->SearchLocation_x != NiPoint3_ZERO || this->SearchLocation_y != NiPoint3_ZERO_y || this->SearchLocation_z != NiPoint3_ZERO_z) {
        float dx = x - this->SearchLocation_x;
        float dy = y - this->SearchLocation_y;
        float dz = z - this->SearchLocation_z;
        dist = sqrtf(dx * dx + dy * dy + dz * dz);
    }
    void* res = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(this, packed, &node, afCost, dist);
    if (!this->pStartAStarNode) this->pStartAStarNode = res;
    return res;
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel

// @f4 0x1411aa500  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard {
struct NiPoint3 { float x, y, z; };
struct NavVt { void* f0; uint32_t (*GetType)(void*); };
struct NavObj { NavVt* vtbl; };
struct BSFastNavmeshTriLocation { NavObj* pNavMesh; uint16_t usTriangle; uint8_t pad0a[6]; NiPoint3 Location; };
struct CombatNavmeshSearchNode {
    NavObj* pNavMesh; uint16_t usTriangle, pad0a; uint32_t pad0c;
    NiPoint3 Location; uint32_t pad1c; float fDistance; uint16_t usUserData; uint8_t ucGoalIndex; uint8_t Flags;
};
struct CombatPathingRequest {
    uint8_t pad00[0xc0];
    float ActorAttributes_fRadius;
    uint8_t padc4[0x94];
    void* spSearchArea;
};

extern "C" {
bool __fastcall CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* __fastcall AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(void* self, uint64_t packed, const CombatNavmeshSearchNode* st, float farg, float dist);
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
}

struct CombatNavmeshSearchT {
    uint8_t pad00[0x120];
    void* pStartAStarNode;
    uint8_t pad128[0x48];
    CombatPathingRequest* spRequest;
    uint8_t pad178[0x88];
    float SearchLocation_x;
    float SearchLocation_y;
    float SearchLocation_z;

    void* AddStartNode(const BSFastNavmeshTriLocation* src, float arg3);
};

// Adds the start triangle node to the combat navmesh A* search, computing distance to goal.
// src: PC_PDB_2019 0x1411aa500
void* CombatNavmeshSearchT::AddStartNode(const BSFastNavmeshTriLocation* arStartNode, float afCost) {
    CombatPathingRequest* sub = this->spRequest;
    uint32_t hit = (sub->spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(sub->spSearchArea, const_cast<NiPoint3*>(&arStartNode->Location), sub->ActorAttributes_fRadius)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    NavObj* obj = arStartNode->pNavMesh;
    uint16_t w = arStartNode->usTriangle;
    float x = arStartNode->Location.x;
    float y = arStartNode->Location.y;
    float z = arStartNode->Location.z;
    CombatNavmeshSearchNode node;
    node.fDistance = 0.0f;
    node.usUserData = 0;
    node.Location.x = x; node.Location.y = y; node.Location.z = z;
    node.pNavMesh = obj; node.usTriangle = w;
    node.Flags = fl;
    NavVt* vt = obj->vtbl;
    node.ucGoalIndex = 0;
    uint32_t hi = vt->GetType(obj);
    uint32_t packed = (hi << 16) | w;
    float dist = 0.0f;
    if (this->SearchLocation_x != NiPoint3_ZERO || this->SearchLocation_y != NiPoint3_ZERO_y || this->SearchLocation_z != NiPoint3_ZERO_z) {
        float dx = x - this->SearchLocation_x;
        float dy = y - this->SearchLocation_y;
        float dz = z - this->SearchLocation_z;
        dist = sqrtf(dx * dx + dy * dy + dz * dz);
    }
    void* res = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(this, packed, &node, afCost, dist);
    if (!this->pStartAStarNode) this->pStartAStarNode = res;
    return res;
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard

// @f4 0x1411aa680  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel {
struct NiPoint3 { float x, y, z; };
struct LocalVt { void* f0; uint32_t (*GetType)(void*); };
struct Obj { LocalVt* vtbl; };
struct BSFastNavmeshTriLocation { Obj* pNavMesh; uint16_t usTriangle; uint8_t pad0a[6]; NiPoint3 Location; };
struct CombatNavmeshSearchNode {
    Obj* pNavMesh; uint16_t usTriangle, pad0a; uint32_t pad0c;
    NiPoint3 Location; uint32_t pad1c; float fDistance; uint16_t usUserData; uint8_t ucGoalIndex; uint8_t Flags;
};
struct CombatPathingRequest {
    uint8_t pad00[0xc0];
    float ActorAttributes_fRadius;
    uint8_t padc4[0x94];
    void* spSearchArea;
};
struct CombatNavmeshSearchT {
    uint8_t pad00[0x120];
    void* pStartAStarNode;
    uint8_t pad128[0x48];
    CombatPathingRequest* spRequest;
    uint8_t pad178[0x70];
    NiPoint3 WanderLocation;
    void InitStartNode(BSFastNavmeshTriLocation* src, float arg3);
};

extern "C" {
bool CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(CombatNavmeshSearchT* self, uint32_t packed, CombatNavmeshSearchNode* st, float farg, float dist);
}

// Initializes a navmesh search start node and records it when the slot is empty.
// src: RTTI
void CombatNavmeshSearchT::InitStartNode(BSFastNavmeshTriLocation* arStartNode, float afCost)
{
    CombatPathingRequest* sub = this->spRequest;
    uint32_t hit = (sub->spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(sub->spSearchArea, &arStartNode->Location, sub->ActorAttributes_fRadius)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    Obj* obj = arStartNode->pNavMesh;
    uint16_t w = arStartNode->usTriangle;
    CombatNavmeshSearchNode node;
    float x = arStartNode->Location.x; float y = arStartNode->Location.y; float z = arStartNode->Location.z;
    node.usUserData = 0; node.ucGoalIndex = 0;
    node.Location.x = x; node.Location.y = y; node.Location.z = z;
    node.pNavMesh = obj; node.usTriangle = w;
    node.fDistance = 0.0f;
    node.Flags = fl;
    uint32_t hi = obj->vtbl->GetType(obj);
    uint32_t p = hi << 16;
    float dy = y - this->WanderLocation.y;
    float dx = x - this->WanderLocation.x;
    float dz = z - this->WanderLocation.z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    uint32_t packed = w | p;
    void* res = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(this, packed, &node, afCost, dist);
    if (!this->pStartAStarNode) this->pStartAStarNode = res;
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel

// @f4 0x1411aa7d0  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard {
struct NiPoint3 { float x, y, z; };
struct LocalVt { void* f0; uint32_t (*GetType)(void*); };
struct Obj { LocalVt* vtbl; };
struct BSFastNavmeshTriLocation { Obj* pNavMesh; uint16_t usTriangle; uint8_t pad0a[6]; NiPoint3 Location; };
struct CombatNavmeshSearchNode {
    Obj* pNavMesh; uint16_t usTriangle, pad0a; uint32_t pad0c;
    NiPoint3 Location; uint32_t pad1c; float fDistance; uint16_t usUserData; uint8_t ucGoalIndex; uint8_t Flags;
};
struct CombatPathingRequest {
    uint8_t pad00[0xc0];
    float ActorAttributes_fRadius;
    uint8_t padc4[0x94];
    void* spSearchArea;
};
struct CombatNavmeshSearchT {
    uint8_t pad00[0x120];
    void* pStartAStarNode;
    uint8_t pad128[0x48];
    CombatPathingRequest* spRequest;
    uint8_t pad178[0x70];
    NiPoint3 WanderLocation;
    void InitStartNode(BSFastNavmeshTriLocation* src, float arg3);
};

extern "C" {
bool CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(CombatNavmeshSearchT* self, uint32_t packed, CombatNavmeshSearchNode* st, float farg, float dist);
}

// Initializes a navmesh search start node and records it when the slot is empty.
// src: RTTI
void CombatNavmeshSearchT::InitStartNode(BSFastNavmeshTriLocation* arStartNode, float afCost)
{
    CombatPathingRequest* sub = this->spRequest;
    uint32_t hit = (sub->spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(sub->spSearchArea, &arStartNode->Location, sub->ActorAttributes_fRadius)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    Obj* obj = arStartNode->pNavMesh;
    uint16_t w = arStartNode->usTriangle;
    CombatNavmeshSearchNode node;
    float x = arStartNode->Location.x; float y = arStartNode->Location.y; float z = arStartNode->Location.z;
    node.usUserData = 0; node.ucGoalIndex = 0;
    node.Location.x = x; node.Location.y = y; node.Location.z = z;
    node.pNavMesh = obj; node.usTriangle = w;
    node.fDistance = 0.0f;
    node.Flags = fl;
    uint32_t hi = obj->vtbl->GetType(obj);
    uint32_t p = hi << 16;
    float dy = y - this->WanderLocation.y;
    float dx = x - this->WanderLocation.x;
    float dz = z - this->WanderLocation.z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    uint32_t packed = w | p;
    void* res = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(this, packed, &node, afCost, dist);
    if (!this->pStartAStarNode) this->pStartAStarNode = res;
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard

// @f4 0x1411ac1e0  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  PathKey iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle()
      : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
};
struct AStarSearch_MapEntry {
  PathKey First;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *Second;
};
struct BSTBTreePolicy_Node {
  AStarSearch_MapEntry Entries[84];
  BSTBTreePolicy_Node *pNodes[85];
  unsigned uiUsedEntries;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct BSTBTreePolicy {
  unsigned uiActiveEntry, uiAllocatedSize;
  BSTBTreePolicy_Node *pRoot;
  BSTBTreePolicy_Node *pAvailNodes;
  bool find(const PathKey &key, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node) const {
    for (BSTBTreePolicy_Node *page = pRoot; page;) {
      unsigned first = 0, last = page->uiUsedEntries;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->Entries[mid].First)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->uiUsedEntries && page->Entries[last].First == key) {
          node = page->Entries[last].Second;
          return true;
        }
      }
      page = page->pNodes[last];
    }
    return false;
  }
};
struct CombatPathingSearchPolicyTunnel;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CombatPathingSearchPolicyTunnel &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
struct CombatPathingSearchPolicyTunnel {
  void *context[3];
  float fTunnelCost;
  float evaluateCost(const CombatNavmeshSearchNode &start, const CombatNavmeshSearchNode &dest,
                     const BSFastNavmeshEdgeHandle &edge, float length) {
    return edge.surface.triangle == 0xffff
               ? fTunnelCost
               : CombatPathingSearchPolicyStandard_CalculateCost(*this, start, dest, edge, length);
  }
};
struct Frontier {
  char pool[0x40];
  BSTBTreePolicy index;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *spRequest;
  char settings[0x58];
  struct GoalPolicy {
    void *context[8];
  } goal;

  CombatPathingSearchPolicyTunnel policy;
};
extern float CombatPathingGoalPolicyInvestigateLocation_GetHeuristic(CombatNavmeshSearchT::GoalPolicy &,
                           const CombatNavmeshSearchNode &);
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(BSTBTreePolicy *, const PathKey &, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node, float cost) {
  if (cost >= node->fCost)
    return Unchanged;
  else {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *old = node;
    if (old->ppPrevNode)
      *old->ppPrevNode = old->pNextNode;
    if (old->pNextNode)
      old->pNextNode->ppPrevNode = old->ppPrevNode;
    old->ppPrevNode = 0;
    old->pNextNode = 0;
    node->fCost = cost;
    return Improved;
  }
}
// src: RTTI on the calling combat tunnel search specialization.
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT *search,
                          AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *source, const CombatNavmeshSearchNode &arNode,
                          const BSFastNavmeshEdgeHandle &arLink) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node = 0;
  if (source) {
    SearchLimits *limits = search->spRequest;
    if (limits->radius >= real_7f7fffff ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->NodeData.position));
      float distance = length + source->NodeData.distance;
      if (distance <= limits->distance) {
        float cost =
            search->policy.evaluateCost(source->NodeData, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          Frontier &frontier = search->frontierState;
          cost += source->fCost;
          PathKey key = (arNode.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(arNode.surface.triangle);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(frontier.pool);
            node = storage ? ::new (storage) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle : 0;
            node->iKey = key;
            node->fCost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->NodeData = arNode;
            node->NodeData.distance = distance;
            node->fHeuristic = CombatPathingGoalPolicyInvestigateLocation_GetHeuristic(search->goal, arNode);
            node->ParentLink = arLink;
            break;
          case Improved:
            node->ParentLink = arLink;
            node->NodeData.position = arNode.position;
            node->NodeData.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1411ac570  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  PathKey iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle()
      : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
};
struct AStarSearch_MapEntry {
  PathKey First;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *Second;
};
struct BSTBTreePolicy_Node {
  AStarSearch_MapEntry Entries[84];
  BSTBTreePolicy_Node *pNodes[85];
  unsigned uiUsedEntries;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct BSTBTreePolicy {
  unsigned uiActiveEntry, uiAllocatedSize;
  BSTBTreePolicy_Node *pRoot;
  BSTBTreePolicy_Node *pAvailNodes;
  bool find(const PathKey &key, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node) const {
    for (BSTBTreePolicy_Node *page = pRoot; page;) {
      unsigned first = 0, last = page->uiUsedEntries;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->Entries[mid].First)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->uiUsedEntries && page->Entries[last].First == key) {
          node = page->Entries[last].Second;
          return true;
        }
      }
      page = page->pNodes[last];
    }
    return false;
  }
};
struct CostPolicy;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
struct CostPolicy {
  void *context[3];
  float fallback;

};
struct Frontier {
  char pool[0x40];
  BSTBTreePolicy index;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *spRequest;
  char settings[0x58];
  struct GoalPolicy {
    void *context[8];
  } goal;

  CostPolicy policy;
};
extern float CombatPathingGoalPolicyInvestigateLocation_GetHeuristic(CombatNavmeshSearchT::GoalPolicy &,
                           const CombatNavmeshSearchNode &);
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(BSTBTreePolicy *, const PathKey &, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node, float cost) {
  if (cost >= node->fCost)
    return Unchanged;
  else {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *old = node;
    if (old->ppPrevNode)
      *old->ppPrevNode = old->pNextNode;
    if (old->pNextNode)
      old->pNextNode->ppPrevNode = old->ppPrevNode;
    old->ppPrevNode = 0;
    old->pNextNode = 0;
    node->fCost = cost;
    return Improved;
  }
}
// src: RTTI on the calling combat tunnel search specialization.
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard(CombatNavmeshSearchT *search,
                          AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *source, const CombatNavmeshSearchNode &arNode,
                          const BSFastNavmeshEdgeHandle &arLink) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node = 0;
  if (source) {
    SearchLimits *limits = search->spRequest;
    if (limits->radius >= FLT_MAX ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->NodeData.position));
      float distance = length + source->NodeData.distance;
      if (distance <= limits->distance) {
        float cost =
            CombatPathingSearchPolicyStandard_CalculateCost(search->policy, source->NodeData, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          Frontier &frontier = search->frontierState;
          cost += source->fCost;
          PathKey key = (arNode.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(arNode.surface.triangle);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(frontier.pool);
            node = storage ? ::new (storage) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle : 0;
            node->iKey = key;
            node->fCost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->NodeData = arNode;
            node->NodeData.distance = distance;
            node->fHeuristic = CombatPathingGoalPolicyInvestigateLocation_GetHeuristic(search->goal, arNode);
            node->ParentLink = arLink;
            break;
          case Improved:
            node->ParentLink = arLink;
            node->NodeData.position = arNode.position;
            node->NodeData.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard

// @f4 0x1411ac8f0  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  PathKey iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle()
      : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
};
struct AStarSearch_MapEntry {
  PathKey First;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *Second;
};
struct BSTBTreePolicy_Node {
  AStarSearch_MapEntry Entries[84];
  BSTBTreePolicy_Node *pNodes[85];
  unsigned uiUsedEntries;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct BSTBTreePolicy {
  unsigned uiActiveEntry, uiAllocatedSize;
  BSTBTreePolicy_Node *pRoot;
  BSTBTreePolicy_Node *pAvailNodes;
  bool find(const PathKey &key, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node) const {
    for (BSTBTreePolicy_Node *page = pRoot; page;) {
      unsigned first = 0, last = page->uiUsedEntries;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->Entries[mid].First)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->uiUsedEntries && page->Entries[last].First == key) {
          node = page->Entries[last].Second;
          return true;
        }
      }
      page = page->pNodes[last];
    }
    return false;
  }
};
struct CombatPathingSearchPolicyTunnel;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CombatPathingSearchPolicyTunnel &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
struct CombatPathingSearchPolicyTunnel {
  void *context[3];
  float fTunnelCost;
  float evaluateCost(const CombatNavmeshSearchNode &start, const CombatNavmeshSearchNode &dest,
                     const BSFastNavmeshEdgeHandle &edge, float length) {
    return edge.surface.triangle == 0xffff
               ? fTunnelCost
               : CombatPathingSearchPolicyStandard_CalculateCost(*this, start, dest, edge, length);
  }
};
struct Frontier {
  char pool[0x40];
  BSTBTreePolicy index;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *spRequest;
  char settings[0x58];
  struct GoalPolicy {
    void *context[10];
  } goal;

  CombatPathingSearchPolicyTunnel policy;
};
extern float CombatPathingGoalPolicySearch_GetHeuristic(CombatNavmeshSearchT::GoalPolicy &,
                           const CombatNavmeshSearchNode &);
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(BSTBTreePolicy *, const PathKey &, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node, float cost) {
  if (cost >= node->fCost)
    return Unchanged;
  else {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *old = node;
    if (old->ppPrevNode)
      *old->ppPrevNode = old->pNextNode;
    if (old->pNextNode)
      old->pNextNode->ppPrevNode = old->ppPrevNode;
    old->ppPrevNode = 0;
    old->pNextNode = 0;
    node->fCost = cost;
    return Improved;
  }
}
// src: RTTI on the calling combat tunnel search specialization.
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT *search, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *source,
                          const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node = 0;
  if (source) {
    SearchLimits *limits = search->spRequest;
    if (limits->radius >= real_7f7fffff ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->NodeData.position));
      float distance = length + source->NodeData.distance;
      if (distance <= limits->distance) {
        float cost =
            search->policy.evaluateCost(source->NodeData, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          Frontier &frontier = search->frontierState;
          cost += source->fCost;
          PathKey key = (arNode.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(arNode.surface.triangle);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(frontier.pool);
            node = storage ? ::new (storage) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle : 0;
            node->iKey = key;
            node->fCost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->NodeData = arNode;
            node->NodeData.distance = distance;
            node->fHeuristic = CombatPathingGoalPolicySearch_GetHeuristic(search->goal, arNode);
            node->ParentLink = arLink;
            break;
          case Improved:
            node->ParentLink = arLink;
            node->NodeData.position = arNode.position;
            node->NodeData.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel

// @f4 0x1411acc80  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  PathKey iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle()
      : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
};
struct AStarSearch_MapEntry {
  PathKey First;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *Second;
};
struct BSTBTreePolicy_Node {
  AStarSearch_MapEntry Entries[84];
  BSTBTreePolicy_Node *pNodes[85];
  unsigned uiUsedEntries;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct BSTBTreePolicy {
  unsigned uiActiveEntry, uiAllocatedSize;
  BSTBTreePolicy_Node *pRoot;
  BSTBTreePolicy_Node *pAvailNodes;
  bool find(const PathKey &key, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node) const {
    for (BSTBTreePolicy_Node *page = pRoot; page;) {
      unsigned first = 0, last = page->uiUsedEntries;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->Entries[mid].First)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->uiUsedEntries && page->Entries[last].First == key) {
          node = page->Entries[last].Second;
          return true;
        }
      }
      page = page->pNodes[last];
    }
    return false;
  }
};
struct CostPolicy;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
struct CostPolicy {
  void *context[3];

};
struct Frontier {
  char pool[0x40];
  BSTBTreePolicy index;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *spRequest;
  char settings[0x58];
  struct GoalPolicy {
    void *context[10];
  } goal;

  CostPolicy policy;
};
extern float CombatPathingGoalPolicySearch_GetHeuristic(CombatNavmeshSearchT::GoalPolicy &,
                           const CombatNavmeshSearchNode &);
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(BSTBTreePolicy *, const PathKey &, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node, float cost) {
  if (cost >= node->fCost)
    return Unchanged;
  else {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *old = node;
    if (old->ppPrevNode)
      *old->ppPrevNode = old->pNextNode;
    if (old->pNextNode)
      old->pNextNode->ppPrevNode = old->ppPrevNode;
    old->ppPrevNode = 0;
    old->pNextNode = 0;
    node->fCost = cost;
    return Improved;
  }
}
// src: RTTI on the calling combat tunnel search specialization.
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard(CombatNavmeshSearchT *search, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *source,
                          const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node = 0;
  if (source) {
    SearchLimits *limits = search->spRequest;
    if (limits->radius >= FLT_MAX ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->NodeData.position));
      float distance = length + source->NodeData.distance;
      if (distance <= limits->distance) {
        float cost =
            CombatPathingSearchPolicyStandard_CalculateCost(search->policy, source->NodeData, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          Frontier &frontier = search->frontierState;
          cost += source->fCost;
          PathKey key = (arNode.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(arNode.surface.triangle);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(frontier.pool);
            node = storage ? ::new (storage) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle : 0;
            node->iKey = key;
            node->fCost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->NodeData = arNode;
            node->NodeData.distance = distance;
            node->fHeuristic = CombatPathingGoalPolicySearch_GetHeuristic(search->goal, arNode);
            node->ParentLink = arLink;
            break;
          case Improved:
            node->ParentLink = arLink;
            node->NodeData.position = arNode.position;
            node->NodeData.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard

// @f4 0x1411ad000  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  PathKey iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle()
      : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
};
struct AStarSearch_MapEntry {
  PathKey First;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *Second;
};
struct BSTBTreePolicy_Node {
  AStarSearch_MapEntry Entries[84];
  BSTBTreePolicy_Node *pNodes[85];
  unsigned uiUsedEntries;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct BSTBTreePolicy {
  unsigned uiActiveEntry, uiAllocatedSize;
  BSTBTreePolicy_Node *pRoot;
  BSTBTreePolicy_Node *pAvailNodes;
  bool find(const PathKey &key, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node) const {
    for (BSTBTreePolicy_Node *page = pRoot; page;) {
      unsigned first = 0, last = page->uiUsedEntries;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->Entries[mid].First)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->uiUsedEntries && page->Entries[last].First == key) {
          node = page->Entries[last].Second;
          return true;
        }
      }
      page = page->pNodes[last];
    }
    return false;
  }
};
struct CombatPathingSearchPolicyTunnel;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CombatPathingSearchPolicyTunnel &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
struct CombatPathingSearchPolicyTunnel {
  void *context[3];
  float fTunnelCost;
  float evaluateCost(const CombatNavmeshSearchNode &start, const CombatNavmeshSearchNode &dest,
                     const BSFastNavmeshEdgeHandle &edge, float length) {
    return edge.surface.triangle == 0xffff
               ? fTunnelCost
               : CombatPathingSearchPolicyStandard_CalculateCost(*this, start, dest, edge, length);
  }
};
struct Frontier {
  char pool[0x40];
  BSTBTreePolicy index;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *spRequest;
  char settings[0x70];
  PathPoint WanderLocation;
  char goalOptions[8];
  CombatPathingSearchPolicyTunnel policy;
};
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(BSTBTreePolicy *, const PathKey &, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node, float cost) {
  if (cost >= node->fCost)
    return Unchanged;
  else {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *old = node;
    if (old->ppPrevNode)
      *old->ppPrevNode = old->pNextNode;
    if (old->pNextNode)
      old->pNextNode->ppPrevNode = old->ppPrevNode;
    old->ppPrevNode = 0;
    old->pNextNode = 0;
    node->fCost = cost;
    return Improved;
  }
}
// src: RTTI identifies the calling tunnel search specialization.
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT *search, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *source,
                          const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node = 0;
  if (source) {
    SearchLimits *limits = search->spRequest;
    if (limits->radius >= real_7f7fffff ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->NodeData.position));
      float distance = length + source->NodeData.distance;
      if (distance <= limits->distance) {
        float cost =
            search->policy.evaluateCost(source->NodeData, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          Frontier &frontier = search->frontierState;
          cost += source->fCost;
          PathKey key = (arNode.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(arNode.surface.triangle);
          NodeUpdate status;
          if (frontier.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(frontier.pool);
            node = storage ? ::new (storage) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle : 0;
            node->iKey = key;
            node->fCost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->NodeData = arNode;
            node->NodeData.distance = distance;
            node->fHeuristic =
                sqrtf(arNode.position.squaredDistance(search->WanderLocation));
            node->ParentLink = arLink;
            break;
          case Improved:
            node->ParentLink = arLink;
            node->NodeData.position = arNode.position;
            node->NodeData.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel

// @f4 0x1411ad3c0  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearchWander {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  PathKey iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle()
      : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
};
struct AStarSearch_MapEntry {
  PathKey First;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *Second;
};
struct BSTBTreePolicy_Node {
  AStarSearch_MapEntry Entries[84];
  BSTBTreePolicy_Node *pNodes[85];
  unsigned uiUsedEntries;
};
struct BSTBTreePolicy {
  unsigned uiActiveEntry, uiAllocatedSize;
  BSTBTreePolicy_Node *pRoot;
  BSTBTreePolicy_Node *pAvailNodes;
  bool find(const PathKey &key, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node) const {
    for (BSTBTreePolicy_Node *page = pRoot; page;) {
      unsigned first = 0, last = page->uiUsedEntries;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->Entries[mid].First)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->uiUsedEntries && page->Entries[last].First == key) {
          node = page->Entries[last].Second;
          return true;
        }
      }
      page = page->pNodes[last];
    }
    return false;
  }
};
struct CostPolicy {
  void *context[3];
  float fallback;
};
struct Frontier {
  char pool[0x40];
  BSTBTreePolicy index;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *spRequest;
  char settings[0x70];
  PathPoint WanderLocation;
  unsigned char goalOptions[8];
  CostPolicy policy;
};
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(BSTBTreePolicy *, const PathKey &, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *const &);
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node, float cost) {
  if (cost >= node->fCost)
    return Unchanged;
  else {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *old = node;
    if (old->ppPrevNode)
      *old->ppPrevNode = old->pNextNode;
    if (old->pNextNode)
      old->pNextNode->ppPrevNode = old->ppPrevNode;
    old->ppPrevNode = 0;
    old->pNextNode = 0;
    node->fCost = cost;
    return Improved;
  }
}
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearchWander(CombatNavmeshSearchT *search,
                          AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *source, const CombatNavmeshSearchNode &arNode,
                          const BSFastNavmeshEdgeHandle &arLink) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node = 0;
  if (source) {
    SearchLimits *limits = search->spRequest;
    if (limits->radius >= FLT_MAX ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->NodeData.position));
      float distance = length + source->NodeData.distance;
      if (distance <= limits->distance) {
        float cost =
            CombatPathingSearchPolicyStandard_CalculateCost(search->policy, source->NodeData, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          BSTBTreePolicy &index = search->frontierState.index;
          cost += source->fCost;
          PathKey key = (arNode.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(arNode.surface.triangle);
          NodeUpdate status;
          if (index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->frontierState.pool);
            if (storage)
              node = ::new (storage) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle;
            else
              node = 0;
            node->iKey = key;
            node->fCost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->NodeData = arNode;
            node->NodeData.distance = distance;
            node->fHeuristic =
                sqrtf(arNode.position.squaredDistance(search->WanderLocation));
            node->ParentLink = arLink;
            break;
          case Improved:
            node->ParentLink = arLink;
            node->NodeData.position = arNode.position;
            node->NodeData.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearchWander

// @f4 0x1411afeb0  game/ai/combat/CombatBehaviorSearch.cpp:723
namespace ns_CombatPathingGoalPolicyInvestigateLocation_GetHeuristic {
struct CombatCoverSearch
{
    uint8_t unknown000[0x1c];
    float SearchData_OptimalRange_fMaxRange;
};

struct CombatPathingGoalPolicyInvestigateLocation
{
    uint8_t unknown000[8];
    CombatCoverSearch* spCoverSearch;
    uint8_t unknown010[0x18];
    float GoalLocation_Goal_Location_x;
    float GoalLocation_Goal_Location_y;
    float GoalLocation_Goal_Location_z;
    uint8_t unknown034[4];
    float fLOSDistance;
};

struct CombatNavmeshSearchNode
{
    uint8_t unknown000[0x10];
    float Location_x;
    float Location_y;
    float Location_z;
};

extern "C" __m128 xmm_80000000800000008000000080000000;

float CombatPathingGoalPolicyInvestigateLocation_GetHeuristic(const CombatPathingGoalPolicyInvestigateLocation* object, const CombatNavmeshSearchNode& arNode)
{
    float dy = arNode.Location_y - object->GoalLocation_Goal_Location_y;
    float dz = arNode.Location_z - object->GoalLocation_Goal_Location_z;
    float dx = arNode.Location_x - object->GoalLocation_Goal_Location_x;
    float fgoalDistanceSquared = dx * dx + dy * dy + dz * dz;
    float limit = object->fLOSDistance;
    float threshold = object->spCoverSearch->SearchData_OptimalRange_fMaxRange;
    if (threshold <= limit)
        threshold = limit;
    if (fgoalDistanceSquared < 0.0f)
        return _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(sqrtf(fgoalDistanceSquared)), xmm_80000000800000008000000080000000));
    if (fgoalDistanceSquared > threshold * threshold)
        return sqrtf(fgoalDistanceSquared) - threshold;
    return 0.0f;
}
}   // namespace ns_CombatPathingGoalPolicyInvestigateLocation_GetHeuristic

// @f4 0x1411aff30  game/ai/combat/CombatBehaviorSearch.cpp:281
namespace ns_CombatPathingGoalPolicySearch_GetHeuristic {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct CombatPathingGoalPolicySearch
{
    uint8_t unknown000[0x30];
    float x;
    float y;
    float z;
};

struct CombatNavmeshSearchNode
{
    uint8_t unknown000[0x10];
    float x;
    float y;
    float z;
};

float CombatPathingGoalPolicySearch_GetHeuristic(CombatPathingGoalPolicySearch* target, const CombatNavmeshSearchNode& arNode)
{
    if (target->x == NiPoint3_ZERO && target->y == NiPoint3_ZERO_y && target->z == NiPoint3_ZERO_z)
        return 0.0f;
    float deltaX = arNode.x - target->x;
    float deltaY = arNode.y - target->y;
    float deltaZ = arNode.z - target->z;
    return sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
}
}   // namespace ns_CombatPathingGoalPolicySearch_GetHeuristic

// @f4 0x1411b0000  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel {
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
  AStarNode *parent;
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
extern int BSTArray_ForEach_lambda_e3f70b05(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_e3f70b05(this, visitor) == BSContainer::Continue;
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
class CombatCoverSearch;
template <class T> struct BSTSmartPointer {
  T *pPtr;
};
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
};
class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicy {
  BSTSmartPointer<CombatCoverSearch> spCoverSearch;
  CombatPathingGoalPolicyLocation GoalLocation;
  float fLOSDistance;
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
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411b0000
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyInvestigateLocation,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->NodeData.surface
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
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1411b05f0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard {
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
  AStarNode *parent;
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
extern int BSTArray_ForEach_lambda_e3f70b05(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_e3f70b05(this, visitor) == BSContainer::Continue;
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
class CombatCoverSearch;
template <class T> struct BSTSmartPointer {
  T *pPtr;
};
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
};
class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicy {
  BSTSmartPointer<CombatCoverSearch> spCoverSearch;
  CombatPathingGoalPolicyLocation GoalLocation;
  float fLOSDistance;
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
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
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
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411b05f0
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,
                          CombatPathingSearchPolicyStandard>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1)) {
    const PathTriangle &parent = source.parent ? source.parent->NodeData.surface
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
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard

// @f4 0x1411b0bd0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel {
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
  AStarNode *parent;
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
extern int BSTArray_ForEach_lambda_e3f70b05(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_e3f70b05(this, visitor) == BSContainer::Continue;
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
class BSPathingLOSGridMap;
class BSPathingLOSMap;
template <class T> class BSPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T> class BSTSmartPointer {
public:
  T *pPtr;
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy {
  BSPointerHandle<Actor> hActor;
  BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;
  BSTArray<NiPoint3> IgnoreLocationArray;
  NiPoint3 SearchLocation;
  NiPoint3 GoalLocation;
  BSTSmartPointer<BSPathingLOSMap> spLOSMap;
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
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411b0bd0
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicySearch,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->NodeData.surface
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
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel

// @f4 0x1411b11c0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard {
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
  AStarNode *parent;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
  AStarNode(const CombatNavmeshSearchNode &value)
      : fCost(0), fHeuristic(0), NodeData(value), iKey(0), parent(0), ppPrevNode(0),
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
extern int BSTArray_ForEach_lambda_e3f70b05(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_e3f70b05(this, visitor) == BSContainer::Continue;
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
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatPathingGoalPolicySearch {
  char policy[80];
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
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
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
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
public:
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411b11c0
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicySearch,
                          CombatPathingSearchPolicyStandard>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &node = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1)) {
    const PathTriangle &parent =
        node.parent ? node.parent->NodeData.surface : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(node.NodeData.surface, i), hmatchingEdge;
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
      NiPoint3 delta = edgeVertexArray[1] - edgeVertexArray[0];
      float fvecSquaredLength = delta.dot(delta);
      float projection =
          (node.NodeData.position - edgeVertexArray[0]).dot(delta) /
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
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard(this, apNode, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard

// @f4 0x1411b17a0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel {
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
  AStarNode *parent;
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
extern int BSTArray_ForEach_lambda_e3f70b05(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_e3f70b05(this, visitor) == BSContainer::Continue;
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
class BSPathingLOSGridMap;
class BSPathingLOSMap;
template <class T> class BSPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T> class BSTSmartPointer {
public:
  T *pPtr;
};
class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy {
  BSPointerHandle<Actor> hActor;
  BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;
  NiPoint3 WanderLocation;
  BSTSmartPointer<BSPathingLOSMap> spLOSMap;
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
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411b17a0
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicySearchWander,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->NodeData.surface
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
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel

// @f4 0x1411b1d90  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard {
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
  AStarNode *parent;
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
extern int BSTArray_ForEach_lambda_e3f70b05(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_e3f70b05(this, visitor) == BSContainer::Continue;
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
class BSPathingLOSGridMap;
class BSPathingLOSMap;
class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy {
  unsigned hActor;
  BSPathingLOSGridMap* spLOSGridMap;
  NiPoint3 WanderLocation;
  BSPathingLOSMap* spLOSMap;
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
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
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
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearchWander(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411b1d90
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,
                          CombatPathingSearchPolicyStandard>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1)) {
    const PathTriangle &parent = source.parent ? source.parent->NodeData.surface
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
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicySearchWander(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard

// @f4 0x1411b3980  game/ai/combat/CombatBehaviorSearch.cpp:678
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatPathingGoalPolicyInvestigateLocation_IsGoal {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BSNavmesh;

// Q14: user-declared copy constructor on derived BSPointerHandle preserves x64 pass-by-pointer ABI for CheckPosition's by-value handle parameter
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() : Handle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};



template <class T>
class CombatFlagsT
{
public:
    T Flags;
};


class CombatCoverSearchData
{
public:
    BSPointerHandle<Actor> hActor;          // +0x00
    CombatFlagsT<int> Flags;                // +0x04
    CombatRange OptimalRange;               // +0x08
    CombatRange MaximumRange;               // +0x10
    float fActorRadius;                     // +0x18
    float fActorHighAttackOffset;           // +0x1c
    float fActorLowAttackOffset;            // +0x20
    float fActorSpeed;                      // +0x24
    uint8_t ucActorMinCoverHeight;          // +0x28
    uint8_t ucActorVeryLowCoverHeight;      // +0x29
    uint8_t ucActorLowCoverHeight;          // +0x2a
    uint8_t ucActorLowNarrowCoverHeight;    // +0x2b
    uint8_t ucActorMidCoverHeight;          // +0x2c
    uint8_t ucActorHighCoverHeight;         // +0x2d
    uint8_t ucActorStandCoverHeight;        // +0x2e
    uint8_t ucActorCrouchCoverHeight;       // +0x2f
    NiPoint3 ActorLocation;                 // +0x30
    NiPoint3 ThreatLocation;                // +0x3c
    NiPoint3 ThreatAimLocation;             // +0x48

    // Q14: by-value handle getter schedules pCoverSearch into rax and BSTSingletonSDMBase_pinstanceS_CombatPositionMap into rcx ahead of the handle stack copy
    BSPointerHandle<Actor> QActor() const { return hActor; }
    float QActorRadius() const { return fActorRadius; }
    bool CheckAim(const ActorStance& arStance, float afHeading, const NiPoint3& arAttackLocation) const;
};

class CombatCoverSearch : public NiRefObject
{
public:
    CombatCoverSearchData SearchData;       // +0x10
};

class CombatPositionMap;
extern CombatPositionMap* BSTSingletonSDMBase_pinstanceS_CombatPositionMap;

class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool CheckPosition(BSPointerHandle<Actor> ahActor, float afActorRadius, const NiPoint3& arLocation) const;
    static CombatPositionMap*& QInstancePtr() { return BSTSingletonSDMBase_pinstanceS_CombatPositionMap; }
    static CombatPositionMap* QInstance() { return QInstancePtr(); }
};


class BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
public:
    NiPoint3 Location;                      // +0x10
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;                        // +0x20
    uint16_t usUserData;                    // +0x24
    uint8_t ucGoalIndex;                    // +0x26
    CombatFlagsT<char> Flags;               // +0x27
};

class AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle
{
public:
    float fCost;                            // +0x00
    float fHeuristic;                       // +0x04
    CombatNavmeshSearchNode NodeData;       // +0x08
};

class CombatNavmeshSearch
{
public:
    virtual ~CombatNavmeshSearch();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void AddStartNode();
    virtual void AddStartNodes();
    virtual void AddNode();
    virtual AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* AddGoalNode(AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle& arNode, const NiPoint3& arLocation, uint16_t ausUserData);

    uint64_t unk08;
    uint64_t NodeHeap_Arena_pHead;
    uint64_t NodeHeap_Arena_ppTail;
    uint64_t NodeHeap_Arena_pCurr;
    uint64_t NodeHeap_Arena_pAvail;
    uint64_t NodeHeap_Arena_pCurrAddPos;
    uint64_t NodeHeap_Arena_pCurrHeadPos;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t AStarNodeMap_pRoot;
    uint64_t AStarNodeMap_pAvailNodes;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t pBestNodeSoFar;
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* pLastSearchedNode;  // +0x118
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        NONE = 0,
        GOAL = 1,
        ALTERNATE_GOAL = 2,
        POTENTIAL_GOAL = 3,
        SPLIT = 4
    };

    CombatNavmeshSearch* pSearch;           // +0x00
};

class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy
{
public:
    BSFastNavmeshTriLocation Goal;  // +0x08

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const
    {
        return arNode == Goal ? GOAL : NONE;
    }
};

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    NiPointer<CombatCoverSearch> spCoverSearch;  // +0x08

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover
{
public:
    CombatPathingGoalPolicyLocation GoalLocation;  // +0x10
    float fLOSDistance;                            // +0x38

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
};

// src: PC_PDB_2019 0x1411b3980
CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyInvestigateLocation::IsGoal(const CombatNavmeshSearchNode& arNode) const
{
    RESULT eresult = NONE;
    RESULT eLocation = GoalLocation.IsGoal(arNode);
    if (eLocation == GOAL && arNode.ucGoalIndex == 0)
    {
        pSearch->pLastSearchedNode->NodeData.usUserData = 0xffff;
        eresult = POTENTIAL_GOAL;
    }
    else if (eLocation != NONE)
    {
        eresult = eLocation;
    }
    else
    {
        if (arNode.usUserData != 0xffff)
        {
            eresult = CombatPathingGoalPolicyFindCover::IsGoal(arNode);
        }
        if (arNode.usUserData == 0xffff &&
            CombatPositionMap::QInstance()->CheckPosition(spCoverSearch->SearchData.QActor(), spCoverSearch->SearchData.QActorRadius(), arNode.Location))
        {
            NiPoint3 threatVector = spCoverSearch->SearchData.ThreatAimLocation - arNode.Location;
            float fHeading = 0.0f;
            if (threatVector.x != 0.0f || threatVector.y != 0.0f)
            {
                fHeading = threatVector.GetZAngleFromVector();
            }
            ActorStance stance = { 0, 0, 0 };
            if (spCoverSearch->SearchData.CheckAim(stance, fHeading, arNode.Location))
            {
                eresult = GOAL;
            }
        }
        else if (arNode.ucGoalIndex == 0)
        {
            NiPoint3 kDelta = arNode.Location - spCoverSearch->SearchData.ThreatLocation;
            float fDistSq = kDelta.x * kDelta.x + kDelta.y * kDelta.y + kDelta.z * kDelta.z;
            // Q14: reuse kDelta.z for fLOSDistance so the squared distance finishes in xmm0..xmm2 before loading fLOSDistance
            kDelta.z = fLOSDistance;
            if (fDistSq < kDelta.z * kDelta.z)
            {
                pSearch->AddGoalNode(*pSearch->pLastSearchedNode, arNode.Location, 0xffff);
                if (eresult == NONE)
                {
                    eresult = SPLIT;
                }
            }
        }
    }
    return eresult;
}
}   // namespace ns_CombatPathingGoalPolicyInvestigateLocation_IsGoal
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1411b3b40  game/ai/combat/CombatBehaviorSearch.cpp:253
namespace ns_CombatPathingGoalPolicySearch_IsGoal {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 &operator*=(float v) {
    x *= v;
    y *= v;
    z *= v;
    return *this;
  }
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  float distanceSquared(const NiPoint3 &rhs) const {
    float dx = x - rhs.x, dy = y - rhs.y, dz = z - rhs.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  char topology[18];
};
struct BSNavmesh {
  virtual ~BSNavmesh();
  virtual unsigned QNavmeshID() const = 0;
  char meshData[8];
  NiPoint3 *Vertices_pBuffer;
  char vertexData[0x10];
  BSNavmeshTriangle *Triangles_pBuffer;
  const NiPoint3 &vertex(const BSNavmeshTriangle &face, unsigned corner) const {
    return Vertices_pBuffer[face.Vertices[corner]];
  }
};
struct CombatNavmeshSearchNode {
  BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  char faceData[6];
  NiPoint3 Location;
  float score, cost;
};
struct CombatPathingRequest {
  char data[0xc0];
  float ActorAttributes_fRadius;
  char pathData[0x7c];
  unsigned hActor;
};
struct CombatNavmeshSearch {
  char data[0x170];
  CombatPathingRequest *spRequest;
  char nodeData[0x48];
  void *pAlternateGoalNode;
};
struct NavigationQuery;
struct CombatPathingGoalPolicySearch {
  CombatNavmeshSearch *pSearch;
  char policyData[0x10];
  NiPoint3 *IgnoreLocationArray_pBuffer;
  unsigned IgnoreLocationArray_iAllocSize, allocation, IgnoreLocationArray_iSize;
  char resultData[0x10];
  NiPoint3 GoalLocation;
  NavigationQuery *spLOSMap;
};
struct ThreatManager;
extern ThreatManager *BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
extern float fCombatSearchIgnoreLocationRadius_uValue_str;
extern unsigned char BSPathingLOSMap_GetAt(NavigationQuery *, unsigned, unsigned short);
extern float CombatPathingRequest_GetSpeed(CombatPathingRequest *);
extern bool CombatThreatMap_CheckLocationForThreats(ThreatManager *, const unsigned &,
                          const NiPoint3 &, float, float);
enum VisitResult { Reject, Continue, Finish };
VisitResult CombatPathingGoalPolicySearch_IsGoal(CombatPathingGoalPolicySearch *search, const CombatNavmeshSearchNode &arNode) {
  VisitResult result = Reject;
  NavigationQuery *query = search->spLOSMap;
  if (BSPathingLOSMap_GetAt(query, arNode.pNavMesh->QNavmeshID(), arNode.usTriangle) & 128) {
    ThreatManager *manager = BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
    float cost = arNode.cost;
    CombatPathingRequest *agent = search->pSearch->spRequest;
    float radius = agent->ActorAttributes_fRadius;
    unsigned handle = agent->hActor;
    float arrival = cost / CombatPathingRequest_GetSpeed(agent);
    if (!CombatThreatMap_CheckLocationForThreats(manager, handle, arNode.Location, radius, arrival)) {
      float range = fCombatSearchIgnoreLocationRadius_uValue_str;
      result = Continue;
      unsigned count = search->IgnoreLocationArray_iSize;
      for (unsigned i = 0; i < count && result == Continue; ++i) {
        result =
            (arNode.Location.distanceSquared(search->IgnoreLocationArray_pBuffer[i]) < range * range)
                ? (search->pSearch->pAlternateGoalNode ? Reject : Finish)
                : Continue;
      }
      if (result != Reject) {
        const BSNavmeshTriangle &face = arNode.pNavMesh->Triangles_pBuffer[arNode.usTriangle];
        NiPoint3 mid = arNode.pNavMesh->vertex(face, 0);
        mid += arNode.pNavMesh->vertex(face, 1);
        mid += arNode.pNavMesh->vertex(face, 2);
        mid *= 0.333333f;
        search->GoalLocation = mid;
      }
    }
  }
  return result;
}
}   // namespace ns_CombatPathingGoalPolicySearch_IsGoal

// @f4 0x1411b3ee0  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel {
// CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyInvestigateLocation: 201 bytes, ?$CombatNavmeshSearchT@VCombatPathingGoalPolicyInvestigateLocation@@V?$CombatPathingSearchPolicyTunnel@VCombatPathingSearchPolicyStandard@@, virtual function slot 2.
// Real name (PC_PDB_2019): CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::IsGoalNode
// Declaration: virtual bool CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::IsGoalNode(AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> const* apNode)
// Decorated: ?IsGoalNode@?$CombatNavmeshSearchT@VCombatPathingGoalPolicyInvestigateLocation@@V?$CombatPathingSearchPolicyTunnel@VCombatPathingSearchPolicyStandard@@@@@@MEAA_NPEBV?$AStarNode@VCombatNavmeshSearchNode@@UBSFastNavmeshEdgeHandle@@@@@Z
// Original source file: Game/AI/Combat/CombatBehaviorSearch.cpp

// Stand-in types: only the members this function touches.
extern float fCombatSearchLocationLOSGoalHeuristic_uValue_str;   // heuristic used for nodes without cover

class CombatNavmeshSearchNode
{
public:
    char pad0[0x24];
    unsigned short usUserData;      // 0xFFFF when the node has no cover
    char ucGoalIndex;
};

template <class NODE, class EDGE>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;
};

template <class NODE, class EDGE>
class AStarQueue
{
public:
    void AddNode(AStarNode<NODE, EDGE>* apNode);
};

template <class NODE, class EDGE, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void BuildPathStart();

    char pad8[0x60];
    AStarQueue<NODE, EDGE> OpenQueue;            // 68
    char pad69[0xaf];
    AStarNode<NODE, EDGE>* pCurrentNode;         // 118
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);

public:
    char pad120[0xa0];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pGoalNode;   // 1C0
    char pad1c8[0x8];
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE,
        RESULT_GOAL,
        RESULT_PARTIAL_GOAL,
        RESULT_UPDATE_HEURISTIC,
        RESULT_CONTINUE,
        RESULT_WAYPOINT
    };
};

class CombatPathingGoalPolicyFindCover
{
public:
    float GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const;
    char pad0[0x40];
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const
    {
        if (arNode.usUserData == 0xFFFF)
            return fCombatSearchLocationLOSGoalHeuristic_uValue_str;
        return GetGoalHeuristic(arNode);
    }
};



template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};


// src: PC_PDB_2019 0x1411b3ee0
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
{
    CombatPathingGoalPolicy::RESULT eResult = IsGoal(apNode->NodeData);
    if (eResult == CombatPathingGoalPolicy::RESULT_WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_PARTIAL_GOAL)
    {
        pGoalNode = apNode;
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_UPDATE_HEURISTIC)
    {
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* goalNode = pCurrentNode;
        CombatNavmeshSearchNode& rData = goalNode->NodeData;
        float fHeuristic = GetHeuristic(rData);
        if (fHeuristic < FLT_MAX)
        {
            goalNode->fHeuristic = fHeuristic;
            ++rData.ucGoalIndex;
            OpenQueue.AddNode(goalNode);
        }
    }
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1411b3fb0  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard {
// src: PC_PDB_2019 0x1411b3fb0
extern "C" float fCombatSearchLocationLOSGoalHeuristic_uValue_str;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* p;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};


template <class T>
class CombatFlagsT {
public:
    T Flags;
    CombatFlagsT() : Flags(0) {}
    __forceinline void Set(T aFlag, bool abVal) {
        if (abVal) {
            Flags |= aFlag;
        } else {
            Flags &= ~aFlag;
        }
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetID() const;
};

struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavMesh;
    uint16_t usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arRhs)
        : pNavMesh(arRhs.pNavMesh), usTriangle(arRhs.usTriangle) {}

    __forceinline uint32_t GetKey() const {
        return (pNavMesh->GetID() << 16) | usTriangle;
    }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;

    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arRhs)
        : BSFastNavmeshTriHandle(arRhs), Location(arRhs.Location) {}
};

struct BSFastNavmeshEdgeHandle {
    uint64_t uiEdgeData[3];
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    CombatFlagsT<char> Flags;

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLoc)
        : BSFastNavmeshTriLocation(arLoc), fDistance(0.0f), usUserData(0), ucGoalIndex(0) {}
};

template <class NodeT, class LinkT>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    NodeT NodeData;
    LinkT ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class NodeT, class LinkT>
class AStarQueue {
public:
    uint64_t aQueueFields[21];
    void AddNode(AStarNode<NodeT, LinkT>* apNode);
};

template <class NodeT, class LinkT, int N>
class AStarSearch : public AStarSearchBase {
public:
    typedef AStarNode<NodeT, LinkT> StarNode;
    virtual ~AStarSearch();
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);

    uint64_t aHeapAndMap[11];
    AStarQueue<NodeT, LinkT> SearchQueue;
    StarNode* pBestNodeSoFar;
    StarNode* pLastSearchedNode;
    StarNode* pStartAStarNode;
    uint64_t aTimersAndConn[7];
    bool bIsRunningInTasklet;

    StarNode* AddNode(uint64_t auiKey, const NodeT& arNodeData, float afCost, float afHeuristic);
    void BuildPathStart();
};

class CombatPathingSearchArea {
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    uint64_t aReqPrefix[23];
    BSPathingActorAttributes ActorAttributes;
    uint64_t aReqSuffix[12];
};

class BSPathingSolution;
class CombatPathingRequest : public BSPathingRequest {
public:
    uint32_t hActor;
    int32_t Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSPathingSolution* spUpdatingPath;
};

class CombatPathBuilder;

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest> spRequest;
    uint64_t aArrays[9];
    const StarNode* pAlternateGoalNode;
    uint32_t eState;

protected:
    StarNode* AddWaypoint(const StarNode* apNode);
};

class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

class CombatPathingSearchPolicyCovered : public CombatPathingSearchPolicyStandard {
public:
    uint64_t aCovFields[2];
};

class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard {
public:
    uint64_t aChgFields[2];
};

class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
    uint64_t uiFlankField;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    bool bTunneled;
};

class CombatPathingGoalPolicy {
public:
    enum RESULT {
        RESULT_NONE = 0,
        RESULT_GOAL = 1,
        RESULT_ALTERNATE = 2,
        RESULT_RETRY = 3,
        RESULT_SKIP = 4,
        RESULT_WAYPOINT = 5
    };
    CombatNavmeshSearch* pSearch;
    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = 3.402823466e+38f;
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatCoverSearch;

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    NiPointer<CombatCoverSearch> spCoverSearch;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover {};

class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover {
public:
    float fThreatHeading;

    bool CheckAngle(const NiPoint3& arLocation) const;
    __forceinline RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const {
        if (arNode.ucGoalIndex != 1 && !CheckAngle(arNode.Location)) {
            return RESULT_NONE;
        }
        return CombatPathingGoalPolicyFindCover::IsGoal(arNode);
    }
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover {
public:
    uint64_t GoalLocation[5];
    float fLOSDistance;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = (arNode.usUserData == 0xFFFF)
                      ? fCombatSearchLocationLOSGoalHeuristic_uValue_str
                      : CombatPathingGoalPolicyFindCover::GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
public:
    uint64_t aRetreatFields[9];
    float GetHeuristic(const CombatNavmeshSearchNode& arNode);
};

class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat {};

class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy {
public:
    NiPoint3 Location;
    bool bValid;
};

class CombatPathingGoalPolicyFindAttackLocation : public CombatPathingGoalPolicy {
public:
    uint64_t aAttackFields[18];

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode);

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float d = pSearch->pLastSearchedNode->fHeuristic;
        float h = (d > 0.0f) ? (d * 2.0f + 1024.0f) : 0.0f;
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

struct CombatDirectionalSearchData {
    uint64_t aPrefix[11];
    uint32_t uiGoalIndex;
};

class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicy {
public:
    uint64_t Goal[4];
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;

    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

class CombatChargingSearchData : public CombatDirectionalSearchData {};
class CombatFlankingSearchData : public CombatDirectionalSearchData {};

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatChargingSearchData> spSearchData;
    __forceinline RESULT IsGoal(const CombatNavmeshSearchNode& arNode) {
        RESULT res = RESULT_NONE;
        if (spTargetLocationSearch.m_pObject) {
            if (spTargetLocationSearch.m_pObject->eState != 3) {
                return RESULT_NONE;
            }
            res = RESULT_GOAL;
        } else {
            res = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? RESULT_GOAL : RESULT_NONE;
        }
        if (res == RESULT_GOAL) {
            spSearchData.m_pObject->uiGoalIndex = static_cast<uint32_t>(pSearch->pLastSearchedNode->iKey) & 0xFU;
        }
        return res;
    }
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatFlankingSearchData> spSearchData;
    __forceinline RESULT IsGoal(const CombatNavmeshSearchNode& arNode) {
        RESULT res = RESULT_NONE;
        if (spTargetLocationSearch.m_pObject) {
            if (spTargetLocationSearch.m_pObject->eState != 3) {
                return RESULT_NONE;
            }
            res = RESULT_GOAL;
        } else {
            res = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? RESULT_GOAL : RESULT_NONE;
        }
        if (res == RESULT_GOAL) {
            spSearchData.m_pObject->uiGoalIndex = static_cast<uint32_t>(pSearch->pLastSearchedNode->iKey) & 0xFU;
        }
        return res;
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);
};

template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::IsGoalNode(
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode) {
    CombatPathingGoalPolicy::RESULT res = CombatPathingGoalPolicyInvestigateLocation::IsGoal(apNode->NodeData);
    if (res == CombatPathingGoalPolicy::RESULT_WAYPOINT) {
        AddWaypoint(apNode);
        BuildPathStart();
    } else if (res == CombatPathingGoalPolicy::RESULT_ALTERNATE) {
        pAlternateGoalNode = apNode;
    } else if (res == CombatPathingGoalPolicy::RESULT_RETRY) {
        StarNode* goalNode = pLastSearchedNode;
        if (CombatPathingGoalPolicyInvestigateLocation::RetryGoal(goalNode->NodeData, goalNode->fHeuristic)) {
            SearchQueue.AddNode(goalNode);
        }
    }
    return res == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard

// @f4 0x1411b8510  game/ai/combat/CombatTunnelPath.inl:103
namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyInvestigateLocation {
extern "C" {
int CombatNavmeshSearchT_Search_CombatPathingGoalPolicyInvestigateLocation(void* self);
}


struct BSNavmeshTriangle {
    uint16_t Vertices[3];
    uint16_t pad[9];
};

struct BSNavmesh {
    uint8_t pad00[0x10];
    NiPoint3* Vertices_pBuffer;
    uint8_t pad18[0x10];
    BSNavmeshTriangle* Triangles_pBuffer;
};

struct CombatNavmeshSearchNode {
    BSNavmesh* mesh;
    uint16_t usTriangle;
    uint16_t pad0a;
    uint32_t pad0c;
    NiPoint3 Location;
    float f1c;
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    uint8_t Flags;
};

struct Item24 {
    BSNavmesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t iEdgeIndex;
    uint32_t pad14;
};

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(Array<CombatNavmeshSearchNode>* arr, uint32_t idx, const CombatNavmeshSearchNode* item);
void BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(Array<Item24>* arr, uint32_t idx, const Item24* item);
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(void* arr1a8, CombatNavmeshSearchNode* item);
}

template <class T0, class T1>
struct CombatNavmeshSearchTunnel {
    uint8_t pad000[0x178];
    Array<CombatNavmeshSearchNode> a178;
    Array<Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x6c];
    uint8_t bTunneled;
    int UpdateSearchTunnel();
};

static inline uint32_t Find(Array<Item24>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel<T0, T1>::UpdateSearchTunnel() {
    int eresult = CombatNavmeshSearchT_Search_CombatPathingGoalPolicyInvestigateLocation(this);
    if (this->bTunneled) {
        Array<Item24>* linkArray = &this->a190;
        Array<CombatNavmeshSearchNode>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = Find(linkArray, 0xffff);
        if (idx < (uint32_t)-1) {
            CombatNavmeshSearchNode* arr = p178->data_ptr();
            BSNavmesh* mesh = arr[idx].mesh;
            const BSNavmeshTriangle& tri = mesh->Triangles_pBuffer[arr[idx].usTriangle];
            const NiPoint3* verts = mesh->Vertices_pBuffer;
            NiPoint3 s = verts[tri.Vertices[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.Vertices[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].Location.x != cx || arr[0].Location.y != cy || arr[0].Location.z != cz)) {
                {
                    CombatNavmeshSearchNode tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.usTriangle = arr[0].usTriangle;
                    tmp.Location = arr[0].Location;
                    tmp.fDistance = arr[0].fDistance;
                    tmp.usUserData = arr[0].usUserData;
                    tmp.ucGoalIndex = arr[0].ucGoalIndex;
                    tmp.Flags = arr[0].Flags;
                    BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(p178, 0, &tmp);
                }
                {
                    Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.iEdgeIndex = 0xffff;
                    BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(linkArray, 0, &tmp2);
                }
                BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, p178->data_ptr());
                idx = 1;
            }
            CombatNavmeshSearchNode* elem = &p178->data_ptr()[idx];
            elem->Location.x = cx;
            elem->Location.y = cy;
            elem->Location.z = cz;
            BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, elem);
        }
    }
    return eresult;
}

template int CombatNavmeshSearchTunnel<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::UpdateSearchTunnel();
}   // namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411b8760  game/ai/combat/CombatTunnelPath.inl:103
namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicySearch {
extern "C" {
int CombatNavmeshSearchT_Search_CombatPathingGoalPolicySearch(void* self);
}

struct NiPoint3 {
    float x;
    float y;
    float z;
    NiPoint3& operator+=(const NiPoint3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct BSNavmeshTriangle {
    uint16_t Vertices[3];
    uint16_t pad[9];
};

struct BSNavmesh {
    uint8_t pad00[0x10];
    NiPoint3* Vertices_pBuffer;
    uint8_t pad18[0x10];
    BSNavmeshTriangle* Triangles_pBuffer;
};

struct CombatNavmeshSearchNode {
    BSNavmesh* mesh;
    uint16_t usTriangle;
    uint16_t pad0a;
    uint32_t pad0c;
    NiPoint3 Location;
    float f1c;
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    uint8_t Flags;
};

struct Item24 {
    BSNavmesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t iEdgeIndex;
    uint32_t pad14;
};

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(Array<CombatNavmeshSearchNode>* arr, uint32_t idx, const CombatNavmeshSearchNode* item);
void BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(Array<Item24>* arr, uint32_t idx, const Item24* item);
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(void* arr1a8, CombatNavmeshSearchNode* item);
}

template <class T0, class T1>
struct CombatNavmeshSearchTunnel {
    uint8_t pad000[0x178];
    Array<CombatNavmeshSearchNode> a178;
    Array<Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x7c];
    uint8_t bTunneled;
    int UpdateSearchTunnel();
};

static inline uint32_t Find(Array<Item24>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel<T0, T1>::UpdateSearchTunnel() {
    int eresult = CombatNavmeshSearchT_Search_CombatPathingGoalPolicySearch(this);
    if (this->bTunneled) {
        Array<Item24>* linkArray = &this->a190;
        Array<CombatNavmeshSearchNode>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = Find(linkArray, 0xffff);
        if (idx < (uint32_t)-1) {
            CombatNavmeshSearchNode* arr = p178->data_ptr();
            BSNavmesh* mesh = arr[idx].mesh;
            const BSNavmeshTriangle& tri = mesh->Triangles_pBuffer[arr[idx].usTriangle];
            const NiPoint3* verts = mesh->Vertices_pBuffer;
            NiPoint3 s = verts[tri.Vertices[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.Vertices[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].Location.x != cx || arr[0].Location.y != cy || arr[0].Location.z != cz)) {
                {
                    CombatNavmeshSearchNode tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.usTriangle = arr[0].usTriangle;
                    tmp.Location = arr[0].Location;
                    tmp.fDistance = arr[0].fDistance;
                    tmp.usUserData = arr[0].usUserData;
                    tmp.ucGoalIndex = arr[0].ucGoalIndex;
                    tmp.Flags = arr[0].Flags;
                    BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(p178, 0, &tmp);
                }
                {
                    Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.iEdgeIndex = 0xffff;
                    BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(linkArray, 0, &tmp2);
                }
                BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, p178->data_ptr());
                idx = 1;
            }
            CombatNavmeshSearchNode* elem = &p178->data_ptr()[idx];
            elem->Location.x = cx;
            elem->Location.y = cy;
            elem->Location.z = cz;
            BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, elem);
        }
    }
    return eresult;
}

template int CombatNavmeshSearchTunnel<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>::UpdateSearchTunnel();
}   // namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicySearch

// @f4 0x1411b89b0  game/ai/combat/CombatTunnelPath.inl:103
namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicySearchWander {
extern "C" {
int CombatNavmeshSearchT_Search_CombatPathingGoalPolicySearchWander(void* self);
}


struct BSNavmeshTriangle {
    uint16_t Vertices[3];
    uint16_t pad[9];
};

struct BSNavmesh {
    uint8_t pad00[0x10];
    NiPoint3* Vertices_pBuffer;
    uint8_t pad18[0x10];
    BSNavmeshTriangle* Triangles_pBuffer;
};

struct CombatNavmeshSearchNode {
    BSNavmesh* mesh;
    uint16_t usTriangle;
    uint16_t pad0a;
    uint32_t pad0c;
    NiPoint3 Location;
    float f1c;
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    uint8_t Flags;
};

struct Item24 {
    BSNavmesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t iEdgeIndex;
    uint32_t pad14;
};

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(Array<CombatNavmeshSearchNode>* arr, uint32_t idx, const CombatNavmeshSearchNode* item);
void BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(Array<Item24>* arr, uint32_t idx, const Item24* item);
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(void* arr1a8, CombatNavmeshSearchNode* item);
}

template <class T0, class T1>
struct CombatNavmeshSearchTunnel {
    uint8_t pad000[0x178];
    Array<CombatNavmeshSearchNode> a178;
    Array<Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x5c];
    uint8_t bTunneled;
    int UpdateSearchTunnel();
};

static inline uint32_t Find(Array<Item24>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel<T0, T1>::UpdateSearchTunnel() {
    int eresult = CombatNavmeshSearchT_Search_CombatPathingGoalPolicySearchWander(this);
    if (this->bTunneled) {
        Array<Item24>* linkArray = &this->a190;
        Array<CombatNavmeshSearchNode>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = Find(linkArray, 0xffff);
        if (idx < (uint32_t)-1) {
            CombatNavmeshSearchNode* arr = p178->data_ptr();
            BSNavmesh* mesh = arr[idx].mesh;
            const BSNavmeshTriangle& tri = mesh->Triangles_pBuffer[arr[idx].usTriangle];
            const NiPoint3* verts = mesh->Vertices_pBuffer;
            NiPoint3 s = verts[tri.Vertices[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.Vertices[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].Location.x != cx || arr[0].Location.y != cy || arr[0].Location.z != cz)) {
                {
                    CombatNavmeshSearchNode tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.usTriangle = arr[0].usTriangle;
                    tmp.Location = arr[0].Location;
                    tmp.fDistance = arr[0].fDistance;
                    tmp.usUserData = arr[0].usUserData;
                    tmp.ucGoalIndex = arr[0].ucGoalIndex;
                    tmp.Flags = arr[0].Flags;
                    BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(p178, 0, &tmp);
                }
                {
                    Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.iEdgeIndex = 0xffff;
                    BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(linkArray, 0, &tmp2);
                }
                BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, p178->data_ptr());
                idx = 1;
            }
            CombatNavmeshSearchNode* elem = &p178->data_ptr()[idx];
            elem->Location.x = cx;
            elem->Location.y = cy;
            elem->Location.z = cz;
            BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, elem);
        }
    }
    return eresult;
}

template int CombatNavmeshSearchTunnel<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>::UpdateSearchTunnel();
}   // namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicySearchWander
