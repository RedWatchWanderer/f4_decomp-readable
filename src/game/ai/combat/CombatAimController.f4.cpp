// Functions of game/ai/combat/CombatAimController in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "BSHandleRefObject.h"
#include "Actor.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <stdlib.h>
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "AITimer.h"
#include "TESObjectREFR.h"

// @f4 0x140fef110
namespace ns_CombatAimController_ctor {
extern volatile long NiRefObject_ms_uiObjects;

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) { }
    float x, y, z;
};

extern NiPoint3 NiPoint3_ZERO;

class AITimer
{
public:
    AITimer() : fStart(-3.402823466e+38F), fEnd(-3.402823466e+38F) { }
    float fStart;
    float fEnd;
};

class CombatAimController;

class CombatController
{
public:
    void AddAimController(CombatAimController* apController);
};

class __declspec(novtable) CombatAimControllerBase : public NiRefObject
{
};

class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY { PRIORITY_0 };

    CombatAimController(CombatController* apCombatController, PRIORITY aePriority);
    virtual ~CombatAimController();

    CombatController* pCombatController;
    NiPoint3 AimLocation;
    unsigned int hTarget;
    PRIORITY ePriority;
    PRIORITY eCurrentPriority;
    unsigned int uiOwnerID;
    int Flags;
    AITimer UpdateTimer;
};

// src: PC_PDB_2019 0x140fef110
CombatAimController::CombatAimController(CombatController* apCombatController, PRIORITY aePriority)
    : pCombatController(apCombatController), AimLocation(NiPoint3_ZERO), hTarget(0), ePriority(aePriority),
      eCurrentPriority(aePriority), uiOwnerID(0), Flags(0)
{
    if (pCombatController) {
        pCombatController->AddAimController(this);
    }
}
}   // namespace ns_CombatAimController_ctor

// @f4 0x140fef1b0
namespace ns_CombatAimController_ctor_NiPoint3 {
extern volatile long NiRefObject_ms_uiObjects;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float AITimer_fTimer;

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;        // 0x08
};

struct Point3 { float x, y, z; };
void CombatController_AddAimController(void* owner, void* self);

// src: RTTI (vtable ??_7CombatAimController@@6B@)
class CombatAimController : public NiRefObject
{
public:
    CombatAimController(void* owner, uint32_t time, const Point3* target);
    virtual ~CombatAimController() throw();

    void* owner;           // 0x10
    float aim[3];          // 0x18
    uint32_t v24;
    uint32_t timeA;        // 0x28
    uint32_t timeB;        // 0x2c
    uint32_t v30[2];       // 0x30, flags at 0x34
    float limitA;          // 0x38
    float limitB;          // 0x3c
};

CombatAimController::CombatAimController(void* o, uint32_t time, const Point3* target)
{
    owner = o;
    aim[0] = NiPoint3_ZERO;
    aim[1] = NiPoint3_ZERO_y;
    aim[2] = NiPoint3_ZERO_z;
    v24 = 0;
    timeA = time;
    timeB = time;
    v30[0] = v30[1] = 0;
    limitA = -3.402823466e+38f;
    limitB = -3.402823466e+38f;
    if (owner)
        CombatController_AddAimController(owner, this);
    aim[0] = target->x;
    aim[1] = target->y;
    aim[2] = target->z;
    limitA = AITimer_fTimer;
    limitB = 0;
    v30[1] |= 1;
}
}   // namespace ns_CombatAimController_ctor_NiPoint3

// @f4 0x140fef920
namespace ns_CombatAimController_IsTargetKnown {
struct HandleBase {
  virtual ~HandleBase();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
class TESObjectREFR {
public:
  char formData[0x20];
  HandleBase handle;
};
class NiPoint3;
enum DETECTION_PRIORITY { DETECTION_PRIORITY_LOW = 0, DETECTION_PRIORITY_HIGH = 3 };
class Actor : public TESObjectREFR {
public:
  bool Request360LOS(Actor *apTarget, DETECTION_PRIORITY aePriority);
};
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const unsigned &, Actor *&);
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource() : direct(0), handle(0) {}
  ActorSource(const ActorSource &s) : direct(s.direct), handle(s.handle) {}
  ActorSource(Actor *a, const ActorHandle &h)
      : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};

struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle.value, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float x, float y, float z) {
    this->x = x;
    this->z = z;
    this->y = y;
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class CombatTargetPtrProxy {
public:
  ActorSource attacker;
  TESObjectREFR *reference;
  unsigned referenceHandle;
};
class CombatTargetPtr {
public:
  TESObjectREFR *held, *ref;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &);
  ~CombatTargetPtr() {
    if (held)
      held->handle.release();
  }
};
class CombatGroup {
public:
  float GetTargetLastKnownTime(Actor *apTarget) const;
};
struct TargetInfo {
  char infoData[0x22];
  bool bKnown;
  bool bSuspected;
  bool bSeen;
};
struct CombatController {
  char controllerData[0x40];
  CombatGroup *pCombatGroup;
  TargetInfo *pTargetInfo;
  char moreData[0x18];
  unsigned hAttacker;
  unsigned hTarget;
  char targetData[0x108];
  Actor *spCachedAttacker;
};
class CombatAimController {
public:
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  unsigned Flags;
  float UpdateTimer[2];
  CombatTargetPtrProxy GetTarget() const;
  ActorSource GetAttacker() const {
    return pCombatController
               ? ActorSource(pCombatController->spCachedAttacker,
                             ActorHandle(pCombatController->hAttacker))
               : ActorSource();
  }
  bool IsTargetKnown(float afTime) const;
};
// src: PC_PDB_2019 0x140fef920
bool CombatAimController::IsTargetKnown(float afTime) const {
  bool known;
  CombatTargetPtr sptarget(GetTarget());
  if (sptarget.ref && (!hTarget || (pCombatController && pCombatController->hTarget == hTarget))) {
    TargetInfo *info = pCombatController->pTargetInfo;
    known = !info->bSeen && (info->bKnown || !(pCombatController->pCombatGroup->GetTargetLastKnownTime(sptarget.pActor) >= afTime));
  } else {
    ActorRef spattacker(GetAttacker());
    Actor *held = spattacker.held;
    Actor *attacker = spattacker.actor;
    if (attacker && sptarget.ref && sptarget.pActor)
      known = attacker->Request360LOS(sptarget.pActor, DETECTION_PRIORITY_HIGH);
    else
      known = true;
    if (held)
      held->handle.release();
  }
  return known;
}
}   // namespace ns_CombatAimController_IsTargetKnown

// @f4 0x140fefad0
namespace ns_CombatAimController_IsTargetSuspected {
struct HandleBase {
  virtual ~HandleBase();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
class TESObjectREFR {
public:
  char formData[0x20];
  HandleBase handle;
};
class NiPoint3;
enum DETECTION_PRIORITY { DETECTION_PRIORITY_LOW = 0, DETECTION_PRIORITY_HIGH = 3 };
class Actor : public TESObjectREFR {
public:
  bool Request360LOS(Actor *apTarget, DETECTION_PRIORITY aePriority);
};
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const unsigned &, Actor *&);
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource() : direct(0), handle(0) {}
  ActorSource(const ActorSource &s) : direct(s.direct), handle(s.handle) {}
  ActorSource(Actor *a, const ActorHandle &h)
      : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};

struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle.value, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float x, float y, float z) {
    this->x = x;
    this->z = z;
    this->y = y;
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class CombatTargetPtrProxy {
public:
  ActorSource attacker;
  TESObjectREFR *reference;
  unsigned referenceHandle;
};
class CombatTargetPtr {
public:
  TESObjectREFR *held, *ref;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &);
  ~CombatTargetPtr() {
    if (held)
      held->handle.release();
  }
};
class CombatGroup {
public:
  float GetTargetLastSuspectedTime(Actor *apTarget) const;
};
struct TargetInfo {
  char infoData[0x23];
  bool bSuspected;
  bool bSeen;
};
struct CombatController {
  char controllerData[0x40];
  CombatGroup *pCombatGroup;
  TargetInfo *pTargetInfo;
  char moreData[0x18];
  unsigned hAttacker;
  unsigned hTarget;
  char targetData[0x108];
  Actor *spCachedAttacker;
};
class CombatAimController {
public:
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  unsigned Flags;
  float UpdateTimer[2];
  CombatTargetPtrProxy GetTarget() const;
  ActorSource GetAttacker() const {
    return pCombatController
               ? ActorSource(pCombatController->spCachedAttacker,
                             ActorHandle(pCombatController->hAttacker))
               : ActorSource();
  }
  bool IsTargetSuspected(float afTime) const;
};
// src: PC_PDB_2019 0x140fefad0
bool CombatAimController::IsTargetSuspected(float afTime) const {
  bool suspected;
  CombatTargetPtr sptarget(GetTarget());
  if (sptarget.ref && (!hTarget || (pCombatController && pCombatController->hTarget == hTarget))) {
    TargetInfo *info = pCombatController->pTargetInfo;
    suspected = !info->bSeen && (info->bSuspected || (afTime > 0.0f && !(pCombatController->pCombatGroup->GetTargetLastSuspectedTime(sptarget.pActor) >= afTime)));
  } else {
    ActorRef spattacker(GetAttacker());
    Actor *held = spattacker.held;
    Actor *attacker = spattacker.actor;
    if (attacker && sptarget.ref && sptarget.pActor)
      suspected = attacker->Request360LOS(sptarget.pActor, DETECTION_PRIORITY_HIGH);
    else
      suspected = true;
    if (held)
      held->handle.release();
  }
  return suspected;
}
}   // namespace ns_CombatAimController_IsTargetSuspected

// @f4 0x140ff0400
namespace ns_CombatAimController_GetTargetLastAttackLocation {
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x, y, z;
};

class TESWorldSpace;

// The default location (origin).
extern const NiPoint3 NiPoint3_ZERO;

class BGSWorldLocation
{
public:
    BGSWorldLocation() : kLocation(NiPoint3_ZERO), pWorldSpace(0) {}

    NiPoint3 kLocation;
    TESWorldSpace* pWorldSpace;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSWorldLocation GetWorldLocation() const;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

class CombatTargetPtrProxy
{
public:
    unsigned char data[0x20];
};

class CombatTargetPtr
{
public:
    CombatTargetPtr(const CombatTargetPtrProxy& arProxy);

    NiPointer<TESObjectREFR> spRef;
    TESObjectREFR* pRef;
    Actor* pActor;
};

class CombatGroup
{
public:
    bool GetTargetLastAttackLocation(Actor* apTarget, BGSWorldLocation& arLocation, float afMaxAge) const;
};

class CombatController
{
public:
    unsigned char pad00[0x40];
    CombatGroup* pCombatGroup;
};

// The maximum age of a remembered attack location.
extern float fCombatAimLastAttackLocationTimeLimit_uValue_str;

class CombatAimController
{
public:
    CombatTargetPtrProxy GetTarget() const;
    bool GetTargetLastAttackLocation(NiPoint3& arLocation) const;

    unsigned char pad00[0x10];
    CombatController* pCombatController;
};

// src: PC_PDB_2019 0x140ff0400
bool CombatAimController::GetTargetLastAttackLocation(NiPoint3& arLocation) const
{
    bool bResult = false;
    BGSWorldLocation location;
    CombatTargetPtr ptarget(GetTarget());
    if (ptarget.pRef) {
        if (ptarget.pActor) {
            CombatGroup* pGroup = pCombatController->pCombatGroup;
            if (!pGroup->GetTargetLastAttackLocation(ptarget.pActor, location, fCombatAimLastAttackLocationTimeLimit_uValue_str))
                return bResult;
        } else {
            location = ptarget.pRef->GetWorldLocation();
        }
        arLocation = location.kLocation;
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_CombatAimController_GetTargetLastAttackLocation

// @f4 0x140ff0530
namespace ns_CombatAimController_GetTargetLastKnownLocation {
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;  // 0x00
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int m_uiHandle;  // 0x00
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
};

extern const NiPoint3 NiPoint3_ZERO;
extern const float fCombatAimLastKnownLocationTimeLimit_uValue_str;

class BGSWorldLocation
{
public:
    BGSWorldLocation() : kLocation(NiPoint3_ZERO), pUnknown10(0) {}

    NiPoint3 kLocation;  // 0x00
    void* pUnknown10;    // 0x10 meaning unknown
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t uiUnknown08;  // 0x08 meaning unknown
    uint64_t uiUnknown10;  // 0x10 meaning unknown
    uint64_t uiUnknown18;  // 0x18 meaning unknown
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSWorldLocation GetWorldLocation() const;
};

// Built by CombatAimController::GetTarget; CombatTargetPtr's constructor reads it.
class CombatTargetPtrProxy
{
public:
    void* pUnknown00;      // 0x00 meaning unknown
    uint32_t uiHandle;     // 0x08 target handle (name is a guess)
    void* pUnknown10;      // 0x10 meaning unknown
    uint32_t uiUnknown18;  // 0x18 meaning unknown
};

// Field names are guesses: the constructor sets both raw pointers from the resolved target.
class CombatTargetPtr
{
public:
    CombatTargetPtr(const CombatTargetPtrProxy& arProxy);

    NiPointer<TESObjectREFR> spTargetRef;  // 0x00
    TESObjectREFR* pTargetRef;             // 0x08
    Actor* pTargetActor;                   // 0x10
};

class CombatGroup
{
public:
    bool GetTargetLastKnownLocation(Actor* apTarget, BGSWorldLocation& arLocation, float afMaxAge) const;
};

class CombatState
{
public:
    bool GetTargetLastKnownLocation(NiPoint3& arLocation) const;
};

class CombatController
{
public:
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }
    CombatState* GetCombatState() const { return pCombatState; }

    uint64_t uiUnknown00;                           // 0x00 meaning unknown
    uint64_t uiUnknown08;                           // 0x08 meaning unknown
    uint64_t uiUnknown10;                           // 0x10 meaning unknown
    uint64_t uiUnknown18;                           // 0x18 meaning unknown
    uint64_t uiUnknown20;                           // 0x20 meaning unknown
    uint64_t uiUnknown28;                           // 0x28 meaning unknown
    uint64_t uiUnknown30;                           // 0x30 meaning unknown
    uint64_t uiUnknown38;                           // 0x38 meaning unknown
    CombatGroup* pCombatGroup;                      // 0x40
    CombatState* pCombatState;                      // 0x48
    uint64_t uiUnknown50;                           // 0x50 meaning unknown
    uint64_t uiUnknown58;                           // 0x58 meaning unknown
    uint64_t uiUnknown60;                           // 0x60 meaning unknown
    uint32_t uiUnknown68;                           // 0x68 meaning unknown
    BSPointerHandle<TESObjectREFR> hTarget;         // 0x6C (name is a guess)
};

class CombatAimControllerBase
{
public:
    virtual ~CombatAimControllerBase();

    uint32_t uiUnknown08;                           // 0x08 meaning unknown
};

class CombatAimController : public CombatAimControllerBase
{
public:
    CombatTargetPtrProxy GetTarget() const;
    bool GetTargetLastKnownLocation(NiPoint3& arLocation) const;

    CombatController* pCombatController;            // 0x10
    NiPoint3 AimLocation;                           // 0x18
    BSPointerHandle<TESObjectREFR> hTarget;         // 0x24
};

// src: PC_PDB_2019 0x140ff0530
bool CombatAimController::GetTargetLastKnownLocation(NiPoint3& arLocation) const
{
    bool bFound = false;
    if (hTarget.m_uiHandle && !(pCombatController && pCombatController->hTarget.m_uiHandle == hTarget.m_uiHandle))
    {
        BGSWorldLocation lastKnownLocation;
        CombatTargetPtr sptarget(GetTarget());
        if (sptarget.pTargetRef)
        {
            if (sptarget.pTargetActor)
            {
                if (pCombatController->GetCombatGroup()->GetTargetLastKnownLocation(sptarget.pTargetActor,
                                                                                         lastKnownLocation,
                                                                                         fCombatAimLastKnownLocationTimeLimit_uValue_str))
                    bFound = true;
            }
            else
            {
                lastKnownLocation = sptarget.pTargetRef->GetWorldLocation();
                bFound = true;
            }

            if (bFound)
                arLocation = lastKnownLocation.kLocation;
        }
    }
    else
    {
        bFound = pCombatController->GetCombatState()->GetTargetLastKnownLocation(arLocation);
    }
    return bFound;
}
}   // namespace ns_CombatAimController_GetTargetLastKnownLocation

// @f4 0x140ff0690
namespace ns_CombatAimController_GetTargetLastSuspectedLocation {
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;  // 0x00
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int m_uiHandle;  // 0x00
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
};

extern const NiPoint3 NiPoint3_ZERO;
extern const float fCombatAimLastKnownLocationTimeLimit_uValue_str;

class BGSWorldLocation
{
public:
    BGSWorldLocation() : kLocation(NiPoint3_ZERO), pUnknown10(0) {}

    NiPoint3 kLocation;  // 0x00
    void* pUnknown10;    // 0x10 meaning unknown
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t uiUnknown08;  // 0x08 meaning unknown
    uint64_t uiUnknown10;  // 0x10 meaning unknown
    uint64_t uiUnknown18;  // 0x18 meaning unknown
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSWorldLocation GetWorldLocation() const;
};

// Built by CombatAimController::GetTarget; CombatTargetPtr's constructor reads it.
class CombatTargetPtrProxy
{
public:
    void* pUnknown00;      // 0x00 meaning unknown
    uint32_t uiHandle;     // 0x08 target handle (name is a guess)
    void* pUnknown10;      // 0x10 meaning unknown
    uint32_t uiUnknown18;  // 0x18 meaning unknown
};

// Field names are guesses: the constructor sets both raw pointers from the resolved target.
class CombatTargetPtr
{
public:
    CombatTargetPtr(const CombatTargetPtrProxy& arProxy);

    NiPointer<TESObjectREFR> spTargetRef;  // 0x00
    TESObjectREFR* pTargetRef;             // 0x08
    Actor* pTargetActor;                   // 0x10
};

class CombatGroup
{
public:
    bool GetTargetLastSuspectedLocation(Actor* apTarget, BGSWorldLocation& arLocation, float afMaxAge) const;
};

class CombatState
{
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;
};

class CombatController
{
public:
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }
    CombatState* GetCombatState() const { return pCombatState; }

    uint64_t uiUnknown00;                           // 0x00 meaning unknown
    uint64_t uiUnknown08;                           // 0x08 meaning unknown
    uint64_t uiUnknown10;                           // 0x10 meaning unknown
    uint64_t uiUnknown18;                           // 0x18 meaning unknown
    uint64_t uiUnknown20;                           // 0x20 meaning unknown
    uint64_t uiUnknown28;                           // 0x28 meaning unknown
    uint64_t uiUnknown30;                           // 0x30 meaning unknown
    uint64_t uiUnknown38;                           // 0x38 meaning unknown
    CombatGroup* pCombatGroup;                      // 0x40
    CombatState* pCombatState;                      // 0x48
    uint64_t uiUnknown50;                           // 0x50 meaning unknown
    uint64_t uiUnknown58;                           // 0x58 meaning unknown
    uint64_t uiUnknown60;                           // 0x60 meaning unknown
    uint32_t uiUnknown68;                           // 0x68 meaning unknown
    BSPointerHandle<TESObjectREFR> hTarget;         // 0x6C (name is a guess)
};

class CombatAimControllerBase
{
public:
    virtual ~CombatAimControllerBase();

    uint32_t uiUnknown08;                           // 0x08 meaning unknown
};

class CombatAimController : public CombatAimControllerBase
{
public:
    CombatTargetPtrProxy GetTarget() const;
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;

    CombatController* pCombatController;            // 0x10
    NiPoint3 AimLocation;                           // 0x18
    BSPointerHandle<TESObjectREFR> hTarget;         // 0x24
};

// src: PC_PDB_2019 0x140ff0690
bool CombatAimController::GetTargetLastSuspectedLocation(NiPoint3& arLocation) const
{
    bool bFound = false;
    if (hTarget.m_uiHandle && !(pCombatController && pCombatController->hTarget.m_uiHandle == hTarget.m_uiHandle))
    {
        BGSWorldLocation lastSuspectedLocation;
        CombatTargetPtr sptarget(GetTarget());
        if (sptarget.pTargetRef)
        {
            if (sptarget.pTargetActor)
            {
                if (pCombatController->GetCombatGroup()->GetTargetLastSuspectedLocation(sptarget.pTargetActor,
                                                                                         lastSuspectedLocation,
                                                                                         fCombatAimLastKnownLocationTimeLimit_uValue_str))
                    bFound = true;
            }
            else
            {
                lastSuspectedLocation = sptarget.pTargetRef->GetWorldLocation();
                bFound = true;
            }

            if (bFound)
                arLocation = lastSuspectedLocation.kLocation;
        }
    }
    else
    {
        bFound = pCombatController->GetCombatState()->GetTargetLastSuspectedLocation(arLocation);
    }
    return bFound;
}
}   // namespace ns_CombatAimController_GetTargetLastSuspectedLocation

// @f4 0x140ff07f0
namespace ns_CombatAimController_GetTargetLastDetectedEventLocation {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : m_uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    bool operator!=(const BSUntypedPointerHandle& arHandle) const { return m_uiHandle != arHandle.m_uiHandle; }

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& arPt) : x(arPt.x), y(arPt.y), z(arPt.z) {}
    NiPoint3& operator=(const NiPoint3& arPt) {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO (bss).
extern const NiPoint3 NiPoint3_ZERO;

class TESWorldSpace;

class BGSWorldLocation {
public:
    BGSWorldLocation() : kLocation(NiPoint3_ZERO), pWorldSpace(nullptr) {}

    NiPoint3 kLocation;
    TESWorldSpace* pWorldSpace;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BGSWorldLocation GetWorldLocation() const;
};

class CombatGroup {
public:
    bool GetTargetLastDetectedEventLocation(Actor& arTarget, BGSWorldLocation& arLocation, float afMaxAge) const;
};

class CombatController {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }

    CombatGroup* pCombatGroup;        // +0x40
};

class CombatTargetPtrProxy {
public:
    TESObjectREFR* pRef;
    Actor* pActor;
    ObjectRefHandle hHandle;
    void* pUnknown18;
};

class CombatTargetPtr {
public:
    CombatTargetPtr(const CombatTargetPtrProxy& arProxy);

    NiPointer<TESObjectREFR> spRef;
    TESObjectREFR* pRef;
    Actor* pActor;
};

class CombatAimControllerBase {
public:
    virtual ~CombatAimControllerBase();

    void* pUnknown08;
};

class CombatAimController : public CombatAimControllerBase {
public:
    CombatTargetPtrProxy GetTarget() const;
    bool GetTargetLastDetectedEventLocation(NiPoint3& arLocation) const;

    CombatController* pCombatController;   // +0x10
};

// src: PC_PDB_2019 0x140ff07f0
bool CombatAimController::GetTargetLastDetectedEventLocation(NiPoint3& arLocation) const
{
    bool bResult = false;
    BGSWorldLocation lastDetectedEventLocation;
    CombatTargetPtr sptarget(GetTarget());
    if (sptarget.pRef) {
        bool bFound;
        if (sptarget.pActor) {
            bFound = pCombatController->GetCombatGroup()->GetTargetLastDetectedEventLocation(*sptarget.pActor, lastDetectedEventLocation, 10.0f);
        } else {
            lastDetectedEventLocation = sptarget.pRef->GetWorldLocation();
            bFound = true;
        }
        if (bFound) {
            arLocation = lastDetectedEventLocation.kLocation;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_CombatAimController_GetTargetLastDetectedEventLocation

// @f4 0x140ff0920
namespace ns_CombatAimController_GetTargetDistanceSquared {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
class TESForm
{
public:
    virtual ~TESForm();

    void* SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

// Only the members this function needs.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy() : pPointer(0) {}
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

class CombatController;
class CombatArea;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table types cut down to the two template arguments this layout needs (the real traits take more).
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>,
                             BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> >
{
    BSTScatterTableEntry<Key, Value>* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class BSFixedString;
class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class CombatBehaviorTree;

class AITimer
{
public:
    float fStartTime, fDuration;  // names inferred
};

class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates;  // name and value type inferred
    BSSpinLock Lock;            // name inferred
    unsigned int uiUnknown38;  // meaning unknown
    unsigned int uiUnknown3C;  // meaning unknown
};

enum COMBAT_STANCE : unsigned int;

class CombatController : public CombatEventSource
{
public:
    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    BSTArray<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject> > CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

// Built by CombatAimController::GetTarget; CombatTargetPtr's constructor reads it.
class CombatTargetPtrProxy
{
public:
    void* pUnknown00;      // 0x00 meaning unknown
    uint32_t uiHandle;     // 0x08 target handle (name is a guess)
    void* pUnknown10;      // 0x10 meaning unknown
    uint32_t uiUnknown18;  // 0x18 meaning unknown
};

// Field names are guesses: the constructor sets both raw pointers from the resolved target.
class CombatTargetPtr
{
public:
    CombatTargetPtr(const CombatTargetPtrProxy& arProxy);

    NiPointer<TESObjectREFR> spTargetRef;  // 0x00
    TESObjectREFR* pTargetRef;             // 0x08
    Actor* pTargetActor;                   // 0x10
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
};

class CombatAimControllerBase
{
public:
    virtual ~CombatAimControllerBase();

    uint32_t uiUnknown08;  // meaning unknown
};

class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY : int {};

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return pCombatController
            ? CombatHandlePtrProxy<Actor>(pCombatController->spCachedAttacker, pCombatController->hAttacker)
            : CombatHandlePtrProxy<Actor>();
    }
    CombatTargetPtrProxy GetTarget() const;
    float GetTargetDistanceSquared() const;

    CombatController* pCombatController;     // +0x10
    NiPoint3 AimLocation;                    // +0x18
    BSPointerHandle<TESObjectREFR> hTarget;  // +0x24
    PRIORITY ePriority;                      // +0x28
    PRIORITY eCurrentPriority;               // +0x2C
    unsigned int uiOwnerID;                  // +0x30
    CombatFlagsT<int> Flags;                 // +0x34
    AITimer UpdateTimer;                     // +0x38
};

// src: PC_PDB_2019 0x140ff0920
float CombatAimController::GetTargetDistanceSquared() const
{
    CombatHandlePtr<Actor> spattacker(GetAttacker());
    CombatTargetPtr sptarget(GetTarget());
    if (spattacker.pPointer && sptarget.pTargetRef)
        return CombatUtilities::CalculateDistanceSquared(spattacker.pPointer, sptarget.pTargetRef);
    return 0.0f;
}
}   // namespace ns_CombatAimController_GetTargetDistanceSquared

// @f4 0x140ff1a00
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatProjectileAimController_ctor_CombatController {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSFixedString: the interned string handle; private copy because the shared header has no members yet)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;   // 0x00
};

// The shader data's empty path: a function static built on first use
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;   // 0x00
};

class NiObjectNET : public NiRefObject
{
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;   // 0x10
};

class NiAVObject : public NiObjectNET
{
};

class NiPoint2
{
public:
    float x;   // 0x00
    float y;   // 0x04
};

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO
extern const NiPoint2 NiPoint2_ZERO;   // NiPoint2::ZERO

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;   // the invalid actor handle

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    // Q14: declared noalias, standing in for the link-time knowledge that the handle manager keeps no pointer to the smart pointer
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// A combat actor: the controller's cached pointer, or its handle when nothing is cached
struct CombatActorReference
{
    CombatActorReference() : pActor(0) { hActor.iBits = 0; }
    CombatActorReference(const CombatActorReference& arOther) : pActor(arOther.pActor), hActor(arOther.hActor) {}
    CombatActorReference(Actor* apActor, ActorHandle ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;        // 0x00
    ActorHandle hActor;   // 0x08
};

// The actor a combat actor reference resolves to, held while in use
class CombatActorPointer : public NiPointer<Actor>
{
public:
    CombatActorPointer(CombatActorReference akReference)
    {
        if (akReference.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(akReference.hActor, *this);
            pActor = m_pObject;
        }
        else
            pActor = akReference.pActor;
    }
    operator Actor*() const { return pActor; }

    Actor* pActor;   // 0x08
};

// src: PC_PDB_2019 (CombatController: the attacker's handle at 0x68 and its cached pointer at 0x178)
class CombatController
{
public:
    CombatActorReference GetAttacker() const { return CombatActorReference(spCachedAttacker.m_pObject, hAttacker); }

    void* pUnk00;   // 0x00
    void* pUnk08;   // 0x08
    void* pUnk10;   // 0x10
    void* pUnk18;   // 0x18
    void* pUnk20;   // 0x20
    void* pUnk28;   // 0x28
    void* pUnk30;   // 0x30
    void* pUnk38;   // 0x38
    void* pUnk40;   // 0x40
    void* pUnk48;   // 0x48
    void* pUnk50;   // 0x50
    void* pUnk58;   // 0x58
    void* pUnk60;   // 0x60
    ActorHandle hAttacker;   // 0x68
    ActorHandle hTarget;     // 0x6c
    void* pUnk70;   // 0x70
    void* pUnk78;   // 0x78
    void* pUnk80;   // 0x80
    void* pUnk88;   // 0x88
    void* pUnk90;   // 0x90
    void* pUnk98;   // 0x98
    void* pUnka0;   // 0xa0
    void* pUnka8;   // 0xa8
    void* pUnkb0;   // 0xb0
    void* pUnkb8;   // 0xb8
    void* pUnkc0;   // 0xc0
    void* pUnkc8;   // 0xc8
    void* pUnkd0;   // 0xd0
    void* pUnkd8;   // 0xd8
    void* pUnke0;   // 0xe0
    void* pUnke8;   // 0xe8
    void* pUnkf0;   // 0xf0
    void* pUnkf8;   // 0xf8
    void* pUnk100;   // 0x100
    void* pUnk108;   // 0x108
    void* pUnk110;   // 0x110
    void* pUnk118;   // 0x118
    void* pUnk120;   // 0x120
    void* pUnk128;   // 0x128
    void* pUnk130;   // 0x130
    void* pUnk138;   // 0x138
    void* pUnk140;   // 0x140
    void* pUnk148;   // 0x148
    void* pUnk150;   // 0x150
    void* pUnk158;   // 0x158
    void* pUnk160;   // 0x160
    void* pUnk168;   // 0x168
    void* pUnk170;   // 0x170
    NiPointer<Actor> spCachedAttacker;   // 0x178
};

// src: PC_PDB_2019 (CombatAimController: the base of the aim controllers, 0x40 bytes)
class CombatAimController
{
public:
    enum PRIORITY
    {
        kPriority_Low
    };

    CombatAimController(CombatController* apCombatController, PRIORITY aePriority);
    virtual ~CombatAimController();

    CombatActorReference GetAttacker() const
    {
        return pCombatController ? pCombatController->GetAttacker() : CombatActorReference();
    }

    void* pUnk08;                         // 0x08
    CombatController* pCombatController;  // 0x10
    void* pUnk18;                         // 0x18
    void* pUnk20;                         // 0x20
    void* pUnk28;                         // 0x28
    unsigned int uiUnk30;                 // 0x30
    unsigned int uiFlags;                 // 0x34
    void* pUnk38;                         // 0x38
};

struct CombatRange
{
    CombatRange(float afMinRange, float afMaxRange) : fMinRange(afMinRange), fMaxRange(afMaxRange) {}

    float fMinRange;   // 0x00
    float fMaxRange;   // 0x04
};

class MagicItem : public TESForm
{
public:
    int GetLargestArea() const;
};

// The explosion a projectile makes: its radius at 0x128
class BGSExplosion
{
public:
    void* pUnk00;   // 0x00
    void* pUnk08;   // 0x08
    void* pUnk10;   // 0x10
    void* pUnk18;   // 0x18
    void* pUnk20;   // 0x20
    void* pUnk28;   // 0x28
    void* pUnk30;   // 0x30
    void* pUnk38;   // 0x38
    void* pUnk40;   // 0x40
    void* pUnk48;   // 0x48
    void* pUnk50;   // 0x50
    void* pUnk58;   // 0x58
    void* pUnk60;   // 0x60
    void* pUnk68;   // 0x68
    void* pUnk70;   // 0x70
    void* pUnk78;   // 0x78
    void* pUnk80;   // 0x80
    void* pUnk88;   // 0x88
    void* pUnk90;   // 0x90
    void* pUnk98;   // 0x98
    void* pUnka0;   // 0xa0
    void* pUnka8;   // 0xa8
    void* pUnkb0;   // 0xb0
    void* pUnkb8;   // 0xb8
    void* pUnkc0;   // 0xc0
    void* pUnkc8;   // 0xc8
    void* pUnkd0;   // 0xd0
    void* pUnkd8;   // 0xd8
    void* pUnke0;   // 0xe0
    void* pUnke8;   // 0xe8
    void* pUnkf0;   // 0xf0
    void* pUnkf8;   // 0xf8
    void* pUnk100;   // 0x100
    void* pUnk108;   // 0x108
    void* pUnk110;   // 0x110
    void* pUnk118;   // 0x118
    void* pUnk120;   // 0x120
    float fRadius;   // 0x128
};

// src: PC_PDB_2019 (BGSProjectile: its data at 0xc0, the explosion at 0xe8)
class BGSProjectile
{
public:
    void* pUnk00;   // 0x00
    void* pUnk08;   // 0x08
    void* pUnk10;   // 0x10
    void* pUnk18;   // 0x18
    void* pUnk20;   // 0x20
    void* pUnk28;   // 0x28
    void* pUnk30;   // 0x30
    void* pUnk38;   // 0x38
    void* pUnk40;   // 0x40
    void* pUnk48;   // 0x48
    void* pUnk50;   // 0x50
    void* pUnk58;   // 0x58
    void* pUnk60;   // 0x60
    void* pUnk68;   // 0x68
    void* pUnk70;   // 0x70
    void* pUnk78;   // 0x78
    void* pUnk80;   // 0x80
    void* pUnk88;   // 0x88
    void* pUnk90;   // 0x90
    void* pUnk98;   // 0x98
    void* pUnka0;   // 0xa0
    void* pUnka8;   // 0xa8
    void* pUnkb0;   // 0xb0
    void* pUnkb8;   // 0xb8
    void* pUnkc0;   // 0xc0
    void* pUnkc8;   // 0xc8
    void* pUnkd0;   // 0xd0
    void* pUnkd8;   // 0xd8
    void* pUnke0;   // 0xe0
    BGSExplosion* pExplosionType;   // 0xe8
};

// The weapon form: its enchantment at 0xd0
class TESObjectWEAP : public TESForm
{
public:
    void* pUnk20;   // 0x20
    void* pUnk28;   // 0x28
    void* pUnk30;   // 0x30
    void* pUnk38;   // 0x38
    void* pUnk40;   // 0x40
    void* pUnk48;   // 0x48
    void* pUnk50;   // 0x50
    void* pUnk58;   // 0x58
    void* pUnk60;   // 0x60
    void* pUnk68;   // 0x68
    void* pUnk70;   // 0x70
    void* pUnk78;   // 0x78
    void* pUnk80;   // 0x80
    void* pUnk88;   // 0x88
    void* pUnk90;   // 0x90
    void* pUnk98;   // 0x98
    void* pUnka0;   // 0xa0
    void* pUnka8;   // 0xa8
    void* pUnkb0;   // 0xb0
    void* pUnkb8;   // 0xb8
    void* pUnkc0;   // 0xc0
    void* pUnkc8;   // 0xc8
    MagicItem* pFormEnchanting;   // 0xd0
};

// src: PC_PDB_2019 (BGSObjectInstance: a form and its instance data)
class BGSObjectInstance
{
public:
    TESForm* pObject;       // 0x00
    void* spInstanceData;   // 0x08
};

class CombatUtilities
{
public:
    static float CalculateProjectileSpeed(Actor* apActor, BGSProjectile* apProjectile, const BGSObjectInstance& arItem);
};

extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;
extern SettingT<GameSettingCollection> fCombatRangedDistance;

// A time stamp never set
static const AITimeStamp kNeverTimeStamp = { -FLT_MAX };

// src: PC_PDB_2019 (CombatProjectileAimController: aims a projectile weapon, 0xd0 bytes)
class CombatProjectileAimController : public CombatAimController
{
public:
    CombatProjectileAimController(CombatController* apCombatController, BGSProjectile* apProjectile, const BGSObjectInstance& arItem, NiAVObject* apFireNode, float afMaxRange, CombatAimController::PRIORITY aePriority);
    virtual ~CombatProjectileAimController();

    BGSProjectile* pProjectile;           // 0x40
    float fProjectileSpeed;               // 0x48
    float fProjectileRadius;              // 0x4c
    float fProjectileDelay;               // 0x50
    NiPoint3 AnticipatedLocation;         // 0x54
    NiPoint3 AnticipatedRotation;         // 0x60
    NiPoint2 AnticipatedAimAngles;        // 0x6c
    NiPoint3 AnticipatedFireLocation;     // 0x74
    NiPoint3 TargetLocation;              // 0x80
    NiPoint3 TargetLocationOffset;        // 0x8c
    NiPoint3 AimOffset;                   // 0x98
    float fImpactTime;                    // 0xa4
    float fFireTime;                      // 0xa8
    CombatRange Range;                    // 0xac
    float fAimVariance;                   // 0xb4
    NiPointer<NiAVObject> spFireNode;     // 0xb8
    AITimeStamp fBlockedTimeStamp;        // 0xc0
    BSFixedString FireNodeName;           // 0xc8
};

// src: PC_PDB_2019 0x140ff1a00
CombatProjectileAimController::CombatProjectileAimController(CombatController* apCombatController, BGSProjectile* apProjectile, const BGSObjectInstance& arItem, NiAVObject* apFireNode, float afMaxRange, CombatAimController::PRIORITY aePriority)
    : CombatAimController(apCombatController, aePriority)
    , pProjectile(apProjectile)
    , fProjectileSpeed(FLT_MAX)
    , fProjectileRadius(0.0f)
    , fProjectileDelay(0.0f)
    , AnticipatedLocation(NiPoint3_ZERO)
    , AnticipatedRotation(NiPoint3_ZERO)
    , AnticipatedAimAngles(NiPoint2_ZERO)
    , AnticipatedFireLocation(NiPoint3_ZERO)
    , TargetLocation(NiPoint3_ZERO)
    , TargetLocationOffset(NiPoint3_ZERO)
    , AimOffset(NiPoint3_ZERO)
    , fImpactTime(0.0f)
    , fFireTime(0.0f)
    , Range(0.0f, afMaxRange)
    , fAimVariance(0.0f)
    , spFireNode(apFireNode)
    , fBlockedTimeStamp(kNeverTimeStamp)
{
    if (apProjectile)
    {
        CombatActorPointer spattacker(GetAttacker());
        fProjectileSpeed = CombatUtilities::CalculateProjectileSpeed(spattacker, apProjectile, arItem);
        fProjectileRadius = apProjectile->pExplosionType ? apProjectile->pExplosionType->fRadius : 0.0f;

        MagicItem* pMagicItem = 0;
        if (arItem.pObject->IsMagicItem())
            pMagicItem = static_cast<MagicItem*>(arItem.pObject);
        else if (arItem.pObject->cFormType == 0x2b)
            pMagicItem = static_cast<TESObjectWEAP*>(arItem.pObject)->pFormEnchanting;

        float& rfRadius = fProjectileRadius;
        if (pMagicItem)
        {
            const float fUnitsPerFoot = fMagicUnitsPerFoot.uValue.f;
            const float fArea = static_cast<float>(pMagicItem->GetLargestArea()) * fUnitsPerFoot;
            rfRadius = rfRadius > fArea ? rfRadius : fArea;
        }
    }

    uiFlags |= 0x884;
    if (!(fCombatRangedDistance.uValue.f >= Range.fMaxRange))
        uiFlags |= 8;
    else
        uiFlags &= ~8;

    NiPointer<NiAVObject>& rspFireNode = spFireNode;
    FireNodeName = rspFireNode ? rspFireNode->GetName() : BSShaderDataEmptyPath();
}
}   // namespace ns_CombatProjectileAimController_ctor_CombatController
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140ff1da0
namespace ns_CombatProjectileAimController_Update {
struct HandleBase {
  virtual ~HandleBase();
  virtual void destroy();
  volatile long count;
  void destroyNow() throw() { destroy(); }
  void release() throw() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroyNow();
  }
};
class TESObjectREFR {
public:
  char formData[0x20];
  HandleBase handle;
};
class Actor;
struct ActorSource {
  Actor *direct;
  unsigned handle;
};
class CombatTargetPtrProxy {
public:
  ActorSource attacker;
  TESObjectREFR *reference;
  unsigned referenceHandle;
};
class CombatTargetPtr {
public:
  TESObjectREFR *held, *ref;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &) throw();
  ~CombatTargetPtr() throw() {
    if (held)
      held->handle.release();
  }
};
struct CombatFlags {
  unsigned bits;
  bool test(unsigned bit) const throw() { return ((bits >> bit) & 1) != 0; }
  void set(unsigned bit, bool value) throw() {
    if (value)
      bits |= 1u << bit;
    else
      bits &= ~(1u << bit);
  }
};
extern float AITimer_fTimer;
struct AITimeStamp {
  float fTime;
};
class CombatAimController {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  void *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  CombatFlags Flags;
  struct Timer {
    float startTime, targetTime;
    void Start(float time) throw() {
      startTime = AITimer_fTimer;
      targetTime = time;
    }
  } UpdateTimer;
  bool CheckAimNoThrow(float f) throw() { return CheckAim(f); }
  CombatTargetPtrProxy GetTarget() const throw();
  bool HasTargetLOS(float afTime) const throw();
  bool IsTargetSuspected(float afTime) const throw();
  bool IsTargetObstructed() const throw();
  float GetTargetDistanceSquared() const throw();
};
float MapRangeClamped(float, float, float, float, float) throw();
extern float fCombatAimProjectileLOSCheckTime_uValue_str, fCombatAimProjectileUpdateDistanceMin_uValue_str, fCombatAimProjectileUpdateDistanceMax_uValue_str, fCombatAimProjectileUpdateTimeMin_uValue_str,
    fCombatAimProjectileUpdateTimeMax_uValue_str, fCombatAimProjectileBlockedTime_uValue_str, DEG_360_CombatAimController;
extern const float real_ff7fffff;
class CombatProjectileAimController : public CombatAimController {
public:
  virtual void Update();
  char projData[0xc0 - 0x40];
  AITimeStamp fBlockedTimeStamp;

protected:
  void CalculateAimLocation() throw();
  void CalculateSuppressiveFireLocation() throw();
};
// src: PC_PDB_2019 0x140ff1da0
void CombatProjectileAimController::Update() {
  CombatTargetPtr sptarget(GetTarget());
  if (sptarget.ref && (!Flags.test(6) || Flags.test(10))) {
    Flags.set(0, false);
    bool bLOS = HasTargetLOS(Flags.test(12) ? 0.0f : fCombatAimProjectileLOSCheckTime_uValue_str);
    if (!Flags.test(13) && (bLOS || !Flags.test(12))) {
      CalculateAimLocation();
      eCurrentPriority =
          (bLOS || (IsTargetSuspected(0.0f) && !IsTargetObstructed()))
              ? ePriority
              : 0;
    } else
      CalculateSuppressiveFireLocation();
  }
  float fTime = 0.0f;
  if (!Flags.test(6))
    fTime = MapRangeClamped(GetTargetDistanceSquared(),
                          fCombatAimProjectileUpdateDistanceMin_uValue_str * fCombatAimProjectileUpdateDistanceMin_uValue_str,
                          fCombatAimProjectileUpdateDistanceMax_uValue_str * fCombatAimProjectileUpdateDistanceMax_uValue_str, fCombatAimProjectileUpdateTimeMin_uValue_str,
                          fCombatAimProjectileUpdateTimeMax_uValue_str);
  UpdateTimer.Start(fTime);
  if (!Flags.test(5) && !Flags.test(13)) {
    float fStamp = fBlockedTimeStamp.fTime;
    if (fStamp > real_ff7fffff && AITimer_fTimer - fStamp >= fCombatAimProjectileBlockedTime_uValue_str &&
        !CheckAimNoThrow(DEG_360_CombatAimController))
      Flags.set(5, true);
  }
}
}   // namespace ns_CombatProjectileAimController_Update

// @f4 0x140ff2140
namespace ns_CombatProjectileAimController_CheckAim_float {
struct HandleBase {
  virtual ~HandleBase();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
class TESObjectREFR {
public:
  char formData[0x20];
  HandleBase handle;
};
class Actor : public TESObjectREFR {};
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const unsigned &, Actor *&);
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource() : direct(0), handle(0) {}
  ActorSource(const ActorSource &s) : direct(s.direct), handle(s.handle) {}
  ActorSource(Actor *a, const ActorHandle &h)
      : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};

struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle.value, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float x, float y, float z) {
    this->x = x;
    this->z = z;
    this->y = y;
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class CombatTargetPtrProxy {
public:
  ActorSource attacker;
  TESObjectREFR *reference;
  unsigned referenceHandle;
};
class CombatTargetPtr {
public:
  TESObjectREFR *held, *ref;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &);
  ~CombatTargetPtr() {
    if (held)
      held->handle.release();
  }
};
struct CombatController {
  char controllerData[0x68];
  unsigned hAttacker;
  char targetData[0x10c];
  Actor *spCachedAttacker;
};
struct CombatFlags {
  unsigned bits;
  bool test(unsigned bit) const { return ((bits >> bit) & 1) != 0; }
  void set(unsigned bit, bool value) {
    if (value)
      bits |= 1u << bit;
    else
      bits &= ~(1u << bit);
  }
};
class CombatAimController {
public:
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  CombatFlags Flags;
  float UpdateTimer[2];
  CombatTargetPtrProxy GetTarget() const;
  ActorSource GetAttacker() const {
    return pCombatController
               ? ActorSource(pCombatController->spCachedAttacker,
                             ActorHandle(pCombatController->hAttacker))
               : ActorSource();
  }
};
class CombatProjectileAimController : public CombatAimController {
public:
  char projectileData[0x34];
  NiPoint3 AnticipatedFireLocation, TargetLocation, TargetLocationOffset,
      AimOffset;
  char projectileState[0x1c];
  float fBlockedTimeStamp;
  virtual bool CheckAim(float afMaxAngle);
  bool CheckFiringArc(float);
  bool CheckProjectileAim(Actor *, TESObjectREFR *, const NiPoint3 &,
                          const NiPoint3 &, const NiPoint3 &) const;
};
extern const float real_ff7fffff;
extern float AITimer_fTimer;
// src: PC_PDB_2019 0x140ff2140
bool CombatProjectileAimController::CheckAim(float afMaxAngle) {
  bool good = true;
  CombatTargetPtr sptarget(GetTarget());
  if (sptarget.ref && !Flags.test(9)) {
    if (!CheckFiringArc(afMaxAngle))
      good = false;
    else {
      ActorRef spattacker(GetAttacker());
      Actor *held = spattacker.held;
      float x = AimLocation.x;
      NiPoint3 aimLocation =
          Flags.test(6) ? NiPoint3(x, AimLocation.y, AimLocation.z)
                        : NiPoint3(AimOffset.x + x, AimOffset.y + AimLocation.y,
                                   AimOffset.z + AimLocation.z);
      good = CheckProjectileAim(spattacker.actor, sptarget.ref,
                                AnticipatedFireLocation, aimLocation,
                                TargetLocation);
      if (good) {
        Flags.set(5, false);
        fBlockedTimeStamp = -FLT_MAX;
      } else if (!Flags.test(5) && fBlockedTimeStamp <= real_ff7fffff)
        fBlockedTimeStamp = AITimer_fTimer;
      if (held)
        held->handle.release();
    }
  }
  Flags.set(15, !good && !Flags.test(5));
  return good;
}
}   // namespace ns_CombatProjectileAimController_CheckAim_float

// @f4 0x140ff23b0
namespace ns_CombatProjectileAimController_CheckAim_NiPoint3_CombatAimController {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteObject();  // name is a guess (slot 1, called when the count reaches zero)

    unsigned int uiRefCount;  // +08 name is a guess
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteObject();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
class TESForm
{
public:
    virtual ~TESForm();

    void* SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectCELL;

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    float x, y, z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A Angle;     // +00 name guessed
    NiPoint3A Location;  // +10 name guessed
};

// Only the members this function needs; the other bases of TESObjectREFR are not used here.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t uiUnknown30;  // other bases, not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // not used here
    uint64_t uiUnknown48;  // not used here
    uint64_t uiUnknown50;  // not used here
    uint64_t uiUnknown58;  // not used here
    uint64_t uiUnknown60;  // not used here
    uint64_t uiUnknown68;  // not used here
    uint64_t uiUnknown70;  // not used here
    uint64_t uiUnknown78;  // not used here
    uint64_t uiUnknown80;  // not used here
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    TESObjectCELL* pParentCell;  // +B8
    OBJ_REFR data;               // +C0
};

class ActorStance
{
public:
    unsigned char ucStance;          // +00
    unsigned char ucStanceModifier;  // +01
    bool bMirrored;                  // +02
};

class Actor : public TESObjectREFR
{
public:
    ActorStance GetFullStance() const;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy() : pPointer(0) {}
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

class CombatController;
class CombatArea;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table types cut down to the two template arguments this layout needs (the real traits take more).
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>,
                             BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> >
{
    BSTScatterTableEntry<Key, Value>* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class BSFixedString;
class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class CombatBehaviorTree;

class AITimer
{
public:
    float fStartTime, fDuration;  // names inferred
};

class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates;  // name and value type inferred
    BSSpinLock Lock;            // name inferred
    unsigned int uiUnknown38;  // meaning unknown
    unsigned int uiUnknown3C;  // meaning unknown
};

enum COMBAT_STANCE : unsigned int;

class CombatController : public CombatEventSource
{
public:
    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    BSTArray<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject> > CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

class ActorStance;

class CombatAimControllerBase
{
public:
    virtual ~CombatAimControllerBase();
    virtual void UnknownVirtual08();  // placeholder, not used here
    virtual void UnknownVirtual10();  // placeholder, not used here
    virtual void UnknownVirtual18();  // placeholder (SaveGame), not used here
    virtual void UnknownVirtual20();  // placeholder, not used here
    virtual bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation, TESObjectREFR& arTarget);
    virtual void UnknownVirtual30();  // placeholder, not used here
    virtual void UnknownVirtual38();  // placeholder, not used here
    virtual bool CheckAim(float afMaxAngle);
    virtual bool CheckAim(const NiPoint3& arLocation);
    virtual bool CheckAim(const NiPoint3& arLocation, const NiPoint3& arTargetLocation);
    virtual bool CheckExactAim(const ActorStance& arStance, const NiPoint3& arLocation, const NiPoint3& arRotation,
                               const NiPoint3& arTargetAimLocation);

    uint32_t uiUnknown08;  // meaning unknown
};

class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY : int {};

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return pCombatController
            ? CombatHandlePtrProxy<Actor>(pCombatController->spCachedAttacker, pCombatController->hAttacker)
            : CombatHandlePtrProxy<Actor>();
    }

    CombatController* pCombatController;     // +0x10
    NiPoint3 AimLocation;                    // +0x18
    BSPointerHandle<TESObjectREFR> hTarget;  // +0x24
    PRIORITY ePriority;                      // +0x28
    PRIORITY eCurrentPriority;               // +0x2C
    unsigned int uiOwnerID;                  // +0x30
    CombatFlagsT<int> Flags;                 // +0x34
    AITimer UpdateTimer;                     // +0x38
};

class BGSProjectile;

class CombatProjectileAimController : public CombatAimController
{
public:
    virtual bool CheckAim(const NiPoint3& arLocation);

    BGSProjectile* pProjectile;        // +0x40
    float fProjectileSpeed;            // +0x48
    float fProjectileRadius;           // +0x4C
    float fProjectileDelay;            // +0x50
    NiPoint3 AnticipatedLocation;      // +0x54
    NiPoint3 AnticipatedRotation;      // +0x60
    float fAnticipatedAimAngleX;       // +0x6C NiPoint2 AnticipatedAimAngles
    float fAnticipatedAimAngleY;       // +0x70
    NiPoint3 AnticipatedFireLocation;  // +0x74
    NiPoint3 TargetLocation;           // +0x80
    NiPoint3 TargetLocationOffset;     // +0x8C
};

// src: PC_PDB_2019 0x140ff23b0
bool CombatProjectileAimController::CheckAim(const NiPoint3& arLocation)
{
    CombatHandlePtr<Actor> spattacker(GetAttacker());
    return CheckExactAim(spattacker.pPointer->GetFullStance(), arLocation, NiPoint3(0.0f, 0.0f, FLT_MAX),
                         TargetLocation);
}
}   // namespace ns_CombatProjectileAimController_CheckAim_NiPoint3_CombatAimController

// @f4 0x140ff24e0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace ns_CombatProjectileAimController_CheckAim_NiPoint3_CombatAimController_2 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
// CombatProjectileAimController::CheckAim(const NiPoint3&, const NiPoint3&)
// Source: disassembly of 0x140ff24e0 and of GetAttacker 0x140ff8fd0; PDB function facts (params arLocation,
// arTargetLocation, local spattacker, unit CombatAimController.obj); PDB class layouts of CombatProjectileAimController,
// CombatAimController, CombatAimControllerBase, CombatObject, CombatController, CombatEventSource, CombatHandlePtrProxy<Actor>,
// ActorStance, BSTHashMap and its scatter table; exe vftable of CombatProjectileAimController (slot 11 = CheckExactAim).

class HandleManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatObjectSaveLoadManager;
class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class TESCombatStyle;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;
class CombatBehaviorTree;
class CombatDelegateBase;
class BGSProjectile;
class NiAVObject;
class NiPoint2 { public: float x; float y; };   // src: PC_PDB_2019 NiPoint2 (x, y)
template<class T0, int V1> class BSTSmallArray;

// src: PC_PDB_2019 NiPointer<Actor>
template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { T* pTemp = m_pObject; if (pTemp) pTemp->DecRefCount(); }
    T* operator->() const { return m_pObject; }   // src: reasoned (the held pointer)
    NiPointer& operator=(T* apObject)   // src: reasoned (count the new object, release the old)
    {
        if (m_pObject != apObject) {
            if (apObject) apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;   // 0x0
};

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry (16 bytes)
struct HandleEntry
{
    unsigned int iHandleEntryBits;          // 0x0
    NiPointer<BSHandleRefObject> spPointer; // 0x8
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (no map name)

// src: PC_PDB_2019 (map) BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer
template<class T, class M> class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T,BSUntypedPointerHandle<21,5> >& aHandle, NiPointer<T>& spSmartPointerOut)   // src: PC_PDB_2019 0x140023870 (params)
    {
        unsigned int uiBits = aHandle.iBits;   // src: reasoned
        if (uiBits) {
            unsigned int uiIndex = uiBits & 0x1fffff;   // src: reasoned (21 index bits)
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];   // src: reasoned
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != (uiBits & 0x3e00000)
                || (static_cast<BSHandleRefObject*>(spSmartPointerOut.m_pObject)->GetRefCount() >> 11) != uiIndex)
                spSmartPointerOut = 0;
        } else {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut.m_pObject != 0;
    }
};

// src: PC_PDB_2019 ActorStance (3 bytes)
class ActorStance
{
public:
    unsigned char ucStance;          // 0x0
    unsigned char ucStanceModifier;  // 0x1
    bool bMirrored;                  // 0x2
};

// Private Actor (Q5 debt: Actor.h has no member functions; only the one this unit calls is declared)
// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR
{
public:
    ActorStance GetFullStance() const;   // exe call target ?GetFullStance@Actor@@QEBA?AVActorStance@@XZ
};

typedef BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > ActorHandle;   // src: reasoned (short name)

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;   // src: reasoned (handle used when the cached pointer is set)

// src: PC_PDB_2019 CombatHandlePtrProxy<Actor> (16 bytes)
template<class T> class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy() : pObject(0) { hObject.iBits = 0; }   // src: reasoned
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T,BSUntypedPointerHandle<21,5> > ahObject)   // src: reasoned
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}
    CombatHandlePtrProxy(const CombatHandlePtrProxy& arOther) : pObject(arOther.pObject), hObject(arOther.hObject) {}   // src: reasoned (member-wise copy)
    T* pObject;   // 0x0
    BSPointerHandle<T,BSUntypedPointerHandle<21,5> > hObject;   // 0x8
};

// src: PC_PDB_2019 CombatHandlePtr<Actor> (16 bytes)
template<class T> class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)   // src: reasoned (the proxy's pointer, or its handle resolved)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T,HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = arProxy.pObject;
        }
    }
    ~CombatHandlePtr() {}   // src: reasoned
    T* operator->() const { return pObject; }   // src: reasoned
    NiPointer<T> spObject;   // 0x0
    T* pObject;              // 0x8
};

// --- scatter table (src: PC_PDB_2019 BSTHashMap / BSTHashMapBase / BSTScatterTable / BSTScatterTableBase / kernel) ---
template<class K, class V> struct BSTScatterTableEntry { K Key; V Value; BSTScatterTableEntry* pNext; };   // src: PC_PDB_2019
template<class K> struct BSTScatterTableDefaultHashPolicy {};
template<class E> struct BSTScatterTableHeapAllocator {};
template<class K, class V> struct BSTScatterTableTraits {};
template<class K, class V> struct BSTHashMapTraits {};
template<class K, class V> class BSTScatterTableKernel : public BSTScatterTableTraits<K, V>, public BSTScatterTableDefaultHashPolicy<K>
{
public:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry<K, V>* pTerminator;
};
template<class K, class V> class BSTScatterTableBase : public BSTScatterTableKernel<K, V>, public BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V> >
{
public:
    BSTScatterTableEntry<K, V>* pTable;
};
template<class K, class V> struct BSTDefaultScatterTable : public BSTScatterTableBase<K, V> {};
template<class K, class V, template<class, class> class S> class BSTHashMap : public BSTHashMapTraits<K, V>, public S<K, V>
{
};

// src: PC_PDB_2019 CombatEventSource (64 bytes)
class CombatEventSource
{
public:
    BSTHashMap<unsigned int, BSTSmallArray<CombatDelegateBase,2>*, BSTDefaultScatterTable> Map;   // 0x0
    BSSpinLock Lock;                    // 0x30
    unsigned int uiRegisteredEvents;    // 0x38
    unsigned int uiModifiedCount;       // 0x3c
};

class CombatAimController;
class CombatObject;
enum COMBAT_STANCE { };   // src: PC_PDB_2019 (enum type)

// src: PC_PDB_2019 CombatController (members up to spCachedAttacker)
class CombatController : public CombatEventSource
{
public:
    CombatGroup* pCombatGroup;                     // 0x40
    CombatState* pCombatState;                     // 0x48
    CombatInventory* pCombatInventory;             // 0x50
    CombatBlackboard* pCombatBlackboard;           // 0x58
    CombatBehaviorController* pBehaviorController; // 0x60
    ActorHandle hAttacker;                         // 0x68
    ActorHandle hTarget;                           // 0x6c
    ActorHandle hLastTarget;                       // 0x70
    COMBAT_STANCE eCurrentStance;                  // 0x74
    COMBAT_STANCE eDesiredStance;                  // 0x78
    TESCombatStyle* pCurrentCombatStyle;           // 0x80
    AITimer UpdateTimer;                           // 0x88
    float fLowMovementDelta;                       // 0x90
    BSTArray<CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;         // 0x98
    CombatAimController* pActiveAimController;     // 0xb0
    CombatAimController* pCurrentAimController;    // 0xb8
    BSTArray<CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;       // 0xc0
    CombatViewController* pActiveViewController;   // 0xd8
    BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;           // 0xe0
    CombatArea* pActiveCombatArea;                 // 0xf8
    BSTArray<CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;       // 0x100
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;                          // 0x118
    CombatTargetSelector* pActiveTargetSelector;   // 0x120
    BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;       // 0x128
    BSTHashMap<BSFixedString, const CombatBehaviorTree*, BSTDefaultScatterTable> BehaviorTreeMap;             // 0x140
    unsigned int uiCacheCount;                     // 0x170
    NiPointer<Actor> spCachedAttacker;             // 0x178

    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, hAttacker); }   // src: reasoned
};

// src: PC_PDB_2019 CombatObjectT / CombatObject (16 bytes, NiRefObject vftable slots 0-1)
template<class T, class M, class S, class L> class CombatObjectT : public NiRefObject
{
public:
    virtual unsigned int GetObjectType() const;   // slot 2
    virtual void SaveGame(S* apBuffer) const;     // slot 3
    virtual void LoadGame(L* apBuffer);           // slot 4
};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

// src: PC_PDB_2019 CombatAimControllerBase (16 bytes)
class CombatAimControllerBase : public CombatObject {};

// src: PC_PDB_2019 CombatAimController (64 bytes); virtuals from the exe vftable, slots 5-15
class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY { };   // src: PC_PDB_2019 (enum type)
    // MSVC lists overloads together in reverse order: slots 10, 9, 8, 7, 6, 5
    virtual bool CheckAim(float afTime);
    virtual bool CheckAim(const NiPoint3& arLocation);
    virtual bool CheckAim(const NiPoint3& arLocation, const NiPoint3& arTargetLocation);
    virtual bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation);
    virtual bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation, const NiPoint3& arTargetLocation);
    virtual bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation, TESObjectREFR& arTarget);
    virtual bool CheckExactAim(const ActorStance& arStance, const NiPoint3& arLocation, const NiPoint3& arAimOffset, const NiPoint3& arTargetLocation);   // slot 11; src: reasoned (param names)
    virtual const NiPoint3& GetTargetLocation() const;   // slot 12
    virtual void Update();                               // slot 13
    virtual void ClearCombatController();                // slot 14
    virtual CombatAimController* Clone() const;          // slot 15

    CombatHandlePtrProxy<Actor> GetAttacker() const   // 0x140ff8fd0 (inlined here)
    {
        return pCombatController ? pCombatController->GetAttacker() : CombatHandlePtrProxy<Actor>();
    }

    CombatController* pCombatController;   // 0x10
    NiPoint3 AimLocation;                  // 0x18
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hTarget;   // 0x24
    PRIORITY ePriority;                    // 0x28
    PRIORITY eCurrentPriority;             // 0x2c
    unsigned int uiOwnerID;                // 0x30
    int Flags;                             // 0x34 src: PC_PDB_2019 CombatFlagsT<int>::Flags
    AITimer UpdateTimer;                   // 0x38
};

// src: PC_PDB_2019 CombatProjectileAimController (208 bytes)
class CombatProjectileAimController : public CombatAimController
{
public:
    virtual bool CheckAim(float afTime);
    virtual bool CheckAim(const NiPoint3& arLocation);
    virtual bool CheckAim(const NiPoint3& arLocation, const NiPoint3& arTargetLocation);
    virtual bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation);
    virtual bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation, const NiPoint3& arTargetLocation);
    virtual bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation, TESObjectREFR& arTarget);
    virtual bool CheckExactAim(const ActorStance& arStance, const NiPoint3& arLocation, const NiPoint3& arAimOffset, const NiPoint3& arTargetLocation);

    BGSProjectile* pProjectile;          // 0x40
    float fProjectileSpeed;              // 0x48
    float fProjectileRadius;             // 0x4c
    float fProjectileDelay;              // 0x50
    NiPoint3 AnticipatedLocation;        // 0x54
    NiPoint3 AnticipatedRotation;        // 0x60
    NiPoint2 AnticipatedAimAngles;       // 0x6c
    NiPoint3 AnticipatedFireLocation;    // 0x74
    NiPoint3 TargetLocation;             // 0x80
    NiPoint3 TargetLocationOffset;       // 0x8c
};

// src: PC_PDB_2019 0x140ff24e0
bool CombatProjectileAimController::CheckAim(const NiPoint3& arLocation, const NiPoint3& arTargetLocation)
{
    bool bResult = false;
    CombatHandlePtr<Actor> spattacker(GetAttacker());
    const NiPoint3& rTarget = arTargetLocation;
    const NiPoint3& rOffset = TargetLocationOffset;
    bResult = CheckExactAim(spattacker->GetFullStance(), arLocation, NiPoint3(0.0f, 0.0f, FLT_MAX), rTarget + rOffset);
    return bResult;
}
}   // namespace ns_CombatProjectileAimController_CheckAim_NiPoint3_CombatAimController_2
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")

// @f4 0x140ff26f0
namespace ns_CombatProjectileAimController_CheckAim_TESObjectREFR {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: the copy constructor is written out; with the implicit one the handle is copied differently and the
    // function comes out 7 bytes longer.
    BSPointerHandle() { m_handle.m_handle = 0; }
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;                  // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; 0x110 bytes)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr() : pObject(0) {}
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtr<Actor> GetAttackerPtr() const
    {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t unk6c;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};


// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    // Takes over the reference the pointer already holds.
    explicit BSScopedHandleRef(T* apObject) { this->m_pObject = apObject; }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(CombatHandlePtr<T> aPtr)
    {
        if (aPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = aPtr.pObject;
        }
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    float x;                            // 0
    float y;                            // 4
    float z;                            // 8
};

// src: PC_PDB_2019 (ActorStance)
class ActorStance
{
public:
    uint8_t ucStance;                   // 0
    uint8_t ucStanceModifier;           // 1
    bool bMirrored;                     // 2
};

// src: PC_PDB_2019 (ACTOR_LOS_LOCATION)
// src: reasoned name (the enumerator: only its value 2 is known)
enum ACTOR_LOS_LOCATION
{
    ACTOR_LOS_LOCATION_2 = 2
};

// src: PC_PDB_2019 (CombatUtilities)
class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410aed90
    static NiPoint3 GetTargetAttackLocation(TESObjectREFR* apTarget, ACTOR_LOS_LOCATION aeLocation);
};

// src: PC_PDB_2019 (CombatAimController)
// src: reasoned layout (its combat controller at 10)
class CombatAimController
{
public:
    virtual ~CombatAimController();

    uint64_t unk8;                      // 08
    CombatController* pCombatController;    // 10
};

// src: PC_PDB_2019 (CombatProjectileAimController: its CombatAimController base is at 0; 0xd0 bytes)
class CombatProjectileAimController : public CombatAimController
{
public:
    virtual bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation, TESObjectREFR& arTarget);
    // src: PC_PDB_2019 0x140ff29f0
    bool CheckExactAim(Actor& arAttacker, TESObjectREFR& arTarget, const ActorStance& arStance,
        const NiPoint3& arLocation, const NiPoint3& arOffset, const NiPoint3& arTargetLocation);
};

// src: reasoned name (the upward component of the aim offset)
extern float real_7f7fffff;

// src: PC_PDB_2019 0x140ff26f0
bool CombatProjectileAimController::CheckAim(const ActorStance& arStance, const NiPoint3& arLocation,
    TESObjectREFR& arTarget)
{
    // Look up the actor this controller's combat controller fights for.
    CombatController* pController = pCombatController;
    CombatHandlePtrProxy<Actor> spattacker(pController ? pController->GetAttackerPtr() : CombatHandlePtr<Actor>());
    // Q14: the looked-up reference is dropped by a second holder copied from the proxy; a proxy that drops it in
    // its own destructor reads the pointers back from the stack and comes out 17 bytes shorter.
    BSScopedHandleRef<Actor> spref(spattacker.spObject.m_pObject);
    // Q14: the attacker is kept in a local; read through the proxy at each use, it is reloaded from the stack.
    Actor* pAttacker = spattacker.GetPointer();
    // Where the target is to be hit.
    NiPoint3 targetAimLocation = CombatUtilities::GetTargetAttackLocation(&arTarget, ACTOR_LOS_LOCATION_2);
    // Check the aim from the attacker, raised by the aim offset; without an attacker there is nothing to check.
    return pAttacker ? CheckExactAim(*pAttacker, arTarget, arStance, arLocation, NiPoint3(0, 0, real_7f7fffff),
        targetAimLocation) : true;
}
}   // namespace ns_CombatProjectileAimController_CheckAim_TESObjectREFR

// @f4 0x140ff2860
namespace ns_CombatProjectileAimController_CheckExactAim_CombatAimController {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    unsigned int uiRefCount;  // +08 (name is a guess)
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
class TESForm
{
public:
    virtual ~TESForm();

    void* SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

// Only the members this function needs.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy() : pPointer(0) {}
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

class CombatController;
class CombatArea;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table types cut down to the two template arguments this layout needs (the real traits take more).
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>,
                             BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> >
{
    BSTScatterTableEntry<Key, Value>* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class BSFixedString;
class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class CombatBehaviorTree;

class AITimer
{
public:
    float fStartTime, fDuration;  // names inferred
};

class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates;  // name and value type inferred
    BSSpinLock Lock;            // name inferred
    unsigned int uiUnknown38;  // meaning unknown
    unsigned int uiUnknown3C;  // meaning unknown
};

enum COMBAT_STANCE : unsigned int;

class CombatController : public CombatEventSource
{
public:
    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    BSTArray<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject> > CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

// Built by CombatAimController::GetTarget; CombatTargetPtr's constructor reads it.
class CombatTargetPtrProxy
{
public:
    void* pUnknown00;      // 0x00 meaning unknown
    uint32_t uiHandle;     // 0x08 target handle (name is a guess)
    void* pUnknown10;      // 0x10 meaning unknown
    uint32_t uiUnknown18;  // 0x18 meaning unknown
};

// Field names are guesses: the constructor sets both raw pointers from the resolved target.
class CombatTargetPtr
{
public:
    CombatTargetPtr(const CombatTargetPtrProxy& arProxy);

    NiPointer<TESObjectREFR> spTargetRef;  // 0x00
    TESObjectREFR* pTargetRef;             // 0x08
    Actor* pTargetActor;                   // 0x10
};

class CombatAimControllerBase
{
public:
    virtual ~CombatAimControllerBase();

    uint32_t uiUnknown08;  // meaning unknown
};

class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY : int {};

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return pCombatController
            ? CombatHandlePtrProxy<Actor>(pCombatController->spCachedAttacker, pCombatController->hAttacker)
            : CombatHandlePtrProxy<Actor>();
    }
    CombatTargetPtrProxy GetTarget() const;

    CombatController* pCombatController;     // +0x10
    NiPoint3 AimLocation;                    // +0x18
    BSPointerHandle<TESObjectREFR> hTarget;  // +0x24
    PRIORITY ePriority;                      // +0x28
    PRIORITY eCurrentPriority;               // +0x2C
    unsigned int uiOwnerID;                  // +0x30
    CombatFlagsT<int> Flags;                 // +0x34
    AITimer UpdateTimer;                     // +0x38
};

class ActorStance
{
public:
    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

// Only the members this function needs.
class CombatProjectileAimController : public CombatAimController
{
public:
    virtual bool CheckExactAim(const ActorStance& arStance, const NiPoint3& arLocation, const NiPoint3& arRotation,
                               const NiPoint3& arTargetAimLocation);
    bool CheckExactAim(Actor& arAttacker, TESObjectREFR& arTarget, const ActorStance& arStance,
                       const NiPoint3& arLocation, const NiPoint3& arRotation, const NiPoint3& arTargetAimLocation);
};

// src: PC_PDB_2019 0x140ff2860
bool CombatProjectileAimController::CheckExactAim(const ActorStance& arStance, const NiPoint3& arLocation,
                                                  const NiPoint3& arRotation, const NiPoint3& arTargetAimLocation)
{
    CombatHandlePtr<Actor> spattacker(GetAttacker());
    CombatTargetPtr sptarget(GetTarget());
    if (spattacker.pPointer && sptarget.pTargetRef)
        return CheckExactAim(*spattacker.pPointer, *sptarget.pTargetRef, arStance, arLocation, arRotation,
                             arTargetAimLocation);
    return true;
}
}   // namespace ns_CombatProjectileAimController_CheckExactAim_CombatAimController

// @f4 0x140ff4d90
namespace ns_CombatDisableAimController_SetAttackingDisabled {
class HandleManager;

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    uint64_t uiUnknown30;  // not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // not used here
    uint64_t uiUnknown48;  // not used here
    uint64_t uiUnknown50;  // not used here
    uint64_t uiUnknown58;  // not used here
    uint64_t uiUnknown60;  // not used here
    uint64_t uiUnknown68;  // not used here
    uint64_t uiUnknown70;  // not used here
    uint64_t uiUnknown78;  // not used here
    uint64_t uiUnknown80;  // not used here
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    uint64_t uiUnknown158;  // not used here
    uint64_t uiUnknown160;  // not used here
    uint64_t uiUnknown168;  // not used here
    uint64_t uiUnknown170;  // not used here
    uint64_t uiUnknown178;  // not used here
    uint64_t uiUnknown180;  // not used here
    uint64_t uiUnknown188;  // not used here
    uint64_t uiUnknown190;  // not used here
    uint64_t uiUnknown198;  // not used here
    uint64_t uiUnknown1A0;  // not used here
    uint64_t uiUnknown1A8;  // not used here
    uint64_t uiUnknown1B0;  // not used here
    uint64_t uiUnknown1B8;  // not used here
    uint64_t uiUnknown1C0;  // not used here
    uint64_t uiUnknown1C8;  // not used here
    uint64_t uiUnknown1D0;  // not used here
    uint64_t uiUnknown1D8;  // not used here
    uint64_t uiUnknown1E0;  // not used here
    uint64_t uiUnknown1E8;  // not used here
    uint64_t uiUnknown1F0;  // not used here
    uint64_t uiUnknown1F8;  // not used here
    uint64_t uiUnknown200;  // not used here
    uint64_t uiUnknown208;  // not used here
    uint64_t uiUnknown210;  // not used here
    uint64_t uiUnknown218;  // not used here
    uint64_t uiUnknown220;  // not used here
    uint64_t uiUnknown228;  // not used here
    uint64_t uiUnknown230;  // not used here
    uint64_t uiUnknown238;  // not used here
    uint64_t uiUnknown240;  // not used here
    uint64_t uiUnknown248;  // not used here
    uint64_t uiUnknown250;  // not used here
    uint64_t uiUnknown258;  // not used here
    uint64_t uiUnknown260;  // not used here
    uint64_t uiUnknown268;  // not used here
    uint64_t uiUnknown270;  // not used here
    uint64_t uiUnknown278;  // not used here
    uint64_t uiUnknown280;  // not used here
    uint64_t uiUnknown288;  // not used here
    uint64_t uiUnknown290;  // not used here
    uint64_t uiUnknown298;  // not used here
    uint64_t uiUnknown2A0;  // not used here
    uint64_t uiUnknown2A8;  // not used here
    uint64_t uiUnknown2B0;  // not used here
    uint64_t uiUnknown2B8;  // not used here
    uint64_t uiUnknown2C0;  // not used here
    uint64_t uiUnknown2C8;  // not used here
    uint64_t uiUnknown2D0;  // not used here
    uint64_t uiUnknown2D8;  // not used here
    uint64_t uiUnknown2E0;  // not used here
    uint64_t uiUnknown2E8;  // not used here
    uint64_t uiUnknown2F0;  // not used here
    uint64_t uiUnknown2F8;  // not used here
    uint64_t uiUnknown300;  // not used here
    uint64_t uiUnknown308;  // not used here
    uint64_t uiUnknown310;  // not used here
    uint64_t uiUnknown318;  // not used here
    uint64_t uiUnknown320;  // not used here
    uint64_t uiUnknown328;  // not used here
    uint64_t uiUnknown330;  // not used here
    uint64_t uiUnknown338;  // not used here
    uint64_t uiUnknown340;  // not used here
    uint64_t uiUnknown348;  // not used here
    uint64_t uiUnknown350;  // not used here
    uint64_t uiUnknown358;  // not used here
    uint64_t uiUnknown360;  // not used here
    uint64_t uiUnknown368;  // not used here
    uint64_t uiUnknown370;  // not used here
    uint64_t uiUnknown378;  // not used here
    uint64_t uiUnknown380;  // not used here
    uint64_t uiUnknown388;  // not used here
    uint64_t uiUnknown390;  // not used here
    uint64_t uiUnknown398;  // not used here
    uint64_t uiUnknown3A0;  // not used here
    uint64_t uiUnknown3A8;  // not used here
    uint64_t uiUnknown3B0;  // not used here
    uint64_t uiUnknown3B8;  // not used here
    uint64_t uiUnknown3C0;  // not used here
    uint64_t uiUnknown3C8;  // not used here
    uint64_t uiUnknown3D0;  // not used here
    uint64_t uiUnknown3D8;  // not used here
    uint64_t uiUnknown3E0;  // not used here
    uint64_t uiUnknown3E8;  // not used here
    uint64_t uiUnknown3F0;  // not used here
    uint64_t uiUnknown3F8;  // not used here
    uint64_t uiUnknown400;  // not used here
    uint64_t uiUnknown408;  // not used here
    uint64_t uiUnknown410;  // not used here
    uint64_t uiUnknown418;  // not used here
    uint64_t uiUnknown420;  // not used here
    uint64_t uiUnknown428;  // not used here
    uint64_t uiUnknown430;  // not used here
    uint32_t uiUnknown438;  // not used here
    unsigned int uiFlags;  // +0x43C in the full Actor layout
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy() : pPointer(0) {}
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class TESCombatStyle;

class CombatController
{
public:
    enum COMBAT_STANCE : int {};

    uint64_t uiUnknown00;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown08;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown10;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown18;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown20;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown28;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown30;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown38;  // CombatEventSource base, meaning unknown
    CombatGroup* pCombatGroup;                     // +0x40
    CombatState* pCombatState;                     // +0x48
    CombatInventory* pCombatInventory;             // +0x50
    CombatBlackboard* pCombatBlackboard;           // +0x58
    CombatBehaviorController* pBehaviorController; // +0x60
    BSPointerHandle<Actor> hAttacker;              // +0x68
    BSPointerHandle<Actor> hTarget;                // +0x6C
    BSPointerHandle<Actor> hLastTarget;            // +0x70
    COMBAT_STANCE eCurrentStance;                  // +0x74
    COMBAT_STANCE eDesiredStance;                  // +0x78
    TESCombatStyle* pCurrentCombatStyle;           // +0x80
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    uint64_t uiUnknown158;  // not used here
    uint64_t uiUnknown160;  // not used here
    uint64_t uiUnknown168;  // not used here
    uint64_t uiUnknown170;  // not used here
    NiPointer<Actor> spCachedAttacker;  // +0x178
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

class CombatAimControllerBase
{
public:
    virtual ~CombatAimControllerBase();
    uint32_t uiUnknown08;  // meaning unknown
};

class CombatAimController : public CombatAimControllerBase
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return pCombatController
            ? CombatHandlePtrProxy<Actor>(pCombatController->spCachedAttacker, pCombatController->hAttacker)
            : CombatHandlePtrProxy<Actor>();
    }

    CombatController* pCombatController; // +0x10
    NiPoint3 AimLocation;
    BSPointerHandle<TESObjectREFR> hTarget;
    enum PRIORITY : int {};
    PRIORITY ePriority;
    PRIORITY eCurrentPriority;
    unsigned int uiOwnerID;
    CombatFlagsT<int> Flags;             // +0x34
};

class CombatDisableAimController : public CombatAimController
{
public:
    void SetAttackingDisabled(bool abValue);
};

// src: PC_PDB_2019 0x140ff4d90
void CombatDisableAimController::SetAttackingDisabled(bool abValue)
{
    if (abValue)
        Flags.Flags |= 0x80000000u;
    else
        Flags.Flags &= ~0x80000000u;

    CombatHandlePtr<Actor> spattacker(GetAttacker());
    if (spattacker.pPointer)
    {
        if (abValue)
            spattacker.pPointer->uiFlags |= 0x100000;
        else
            spattacker.pPointer->uiFlags &= ~0x100000;
    }
}
}   // namespace ns_CombatDisableAimController_SetAttackingDisabled

// @f4 0x140ff51d0
namespace ns_CombatProjectileDebugData_SaveGame {
class BGSSaveGameBuffer;
class TESForm;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *self, unsigned auiMinSize);
extern void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer *self, const TESForm *apForm,
                          unsigned aiUnusedMetaDataArg);
extern void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer *self, unsigned aiVariableValue);
extern void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer *self, const void *apData,
                          unsigned auiSize, unsigned auiElementSize,
                          unsigned aiUnusedMetaDataArg);

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
  template <class T> void SaveData(const T *apData, unsigned auiSize) {
    if (auiSize == sizeof(T))
      Write(*apData);
  }
  template <class T> void Write(T aValue) {
    unsigned uiEnd = uiBufferPosition + sizeof(T);
    if (uiEnd > uiBufferSize)
      BGSSaveGameBuffer_ExpandBuffer(this, uiEnd);
    *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = aValue;
    uiBufferPosition = uiEnd;
  }
};

class NiPoint2 {
public:
  float x, y;
};
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &aPoint) : x(aPoint.x), y(aPoint.y), z(aPoint.z) {}
  NiPoint3 &operator=(const NiPoint3 &aPoint) {
    x = aPoint.x;
    y = aPoint.y;
    z = aPoint.z;
    return *this;
  }
};

struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long uiRefCount;
};
class TESForm {
public:
  virtual ~TESForm();
  void *pSourceFiles;
  unsigned uiFormFlags;
  unsigned uiFormID;
  char formData[8];
  unsigned GetFormID() const { return uiFormID; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) {
    if (apObject)
      apObject->IncRefCount();
    m_pObject = apObject;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
class RefSmartPointer : public NiPointer<TESObjectREFR> {
public:
  RefSmartPointer(const ObjectRefHandle &aHandle) {
    ObjectRefHandle hCopy(aHandle);
    RefManager::GetSmartPointer(hCopy, *this);
  }
};

class AITimeStamp {
public:
  float fTime;
  void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
};
class AITimer {
public:
  float fStart;
  float fDuration;
  void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *GetData() const { return static_cast<T *>(data); }
};
template <class T> inline unsigned GetArraySize(const BSTArray<T> *apArray) {
  return apArray ? apArray->size : 0;
}

class CombatObject {
public:
  virtual ~CombatObject();
  unsigned uiRefCount;
  void CombatObjectT_SaveGame_CombatObject(BGSSaveGameBuffer *apSaveGameBuffer) const;
};

class CombatProjectileDebugData : public CombatObject {
public:
  struct ProjectilePoint {
    NiPoint3 Location;
    NiPoint3 Velocity;
  };
  struct ProjectileData {
    BSTArray<ProjectilePoint> PointArray;
    TESObjectREFR *pProjectile;
    unsigned uiFlags;
    AITimer Timer;
  };
  virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  BSTArray<ProjectileData *> ProjectileArray;
  NiPoint3 AttackerLocation;
  NiPoint3 AnticipatedAttackerLocation;
  NiPoint3 AnticipatedFireLocation;
  NiPoint3 ActualAttackerLocation;
  NiPoint3 ActualFireLocation;
  NiPoint3 TargetLocation;
  NiPoint3 AnticipatedTargetLocation;
  NiPoint3 ActualTargetLocation;
  NiPoint3 AimLocation;
  NiPoint3 ImpactLocation;
  NiPoint3 AttackerRotation;
  NiPoint3 AnticipatedAttackerRotation;
  NiPoint3 ActualAttackerRotation;
  NiPoint2 AttackerAimAngles;
  NiPoint2 AnticipatedAttackerAimAngles;
  NiPoint2 ActualAttackerAimAngles;
  float fAnticipatedFireTime;
  float fAnticipatedImpactTime;
  float fActualFireTime;
  float fActualImpactTime;
  ObjectRefHandle hTarget;
  AITimeStamp fTimeStamp;
};

// src: PC_PDB_2019 0x140ff51d0
void CombatProjectileDebugData::SaveGame(
    BGSSaveGameBuffer *apSaveGameBuffer) const {
  CombatObjectT_SaveGame_CombatObject(apSaveGameBuffer);
  apSaveGameBuffer->SaveData(&AttackerLocation, sizeof(AttackerLocation));
  apSaveGameBuffer->SaveData(&AnticipatedAttackerLocation, sizeof(AnticipatedAttackerLocation));
  apSaveGameBuffer->SaveData(&AnticipatedFireLocation, sizeof(AnticipatedFireLocation));
  apSaveGameBuffer->SaveData(&ActualAttackerLocation, sizeof(ActualAttackerLocation));
  apSaveGameBuffer->SaveData(&ActualFireLocation, sizeof(ActualFireLocation));
  apSaveGameBuffer->SaveData(&TargetLocation, sizeof(TargetLocation));
  apSaveGameBuffer->SaveData(&AnticipatedTargetLocation, sizeof(AnticipatedTargetLocation));
  apSaveGameBuffer->SaveData(&ActualTargetLocation, sizeof(ActualTargetLocation));
  apSaveGameBuffer->SaveData(&AimLocation, sizeof(AimLocation));
  apSaveGameBuffer->SaveData(&ImpactLocation, sizeof(ImpactLocation));
  apSaveGameBuffer->SaveData(&AttackerRotation, sizeof(AttackerRotation));
  apSaveGameBuffer->SaveData(&AnticipatedAttackerRotation, sizeof(AnticipatedAttackerRotation));
  apSaveGameBuffer->SaveData(&ActualAttackerRotation, sizeof(ActualAttackerRotation));
  apSaveGameBuffer->SaveData(&AttackerAimAngles, sizeof(AttackerAimAngles));
  apSaveGameBuffer->SaveData(&AnticipatedAttackerAimAngles, sizeof(AnticipatedAttackerAimAngles));
  apSaveGameBuffer->SaveData(&ActualAttackerAimAngles, sizeof(ActualAttackerAimAngles));
  apSaveGameBuffer->SaveData(&fAnticipatedFireTime, sizeof(fAnticipatedFireTime));
  apSaveGameBuffer->SaveData(&fAnticipatedImpactTime, sizeof(fAnticipatedImpactTime));
  apSaveGameBuffer->SaveData(&fActualFireTime, sizeof(fActualFireTime));
  apSaveGameBuffer->SaveData(&fActualImpactTime, sizeof(fActualImpactTime));
  BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, RefSmartPointer(hTarget), 0);
  fTimeStamp.SaveGame(apSaveGameBuffer);
  const BSTArray<ProjectileData *> *pArray = &ProjectileArray;
  unsigned uiCount = &ProjectileArray ? ProjectileArray.size : 0;
  BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, uiCount);
  for (unsigned i = 0; i < uiCount; ++i) {
    ProjectileData *const &rpData = pArray->GetData()[i];
    unsigned uiPointCount = GetArraySize(&rpData->PointArray);
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, uiPointCount);
    for (unsigned j = 0; j < uiPointCount; ++j) {
      const ProjectilePoint &rPoint = rpData->PointArray.GetData()[j];
      apSaveGameBuffer->SaveData(&rPoint.Location, sizeof(rPoint.Location));
      apSaveGameBuffer->SaveData(&rPoint.Velocity, sizeof(rPoint.Velocity));
    }
    TESObjectREFR *pProjectile = rpData->pProjectile;
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer,
                  (pProjectile && pProjectile->GetFormID())
                      ? NiPointer<TESObjectREFR>(pProjectile)
                      : NiPointer<TESObjectREFR>(),
                  0);
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &rpData->uiFlags, 4, 4, 0);
    rpData->Timer.SaveGame(apSaveGameBuffer);
  }
}
}   // namespace ns_CombatProjectileDebugData_SaveGame

// @f4 0x140ff6590
namespace ns_BSTArray_ForEach_CombatProjectileDebugData {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

namespace BSContainer {
    // Deletes each element it visits.  src: PC_PDB_2019 (class name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& arpElement)
        {
            delete arpElement;
            return Continue;
        }
    };
}
// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};


// src: PC_PDB_2019 (class name).  The reference count's low 10 bits count references.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    struct Adopt {
    };

    NiPointer(T* apObject, Adopt) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator (shared code, called by placeholder as
// BSTArray.h says)
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArray2 : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray2()
    {
        if (data) {
            BSTArrayHeapAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class Projectile {
public:
    virtual ~Projectile();

    void DecRefCount() { kHandleRef.DecRefCount(); }

    uint8_t unk08[0x20 - 0x08];
    BSHandleRefObject kHandleRef;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointerMember {
public:
    ~NiPointerMember()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    T* m_pObject;
};

class CombatProjectileDebugData {
public:
    // One projectile's recorded path.  src: PC_PDB_2019 (class name).  Reasoned fields.
    struct ProjectileData {
        static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

        BSTArray2<void*> kPoints;
        NiPointerMember<Projectile> spProjectile;
    };
};

// src: PC_PDB_2019 0x140ff6590
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto&& current = begin();
    auto&& last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<CombatProjectileDebugData::ProjectileData*, BSTArrayHeapAllocator>::ForEach(BSContainer::ArrayElementDeleter<CombatProjectileDebugData::ProjectileData>&);
}   // namespace ns_BSTArray_ForEach_CombatProjectileDebugData

// @f4 0x140ff7740
namespace ns_CombatProjectileDebugData_ctor {
// src: PC_PDB_2019 0x140ff7740
// Game/AI/Combat/CombatAimController.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);
void BSTArrayBase_ctor(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};

extern unsigned int NiRefObject_ms_uiObjects;  // NiRefObject::ms_uiObjects

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&NiRefObject_ms_uiObjects)); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    unsigned int uiHandle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
};

class AITimeStamp
{
public:
    AITimeStamp() : fTime(-FLT_MAX) {}

    float fTime;
};

class NiPoint2
{
public:
    float x;
    float y;
};

class TESObjectREFR;

class CombatObject : public NiRefObject
{
public:
    virtual ~CombatObject();
};

class CombatProjectileDebugData : public CombatObject
{
public:
    struct ProjectileData;

    CombatProjectileDebugData();
    virtual ~CombatProjectileDebugData();

    BSTArray<ProjectileData*, BSTArrayHeapAllocator> ProjectileArray;
    NiPoint3 AttackerLocation;
    NiPoint3 AnticipatedAttackerLocation;
    NiPoint3 AnticipatedFireLocation;
    NiPoint3 ActualAttackerLocation;
    NiPoint3 ActualFireLocation;
    NiPoint3 TargetLocation;
    NiPoint3 AnticipatedTargetLocation;
    NiPoint3 ActualTargetLocation;
    NiPoint3 AimLocation;
    NiPoint3 ImpactLocation;
    NiPoint3 AttackerRotation;
    NiPoint3 AnticipatedAttackerRotation;
    NiPoint3 ActualAttackerRotation;
    NiPoint2 AttackerAimAngles;
    NiPoint2 AnticipatedAttackerAimAngles;
    NiPoint2 ActualAttackerAimAngles;
    float fAnticipatedFireTime;
    float fAnticipatedImpactTime;
    float fActualFireTime;
    float fActualImpactTime;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    AITimeStamp fTimeStamp;
};

CombatProjectileDebugData::CombatProjectileDebugData()
{
}
}   // namespace ns_CombatProjectileDebugData_ctor
