// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "OBJ_REFR.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <float.h>
#include <stddef.h>
#include "TESForm.h"
#include "Setting.h"

// @f4 0x1411f85f0
namespace ns_CombatPathUtilities_CreateAnimatedPath {
class Actor;
class NiPoint3;

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

template <class T>
class CombatFlagsT {
public:
    T iFlags;
};

class CombatPath {
public:
    unsigned char pad00[0x50];
};

class CombatAnimatedPath : public CombatPath {
public:
    CombatAnimatedPath(Actor* apActor, const NiPoint3& arPoint, CombatFlagsT<__int64> aFlags);

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

};

class CombatPathUtilities {
public:
    static CombatPath* CreateAnimatedPath(Actor* apActor, const NiPoint3& arPoint, CombatFlagsT<__int64> aFlags);
};

// src: PC_PDB_2019 0x1411f85f0
CombatPath* CombatPathUtilities::CreateAnimatedPath(Actor* apActor, const NiPoint3& arPoint, CombatFlagsT<__int64> aFlags)
{
    return new CombatAnimatedPath(apActor, arPoint, aFlags);
}
}   // namespace ns_CombatPathUtilities_CreateAnimatedPath

// @f4 0x1411f8670
namespace ns_CombatPathUtilities_CreateOrbitPath {
class Actor;
class CombatPath;
class TESForm;

// A location in a worldspace.  src: PC_PDB_2019 (layout)
class BGSWorldLocation
{
public:
    NiPoint3 kLocation;      // 0x00
    TESForm* pSpace;         // 0x10
};

// The flag sets' common base. It has a destructor of its own: that is what keeps a copy of a flag set in memory
// (the game stores the changed flags to a stack slot before passing them by value); its name is not known.
class CombatFlagsBase
{
public:
    ~CombatFlagsBase() {}
};

// A set of path flags.
template <class T>
class CombatFlagsT : public CombatFlagsBase
{
public:
    void Set(T aiFlags) { iFlags |= aiFlags; }

    T iFlags;
};

// The default destination radius.
extern float CombatPath_DEFAULT_RADIUS;

class BSPathingRequest
{
public:
    // The scalar deleting destructor (vtable slot 0), called with 1 to free the object.
    virtual void DeleteThis(unsigned int auiFlags);

    volatile long iRefCount;   // 0x08
};

// A reference to an object that counts its own references.
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        if (pPtr)
            Release(pPtr);
    }
    static void Release(T* apPtr)
    {
        if (!_InterlockedDecrement(&apPtr->iRefCount))
            apPtr->DeleteThis(1);
    }

    T* pPtr;
};

// A path request to orbit around the destination.
class CombatPathRequestOrbit
{
public:
    explicit CombatPathRequestOrbit(float afRadius);

    BSTSmartPointer<BSPathingRequest> spRequest;   // 0x00
    float fRadius;                                 // 0x08
};

// Where a path should end: a point in a space and how close counts as arrived.
class CombatPathDestinationLocation
{
public:
    explicit CombatPathDestinationLocation(const BGSWorldLocation& arLocation)
        : kLocation(arLocation.kLocation), pSpace(arLocation.pSpace), fRadius(CombatPath_DEFAULT_RADIUS)
    {
    }

    NiPoint3 kLocation;      // 0x00
    TESForm* pSpace;         // 0x10
    float fRadius;           // 0x18
};

class CombatPathUtilities
{
public:
    static CombatPath* CreateOrbitPath(Actor* apActor, const BGSWorldLocation& arDestinationWorldLoc, float afOrbitRadius, CombatFlagsT<__int64> aParameters);

protected:
    template <class REQUEST, class DESTINATION>
    static CombatPath* CreateCombatPath(Actor* apActor, const REQUEST& arRequest, const DESTINATION& arDestination, CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x1411f8670
// Builds a path that orbits a world location at a radius.
CombatPath* CombatPathUtilities::CreateOrbitPath(Actor* apActor, const BGSWorldLocation& arDestinationWorldLoc, float afOrbitRadius, CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationLocation kDestination(arDestinationWorldLoc);
    CombatPathRequestOrbit kRequest(afOrbitRadius);
    CombatFlagsT<__int64> kParameters(aParameters);
    kParameters.Set(0x400);
    return CreateCombatPath(apActor, kRequest, kDestination, kParameters);
}
}   // namespace ns_CombatPathUtilities_CreateOrbitPath

// @f4 0x1411f8710
namespace ns_CombatPathUtilities_CreateLandingPath_Actor_TESObjectREFR_LANDING_TYPE_CombatFlagsT_int64 {
class Actor;
class BGSInventoryList;
class CombatPath;
struct LOADED_REF_DATA;
class TESForm;
class TESObjectCELL;

// A world position and the cell or worldspace it belongs to (0x18 bytes).
class BGSWorldLocation
{
public:
    NiPoint3 Point;   // 00
    TESForm* pSpace;  // 10
};

// Path destination holding a world location and goal radius (0x20 bytes).
class CombatPathDestinationLocation
{
public:
    CombatPathDestinationLocation() {}

    BGSWorldLocation Destination;  // 00
    float fRadius;                 // 18
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    T Flags;
};

class CombatPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~CombatPathingRequest();
};

// Private stand-in of the flag-only TESObjectREFR.h, which does not declare GetWorldLocation.
class TESObjectREFR
{
public:
    BGSWorldLocation GetWorldLocation() const;

    uint8_t unk00[0xb8];
    TESObjectCELL* pParentCell;         // b8
    OBJ_REFR data;                      // c0
    LOADED_REF_DATA* pLoadedData;       // f0
    BGSInventoryList* pInventoryList;   // f8
    uint8_t unk100[0x8];                // 100
    unsigned short usRefScale;          // 108
    unsigned char eModelState;          // 10a
    bool bPredestroyed;                 // 10b
    uint8_t unk10c[4];
};

// CombatPath::DEFAULT_RADIUS (-1.0f), unnamed in the shared symbol map.
extern const float CombatPath_DEFAULT_RADIUS;

enum LANDING_TYPE
{
    LANDING_TYPE_DEFAULT = 0,
    LANDING_TYPE_HASTY = 1,
    LANDING_TYPE_CRASH = 2
};

class CombatPathRequestLanding
{
public:
    CombatPathRequestLanding(TESObjectREFR* apLandingRef, float afHeading, LANDING_TYPE aeLandingType, float afSearchRadius);

    ~CombatPathRequestLanding()
    {
        CombatPathingRequest* p = pRequest;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0)
            delete p;
    }

    CombatPathingRequest* pRequest;                                               // 00
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLandingRef;   // 08
    float fHeading;                                                               // 0c
    LANDING_TYPE eLandingType;                                                    // 10
    float fSearchRadius;                                                          // 14
};

class CombatPathUtilities
{
public:
    static CombatPath* CreateLandingPath(Actor* apActor, TESObjectREFR* apLandingRef, LANDING_TYPE aeLandingType,
                                         CombatFlagsT<__int64> aParameters);

protected:
    template <class RequestType, class DestinationType>
    static CombatPath* CreateCombatPath(Actor* apActor, const RequestType& arRequest, const DestinationType& arDestination,
                                        CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x1411f8710
CombatPath* CombatPathUtilities::CreateLandingPath(Actor* apActor, TESObjectREFR* apLandingRef, LANDING_TYPE aeLandingType,
                                                   CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationLocation location;
    float fRadius = CombatPath_DEFAULT_RADIUS;
    // Q14: copy through __restrict pointers in this function so the back end hoists loads ahead of stores and reuses xmm0 for z.
    const BGSWorldLocation* __restrict pWorldLocation = &apLandingRef->GetWorldLocation();
    BGSWorldLocation* __restrict pLocation = &location.Destination;
    location.fRadius = fRadius;
    pLocation->Point.x = pWorldLocation->Point.x;
    pLocation->Point.y = pWorldLocation->Point.y;
    pLocation->Point.z = pWorldLocation->Point.z;
    pLocation->pSpace = pWorldLocation->pSpace;
    CombatPathRequestLanding landRequest(apLandingRef, apLandingRef->data.Angle.z, aeLandingType, 0.0f);

    return CreateCombatPath<CombatPathRequestLanding, CombatPathDestinationLocation>(apActor, landRequest, location, aParameters | 0x400);
}
}   // namespace ns_CombatPathUtilities_CreateLandingPath_Actor_TESObjectREFR_LANDING_TYPE_CombatFlagsT_int64

// @f4 0x1411f8920
namespace ns_CombatPathUtilities_CreateFlyingAttackPath {
class Actor;
class CombatPath;
class CombatPathDestinationNone;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& r) : uiHandle(r.uiHandle) {}
    ~BSUntypedPointerHandle() {}
    uint32_t uiHandle;
};

template <class T, class H>
class BSPointerHandle : public H
{
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

class CombatPathRequestData
{
public:
    virtual void DeleteThis(unsigned int);
    void DecRefCount() { if (!_InterlockedDecrement(&uiRefCount)) DeleteThis(1); }
    volatile long uiRefCount;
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

class CombatPathRequestFlyingAttack
{
public:
    CombatPathRequestFlyingAttack(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget);

    NiPointer<CombatPathRequestData> spData;
    uint64_t data08[2];
};

template <class T>
class CombatFlagsT
{
public:
    struct Value { T v; Value(T a) : v(a) {} };
    CombatFlagsT(T f) : Flags(f) {}
    Value Flags;
};
class CombatPathUtilities
{
public:
    static CombatPath* CreateFlyingAttackPath(Actor* apActor, TESObjectREFR* apTarget, CombatFlagsT<__int64> aParameters);
protected:
    template <class Req, class Dest>
    static CombatPath* CreateCombatPath(Actor* apActor, const Req& arRequest, CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x1411f8920
CombatPath* CombatPathUtilities::CreateFlyingAttackPath(Actor* apActor, TESObjectREFR* apTarget, CombatFlagsT<__int64> aParameters)
{
    CombatPathRequestFlyingAttack flyingAttackRequest(apTarget->GetHandle());
    return CreateCombatPath<CombatPathRequestFlyingAttack, CombatPathDestinationNone>(apActor, flyingAttackRequest, CombatFlagsT<__int64>(aParameters.Flags.v | 0x400));
}
}   // namespace ns_CombatPathUtilities_CreateFlyingAttackPath

// @f4 0x1411f8e20
namespace ns_CombatPathUtilities_GetChildPath {
extern const char string_517[]; // "CombatCoveredPath"
extern unsigned int CombatCoveredPath_GetClassType_uiclassType; // CombatCoveredPath::GetClassType class type
extern unsigned int CombatCoveredPath_GetClassType_local_static_guard; // CombatCoveredPath::GetClassType static guard

// src: PDB 1.10.155
struct AITimer
{
    int iTimer;
    float fTimer;
};

// src: PDB 1.10.155
struct BSUntypedPointerHandle
{
    unsigned int uiHandle;
};

// src: PDB 1.10.155
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& arOther)
    {
        T* pObject = arOther.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155
class CombatObjectBase : public NiRefObject
{
public:
    static unsigned int GenerateClassType(const char* apClassName); // 0x14108a550
};

// src: PDB 1.10.155
class CombatObject : public CombatObjectBase
{
};

// src: PDB 1.10.155
class CombatPathController : public CombatObject
{
};

// src: PDB 1.10.155
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        kStateNone = 0
    };
    enum SPEED
    {
        kSpeedNone = 0
    };

    virtual unsigned int GetObjectType();
    virtual void SaveGame(void* apBuffer);
    virtual void LoadGame(void* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void* GetPathDestination(unsigned int auiPoint);
    virtual bool GetPathDestination_2(void* apLocation);
    virtual bool GetPathDistance(float* apfDistance);
    virtual bool CheckFinalPathSegment();
    virtual bool CalculatePathLocation(float afDistance, void* apLocation);
    virtual void SetSpeed(float afSpeed);
    virtual void SetSpeed_2(SPEED aeSpeed);
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void* GetPathRequest(unsigned int auiPoint);
    virtual void* GetRequest();
    virtual void* GetPathingRequest();
    virtual unsigned int GetPathType() const;

    BSUntypedPointerHandle hActor;         // 0x10
    STATE eState;                          // 0x14
    STATE eLastState;                      // 0x18
    SPEED eSpeed;                          // 0x1c
    AITimer RetryTimer;                    // 0x20
    AITimer WaitTimer;                     // 0x28
    NiPointer<CombatPathController> spPathController; // 0x30
    int iFlags;                            // 0x38
};

// src: PDB 1.10.155
class CombatCoveredPath : public CombatPath
{
public:
    static unsigned int GetClassType()
    {
        unsigned int uiClassType;

        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0)
        {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            uiClassType = CombatObjectBase::GenerateClassType(string_517);
            CombatCoveredPath_GetClassType_uiclassType = uiClassType;
        }
        else
        {
            uiClassType = CombatCoveredPath_GetClassType_uiclassType;
        }
        return uiClassType;
    }

    STATE eInternalState;                  // 0x40
    NiPointer<CombatPath> spCoveredPath;   // 0x48
};

// src: PDB 1.10.155
class CombatPathUtilities
{
public:
    static CombatPath* GetChildPath(const CombatPath* apPath);
};

// src: PC_PDB_2019 0x1411f8e20
CombatPath* CombatPathUtilities::GetChildPath(const CombatPath* apPath)
{
    const NiPointer<CombatPath>& rChildPath = static_cast<const CombatCoveredPath*>(apPath)->spCoveredPath;

    return apPath->GetPathType() == CombatCoveredPath::GetClassType() ?
        rChildPath : NiPointer<CombatPath>();
}
}   // namespace ns_CombatPathUtilities_GetChildPath

// @f4 0x1411f9580
namespace ns_CombatPathUtilities_CheckUseCoveredPath {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern float fCombatRangedDistance_uValue_str;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESFormBase {
public:
    virtual ~TESFormBase();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class Actor;

template <class T>
class NiPointer {
public:
    T* pObject;

    NiPointer() {}
    ~NiPointer() {
        if (pObject) {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(uint32_t auiBits) : iBits(auiBits) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() : kHandle() {}
    BSPointerHandle(uint32_t auiBits) : kHandle(auiBits) {}

    Handle kHandle;
};

typedef BSPointerHandle<Actor> ActorHandle;

class HandleManager;

struct HandleTableEntry {
    uint32_t iBits;
    BSHandleRefObject* pObject;
};

extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) {
        const uint32_t iBits = arHandle.kHandle.iBits;
        if (iBits) {
            const uint32_t uiIndex = iBits & 0x1FFFFF;
            const uint32_t uiAge = iBits & 0x3E00000;
            HandleTableEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            BSHandleRefObject* pRefObject = rEntry.pObject;
            arSmartPointer = pRefObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(pRefObject) - 0x20) : 0;
            const uint32_t iEntryBits = rEntry.iBits;
            if ((iEntryBits & 0x4000000) && (iEntryBits & 0x3E00000) == uiAge
                && (static_cast<uint32_t>(arSmartPointer.pObject->uiRefCount) >> 11) == uiIndex) {
                return true;
            }
        }
        arSmartPointer = 0;
        return false;
    }
};

class CombatGroup {
public:
    bool GetTargetObserved(Actor* apTarget) const;
};

class CombatController {
public:
    ActorHandle GetTargetHandle() const { return hTarget; }
    Actor* GetCachedTarget() const { return pCachedTarget; }
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }

    uint64_t unk00[8];
    CombatGroup* pCombatGroup;
    uint64_t unk48[4];
    uint32_t unk68;
    ActorHandle hTarget;
    uint64_t unk70[34];
    Actor* pCachedTarget;
};

class TESObjectREFR : public TESFormBase, public BSHandleRefObject {
public:
    bool IsCellAttached();
};

class Actor : public TESObjectREFR {
public:
    bool CanEnterCover() const;
    bool CanUseCover() const;
    bool IsFleeing();

    uint64_t unk30[95];
    CombatController* pCombatController;
};

float CombatUtilities_CalculateAttackRange(Actor* apTarget, Actor* apActor);

class CombatHandlePtr {
public:
    CombatHandlePtr(Actor* apCached, const ActorHandle& arHandle)
        : pCached(apCached)
        , hHandle(apCached ? *reinterpret_cast<const ActorHandle*>(&BSUntypedPointerHandle_21_5_hNull) : arHandle)
    {
        spActor.pObject = 0;
        if (hHandle.kHandle.iBits != 0) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hHandle, spActor);
            pActor = spActor.pObject;
        } else {
            pActor = pCached;
        }
    }

    Actor* const& GetPtr() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
    Actor* pCached;
    ActorHandle hHandle;
};

template <class T>
class CombatFlagsT {
public:
    bool TestAny(T aMask) const { return (Flags & aMask) != 0; }
    bool TestBit(int aBit) const { return ((static_cast<uint64_t>(Flags) >> aBit) & 1) != 0; }

    T Flags;
};

class CombatPathUtilities {
protected:
    static bool CheckUseCoveredPath(Actor* apActor, CombatFlagsT<__int64> aParameters);
};

static inline bool IsBeyondCoverMaxRange(Actor* apTarget, Actor* apActor) {
    const float fMaxRange = fCombatRangedDistance_uValue_str;
    return CombatUtilities_CalculateAttackRange(apTarget, apActor) > fMaxRange;
}

// src: PC_PDB_2019 0x1411f9580
bool CombatPathUtilities::CheckUseCoveredPath(Actor* apActor, CombatFlagsT<__int64> aParameters) {
    bool bUseCovered = false;
    if (apActor->CanEnterCover() && apActor->CanUseCover() && apActor->IsCellAttached() && !apActor->IsFleeing()) {
        if (!aParameters.TestAny(0x10400)) {
            if (aParameters.TestBit(11)) {
                bUseCovered = true;
            } else if (apActor->pCombatController) {
                CombatController* pController = apActor->pCombatController;
                CombatHandlePtr sptarget(pController->GetCachedTarget(), pController->GetTargetHandle());
                Actor* pTarget = sptarget.GetPtr();
                if (pTarget) {
                    if (!apActor->pCombatController->GetCombatGroup()->GetTargetObserved(pTarget) ||
                        IsBeyondCoverMaxRange(pTarget, apActor)) {
                        bUseCovered = true;
                    }
                }
            }
        }
    }
    return bUseCovered;
}
}   // namespace ns_CombatPathUtilities_CheckUseCoveredPath

// @f4 0x1411fa100
namespace ns_CombatApproachTargetPathController_SaveGame {
// src: PC_PDB_2019 0x1411fa100 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, slots, bases, layouts, the save
// helpers' layering)

class TESObjectREFR;
class Actor;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the object the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overload used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for float 0x1400088c0; SaveSimpleData<float> 0x1400086d0; SaveFormID<Actor,
// BSUntypedPointerHandle<21,5> > 0x14001e1d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class BGSLoadGameBuffer;
class CombatObject;
class CombatObjectSaveLoadManager;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (Save and its parameters)
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    static void Save(BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject);
};

// src: PDB 1.10.155 (base, the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

private:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (SaveGame; the size, 0x8)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x8];
};

// src: PDB 1.10.155 (member, SaveGame)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T Flags;
};

// src: PDB 1.10.155 (base, SaveGame; the size, 0x18)
class CombatPathController : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (the enumeration's name; its enumerators are not needed here)
class CombatPath
{
public:
    enum SPEED
    {
    };
};

// src: PDB 1.10.155 (base, members, SaveGame; the size, 0x38)
class CombatApproachTargetPathController : public CombatPathController
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    float fInnerRadius;
    float fOuterRadius;
    float fPathingDistance;
    CombatPath::SPEED eSpeed;
    AITimer UpdateTimer;
    CombatFlagsT<int> Flags;
};

// Saves the path controller, then the target the handle names (none when the handle is stale), the inner and outer
// radius and pathing distance, the flags, the speed and the update timer. The speed, an enumeration, goes through
// SaveDataEndian with its own size, as the game's code calls it. The metadata argument is unused by these writes and
// the game's code shows no value for it: written 0.
void CombatApproachTargetPathController::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatPathController::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hTarget, 0);
    apSaveGameBuffer->SaveData(&fInnerRadius, sizeof(fInnerRadius), 0);
    apSaveGameBuffer->SaveData(&fOuterRadius, sizeof(fOuterRadius), 0);
    apSaveGameBuffer->SaveData(&fPathingDistance, sizeof(fPathingDistance), 0);
    Flags.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveDataEndian(&eSpeed, sizeof(eSpeed), sizeof(eSpeed), 0);
    UpdateTimer.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatApproachTargetPathController_SaveGame

// @f4 0x1411fa3d0
namespace ns_CombatFollowTargetPathController_Start {
class HandleManager;
class CombatController;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCountAndHandle, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class TESForm {
protected:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class Actor : public TESObjectREFR {
    uint8_t referenceData[0x328 - 0x30];

public:
    CombatController* pCombatController;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    NiPointer& operator=(T* replacement)
    {
        T* previous = object;
        if (previous != replacement) {
            if (replacement)
                replacement->IncRefCount();
            object = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* get() const { return object; }
    T* operator->() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState
extern "C" void MemoryManager_UpdateInitState(char* apManager, unsigned int* apState);
extern "C" float AITimer_fTimer;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class CombatAimController : public NiRefObject {
public:
    enum PRIORITY { kMatchTargetPriority = 3 };

    bool CanUpdate() const { return bUpdateDisabled == 0; }

    void Start()
    {
        if (AITimer_fTimer - fLastUpdate >= fUpdateInterval && CanUpdate())
            Update();
    }

private:
    virtual void ReservedSlot2();
    virtual void SaveGame(BGSSaveGameBuffer* buffer) const;
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual bool CheckAim(float time);
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void Update();

    uint8_t aimData[0x34 - 0x10];
    unsigned int : 1;
    unsigned int bUpdateDisabled : 1;
    float fLastUpdate;
    float fUpdateInterval;
};

class CombatMatchTargetAimController : public CombatAimController {
public:
    CombatMatchTargetAimController(CombatController* apController, BSPointerHandle<Actor> ahTarget,
        PRIORITY aePriority);

    static void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
    static void operator delete(void* memory) { GetMemoryManager().Deallocate(memory, false); }
};

template <class T>
class CombatFlagsT {
public:
    bool Test(T mask) const { return (iFlags & mask) != 0; }
    void Set(T mask) { iFlags |= mask; }

private:
    T iFlags;
};

class CombatPath {
    uint8_t pathData[0x10];

public:
    BSPointerHandle<Actor> hActor;
};

class CombatPathController : public NiRefObject {
    virtual void ReservedSlot2();
    virtual void SaveGame(BGSSaveGameBuffer* buffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* buffer);
    virtual void ReservedSlot5();

public:
    virtual void Start(CombatPath* apPath);

private:
    uint8_t pathControllerData[0x8];
};

class CombatFollowTargetPathController : public CombatPathController {
public:
    void Start(CombatPath* apPath) override;

private:
    enum { kSkipAimController = 1, kStartedAimController = 2 };

    BSPointerHandle<Actor> hTarget;
    uint8_t followData[0x28 - 0x1c];
    NiPointer<CombatAimController> spAimController;
    CombatFlagsT<int> Flags;
};

template <class T>
class CombatHandlePtrProxy {
public:
    explicit CombatHandlePtrProxy(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, pointer);
        resolved = pointer.get();
    }

    T* get() const { return resolved; }
    T* operator->() const { return resolved; }

private:
    // The owning pointer keeps the resolved object alive for the proxy's lifetime.
    NiPointer<T> pointer;
    T* resolved;
};

// src: PC_PDB_2019 0x1411fa3d0
void CombatFollowTargetPathController::Start(CombatPath* apPath)
{
    __declspec(align(16)) CombatHandlePtrProxy<Actor> spactor(apPath->hActor);

    if (spactor.get()) {
        if (spactor->pCombatController && !Flags.Test(kSkipAimController)) {
            spAimController = new CombatMatchTargetAimController(spactor->pCombatController, hTarget,
                CombatAimController::kMatchTargetPriority);
            spAimController->Start();
            Flags.Set(kStartedAimController);
        }
    }
}
}   // namespace ns_CombatFollowTargetPathController_Start

// @f4 0x1411fa9c0
namespace ns_CombatFollowTargetPathController_SaveGame {
// src: PC_PDB_2019 0x1411fa9c0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

class TESObjectREFR;
class Actor;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the object the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overload used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for float 0x1400088c0; SaveSimpleData<float> 0x1400086d0; SaveFormID<Actor,
// BSUntypedPointerHandle<21,5> > 0x14001e1d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class BGSLoadGameBuffer;
class CombatObject;
class CombatObjectSaveLoadManager;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (Save and its parameters)
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    static void Save(BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject);
};

// src: PDB 1.10.155 (base, the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

private:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (base: CombatAimControllerBase, itself a combat object)
class CombatAimController : public CombatObject
{
};

// src: PDB 1.10.155 (SaveGame; the size, 0x8)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x8];
};

// src: PDB 1.10.155 (member, SaveGame)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T Flags;
};

// src: PDB 1.10.155 (base, SaveGame; the size, 0x18)
class CombatPathController : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (base, members, SaveGame; the size, 0x38)
class CombatFollowTargetPathController : public CombatPathController
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    float fDistance;
    AITimer UpdateTimer;
    NiPointer<CombatAimController> spAimController;
    CombatFlagsT<int> Flags;
};

// Saves the path controller, then the target the handle names (none when the handle is stale), the distance to keep,
// the update timer, the aim controller and the flags. The metadata argument is unused by these writes and the game's
// code shows no value for it: written 0.
void CombatFollowTargetPathController::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatPathController::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hTarget, 0);
    apSaveGameBuffer->SaveData(&fDistance, sizeof(fDistance), 0);
    UpdateTimer.SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spAimController);
    Flags.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatFollowTargetPathController_SaveGame

// @f4 0x1411fbc00
namespace ns_CombatPathingGoalPolicyFollow_SaveGame {
class HandleManager;
class CombatPathingGoalPolicyFollow;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

private:
    friend class CombatPathingGoalPolicyFollow;

    long refCountAndHandle;
};

class TESForm {
protected:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <class T>
class NiPointer {
public:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

class BGSSaveLoadBuffer {
    friend class CombatPathingGoalPolicyFollow;

    uint8_t* data;
};

class BGSSaveGameBuffer {
    friend class CombatPathingGoalPolicyFollow;

public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);

protected:
    void ExpandBuffer(uint32_t size);

private:
    BGSSaveLoadBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pointer;
};

class CombatPathingSolution {
public:
    BSTSmartPointer<BSPathingSolution> spPath;
    float fPathParameter;
};

class BSPathingStreamWrite {
public:
    virtual void ReservedSlot0();
    virtual bool DoWrite(float value);

private:
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();

public:
    virtual bool DoWritePathingSolution(const BSTSmartPointer<BSPathingSolution>& solution);

private:
    virtual void ReservedSlot14();

public:
    virtual ~BSPathingStreamWrite();
};

class PathingStreamSaveGame : public BSPathingStreamWrite {
public:
    explicit PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    ~PathingStreamSaveGame() override;

private:
    BGSSaveGameBuffer* pSaveGameBuffer;
};

class CombatPathingGoalPolicyFollow {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t goalPolicyData[0x28];
    BSPointerHandle<Actor> hTarget;
    float fTargetAimHeading;
    float fTargetRadius;
    float fDistance;
    uint8_t goalLocationData[0x20];
    CombatPathingSolution TargetPath;
};

static_assert(offsetof(CombatPathingSolution, fPathParameter) == 0x8, "Path parameter offset");
static_assert(sizeof(CombatPathingGoalPolicyFollow) == 0x68, "Follow policy layout");
static_assert(sizeof(BGSSaveGameBuffer) == 0x18, "Save buffer layout");
static_assert(sizeof(PathingStreamSaveGame) == 0x10, "Save stream layout");

// src: PC_PDB_2019 0x1411fbc00
void CombatPathingGoalPolicyFollow::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    {
        __declspec(align(16)) NiPointer<Actor> target = { nullptr };
        BSPointerHandle<Actor> handle = hTarget;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, target);
        Actor* actor = target.object;
        apSaveGameBuffer->SaveFormID(actor, 0);
        if (actor) {
            BSHandleRefObject* referencedObject = actor;
            if ((_InterlockedDecrement(&referencedObject->refCountAndHandle) & 0x3ff) == 0)
                referencedObject->DeleteThis();
        }
    }

    {
        const float value = fTargetAimHeading;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned float*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }

    {
        const float value = fTargetRadius;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned float*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }

    {
        const float value = fDistance;
        const uint32_t endPosition = apSaveGameBuffer->iBufferPosition + sizeof(value);
        if (endPosition > apSaveGameBuffer->iBufferSize)
            apSaveGameBuffer->ExpandBuffer(endPosition);

        *reinterpret_cast<__unaligned float*>(
            apSaveGameBuffer->Buffer.data + apSaveGameBuffer->iBufferPosition) = value;
        apSaveGameBuffer->iBufferPosition = endPosition;
    }

    PathingStreamSaveGame saveStream(apSaveGameBuffer);
    BSPathingStreamWrite& stream = saveStream;
    stream.DoWritePathingSolution(TargetPath.spPath);
    stream.DoWrite(TargetPath.fPathParameter);
}
}   // namespace ns_CombatPathingGoalPolicyFollow_SaveGame

// @f4 0x1411fbd40
namespace ns_CombatPathingGoalPolicyFollow_LoadGame {
// src: PC_PDB_2019 (BSUntypedPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class Actor;

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);

    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};

// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), f4decomp_symbols.json (BSPathingStream::Trait<T>::Read)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool Unknown20();
    virtual bool Unknown28();
    virtual bool Unknown30();
    virtual bool Unknown38();
    virtual bool Unknown40();
    virtual bool Unknown48();
    virtual bool Unknown50();
    virtual bool Unknown58();
    virtual bool Unknown60();
    virtual bool Unknown68();
    virtual bool Unknown70(void* apSolution);
};

// A pathing stream over a save game.  src: PC_PDB_2019 PathingStreamLoadGame
class PathingStreamLoadGame : public BSPathingStreamRead {
public:
    PathingStreamLoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual ~PathingStreamLoadGame();

    BGSLoadGameBuffer* apLoadGameBuffer;
};

class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;

// A counted pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pObject;
};

// Reads and writes values on pathing streams.  src: f4decomp_symbols.json (BSPathingStream::Trait)
namespace BSPathingStream {
    template <class T>
    struct Trait;

    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue) { return arStream.ReadFloat(arValue); }
    };

    template <>
    struct Trait<BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> > {
        static bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arValue)
        {
            return arStream.Unknown70(&arValue);
        }
    };
}

class BSNavmesh;
class CombatNavmeshSearch;

// A triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriHandle
class BSFastNavmeshTriHandle {
public:
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// A point on a navmesh triangle.  src: PC_PDB_2019 BSFastNavmeshTriLocation
class BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
public:
    NiPoint3 Location;
};

// A path an actor follows and how far along it is.  src: PC_PDB_2019 CombatPathingSolution
class CombatPathingSolution {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        PathingStreamLoadGame stream(apLoadGameBuffer);
        BSPathingStream::Trait<BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> >::Read(stream, spPath);
        BSPathingStream::Trait<float>::Read(stream, fPosition);
    }

    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    float fPosition;
};

// A BSTTuple3<unsigned int, float, NiPoint3>.  src: PC_PDB_2019 BSTTuple3
struct Unknown_GoalLocation {
    uint32_t first;
    float second;
    NiPoint3 third;
};

// A BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 BSTArray
class Unknown_GoalLocationArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// src: PC_PDB_2019 CombatPathingGoalPolicyLocation
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    BSFastNavmeshTriLocation Goal;
};

// src: PC_PDB_2019 CombatPathingGoalPolicyStandard
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {
};

// A goal policy that follows a target actor.  src: PC_PDB_2019 CombatPathingGoalPolicyFollow
class CombatPathingGoalPolicyFollow : public CombatPathingGoalPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    float fTargetAimHeading;
    float fTargetRadius;
    float fDistance;
    Unknown_GoalLocationArray GoalLocationArray;
    uint32_t uiDesiredGoalIndex;
    uint32_t uiCurrentGoalIndex;
    CombatPathingSolution TargetPath;
};

// Reads the target, its heading, radius and distance, then the target's path from a save game.  src: PC_PDB_2019 0x1411fbd40
void CombatPathingGoalPolicyFollow::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->LoadFormID(hTarget);
    apLoadGameBuffer->LoadDataEndian(&fTargetAimHeading, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fTargetRadius, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fDistance, 4, 4);
    TargetPath.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatPathingGoalPolicyFollow_LoadGame

// @f4 0x1411fd020
namespace ns_BSTArray_Add_BSPathingLocation_u_char {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

class BSNavmeshInfo;
class Unknown_NavmeshArray;
class BSPathingCell;
class MovementMessage;

// A position on the navmesh.  src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& rhs);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const Unknown_NavmeshArray* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// A node of a virtual path.  src: PC_PDB_2019 BSVirtualPathingNode
class BSVirtualPathingNode {
public:
    BSVirtualPathingNode(const BSPathingLocation& aLocation, uint8_t aFlags);

    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
};

// A BSTArray on BSTSmallArrayHeapAllocator<112>.
template <class T>
class Unknown_Array {
public:
    T* Data()
    {
        T* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<T*>(local);
        } else {
            pData = static_cast<T*>(heap);
        }
        return pData;
    }

    template <class A0, class A1>
    void Construct(uint32_t index, A0 aArg0, A1 aArg1)
    {
        new (Data() + index) T(aArg0, aArg1);
    }

    // Appends an item built from the arguments and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x1411fd020 (BSTArray<BSVirtualPathingNode,BSTSmallArrayHeapAllocator<112> >::Add<BSPathingLocation,unsigned char>)
    uint32_t BSTArray_Add_BSPathingLocation_u_char(BSPathingLocation aP0, uint8_t aP1)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Construct(index, aP0, aP1);
        }
        return index;
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[112];
    };
    BSTArrayBase base;
};

template class Unknown_Array<BSVirtualPathingNode>;
}   // namespace ns_BSTArray_Add_BSPathingLocation_u_char

// @f4 0x1411fdc20
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathUtilities {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderStandard_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderStandard {
public:
    CombatPathBuilderStandard(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderStandard_ctor(this, actor, data); }
    virtual ~CombatPathBuilderStandard();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x1c8];
};
// src: RTTI
class CombatPathingGoalPolicyFollow {};
// src: RTTI
class CombatPathingSearchPolicyStandard {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatPathUtilities(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(actor), data);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathUtilities

// @f4 0x141208ff0
namespace ns_CombatNavmeshSearchT_ctor_CombatPathUtilities {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* apBase);                  // BSTArrayBase::BSTArrayBase

template <class T>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&Allocator);
        BSTArrayBase_ctor(&Base);
    }
    BSTArrayHeapAllocator Allocator;   // 00
    BSTArrayBase Base;                 // 10
};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* pPtr;
};
struct BSTSmartPointerIntrusiveRefCount;

class CombatPathBuilder;
class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual bool InitializeSearch(CombatNavmeshSearch* apSearch);
};

class CombatNavmeshSearch {
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual ~CombatNavmeshSearch();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // 170
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint32_t eSearchState;   // 1c8
};

class CombatTunnelPathController {
public:
    static float CalculateTunnelCost(const CombatPathingRequest& arRequest);
};

class CombatPathingGoalPolicyFollow {
public:
    CombatPathingGoalPolicyFollow() : pSearch(0), unk28(0), unk30(0), unk50(0xffffffffffffffffULL), unk58(0), unk60(0) {}
    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pSearch;   // 00
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    BSTArray<uint64_t> unk38;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t unk60;
};

class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard() : pSearch(0), unk08(0), unk10(0x10000), unk14(false) {}
    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pSearch;   // 00
    uint64_t unk08;
    uint32_t unk10;
    bool unk14;
};

template <class Base>
class CombatPathingSearchPolicyTunnel : public Base {
public:
    CombatPathingSearchPolicyTunnel() : fTunnelCost(0), bTunnelFound(false) {}
    void Setup(CombatNavmeshSearch* apSearch) {
        Base::Setup(apSearch);
        fTunnelCost = CombatTunnelPathController::CalculateTunnelCost(*Base::pSearch->spRequest);
        bTunnelFound = false;
    }

    float fTunnelCost;   // 18
    bool bTunnelFound;   // 1c
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
};

// src: PC_PDB_2019 0x141208ff0
template <>
CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest) {
    if (!spRequest->InitializeSearch(this))
        eSearchState = 2;
    CombatPathingGoalPolicyFollow::Setup(this);
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::Setup(this);
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathUtilities

// @f4 0x141209520
namespace ns_CombatPathT_ctor_CombatPathUtilities_2 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO_2;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO_2), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : unk68(0) {}
    virtual ~CombatPathDestinationRef();
    int unk68;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : unk78(0) {}
    virtual ~CombatPathDestinationActor();
    int unk78;
};

class TrackedSet {
public:
    TrackedSet();
    char data[0x30];
};
class CombatPathingGoalPolicyFollow;
class CombatPathingSearchPolicyStandard;
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    TrackedSet set;
};
class CombatPathDestinationFollowActor : public CombatPathDestinationActor {
public:
    CombatPathDestinationFollowActor() : unk80(0) {}
    virtual ~CombatPathDestinationFollowActor();
    int unk80;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x141209520
template <>
CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_2

// @f4 0x141209720
namespace ns_CombatPathT_ctor_CombatPathUtilities_5 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO_2;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO_2), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : unk68(0) {}
    virtual ~CombatPathDestinationRef();
    int unk68;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : unk78(0) {}
    virtual ~CombatPathDestinationActor();
    int unk78;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x141209720
template <>
CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_5

// @f4 0x141209970
namespace ns_CombatPathT_ctor_CombatPathUtilities_9 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO_2;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO_2), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : unk68(0) {}
    virtual ~CombatPathDestinationRef();
    int unk68;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : unk78(0) {}
    virtual ~CombatPathDestinationActor();
    int unk78;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x141209970
template <>
CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_9

// @f4 0x14120a690
namespace ns_CombatPathT_ctor_CombatPathUtilities_37 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO_2;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO_2), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : unk68(0) {}
    virtual ~CombatPathDestinationRef();
    int unk68;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : unk78(0) {}
    virtual ~CombatPathDestinationActor();
    int unk78;
};

class TrackedSet {
public:
    TrackedSet();
    char data[0x30];
};
class CombatPathingGoalPolicyFollow;
class CombatPathingSearchPolicyStandard;
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    TrackedSet set;
};
class CombatPathDestinationFollowActor : public CombatPathDestinationActor {
public:
    CombatPathDestinationFollowActor() : unk80(0) {}
    virtual ~CombatPathDestinationFollowActor();
    int unk80;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120a690
template <>
CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_37

// @f4 0x14120a890
namespace ns_CombatPathT_ctor_CombatPathUtilities_40 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO_2;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO_2), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : unk68(0) {}
    virtual ~CombatPathDestinationRef();
    int unk68;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : unk78(0) {}
    virtual ~CombatPathDestinationActor();
    int unk78;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120a890
template <>
CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_40

// @f4 0x14120aae0
namespace ns_CombatPathT_ctor_CombatPathUtilities_44 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO_2;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO_2), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : unk68(0) {}
    virtual ~CombatPathDestinationRef();
    int unk68;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : unk78(0) {}
    virtual ~CombatPathDestinationActor();
    int unk78;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120aae0
template <>
CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_44

// @f4 0x14120b7f0
namespace ns_CombatPathT_ctor_CombatPathUtilities_72 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO_2;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO_2), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : unk68(0) {}
    virtual ~CombatPathDestinationRef();
    int unk68;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : unk78(0) {}
    virtual ~CombatPathDestinationActor();
    int unk78;
};

class TrackedSet {
public:
    TrackedSet();
    char data[0x30];
};
class CombatPathingGoalPolicyFollow;
class CombatPathingSearchPolicyStandard;
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    TrackedSet set;
};
class CombatPathDestinationFollowActor : public CombatPathDestinationActor {
public:
    CombatPathDestinationFollowActor() : unk80(0) {}
    virtual ~CombatPathDestinationFollowActor();
    int unk80;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120b7f0
template <>
CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_72

// @f4 0x14120b9f0
namespace ns_CombatPathT_ctor_CombatPathUtilities_75 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO_2;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO_2), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : unk68(0) {}
    virtual ~CombatPathDestinationRef();
    int unk68;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : unk78(0) {}
    virtual ~CombatPathDestinationActor();
    int unk78;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120b9f0
template <>
CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_75

// @f4 0x14120bc40
namespace ns_CombatPathT_ctor_CombatPathUtilities_79 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO_2;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO_2), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : unk68(0) {}
    virtual ~CombatPathDestinationRef();
    int unk68;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : unk78(0) {}
    virtual ~CombatPathDestinationActor();
    int unk78;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120bc40
template <>
CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_79

// @f4 0x14120c8f0
namespace ns_CombatPathT_ctor_CombatPathUtilities_107 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO_2;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : unk00(0) {}
    void* unk00;
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO_2), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : unk68(0) {}
    virtual ~CombatPathDestinationRef();
    int unk68;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : unk78(0) {}
    virtual ~CombatPathDestinationActor();
    int unk78;
};

class TrackedSet {
public:
    TrackedSet();
    char data[0x30];
};
class CombatPathingGoalPolicyFollow;
class CombatPathingSearchPolicyStandard;
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    TrackedSet set;
};
class CombatPathDestinationFollowActor : public CombatPathDestinationActor {
public:
    CombatPathDestinationFollowActor() : unk80(0) {}
    virtual ~CombatPathDestinationFollowActor();
    int unk80;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120c8f0
template <>
CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_107

// @f4 0x14120cb10
namespace ns_CombatPathT_ctor_CombatPathUtilities_109 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO_2;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO_2), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : unk68(0) {}
    virtual ~CombatPathDestinationRef();
    int unk68;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : unk78(0) {}
    virtual ~CombatPathDestinationActor();
    int unk78;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120cb10
template <>
CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_109

// @f4 0x14120cc40
namespace ns_CombatPathT_ctor_CombatPathUtilities_111 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO_2;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO_2), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120cc40
template <>
CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_111

// @f4 0x14120cd80
namespace ns_CombatPathT_ctor_CombatPathUtilities_113 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO_2;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO_2), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : unk68(0) {}
    virtual ~CombatPathDestinationRef();
    int unk68;
    Range2_b range6c;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120cd80
template <>
CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_113

// @f4 0x14120d060
namespace ns_CombatPathT_ctor_CombatPathUtilities_119 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO_2;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatPathRequestLanding {
public:
    CombatPathRequestLanding();
    char data[0x18];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO_2), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120d060
template <>
CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_119

// @f4 0x14120d360
namespace ns_CombatPathT_ctor_CombatPathUtilities_125 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO_2;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatPathRequestOrbit {
public:
    CombatPathRequestOrbit();
    char data[0x10];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO_2), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120d360
template <>
CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_125

// @f4 0x14120d9f0
namespace ns_CombatPathT_ctor_CombatPathUtilities_134 {
extern long NiRefObject_ms_uiObjects;
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    unsigned int refCount;
};
class CombatObject : public NiRefObject {};
struct AITimer {
    AITimer() : fStartTime(-FLT_MAX),fTargetTime(-FLT_MAX) {}
    float fStartTime,fTargetTime;
};
template<class T> struct CombatFlagsT {
    CombatFlagsT() : bits(0) {}
    T bits;
};
class CombatPathController;
template<class T> struct CombatPointer {
    CombatPointer() : pointer(0) {}
    T* pointer;
};
struct ActorHandle { ActorHandle() : value(0) {} unsigned int value; };
class CombatPath : public CombatObject {
public:
    CombatPath() {}
    virtual ~CombatPath();
    ActorHandle hActor;
    int eState,eLastState,eSpeed;
    AITimer RetryTimer,WaitTimer;
    CombatPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathRequestWeightedMultiGoal();
    unsigned char requestState[32];
};
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
class CombatPathDestinationLocations {
public:
    CombatPathDestinationLocations() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
template<class Path,class Request,class Destination> class CombatPathT : public Path,public Request,public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};
// src: PC_PDB_2019 0x14120d9f0
template<> CombatPathT<CombatPath,CombatPathRequestWeightedMultiGoal,CombatPathDestinationLocations>::CombatPathT() {}

}   // namespace ns_CombatPathT_ctor_CombatPathUtilities_134

// @f4 0x14120de50
namespace ns_CombatPathDestinationRefs_ctor_CombatPathDestinationRefs {
// Constructor of a destination reference list: copies the destination data (when a source is
// given), then the extra values, and starts the list part.

struct DestData {
    uint32_t a;       // +0x00
    uint32_t b;       // +0x04
    uint32_t c;       // +0x08
    uint32_t unk0c;
    uint64_t d;       // +0x10
    uint32_t e;       // +0x18
    uint32_t unk1c;
    DestData(const DestData* s) : a(s->a), b(s->b), c(s->c), d(s->d), e(s->e) {}
};

struct IdPair {
    uint32_t first;
    uint32_t second;
};

class SubList_BSTArray_ctor_CombatPathUtilities_3 {
public:
    SubList_BSTArray_ctor_CombatPathUtilities_3(const SubList_BSTArray_ctor_CombatPathUtilities_3& other);
    uint8_t unk[0x20];
};

class CombatPathDestinationRef : public DestData {
public:
    CombatPathDestinationRef(const CombatPathDestinationRef* src) : DestData(src), value(src->value), ids(src->ids) {}
    virtual ~CombatPathDestinationRef();
    uint32_t value;    // +0x28
    IdPair ids;        // +0x2c
    uint32_t unk34;
};

class CombatPathDestinationRefs : public CombatPathDestinationRef {
public:
    CombatPathDestinationRefs(const CombatPathDestinationRefs* src);
    virtual ~CombatPathDestinationRefs();
    SubList_BSTArray_ctor_CombatPathUtilities_3 list;  // +0x38
};

// src: RTTI (class names)
CombatPathDestinationRefs::CombatPathDestinationRefs(const CombatPathDestinationRefs* src)
    : CombatPathDestinationRef(src), list(src->list)
{
}
}   // namespace ns_CombatPathDestinationRefs_ctor_CombatPathDestinationRefs

// @f4 0x14120e210
namespace ns_CombatPathingRequestAdapter_ctor_BSPathingRequest {
class NiRefObject {
public:
    virtual ~NiRefObject();
    volatile long refCount;
};

template <class T>
struct NiPointer {
    __forceinline NiPointer() : object(0) {}
    __forceinline NiPointer& operator=(T* other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        T* old = object;
        if (old != other) {
            object = other;
            other = old;
        }
        if (other) {
            if (_InterlockedDecrement(&other->refCount) == 0) {
                delete other;
            }
        }
        return *this;
    }
    T* object;
};

class CombatPathingRequest;
void BSPathingRequest_CopyTo(NiRefObject* request, void* adapter);

class __declspec(novtable) PathingRequestAdapter {
public:
    __forceinline PathingRequestAdapter() {
        CombatPathingRequest_ctor();
    }
    virtual ~PathingRequestAdapter();
    void CombatPathingRequest_ctor();

    uint8_t unk08[0x160];
};

class CombatPathingRequestAdapter : public PathingRequestAdapter {
public:
    CombatPathingRequestAdapter(NiRefObject* request);
    virtual ~CombatPathingRequestAdapter();

    NiPointer<NiRefObject> request;
};

CombatPathingRequestAdapter::CombatPathingRequestAdapter(NiRefObject* request) {
    this->request = request;
    BSPathingRequest_CopyTo(this->request.object, this);
}
}   // namespace ns_CombatPathingRequestAdapter_ctor_BSPathingRequest

// @f4 0x1412100f0
namespace ns_CombatPathT_dtor_CombatPathUtilities_15 {
// Stand-in for the CombatSharedPathT<CombatCoveredPath> base (src: RTTI); its destructor is CombatSharedPathT_CombatCoveredPath_dtor.
class CombatPathBase_CombatSharedPathT_CombatCoveredPath_dtor
{
public:
    virtual ~CombatPathBase_CombatSharedPathT_CombatCoveredPath_dtor();

    char pad08[0xc];
    uint32_t state;             // 0x14
};

class RefObject
{
public:
    virtual ~RefObject();
    volatile long refCount;     // 0x08
};

class CombatCoveredPath;
template <class T> class CombatSharedPathT;
class CombatPathRequestStraightPath;
class CombatPathDestinationLocation;

void CombatPath_Fail(void* path);

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathBase_CombatSharedPathT_CombatCoveredPath_dtor
{
public:
    virtual ~CombatPathT();

    char pad18[0xd0 - 0x18];
    RefObject* shared;    // 0xd0
};

template <class Path, class Request, class Destination>
CombatPathT<Path, Request, Destination>::~CombatPathT()
{
    if (state - 1 <= 3)
        CombatPath_Fail(this);
    RefObject* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>;
}   // namespace ns_CombatPathT_dtor_CombatPathUtilities_15

// @f4 0x141211320
namespace ns_CombatPathT_dtor_CombatPathUtilities_56 {
// Stand-in for the CombatPath base (src: RTTI); its destructor is CombatPath_dtor.
class CombatPathBase_CombatPath_dtor
{
public:
    virtual ~CombatPathBase_CombatPath_dtor();

    char pad08[0xc];
    uint32_t state;             // 0x14
};

class RefObject_1411211320
{
public:
    virtual ~RefObject_1411211320();
    volatile long refCount;     // 0x08
};

class CombatPath;
class CombatPathRequestFlyingAttack;
class CombatPathDestinationNone;

void CombatPath_Fail(void* path);

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathBase_CombatPath_dtor
{
public:
    virtual ~CombatPathT();

    char pad18[0x28];
    RefObject_1411211320* shared;   // 0x40
};

template <class Path, class Request, class Destination>
CombatPathT<Path, Request, Destination>::~CombatPathT()
{
    if (state - 1 <= 3)
        CombatPath_Fail(this);
    RefObject_1411211320* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
}

template class CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_dtor_CombatPathUtilities_56

// @f4 0x141211ad0
namespace ns_CombatPathRequestWeightedMultiGoal_dtor {
// src: PC_PDB_2019 0x141211ad0
// CombatPathRequestWeightedMultiGoal::~CombatPathRequestWeightedMultiGoal() (Game/AI/Combat/CombatPathUtilities.cpp):
// frees the goal costs, then the multi-goal request part (releases its goals).

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// The goals a request refers to (reduced: reference count at +8, deleted through the virtual destructor).
class CombatPathGoals
{
public:
    virtual ~CombatPathGoals();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

// src: PC_PDB_2019 (CombatPathRequestMultiGoal, reduced)
class CombatPathRequestMultiGoal
{
public:
    BSTSmartPointer<CombatPathGoals> spGoals;   // 00
};

// src: PC_PDB_2019 (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal : public CombatPathRequestMultiGoal
{
public:
    ~CombatPathRequestWeightedMultiGoal();

    BSTArray<float, BSTArrayHeapAllocator> CostArray;   // 08
};

CombatPathRequestWeightedMultiGoal::~CombatPathRequestWeightedMultiGoal()
{
}
}   // namespace ns_CombatPathRequestWeightedMultiGoal_dtor

// @f4 0x14121bf00
namespace ns_CombatPathRequest_Build_CombatPathUtilities {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct OwnedObject;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class Shared {
public:
    virtual void Unk00(uint32_t flags);     // called with 1 when the last reference goes

    // Drops one reference; the last one releases the object.
    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&unk08)) == 0)
            Unk00(1);
    }

    uint32_t unk08;                 // 0x08  reference count
};

// Owning reference to a Shared.
struct SharedRef {
    SharedRef(Shared* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
    }
    ~SharedRef()
    {
        if (object)
            object->DecRef();
    }

    Shared* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request {
    uint32_t unk00;                 // 0x00  reference count
};

Request* BSPathingSolution_ctor(void* memory);         // constructs the request in memory
void BSPathingSolution_dtor(Request* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef {
    RequestRef(Request* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef()
    {
        Request* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request* request;
};

// The object whose first field the request is made for.
struct Source {
    Shared* target;       // 0x00
};

struct Queue;
struct Handler;

extern Queue* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern Handler* BSTSingletonSDMBase_pinstanceS_112;

bool BSPathing_BuildPath(Queue* queue, const SharedRef& target, const RequestRef& request);
bool CombatPathManager_SetPath(Handler* handler, void* argument, const SharedRef& target,
                   const RequestRef& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_Build_CombatPathUtilities(Source* source, void* argument)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    RequestRef request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, source->target, request);
    return queued ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, argument, source->target, request) : false;
}
}   // namespace ns_CombatPathRequest_Build_CombatPathUtilities

// @f4 0x14121c070
namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_Build {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

struct _14121c070_Node {
    long refCount;
};

struct _14121c070_NodePtr {
    _14121c070_Node* ptr;
    _14121c070_NodePtr(_14121c070_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c070_NodePtr() {
        _14121c070_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
        }
    }
};

struct _14121c070_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14121c070_RefPtr {
    _14121c070_Ref* ptr;
    _14121c070_RefPtr(_14121c070_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c070_RefPtr() {
        _14121c070_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const _14121c070_RefPtr& a, _14121c070_NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const _14121c070_RefPtr& a, _14121c070_NodePtr* n);
}

// Allocates a tracking node and registers it in both global tables.
// src: reasoned name
bool RegisterTrackingNode(_14121c070_Ref** self, void* arg2) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    _14121c070_NodePtr node(mem ? (_14121c070_Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, *self, &node);
    return ok ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, arg2, *self, &node) : false;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_Build

// @f4 0x14121c1e0
namespace ns_CombatPathRequest_CombatPathingRequestStandard_Build {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

struct _14121c1e0_Node {
    long refCount;
};

struct _14121c1e0_NodePtr {
    _14121c1e0_Node* ptr;
    _14121c1e0_NodePtr(_14121c1e0_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c1e0_NodePtr() {
        _14121c1e0_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
        }
    }
};

struct _14121c1e0_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14121c1e0_RefPtr {
    _14121c1e0_Ref* ptr;
    _14121c1e0_RefPtr(_14121c1e0_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c1e0_RefPtr() {
        _14121c1e0_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const _14121c1e0_RefPtr& a, _14121c1e0_NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const _14121c1e0_RefPtr& a, _14121c1e0_NodePtr* n);
}

// Allocates a tracking node and registers it in both global tables.
// src: reasoned name
bool RegisterTrackingNode(_14121c1e0_Ref** self, void* arg2) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    _14121c1e0_NodePtr node(mem ? (_14121c1e0_Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, *self, &node);
    return ok ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, arg2, *self, &node) : false;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestStandard_Build

// @f4 0x14121c350
namespace ns_CombatPathRequestAdapter_PathingRequestFly_Build {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
void BSPathingRequest_CopyTo(void* obj, void* sub);
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

struct _14121c350_Node {
    long refCount;
};

struct _14121c350_NodePtr {
    _14121c350_Node* ptr;
    _14121c350_NodePtr(_14121c350_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c350_NodePtr() {
        _14121c350_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
        }
    }
};

struct _14121c350_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14121c350_Owner {
    uint8_t pad00[0x168];
    _14121c350_Ref* sub;
};

struct _14121c350_OwnerPtr {
    _14121c350_Owner* ptr;
};

struct _14121c350_RefPtr {
    _14121c350_Ref* ptr;
    _14121c350_RefPtr(_14121c350_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c350_RefPtr() {
        _14121c350_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const _14121c350_RefPtr& a, _14121c350_NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const _14121c350_RefPtr& a, _14121c350_NodePtr* n);
}

// Attaches owner sub-reference and registers tracking node in both global tables.
// src: reasoned name
bool RegisterOwnerTrackingNode(_14121c350_OwnerPtr* owner, void* arg2) {
    _14121c350_Ref* r = owner->ptr->sub;
    _14121c350_RefPtr sub(r);
    BSPathingRequest_CopyTo(owner->ptr, r);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    _14121c350_NodePtr node(mem ? (_14121c350_Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, r, &node);
    return ok ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, arg2, r, &node) : false;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFly_Build

// @f4 0x14121c4f0
namespace ns_CombatPathRequestAdapter_PathingRequestFlyAction_Build {
// A reference-counted object whose count sits at 0x08.  src: RTTI layout of NiRefObject (modding community)
class Unknown_Object {
public:
    virtual ~Unknown_Object();

    int unk08;
};

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
        }
    }
    Unknown_Ref(const Unknown_Ref& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->unk08))) {
            delete held;
        }
    }

    Unknown_Object* object;
};

// A block whose reference count sits at 0x00.
class Unknown_Data {
public:
    int unk00;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

Unknown_Data* BSPathingSolution_ctor(void* memory);
void BSPathingSolution_dtor(Unknown_Data* data);

// Holds a reference to an Unknown_Data.
class Unknown_DataRef {
public:
    explicit Unknown_DataRef(Unknown_Data* data) : data(data)
    {
        if (data) {
            _InterlockedIncrement(reinterpret_cast<long*>(&data->unk00));
        }
    }
    ~Unknown_DataRef()
    {
        Unknown_Data* held = data;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->unk00))) {
            BSPathingSolution_dtor(held);
            GetMemoryManager().Deallocate(held, false);
        }
    }

    Unknown_Data* data;
};

class Unknown_Arg;

class Unknown_Source {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    Unknown_Object* unk168;
};

class Unknown1458ceb18;
extern Unknown1458ceb18* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
class Unknown145a5c770;
extern Unknown145a5c770* BSTSingletonSDMBase_pinstanceS_112;

void BSPathingRequest_CopyTo(Unknown_Source* source, Unknown_Object* object);
bool BSPathing_BuildPath(Unknown1458ceb18* manager, const Unknown_Ref& ref, Unknown_DataRef* data);
bool CombatPathManager_SetPath(Unknown145a5c770* owner, Unknown_Arg* arg, const Unknown_Ref& ref, Unknown_DataRef* data);

class Unknown14121c4f0 {
public:
    Unknown_Source* unk00;

    bool CombatPathRequestAdapter_PathingRequestFlyAction_Build(Unknown_Arg* arg);
};

bool Unknown14121c4f0::CombatPathRequestAdapter_PathingRequestFlyAction_Build(Unknown_Arg* arg)
{
    Unknown_Ref object(unk00->unk168);
    BSPathingRequest_CopyTo(unk00, object.object);
    void* memory = GetMemoryManager().Allocate(0xb0, 0, false);
    Unknown_DataRef data(memory ? BSPathingSolution_ctor(memory) : nullptr);
    bool added = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, Unknown_Ref(object), &data);
    return added ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, arg, object.object, &data) : false;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyAction_Build

// @f4 0x14121c690
namespace ns_CombatPathRequestAdapter_PathingRequestFlyHover_Build {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
void BSPathingRequest_CopyTo(void* obj, void* sub);
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

struct _14121c690_Node {
    long refCount;
};

struct _14121c690_NodePtr {
    _14121c690_Node* ptr;
    _14121c690_NodePtr(_14121c690_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c690_NodePtr() {
        _14121c690_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
        }
    }
};

struct _14121c690_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14121c690_Owner {
    uint8_t pad00[0x168];
    _14121c690_Ref* sub;
};

struct _14121c690_OwnerPtr {
    _14121c690_Owner* ptr;
};

struct _14121c690_RefPtr {
    _14121c690_Ref* ptr;
    _14121c690_RefPtr(_14121c690_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c690_RefPtr() {
        _14121c690_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const _14121c690_RefPtr& a, _14121c690_NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const _14121c690_RefPtr& a, _14121c690_NodePtr* n);
}

// Attaches owner sub-reference and registers tracking node in both global tables.
// src: reasoned name
bool RegisterOwnerTrackingNode(_14121c690_OwnerPtr* owner, void* arg2) {
    _14121c690_Ref* r = owner->ptr->sub;
    _14121c690_RefPtr sub(r);
    BSPathingRequest_CopyTo(owner->ptr, r);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    _14121c690_NodePtr node(mem ? (_14121c690_Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, r, &node);
    return ok ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, arg2, r, &node) : false;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyHover_Build

// @f4 0x14121c830
namespace ns_CombatPathRequestAdapter_PathingRequestFlyLand_Build {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
void BSPathingRequest_CopyTo(void* obj, void* sub);
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

struct _14121c830_Node {
    long refCount;
};

struct _14121c830_NodePtr {
    _14121c830_Node* ptr;
    _14121c830_NodePtr(_14121c830_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c830_NodePtr() {
        _14121c830_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
        }
    }
};

struct _14121c830_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14121c830_Owner {
    uint8_t pad00[0x168];
    _14121c830_Ref* sub;
};

struct _14121c830_OwnerPtr {
    _14121c830_Owner* ptr;
};

struct _14121c830_RefPtr {
    _14121c830_Ref* ptr;
    _14121c830_RefPtr(_14121c830_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c830_RefPtr() {
        _14121c830_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const _14121c830_RefPtr& a, _14121c830_NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const _14121c830_RefPtr& a, _14121c830_NodePtr* n);
}

// Attaches owner sub-reference and registers tracking node in both global tables.
// src: reasoned name
bool RegisterOwnerTrackingNode(_14121c830_OwnerPtr* owner, void* arg2) {
    _14121c830_Ref* r = owner->ptr->sub;
    _14121c830_RefPtr sub(r);
    BSPathingRequest_CopyTo(owner->ptr, r);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    _14121c830_NodePtr node(mem ? (_14121c830_Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, r, &node);
    return ok ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, arg2, r, &node) : false;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyLand_Build

// @f4 0x14121c9d0
namespace ns_CombatPathRequestAdapter_PathingRequestFlyOrbit_Build {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
void BSPathingRequest_CopyTo(void* obj, void* sub);
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

struct _14121c9d0_Node {
    long refCount;
};

struct _14121c9d0_NodePtr {
    _14121c9d0_Node* ptr;
    _14121c9d0_NodePtr(_14121c9d0_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c9d0_NodePtr() {
        _14121c9d0_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
        }
    }
};

struct _14121c9d0_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14121c9d0_Owner {
    uint8_t pad00[0x168];
    _14121c9d0_Ref* sub;
};

struct _14121c9d0_OwnerPtr {
    _14121c9d0_Owner* ptr;
};

struct _14121c9d0_RefPtr {
    _14121c9d0_Ref* ptr;
    _14121c9d0_RefPtr(_14121c9d0_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14121c9d0_RefPtr() {
        _14121c9d0_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const _14121c9d0_RefPtr& a, _14121c9d0_NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const _14121c9d0_RefPtr& a, _14121c9d0_NodePtr* n);
}

// Attaches owner sub-reference and registers tracking node in both global tables.
// src: reasoned name
bool RegisterOwnerTrackingNode(_14121c9d0_OwnerPtr* owner, void* arg2) {
    _14121c9d0_Ref* r = owner->ptr->sub;
    _14121c9d0_RefPtr sub(r);
    BSPathingRequest_CopyTo(owner->ptr, r);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    _14121c9d0_NodePtr node(mem ? (_14121c9d0_Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, r, &node);
    return ok ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, arg2, r, &node) : false;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyOrbit_Build

// @f4 0x14121cb70
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathUtilities {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void BSPathingSolution_dtor(SharedObject* object);

inline void SharedObject::Destroy()
{
    BSPathingSolution_dtor(this);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
}

struct SharedPointer {
    SharedObject* object;
    void Release() {
        if (object) {
            object->Release();
        }
    }
};

struct CountedBase {
    virtual void* DeleteThis(uint32_t flags);
    virtual int GetType();
    int field_08;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&field_08)) == 0) {
            DeleteThis(1);
        }
    }
};

struct CountedPointer {
    CountedBase* object;
    CountedPointer(const CountedPointer& other) {
        object = other.object;
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->field_08));
        }
    }
    ~CountedPointer() {
        if (object) {
            object->Release();
        }
    }
};

struct Owner {
    int field_00;
    int field_04;
    char member[8];
};

int CombatPathingRequestGeneric_GetClassType_CombatPathUtilities();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_CombatPathUtilities(Owner* owner, const CountedPointer& holder, SharedPointer& shared)
{
    bool result;
    if (holder.object && holder.object->GetType() == CombatPathingRequestGeneric_GetClassType_CombatPathUtilities()) {
        CountedPointer local(holder);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), shared);
    } else {
        result = false;
    }
    shared.Release();
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathUtilities

// @f4 0x14121cc70
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathUtilities_2 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void BSPathingSolution_dtor(SharedObject* object);

inline void SharedObject::Destroy()
{
    BSPathingSolution_dtor(this);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
}

struct SharedPointer {
    SharedObject* object;
    void Release() {
        if (object) {
            object->Release();
        }
    }
};

struct CountedBase {
    virtual void* DeleteThis(uint32_t flags);
    virtual int GetType();
    int field_08;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&field_08)) == 0) {
            DeleteThis(1);
        }
    }
};

struct CountedPointer {
    CountedBase* object;
    CountedPointer(const CountedPointer& other) {
        object = other.object;
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->field_08));
        }
    }
    ~CountedPointer() {
        if (object) {
            object->Release();
        }
    }
};

struct Owner {
    int field_00;
    int field_04;
    char member[8];
};

int CombatPathingRequestGeneric_GetClassType_CombatBehaviorCloseMovement();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_CombatPathUtilities_2(Owner* owner, const CountedPointer& holder, SharedPointer& shared)
{
    bool result;
    if (holder.object && holder.object->GetType() == CombatPathingRequestGeneric_GetClassType_CombatBehaviorCloseMovement()) {
        CountedPointer local(holder);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), shared);
    } else {
        result = false;
    }
    shared.Release();
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathUtilities_2

// @f4 0x14121ebe0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_46 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A combat path that keeps to cover.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatCoveredPath : public CombatObjectBase {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();

    uint8_t unknown10[0x68];
};

// The goals of a path request with several goals.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatPathRequestMultiGoal {
public:
    CombatPathRequestMultiGoal() : actor(0) {}

    void* actor;
    BSTArray goals;
};

// A destination of several locations.  src: modding community (Buffout 4 PDB, name)
class CombatPathDestinationLocations {
};

// A combat path built from a path type, a request type and a destination type.  src: modding community (Buffout 4 PDB, name)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    ~CombatPathT();
};


// Allocates and constructs a new CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().Allocate(0x98, 0, false);  // sizeof(CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>)
    return memory ? new (memory) CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations> : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_46

// @f4 0x1412206d0
namespace ns_CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest {
extern __declspec(thread) int etMemContextS_2;
struct Context { int previous;Context(int value):previous(etMemContextS_2){etMemContextS_2=value;}~Context(){etMemContextS_2=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Allocated{static void* operator new(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,0,false);}};
struct Inner_PathingRequestFlyLand_ctor_void:Allocated{char fields[0x180];Inner_PathingRequestFlyLand_ctor_void();};
struct Outer_CombatPathingRequestAdapter_ctor:Allocated{virtual void Destroy(unsigned);long count;char fields[0x164];Outer_CombatPathingRequestAdapter_ctor(Inner_PathingRequestFlyLand_ctor_void*);};
struct Owner{Outer_CombatPathingRequestAdapter_ctor* value;Outer_CombatPathingRequestAdapter_ctor* CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest();};
Outer_CombatPathingRequestAdapter_ctor* Owner::CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest(){Outer_CombatPathingRequestAdapter_ctor* created=new Outer_CombatPathingRequestAdapter_ctor(new Inner_PathingRequestFlyLand_ctor_void);Outer_CombatPathingRequestAdapter_ctor* old=value;if(created!=old){if(created)_InterlockedIncrement(&created->count);value=created;if(old&&!_InterlockedDecrement(&old->count))old->Destroy(1);}return value;}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest

// @f4 0x14122c7e0
namespace ns_CombatPathRequest_LoadGame_CombatPathUtilities {

struct RefCounted;

struct RefCountedVtable
{
    void* (*destroy)(RefCounted* object, uint32_t flags);
};

struct RefCounted
{
    const RefCountedVtable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
};

struct RefPtr
{
    RefCounted* object;

    RefPtr() : object(0) {}
    RefPtr(const RefPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefPtr& operator=(const RefPtr& other)
    {
        RefPtr copy(other);
        RefCounted* previous = object;
        if (previous != copy.object) {
            object = copy.object;
            copy.object = previous;
        }
        return *this;
    }
    ~RefPtr() { Release(object); }

    static void Release(RefCounted* target)
    {
        if (target && _InterlockedDecrement(reinterpret_cast<long*>(&target->refCount)) == 0) {
            target->vtable->destroy(target, 1);
        }
    }
};

struct Source;

struct SourceVtable
{
    void* reserved[13];
    void (*fetch)(Source* source, RefPtr* result);
};

struct Source
{
    const SourceVtable* vtable;
    uint8_t field_08[8];
};

extern void PathingStreamLoadGame_ctor(Source* source);
extern void PathingStreamLoadGame_dtor(Source* source);

struct SourceScope
{
    Source source;
    SourceScope() { PathingStreamLoadGame_ctor(&source); }
    ~SourceScope() { PathingStreamLoadGame_dtor(&source); }
};

// Fetches a reference-counted object from a temporary source and stores it in a smart pointer.
void CombatPathRequest_LoadGame_CombatPathUtilities(RefPtr* destination)
{
    SourceScope scope;
    RefPtr fetched;
    scope.source.vtable->fetch(&scope.source, &fetched);
    *destination = fetched;
}

}   // namespace ns_CombatPathRequest_LoadGame_CombatPathUtilities

// @f4 0x14122c880
namespace ns_CombatPathRequest_CombatPathingRequestStandard_LoadGame {

struct RefCounted;

struct RefCountedVtable
{
    void* (*destroy)(RefCounted* object, uint32_t flags);
};

struct RefCounted
{
    const RefCountedVtable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
};

struct RefPtr
{
    RefCounted* object;

    RefPtr() : object(0) {}
    RefPtr(const RefPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefPtr& operator=(const RefPtr& other)
    {
        RefPtr copy(other);
        RefCounted* previous = object;
        if (previous != copy.object) {
            object = copy.object;
            copy.object = previous;
        }
        return *this;
    }
    ~RefPtr() { Release(object); }

    static void Release(RefCounted* target)
    {
        if (target && _InterlockedDecrement(reinterpret_cast<long*>(&target->refCount)) == 0) {
            target->vtable->destroy(target, 1);
        }
    }
};

struct Source;

struct SourceVtable
{
    void* reserved[13];
    void (*fetch)(Source* source, RefPtr* result);
};

struct Source
{
    const SourceVtable* vtable;
    uint8_t field_08[8];
};

extern void PathingStreamLoadGame_ctor(Source* source);
extern void PathingStreamLoadGame_dtor(Source* source);

struct SourceScope
{
    Source source;
    SourceScope() { PathingStreamLoadGame_ctor(&source); }
    ~SourceScope() { PathingStreamLoadGame_dtor(&source); }
};

// Fetches a reference-counted object from a temporary source and stores it in a smart pointer.
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(RefPtr* destination)
{
    SourceScope scope;
    RefPtr fetched;
    scope.source.vtable->fetch(&scope.source, &fetched);
    *destination = fetched;
}

}   // namespace ns_CombatPathRequest_CombatPathingRequestStandard_LoadGame

// @f4 0x141234020
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_2 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationActor_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141234020_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234020_SmartPtr1 {
    _141234020_RefObj* ptr;

    _141234020_SmartPtr1(const _141234020_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234020_SmartPtr1() {
        _141234020_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234020_RefObj2 {
    volatile long refCount;
};

struct _141234020_SmartPtr2 {
    _141234020_RefObj2* ptr;

    _141234020_SmartPtr2() : ptr(NULL) {}

    ~_141234020_SmartPtr2() {
        _141234020_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141234020_WritePtr1Fn)(void* self, const _141234020_SmartPtr1& ptr);
typedef void (*_141234020_WritePtr2Fn)(void* self, _141234020_SmartPtr2* ptr);

struct _141234020_SaveStream {
    void** vftable;
    void* inner;

    _141234020_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141234020_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141234020_SmartPtr1& p) { ((_141234020_WritePtr1Fn)vftable[12])(this, _141234020_SmartPtr1(p)); }
    void WritePtr2(_141234020_SmartPtr2* p) { ((_141234020_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    uint64_t subObj;
    uint8_t padd8[0x38];
    _141234020_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, stream);
    {
        _141234020_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationActor_SaveGame(&subObj, stream);
    if (state == 8) {
        _141234020_SaveStream s2(stream);
        _141234020_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_2

// @f4 0x141234150
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_3 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141234150_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234150_SmartPtr1 {
    _141234150_RefObj* ptr;

    _141234150_SmartPtr1(const _141234150_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234150_SmartPtr1() {
        _141234150_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234150_RefObj2 {
    volatile long refCount;
};

struct _141234150_SmartPtr2 {
    _141234150_RefObj2* ptr;

    _141234150_SmartPtr2() : ptr(NULL) {}

    ~_141234150_SmartPtr2() {
        _141234150_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141234150_WritePtr1Fn)(void* self, const _141234150_SmartPtr1& ptr);
typedef void (*_141234150_WritePtr2Fn)(void* self, _141234150_SmartPtr2* ptr);

struct _141234150_SaveStream {
    void** vftable;
    void* inner;

    _141234150_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141234150_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141234150_SmartPtr1& p) { ((_141234150_WritePtr1Fn)vftable[12])(this, _141234150_SmartPtr1(p)); }
    void WritePtr2(_141234150_SmartPtr2* p) { ((_141234150_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    _141234150_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, stream);
    {
        _141234150_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, stream);
    if (state == 8) {
        _141234150_SaveStream s2(stream);
        _141234150_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_3

// @f4 0x141234280
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_4 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRef_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141234280_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234280_SmartPtr1 {
    _141234280_RefObj* ptr;

    _141234280_SmartPtr1(const _141234280_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234280_SmartPtr1() {
        _141234280_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234280_RefObj2 {
    volatile long refCount;
};

struct _141234280_SmartPtr2 {
    _141234280_RefObj2* ptr;

    _141234280_SmartPtr2() : ptr(NULL) {}

    ~_141234280_SmartPtr2() {
        _141234280_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141234280_WritePtr1Fn)(void* self, const _141234280_SmartPtr1& ptr);
typedef void (*_141234280_WritePtr2Fn)(void* self, _141234280_SmartPtr2* ptr);

struct _141234280_SaveStream {
    void** vftable;
    void* inner;

    _141234280_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141234280_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141234280_SmartPtr1& p) { ((_141234280_WritePtr1Fn)vftable[12])(this, _141234280_SmartPtr1(p)); }
    void WritePtr2(_141234280_SmartPtr2* p) { ((_141234280_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    uint64_t subObj;
    uint8_t padd8[0x30];
    _141234280_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, stream);
    {
        _141234280_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRef_SaveGame(&subObj, stream);
    if (state == 8) {
        _141234280_SaveStream s2(stream);
        _141234280_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_4

// @f4 0x141234630
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_8 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocations_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141234630_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234630_SmartPtr1 {
    _141234630_RefObj* ptr;

    _141234630_SmartPtr1(const _141234630_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234630_SmartPtr1() {
        _141234630_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234630_RefObj2 {
    volatile long refCount;
};

struct _141234630_SmartPtr2 {
    _141234630_RefObj2* ptr;

    _141234630_SmartPtr2() : ptr(NULL) {}

    ~_141234630_SmartPtr2() {
        _141234630_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141234630_WritePtr1Fn)(void* self, const _141234630_SmartPtr1& ptr);
typedef void (*_141234630_WritePtr2Fn)(void* self, _141234630_SmartPtr2* ptr);

struct _141234630_SaveStream {
    void** vftable;
    void* inner;

    _141234630_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141234630_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141234630_SmartPtr1& p) { ((_141234630_WritePtr1Fn)vftable[12])(this, _141234630_SmartPtr1(p)); }
    void WritePtr2(_141234630_SmartPtr2* p) { ((_141234630_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    _141234630_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, stream);
    {
        _141234630_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocations_SaveGame(&subObj, stream);
    if (state == 8) {
        _141234630_SaveStream s2(stream);
        _141234630_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_8

// @f4 0x141234760
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_9 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRefs_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141234760_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234760_SmartPtr1 {
    _141234760_RefObj* ptr;

    _141234760_SmartPtr1(const _141234760_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234760_SmartPtr1() {
        _141234760_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234760_RefObj2 {
    volatile long refCount;
};

struct _141234760_SmartPtr2 {
    _141234760_RefObj2* ptr;

    _141234760_SmartPtr2() : ptr(NULL) {}

    ~_141234760_SmartPtr2() {
        _141234760_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141234760_WritePtr1Fn)(void* self, const _141234760_SmartPtr1& ptr);
typedef void (*_141234760_WritePtr2Fn)(void* self, _141234760_SmartPtr2* ptr);

struct _141234760_SaveStream {
    void** vftable;
    void* inner;

    _141234760_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141234760_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141234760_SmartPtr1& p) { ((_141234760_WritePtr1Fn)vftable[12])(this, _141234760_SmartPtr1(p)); }
    void WritePtr2(_141234760_SmartPtr2* p) { ((_141234760_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    uint64_t subObj;
    uint8_t padd8[0x48];
    _141234760_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, stream);
    {
        _141234760_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRefs_SaveGame(&subObj, stream);
    if (state == 8) {
        _141234760_SaveStream s2(stream);
        _141234760_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_9

// @f4 0x141234970
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_11 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141234970_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234970_SmartPtr1 {
    _141234970_RefObj* ptr;

    _141234970_SmartPtr1(const _141234970_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234970_SmartPtr1() {
        _141234970_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234970_RefObj2 {
    volatile long refCount;
};

struct _141234970_SmartPtr2 {
    _141234970_RefObj2* ptr;

    _141234970_SmartPtr2() : ptr(NULL) {}

    ~_141234970_SmartPtr2() {
        _141234970_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141234970_WritePtr1Fn)(void* self, const _141234970_SmartPtr1& ptr);
typedef void (*_141234970_WritePtr2Fn)(void* self, _141234970_SmartPtr2* ptr);

struct _141234970_SaveStream {
    void** vftable;
    void* inner;

    _141234970_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141234970_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141234970_SmartPtr1& p) { ((_141234970_WritePtr1Fn)vftable[12])(this, _141234970_SmartPtr1(p)); }
    void WritePtr2(_141234970_SmartPtr2* p) { ((_141234970_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    _141234970_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, stream);
    {
        _141234970_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, stream);
    if (state == 8) {
        _141234970_SaveStream s2(stream);
        _141234970_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_11

// @f4 0x141234aa0
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_12 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationActor_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141234aa0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234aa0_SmartPtr1 {
    _141234aa0_RefObj* ptr;

    _141234aa0_SmartPtr1(const _141234aa0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234aa0_SmartPtr1() {
        _141234aa0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234aa0_RefObj2 {
    volatile long refCount;
};

struct _141234aa0_SmartPtr2 {
    _141234aa0_RefObj2* ptr;

    _141234aa0_SmartPtr2() : ptr(NULL) {}

    ~_141234aa0_SmartPtr2() {
        _141234aa0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141234aa0_WritePtr1Fn)(void* self, const _141234aa0_SmartPtr1& ptr);
typedef void (*_141234aa0_WritePtr2Fn)(void* self, _141234aa0_SmartPtr2* ptr);

struct _141234aa0_SaveStream {
    void** vftable;
    void* inner;

    _141234aa0_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141234aa0_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141234aa0_SmartPtr1& p) { ((_141234aa0_WritePtr1Fn)vftable[12])(this, _141234aa0_SmartPtr1(p)); }
    void WritePtr2(_141234aa0_SmartPtr2* p) { ((_141234aa0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    uint64_t subObj;
    uint8_t padd8[0x38];
    _141234aa0_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, stream);
    {
        _141234aa0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationActor_SaveGame(&subObj, stream);
    if (state == 8) {
        _141234aa0_SaveStream s2(stream);
        _141234aa0_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_12

// @f4 0x141234bd0
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_13 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141234bd0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234bd0_SmartPtr1 {
    _141234bd0_RefObj* ptr;

    _141234bd0_SmartPtr1(const _141234bd0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234bd0_SmartPtr1() {
        _141234bd0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234bd0_RefObj2 {
    volatile long refCount;
};

struct _141234bd0_SmartPtr2 {
    _141234bd0_RefObj2* ptr;

    _141234bd0_SmartPtr2() : ptr(NULL) {}

    ~_141234bd0_SmartPtr2() {
        _141234bd0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141234bd0_WritePtr1Fn)(void* self, const _141234bd0_SmartPtr1& ptr);
typedef void (*_141234bd0_WritePtr2Fn)(void* self, _141234bd0_SmartPtr2* ptr);

struct _141234bd0_SaveStream {
    void** vftable;
    void* inner;

    _141234bd0_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141234bd0_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141234bd0_SmartPtr1& p) { ((_141234bd0_WritePtr1Fn)vftable[12])(this, _141234bd0_SmartPtr1(p)); }
    void WritePtr2(_141234bd0_SmartPtr2* p) { ((_141234bd0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    _141234bd0_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, stream);
    {
        _141234bd0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, stream);
    if (state == 8) {
        _141234bd0_SaveStream s2(stream);
        _141234bd0_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_13

// @f4 0x141234d00
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_14 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRef_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141234d00_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234d00_SmartPtr1 {
    _141234d00_RefObj* ptr;

    _141234d00_SmartPtr1(const _141234d00_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234d00_SmartPtr1() {
        _141234d00_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234d00_RefObj2 {
    volatile long refCount;
};

struct _141234d00_SmartPtr2 {
    _141234d00_RefObj2* ptr;

    _141234d00_SmartPtr2() : ptr(NULL) {}

    ~_141234d00_SmartPtr2() {
        _141234d00_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141234d00_WritePtr1Fn)(void* self, const _141234d00_SmartPtr1& ptr);
typedef void (*_141234d00_WritePtr2Fn)(void* self, _141234d00_SmartPtr2* ptr);

struct _141234d00_SaveStream {
    void** vftable;
    void* inner;

    _141234d00_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141234d00_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141234d00_SmartPtr1& p) { ((_141234d00_WritePtr1Fn)vftable[12])(this, _141234d00_SmartPtr1(p)); }
    void WritePtr2(_141234d00_SmartPtr2* p) { ((_141234d00_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    uint64_t subObj;
    uint8_t padd8[0x30];
    _141234d00_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, stream);
    {
        _141234d00_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRef_SaveGame(&subObj, stream);
    if (state == 8) {
        _141234d00_SaveStream s2(stream);
        _141234d00_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_14

// @f4 0x141234e30
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_15 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141234e30_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141234e30_SmartPtr1 {
    _141234e30_RefObj* ptr;

    _141234e30_SmartPtr1(const _141234e30_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141234e30_SmartPtr1() {
        _141234e30_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141234e30_RefObj2 {
    volatile long refCount;
};

struct _141234e30_SmartPtr2 {
    _141234e30_RefObj2* ptr;

    _141234e30_SmartPtr2() : ptr(NULL) {}

    ~_141234e30_SmartPtr2() {
        _141234e30_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141234e30_WritePtr1Fn)(void* self, const _141234e30_SmartPtr1& ptr);
typedef void (*_141234e30_WritePtr2Fn)(void* self, _141234e30_SmartPtr2* ptr);

struct _141234e30_SaveStream {
    void** vftable;
    void* inner;

    _141234e30_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141234e30_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141234e30_SmartPtr1& p) { ((_141234e30_WritePtr1Fn)vftable[12])(this, _141234e30_SmartPtr1(p)); }
    void WritePtr2(_141234e30_SmartPtr2* p) { ((_141234e30_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0xb8];
    uint32_t state;
    uint8_t padbc[0x14];
    _141234e30_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(this, stream);
    {
        _141234e30_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, stream);
    if (state == 8) {
        _141234e30_SaveStream s2(stream);
        _141234e30_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_15

// @f4 0x141235200
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_19 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationActor_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141235200_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141235200_SmartPtr1 {
    _141235200_RefObj* ptr;

    _141235200_SmartPtr1(const _141235200_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141235200_SmartPtr1() {
        _141235200_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141235200_RefObj2 {
    volatile long refCount;
};

struct _141235200_SmartPtr2 {
    _141235200_RefObj2* ptr;

    _141235200_SmartPtr2() : ptr(NULL) {}

    ~_141235200_SmartPtr2() {
        _141235200_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141235200_WritePtr1Fn)(void* self, const _141235200_SmartPtr1& ptr);
typedef void (*_141235200_WritePtr2Fn)(void* self, _141235200_SmartPtr2* ptr);

struct _141235200_SaveStream {
    void** vftable;
    void* inner;

    _141235200_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141235200_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141235200_SmartPtr1& p) { ((_141235200_WritePtr1Fn)vftable[12])(this, _141235200_SmartPtr1(p)); }
    void WritePtr2(_141235200_SmartPtr2* p) { ((_141235200_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    uint64_t subObj;
    uint8_t pada0[0x38];
    _141235200_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatPath_SaveGame(this, stream);
    {
        _141235200_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationActor_SaveGame(&subObj, stream);
    if (state == 8) {
        _141235200_SaveStream s2(stream);
        _141235200_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_19

// @f4 0x141235330
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_20 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141235330_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141235330_SmartPtr1 {
    _141235330_RefObj* ptr;

    _141235330_SmartPtr1(const _141235330_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141235330_SmartPtr1() {
        _141235330_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141235330_RefObj2 {
    volatile long refCount;
};

struct _141235330_SmartPtr2 {
    _141235330_RefObj2* ptr;

    _141235330_SmartPtr2() : ptr(NULL) {}

    ~_141235330_SmartPtr2() {
        _141235330_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141235330_WritePtr1Fn)(void* self, const _141235330_SmartPtr1& ptr);
typedef void (*_141235330_WritePtr2Fn)(void* self, _141235330_SmartPtr2* ptr);

struct _141235330_SaveStream {
    void** vftable;
    void* inner;

    _141235330_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141235330_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141235330_SmartPtr1& p) { ((_141235330_WritePtr1Fn)vftable[12])(this, _141235330_SmartPtr1(p)); }
    void WritePtr2(_141235330_SmartPtr2* p) { ((_141235330_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    _141235330_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatPath_SaveGame(this, stream);
    {
        _141235330_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, stream);
    if (state == 8) {
        _141235330_SaveStream s2(stream);
        _141235330_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_20

// @f4 0x141235460
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_21 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRef_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141235460_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141235460_SmartPtr1 {
    _141235460_RefObj* ptr;

    _141235460_SmartPtr1(const _141235460_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141235460_SmartPtr1() {
        _141235460_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141235460_RefObj2 {
    volatile long refCount;
};

struct _141235460_SmartPtr2 {
    _141235460_RefObj2* ptr;

    _141235460_SmartPtr2() : ptr(NULL) {}

    ~_141235460_SmartPtr2() {
        _141235460_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141235460_WritePtr1Fn)(void* self, const _141235460_SmartPtr1& ptr);
typedef void (*_141235460_WritePtr2Fn)(void* self, _141235460_SmartPtr2* ptr);

struct _141235460_SaveStream {
    void** vftable;
    void* inner;

    _141235460_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141235460_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141235460_SmartPtr1& p) { ((_141235460_WritePtr1Fn)vftable[12])(this, _141235460_SmartPtr1(p)); }
    void WritePtr2(_141235460_SmartPtr2* p) { ((_141235460_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    uint64_t subObj;
    uint8_t pada0[0x30];
    _141235460_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatPath_SaveGame(this, stream);
    {
        _141235460_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRef_SaveGame(&subObj, stream);
    if (state == 8) {
        _141235460_SaveStream s2(stream);
        _141235460_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_21

// @f4 0x141235810
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_25 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocations_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141235810_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141235810_SmartPtr1 {
    _141235810_RefObj* ptr;

    _141235810_SmartPtr1(const _141235810_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141235810_SmartPtr1() {
        _141235810_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141235810_RefObj2 {
    volatile long refCount;
};

struct _141235810_SmartPtr2 {
    _141235810_RefObj2* ptr;

    _141235810_SmartPtr2() : ptr(NULL) {}

    ~_141235810_SmartPtr2() {
        _141235810_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141235810_WritePtr1Fn)(void* self, const _141235810_SmartPtr1& ptr);
typedef void (*_141235810_WritePtr2Fn)(void* self, _141235810_SmartPtr2* ptr);

struct _141235810_SaveStream {
    void** vftable;
    void* inner;

    _141235810_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141235810_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141235810_SmartPtr1& p) { ((_141235810_WritePtr1Fn)vftable[12])(this, _141235810_SmartPtr1(p)); }
    void WritePtr2(_141235810_SmartPtr2* p) { ((_141235810_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    _141235810_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatPath_SaveGame(this, stream);
    {
        _141235810_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocations_SaveGame(&subObj, stream);
    if (state == 8) {
        _141235810_SaveStream s2(stream);
        _141235810_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_25

// @f4 0x141235940
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_26 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRefs_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141235940_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141235940_SmartPtr1 {
    _141235940_RefObj* ptr;

    _141235940_SmartPtr1(const _141235940_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141235940_SmartPtr1() {
        _141235940_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141235940_RefObj2 {
    volatile long refCount;
};

struct _141235940_SmartPtr2 {
    _141235940_RefObj2* ptr;

    _141235940_SmartPtr2() : ptr(NULL) {}

    ~_141235940_SmartPtr2() {
        _141235940_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141235940_WritePtr1Fn)(void* self, const _141235940_SmartPtr1& ptr);
typedef void (*_141235940_WritePtr2Fn)(void* self, _141235940_SmartPtr2* ptr);

struct _141235940_SaveStream {
    void** vftable;
    void* inner;

    _141235940_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141235940_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141235940_SmartPtr1& p) { ((_141235940_WritePtr1Fn)vftable[12])(this, _141235940_SmartPtr1(p)); }
    void WritePtr2(_141235940_SmartPtr2* p) { ((_141235940_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    uint64_t subObj;
    uint8_t pada0[0x48];
    _141235940_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatPath_SaveGame(this, stream);
    {
        _141235940_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRefs_SaveGame(&subObj, stream);
    if (state == 8) {
        _141235940_SaveStream s2(stream);
        _141235940_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_26

// @f4 0x141235b50
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_28 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141235b50_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141235b50_SmartPtr1 {
    _141235b50_RefObj* ptr;

    _141235b50_SmartPtr1(const _141235b50_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141235b50_SmartPtr1() {
        _141235b50_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141235b50_RefObj2 {
    volatile long refCount;
};

struct _141235b50_SmartPtr2 {
    _141235b50_RefObj2* ptr;

    _141235b50_SmartPtr2() : ptr(NULL) {}

    ~_141235b50_SmartPtr2() {
        _141235b50_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141235b50_WritePtr1Fn)(void* self, const _141235b50_SmartPtr1& ptr);
typedef void (*_141235b50_WritePtr2Fn)(void* self, _141235b50_SmartPtr2* ptr);

struct _141235b50_SaveStream {
    void** vftable;
    void* inner;

    _141235b50_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141235b50_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141235b50_SmartPtr1& p) { ((_141235b50_WritePtr1Fn)vftable[12])(this, _141235b50_SmartPtr1(p)); }
    void WritePtr2(_141235b50_SmartPtr2* p) { ((_141235b50_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    _141235b50_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatPath_SaveGame(this, stream);
    {
        _141235b50_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, stream);
    if (state == 8) {
        _141235b50_SaveStream s2(stream);
        _141235b50_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_28

// @f4 0x141235c80
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_29 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationActor_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141235c80_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141235c80_SmartPtr1 {
    _141235c80_RefObj* ptr;

    _141235c80_SmartPtr1(const _141235c80_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141235c80_SmartPtr1() {
        _141235c80_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141235c80_RefObj2 {
    volatile long refCount;
};

struct _141235c80_SmartPtr2 {
    _141235c80_RefObj2* ptr;

    _141235c80_SmartPtr2() : ptr(NULL) {}

    ~_141235c80_SmartPtr2() {
        _141235c80_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141235c80_WritePtr1Fn)(void* self, const _141235c80_SmartPtr1& ptr);
typedef void (*_141235c80_WritePtr2Fn)(void* self, _141235c80_SmartPtr2* ptr);

struct _141235c80_SaveStream {
    void** vftable;
    void* inner;

    _141235c80_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141235c80_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141235c80_SmartPtr1& p) { ((_141235c80_WritePtr1Fn)vftable[12])(this, _141235c80_SmartPtr1(p)); }
    void WritePtr2(_141235c80_SmartPtr2* p) { ((_141235c80_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    uint64_t subObj;
    uint8_t pada0[0x38];
    _141235c80_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatPath_SaveGame(this, stream);
    {
        _141235c80_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationActor_SaveGame(&subObj, stream);
    if (state == 8) {
        _141235c80_SaveStream s2(stream);
        _141235c80_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_29

// @f4 0x141235db0
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_30 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141235db0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141235db0_SmartPtr1 {
    _141235db0_RefObj* ptr;

    _141235db0_SmartPtr1(const _141235db0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141235db0_SmartPtr1() {
        _141235db0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141235db0_RefObj2 {
    volatile long refCount;
};

struct _141235db0_SmartPtr2 {
    _141235db0_RefObj2* ptr;

    _141235db0_SmartPtr2() : ptr(NULL) {}

    ~_141235db0_SmartPtr2() {
        _141235db0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141235db0_WritePtr1Fn)(void* self, const _141235db0_SmartPtr1& ptr);
typedef void (*_141235db0_WritePtr2Fn)(void* self, _141235db0_SmartPtr2* ptr);

struct _141235db0_SaveStream {
    void** vftable;
    void* inner;

    _141235db0_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141235db0_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141235db0_SmartPtr1& p) { ((_141235db0_WritePtr1Fn)vftable[12])(this, _141235db0_SmartPtr1(p)); }
    void WritePtr2(_141235db0_SmartPtr2* p) { ((_141235db0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    _141235db0_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatPath_SaveGame(this, stream);
    {
        _141235db0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, stream);
    if (state == 8) {
        _141235db0_SaveStream s2(stream);
        _141235db0_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_30

// @f4 0x141235ee0
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_31 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRef_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141235ee0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141235ee0_SmartPtr1 {
    _141235ee0_RefObj* ptr;

    _141235ee0_SmartPtr1(const _141235ee0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141235ee0_SmartPtr1() {
        _141235ee0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141235ee0_RefObj2 {
    volatile long refCount;
};

struct _141235ee0_SmartPtr2 {
    _141235ee0_RefObj2* ptr;

    _141235ee0_SmartPtr2() : ptr(NULL) {}

    ~_141235ee0_SmartPtr2() {
        _141235ee0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141235ee0_WritePtr1Fn)(void* self, const _141235ee0_SmartPtr1& ptr);
typedef void (*_141235ee0_WritePtr2Fn)(void* self, _141235ee0_SmartPtr2* ptr);

struct _141235ee0_SaveStream {
    void** vftable;
    void* inner;

    _141235ee0_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141235ee0_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141235ee0_SmartPtr1& p) { ((_141235ee0_WritePtr1Fn)vftable[12])(this, _141235ee0_SmartPtr1(p)); }
    void WritePtr2(_141235ee0_SmartPtr2* p) { ((_141235ee0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    uint64_t subObj;
    uint8_t pada0[0x30];
    _141235ee0_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatPath_SaveGame(this, stream);
    {
        _141235ee0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRef_SaveGame(&subObj, stream);
    if (state == 8) {
        _141235ee0_SaveStream s2(stream);
        _141235ee0_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_31

// @f4 0x141236010
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_32 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatSharedPathT_CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141236010_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141236010_SmartPtr1 {
    _141236010_RefObj* ptr;

    _141236010_SmartPtr1(const _141236010_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141236010_SmartPtr1() {
        _141236010_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141236010_RefObj2 {
    volatile long refCount;
};

struct _141236010_SmartPtr2 {
    _141236010_RefObj2* ptr;

    _141236010_SmartPtr2() : ptr(NULL) {}

    ~_141236010_SmartPtr2() {
        _141236010_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141236010_WritePtr1Fn)(void* self, const _141236010_SmartPtr1& ptr);
typedef void (*_141236010_WritePtr2Fn)(void* self, _141236010_SmartPtr2* ptr);

struct _141236010_SaveStream {
    void** vftable;
    void* inner;

    _141236010_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141236010_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141236010_SmartPtr1& p) { ((_141236010_WritePtr1Fn)vftable[12])(this, _141236010_SmartPtr1(p)); }
    void WritePtr2(_141236010_SmartPtr2* p) { ((_141236010_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x80];
    uint32_t state;
    uint8_t pad84[0x14];
    _141236010_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatSharedPathT_CombatPath_SaveGame(this, stream);
    {
        _141236010_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, stream);
    if (state == 8) {
        _141236010_SaveStream s2(stream);
        _141236010_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_32

// @f4 0x1412363d0
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_36 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationActor_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _1412363d0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _1412363d0_SmartPtr1 {
    _1412363d0_RefObj* ptr;

    _1412363d0_SmartPtr1(const _1412363d0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_1412363d0_SmartPtr1() {
        _1412363d0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _1412363d0_RefObj2 {
    volatile long refCount;
};

struct _1412363d0_SmartPtr2 {
    _1412363d0_RefObj2* ptr;

    _1412363d0_SmartPtr2() : ptr(NULL) {}

    ~_1412363d0_SmartPtr2() {
        _1412363d0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_1412363d0_WritePtr1Fn)(void* self, const _1412363d0_SmartPtr1& ptr);
typedef void (*_1412363d0_WritePtr2Fn)(void* self, _1412363d0_SmartPtr2* ptr);

struct _1412363d0_SaveStream {
    void** vftable;
    void* inner;

    _1412363d0_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_1412363d0_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _1412363d0_SmartPtr1& p) { ((_1412363d0_WritePtr1Fn)vftable[12])(this, _1412363d0_SmartPtr1(p)); }
    void WritePtr2(_1412363d0_SmartPtr2* p) { ((_1412363d0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    uint64_t subObj;
    uint8_t pad80[0x38];
    _1412363d0_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatCoveredPath_SaveGame(this, stream);
    {
        _1412363d0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationActor_SaveGame(&subObj, stream);
    if (state == 8) {
        _1412363d0_SaveStream s2(stream);
        _1412363d0_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_36

// @f4 0x141236500
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_37 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141236500_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141236500_SmartPtr1 {
    _141236500_RefObj* ptr;

    _141236500_SmartPtr1(const _141236500_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141236500_SmartPtr1() {
        _141236500_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141236500_RefObj2 {
    volatile long refCount;
};

struct _141236500_SmartPtr2 {
    _141236500_RefObj2* ptr;

    _141236500_SmartPtr2() : ptr(NULL) {}

    ~_141236500_SmartPtr2() {
        _141236500_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141236500_WritePtr1Fn)(void* self, const _141236500_SmartPtr1& ptr);
typedef void (*_141236500_WritePtr2Fn)(void* self, _141236500_SmartPtr2* ptr);

struct _141236500_SaveStream {
    void** vftable;
    void* inner;

    _141236500_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141236500_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141236500_SmartPtr1& p) { ((_141236500_WritePtr1Fn)vftable[12])(this, _141236500_SmartPtr1(p)); }
    void WritePtr2(_141236500_SmartPtr2* p) { ((_141236500_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    _141236500_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatCoveredPath_SaveGame(this, stream);
    {
        _141236500_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, stream);
    if (state == 8) {
        _141236500_SaveStream s2(stream);
        _141236500_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_37

// @f4 0x141236630
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_38 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRef_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141236630_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141236630_SmartPtr1 {
    _141236630_RefObj* ptr;

    _141236630_SmartPtr1(const _141236630_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141236630_SmartPtr1() {
        _141236630_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141236630_RefObj2 {
    volatile long refCount;
};

struct _141236630_SmartPtr2 {
    _141236630_RefObj2* ptr;

    _141236630_SmartPtr2() : ptr(NULL) {}

    ~_141236630_SmartPtr2() {
        _141236630_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141236630_WritePtr1Fn)(void* self, const _141236630_SmartPtr1& ptr);
typedef void (*_141236630_WritePtr2Fn)(void* self, _141236630_SmartPtr2* ptr);

struct _141236630_SaveStream {
    void** vftable;
    void* inner;

    _141236630_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141236630_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141236630_SmartPtr1& p) { ((_141236630_WritePtr1Fn)vftable[12])(this, _141236630_SmartPtr1(p)); }
    void WritePtr2(_141236630_SmartPtr2* p) { ((_141236630_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    uint64_t subObj;
    uint8_t pad80[0x30];
    _141236630_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatCoveredPath_SaveGame(this, stream);
    {
        _141236630_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRef_SaveGame(&subObj, stream);
    if (state == 8) {
        _141236630_SaveStream s2(stream);
        _141236630_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_38

// @f4 0x1412369d0
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_42 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocations_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _1412369d0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _1412369d0_SmartPtr1 {
    _1412369d0_RefObj* ptr;

    _1412369d0_SmartPtr1(const _1412369d0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_1412369d0_SmartPtr1() {
        _1412369d0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _1412369d0_RefObj2 {
    volatile long refCount;
};

struct _1412369d0_SmartPtr2 {
    _1412369d0_RefObj2* ptr;

    _1412369d0_SmartPtr2() : ptr(NULL) {}

    ~_1412369d0_SmartPtr2() {
        _1412369d0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_1412369d0_WritePtr1Fn)(void* self, const _1412369d0_SmartPtr1& ptr);
typedef void (*_1412369d0_WritePtr2Fn)(void* self, _1412369d0_SmartPtr2* ptr);

struct _1412369d0_SaveStream {
    void** vftable;
    void* inner;

    _1412369d0_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_1412369d0_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _1412369d0_SmartPtr1& p) { ((_1412369d0_WritePtr1Fn)vftable[12])(this, _1412369d0_SmartPtr1(p)); }
    void WritePtr2(_1412369d0_SmartPtr2* p) { ((_1412369d0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    _1412369d0_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatCoveredPath_SaveGame(this, stream);
    {
        _1412369d0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocations_SaveGame(&subObj, stream);
    if (state == 8) {
        _1412369d0_SaveStream s2(stream);
        _1412369d0_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_42

// @f4 0x141236b00
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_43 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRefs_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141236b00_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141236b00_SmartPtr1 {
    _141236b00_RefObj* ptr;

    _141236b00_SmartPtr1(const _141236b00_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141236b00_SmartPtr1() {
        _141236b00_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141236b00_RefObj2 {
    volatile long refCount;
};

struct _141236b00_SmartPtr2 {
    _141236b00_RefObj2* ptr;

    _141236b00_SmartPtr2() : ptr(NULL) {}

    ~_141236b00_SmartPtr2() {
        _141236b00_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141236b00_WritePtr1Fn)(void* self, const _141236b00_SmartPtr1& ptr);
typedef void (*_141236b00_WritePtr2Fn)(void* self, _141236b00_SmartPtr2* ptr);

struct _141236b00_SaveStream {
    void** vftable;
    void* inner;

    _141236b00_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141236b00_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141236b00_SmartPtr1& p) { ((_141236b00_WritePtr1Fn)vftable[12])(this, _141236b00_SmartPtr1(p)); }
    void WritePtr2(_141236b00_SmartPtr2* p) { ((_141236b00_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    uint64_t subObj;
    uint8_t pad80[0x48];
    _141236b00_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatCoveredPath_SaveGame(this, stream);
    {
        _141236b00_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRefs_SaveGame(&subObj, stream);
    if (state == 8) {
        _141236b00_SaveStream s2(stream);
        _141236b00_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_43

// @f4 0x141236d00
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_45 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141236d00_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141236d00_SmartPtr1 {
    _141236d00_RefObj* ptr;

    _141236d00_SmartPtr1(const _141236d00_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141236d00_SmartPtr1() {
        _141236d00_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141236d00_RefObj2 {
    volatile long refCount;
};

struct _141236d00_SmartPtr2 {
    _141236d00_RefObj2* ptr;

    _141236d00_SmartPtr2() : ptr(NULL) {}

    ~_141236d00_SmartPtr2() {
        _141236d00_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141236d00_WritePtr1Fn)(void* self, const _141236d00_SmartPtr1& ptr);
typedef void (*_141236d00_WritePtr2Fn)(void* self, _141236d00_SmartPtr2* ptr);

struct _141236d00_SaveStream {
    void** vftable;
    void* inner;

    _141236d00_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141236d00_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141236d00_SmartPtr1& p) { ((_141236d00_WritePtr1Fn)vftable[12])(this, _141236d00_SmartPtr1(p)); }
    void WritePtr2(_141236d00_SmartPtr2* p) { ((_141236d00_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    _141236d00_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatCoveredPath_SaveGame(this, stream);
    {
        _141236d00_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, stream);
    if (state == 8) {
        _141236d00_SaveStream s2(stream);
        _141236d00_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_45

// @f4 0x141236e30
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_46 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationActor_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141236e30_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141236e30_SmartPtr1 {
    _141236e30_RefObj* ptr;

    _141236e30_SmartPtr1(const _141236e30_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141236e30_SmartPtr1() {
        _141236e30_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141236e30_RefObj2 {
    volatile long refCount;
};

struct _141236e30_SmartPtr2 {
    _141236e30_RefObj2* ptr;

    _141236e30_SmartPtr2() : ptr(NULL) {}

    ~_141236e30_SmartPtr2() {
        _141236e30_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141236e30_WritePtr1Fn)(void* self, const _141236e30_SmartPtr1& ptr);
typedef void (*_141236e30_WritePtr2Fn)(void* self, _141236e30_SmartPtr2* ptr);

struct _141236e30_SaveStream {
    void** vftable;
    void* inner;

    _141236e30_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141236e30_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141236e30_SmartPtr1& p) { ((_141236e30_WritePtr1Fn)vftable[12])(this, _141236e30_SmartPtr1(p)); }
    void WritePtr2(_141236e30_SmartPtr2* p) { ((_141236e30_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    uint64_t subObj;
    uint8_t pad80[0x38];
    _141236e30_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatCoveredPath_SaveGame(this, stream);
    {
        _141236e30_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationActor_SaveGame(&subObj, stream);
    if (state == 8) {
        _141236e30_SaveStream s2(stream);
        _141236e30_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_46

// @f4 0x141236f60
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_47 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141236f60_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141236f60_SmartPtr1 {
    _141236f60_RefObj* ptr;

    _141236f60_SmartPtr1(const _141236f60_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141236f60_SmartPtr1() {
        _141236f60_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141236f60_RefObj2 {
    volatile long refCount;
};

struct _141236f60_SmartPtr2 {
    _141236f60_RefObj2* ptr;

    _141236f60_SmartPtr2() : ptr(NULL) {}

    ~_141236f60_SmartPtr2() {
        _141236f60_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141236f60_WritePtr1Fn)(void* self, const _141236f60_SmartPtr1& ptr);
typedef void (*_141236f60_WritePtr2Fn)(void* self, _141236f60_SmartPtr2* ptr);

struct _141236f60_SaveStream {
    void** vftable;
    void* inner;

    _141236f60_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141236f60_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141236f60_SmartPtr1& p) { ((_141236f60_WritePtr1Fn)vftable[12])(this, _141236f60_SmartPtr1(p)); }
    void WritePtr2(_141236f60_SmartPtr2* p) { ((_141236f60_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    _141236f60_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatCoveredPath_SaveGame(this, stream);
    {
        _141236f60_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, stream);
    if (state == 8) {
        _141236f60_SaveStream s2(stream);
        _141236f60_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_47

// @f4 0x141237090
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_48 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRef_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141237090_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141237090_SmartPtr1 {
    _141237090_RefObj* ptr;

    _141237090_SmartPtr1(const _141237090_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141237090_SmartPtr1() {
        _141237090_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141237090_RefObj2 {
    volatile long refCount;
};

struct _141237090_SmartPtr2 {
    _141237090_RefObj2* ptr;

    _141237090_SmartPtr2() : ptr(NULL) {}

    ~_141237090_SmartPtr2() {
        _141237090_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141237090_WritePtr1Fn)(void* self, const _141237090_SmartPtr1& ptr);
typedef void (*_141237090_WritePtr2Fn)(void* self, _141237090_SmartPtr2* ptr);

struct _141237090_SaveStream {
    void** vftable;
    void* inner;

    _141237090_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141237090_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141237090_SmartPtr1& p) { ((_141237090_WritePtr1Fn)vftable[12])(this, _141237090_SmartPtr1(p)); }
    void WritePtr2(_141237090_SmartPtr2* p) { ((_141237090_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    uint64_t subObj;
    uint8_t pad80[0x30];
    _141237090_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatCoveredPath_SaveGame(this, stream);
    {
        _141237090_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRef_SaveGame(&subObj, stream);
    if (state == 8) {
        _141237090_SaveStream s2(stream);
        _141237090_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_48

// @f4 0x1412371c0
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_49 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatCoveredPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _1412371c0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _1412371c0_SmartPtr1 {
    _1412371c0_RefObj* ptr;

    _1412371c0_SmartPtr1(const _1412371c0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_1412371c0_SmartPtr1() {
        _1412371c0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _1412371c0_RefObj2 {
    volatile long refCount;
};

struct _1412371c0_SmartPtr2 {
    _1412371c0_RefObj2* ptr;

    _1412371c0_SmartPtr2() : ptr(NULL) {}

    ~_1412371c0_SmartPtr2() {
        _1412371c0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_1412371c0_WritePtr1Fn)(void* self, const _1412371c0_SmartPtr1& ptr);
typedef void (*_1412371c0_WritePtr2Fn)(void* self, _1412371c0_SmartPtr2* ptr);

struct _1412371c0_SaveStream {
    void** vftable;
    void* inner;

    _1412371c0_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_1412371c0_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _1412371c0_SmartPtr1& p) { ((_1412371c0_WritePtr1Fn)vftable[12])(this, _1412371c0_SmartPtr1(p)); }
    void WritePtr2(_1412371c0_SmartPtr2* p) { ((_1412371c0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x40];
    uint32_t state;
    uint8_t pad44[0x34];
    _1412371c0_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatCoveredPath_SaveGame(this, stream);
    {
        _1412371c0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, stream);
    if (state == 8) {
        _1412371c0_SaveStream s2(stream);
        _1412371c0_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_49

// @f4 0x141237690
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_54 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141237690_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141237690_SmartPtr1 {
    _141237690_RefObj* ptr;

    _141237690_SmartPtr1(const _141237690_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141237690_SmartPtr1() {
        _141237690_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141237690_RefObj2 {
    volatile long refCount;
};

struct _141237690_SmartPtr2 {
    _141237690_RefObj2* ptr;

    _141237690_SmartPtr2() : ptr(NULL) {}

    ~_141237690_SmartPtr2() {
        _141237690_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141237690_WritePtr1Fn)(void* self, const _141237690_SmartPtr1& ptr);
typedef void (*_141237690_WritePtr2Fn)(void* self, _141237690_SmartPtr2* ptr);

struct _141237690_SaveStream {
    void** vftable;
    void* inner;

    _141237690_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141237690_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141237690_SmartPtr1& p) { ((_141237690_WritePtr1Fn)vftable[12])(this, _141237690_SmartPtr1(p)); }
    void WritePtr2(_141237690_SmartPtr2* p) { ((_141237690_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    _141237690_SmartPtr1 ptr40;
    uint8_t sub48[8];

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional flight data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatPath_SaveGame(this, stream);
    {
        _141237690_SaveStream s1(stream);
        s1.WritePtr1(ptr40);
    }
    CombatPathDestinationLocation_SaveGame(sub48, stream);
    if (state == 8) {
        _141237690_SaveStream s2(stream);
        _141237690_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_54

// @f4 0x1412377b0
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_55 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRef_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _1412377b0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _1412377b0_SmartPtr1 {
    _1412377b0_RefObj* ptr;

    _1412377b0_SmartPtr1(const _1412377b0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_1412377b0_SmartPtr1() {
        _1412377b0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _1412377b0_RefObj2 {
    volatile long refCount;
};

struct _1412377b0_SmartPtr2 {
    _1412377b0_RefObj2* ptr;

    _1412377b0_SmartPtr2() : ptr(NULL) {}

    ~_1412377b0_SmartPtr2() {
        _1412377b0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_1412377b0_WritePtr1Fn)(void* self, const _1412377b0_SmartPtr1& ptr);
typedef void (*_1412377b0_WritePtr2Fn)(void* self, _1412377b0_SmartPtr2* ptr);

struct _1412377b0_SaveStream {
    void** vftable;
    void* inner;

    _1412377b0_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_1412377b0_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _1412377b0_SmartPtr1& p) { ((_1412377b0_WritePtr1Fn)vftable[12])(this, _1412377b0_SmartPtr1(p)); }
    void WritePtr2(_1412377b0_SmartPtr2* p) { ((_1412377b0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    uint64_t subObj;
    uint8_t pad48[0x30];
    _1412377b0_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatPath_SaveGame(this, stream);
    {
        _1412377b0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRef_SaveGame(&subObj, stream);
    if (state == 8) {
        _1412377b0_SaveStream s2(stream);
        _1412377b0_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_55

// @f4 0x141237b40
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_59 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocations_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141237b40_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141237b40_SmartPtr1 {
    _141237b40_RefObj* ptr;

    _141237b40_SmartPtr1(const _141237b40_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141237b40_SmartPtr1() {
        _141237b40_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141237b40_RefObj2 {
    volatile long refCount;
};

struct _141237b40_SmartPtr2 {
    _141237b40_RefObj2* ptr;

    _141237b40_SmartPtr2() : ptr(NULL) {}

    ~_141237b40_SmartPtr2() {
        _141237b40_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141237b40_WritePtr1Fn)(void* self, const _141237b40_SmartPtr1& ptr);
typedef void (*_141237b40_WritePtr2Fn)(void* self, _141237b40_SmartPtr2* ptr);

struct _141237b40_SaveStream {
    void** vftable;
    void* inner;

    _141237b40_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141237b40_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141237b40_SmartPtr1& p) { ((_141237b40_WritePtr1Fn)vftable[12])(this, _141237b40_SmartPtr1(p)); }
    void WritePtr2(_141237b40_SmartPtr2* p) { ((_141237b40_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    _141237b40_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatPath_SaveGame(this, stream);
    {
        _141237b40_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocations_SaveGame(&subObj, stream);
    if (state == 8) {
        _141237b40_SaveStream s2(stream);
        _141237b40_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_59

// @f4 0x141237c60
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_60 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRefs_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141237c60_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141237c60_SmartPtr1 {
    _141237c60_RefObj* ptr;

    _141237c60_SmartPtr1(const _141237c60_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141237c60_SmartPtr1() {
        _141237c60_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141237c60_RefObj2 {
    volatile long refCount;
};

struct _141237c60_SmartPtr2 {
    _141237c60_RefObj2* ptr;

    _141237c60_SmartPtr2() : ptr(NULL) {}

    ~_141237c60_SmartPtr2() {
        _141237c60_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141237c60_WritePtr1Fn)(void* self, const _141237c60_SmartPtr1& ptr);
typedef void (*_141237c60_WritePtr2Fn)(void* self, _141237c60_SmartPtr2* ptr);

struct _141237c60_SaveStream {
    void** vftable;
    void* inner;

    _141237c60_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141237c60_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141237c60_SmartPtr1& p) { ((_141237c60_WritePtr1Fn)vftable[12])(this, _141237c60_SmartPtr1(p)); }
    void WritePtr2(_141237c60_SmartPtr2* p) { ((_141237c60_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    uint64_t subObj;
    uint8_t pad48[0x48];
    _141237c60_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatPath_SaveGame(this, stream);
    {
        _141237c60_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRefs_SaveGame(&subObj, stream);
    if (state == 8) {
        _141237c60_SaveStream s2(stream);
        _141237c60_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_60

// @f4 0x141237e60
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_62 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141237e60_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141237e60_SmartPtr1 {
    _141237e60_RefObj* ptr;

    _141237e60_SmartPtr1(const _141237e60_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141237e60_SmartPtr1() {
        _141237e60_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141237e60_RefObj2 {
    volatile long refCount;
};

struct _141237e60_SmartPtr2 {
    _141237e60_RefObj2* ptr;

    _141237e60_SmartPtr2() : ptr(NULL) {}

    ~_141237e60_SmartPtr2() {
        _141237e60_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141237e60_WritePtr1Fn)(void* self, const _141237e60_SmartPtr1& ptr);
typedef void (*_141237e60_WritePtr2Fn)(void* self, _141237e60_SmartPtr2* ptr);

struct _141237e60_SaveStream {
    void** vftable;
    void* inner;

    _141237e60_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141237e60_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141237e60_SmartPtr1& p) { ((_141237e60_WritePtr1Fn)vftable[12])(this, _141237e60_SmartPtr1(p)); }
    void WritePtr2(_141237e60_SmartPtr2* p) { ((_141237e60_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    _141237e60_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatPath_SaveGame(this, stream);
    {
        _141237e60_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, stream);
    if (state == 8) {
        _141237e60_SaveStream s2(stream);
        _141237e60_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_62

// @f4 0x141237f80
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_63 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationActor_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _141237f80_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _141237f80_SmartPtr1 {
    _141237f80_RefObj* ptr;

    _141237f80_SmartPtr1(const _141237f80_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_141237f80_SmartPtr1() {
        _141237f80_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _141237f80_RefObj2 {
    volatile long refCount;
};

struct _141237f80_SmartPtr2 {
    _141237f80_RefObj2* ptr;

    _141237f80_SmartPtr2() : ptr(NULL) {}

    ~_141237f80_SmartPtr2() {
        _141237f80_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_141237f80_WritePtr1Fn)(void* self, const _141237f80_SmartPtr1& ptr);
typedef void (*_141237f80_WritePtr2Fn)(void* self, _141237f80_SmartPtr2* ptr);

struct _141237f80_SaveStream {
    void** vftable;
    void* inner;

    _141237f80_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_141237f80_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _141237f80_SmartPtr1& p) { ((_141237f80_WritePtr1Fn)vftable[12])(this, _141237f80_SmartPtr1(p)); }
    void WritePtr2(_141237f80_SmartPtr2* p) { ((_141237f80_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    uint64_t subObj;
    uint8_t pad48[0x38];
    _141237f80_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatPath_SaveGame(this, stream);
    {
        _141237f80_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationActor_SaveGame(&subObj, stream);
    if (state == 8) {
        _141237f80_SaveStream s2(stream);
        _141237f80_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_63

// @f4 0x1412380b0
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_64 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _1412380b0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _1412380b0_SmartPtr1 {
    _1412380b0_RefObj* ptr;

    _1412380b0_SmartPtr1(const _1412380b0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_1412380b0_SmartPtr1() {
        _1412380b0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _1412380b0_RefObj2 {
    volatile long refCount;
};

struct _1412380b0_SmartPtr2 {
    _1412380b0_RefObj2* ptr;

    _1412380b0_SmartPtr2() : ptr(NULL) {}

    ~_1412380b0_SmartPtr2() {
        _1412380b0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_1412380b0_WritePtr1Fn)(void* self, const _1412380b0_SmartPtr1& ptr);
typedef void (*_1412380b0_WritePtr2Fn)(void* self, _1412380b0_SmartPtr2* ptr);

struct _1412380b0_SaveStream {
    void** vftable;
    void* inner;

    _1412380b0_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_1412380b0_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _1412380b0_SmartPtr1& p) { ((_1412380b0_WritePtr1Fn)vftable[12])(this, _1412380b0_SmartPtr1(p)); }
    void WritePtr2(_1412380b0_SmartPtr2* p) { ((_1412380b0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    _1412380b0_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatPath_SaveGame(this, stream);
    {
        _1412380b0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, stream);
    if (state == 8) {
        _1412380b0_SaveStream s2(stream);
        _1412380b0_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_64

// @f4 0x1412381d0
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_65 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationRef_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _1412381d0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _1412381d0_SmartPtr1 {
    _1412381d0_RefObj* ptr;

    _1412381d0_SmartPtr1(const _1412381d0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_1412381d0_SmartPtr1() {
        _1412381d0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _1412381d0_RefObj2 {
    volatile long refCount;
};

struct _1412381d0_SmartPtr2 {
    _1412381d0_RefObj2* ptr;

    _1412381d0_SmartPtr2() : ptr(NULL) {}

    ~_1412381d0_SmartPtr2() {
        _1412381d0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_1412381d0_WritePtr1Fn)(void* self, const _1412381d0_SmartPtr1& ptr);
typedef void (*_1412381d0_WritePtr2Fn)(void* self, _1412381d0_SmartPtr2* ptr);

struct _1412381d0_SaveStream {
    void** vftable;
    void* inner;

    _1412381d0_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_1412381d0_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _1412381d0_SmartPtr1& p) { ((_1412381d0_WritePtr1Fn)vftable[12])(this, _1412381d0_SmartPtr1(p)); }
    void WritePtr2(_1412381d0_SmartPtr2* p) { ((_1412381d0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    uint64_t subObj;
    uint8_t pad48[0x30];
    _1412381d0_SmartPtr1 ptrObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatPath_SaveGame(this, stream);
    {
        _1412381d0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationRef_SaveGame(&subObj, stream);
    if (state == 8) {
        _1412381d0_SaveStream s2(stream);
        _1412381d0_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_65

// @f4 0x1412382f0
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_66 {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatPath_SaveGame(void* obj, void* stream);
void PathingStreamSaveGame_ctor(void* wrapper, void* stream);
void PathingStreamSaveGame_dtor(void* wrapper);
void CombatPathDestinationLocation_SaveGame(void* member, void* stream);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* obj, void* outPtr);
void BSPathingSolution_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* memMgr, uint32_t* state);
void MemoryManager_Deallocate(void* memMgr, void* ptr, bool zero);
}

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _1412382f0_RefObj {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct _1412382f0_SmartPtr1 {
    _1412382f0_RefObj* ptr;

    _1412382f0_SmartPtr1(const _1412382f0_SmartPtr1& other) : ptr(other.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~_1412382f0_SmartPtr1() {
        _1412382f0_RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct _1412382f0_RefObj2 {
    volatile long refCount;
};

struct _1412382f0_SmartPtr2 {
    _1412382f0_RefObj2* ptr;

    _1412382f0_SmartPtr2() : ptr(NULL) {}

    ~_1412382f0_SmartPtr2() {
        _1412382f0_RefObj2* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

typedef void (*_1412382f0_WritePtr1Fn)(void* self, const _1412382f0_SmartPtr1& ptr);
typedef void (*_1412382f0_WritePtr2Fn)(void* self, _1412382f0_SmartPtr2* ptr);

struct _1412382f0_SaveStream {
    void** vftable;
    void* inner;

    _1412382f0_SaveStream(void* stream) { PathingStreamSaveGame_ctor(this, stream); }
    ~_1412382f0_SaveStream() { PathingStreamSaveGame_dtor(this); }
    void WritePtr1(const _1412382f0_SmartPtr1& p) { ((_1412382f0_WritePtr1Fn)vftable[12])(this, _1412382f0_SmartPtr1(p)); }
    void WritePtr2(_1412382f0_SmartPtr2* p) { ((_1412382f0_WritePtr2Fn)vftable[13])(this, p); }
};

struct CombatPathT {
    uint8_t pad00[0x14];
    uint32_t state;
    uint8_t pad18[0x28];
    _1412382f0_SmartPtr1 ptrObj;
    uint64_t subObj;

    void SaveGame(void* stream);
};

// Saves path state, smart-pointer reference, and optional target data to the save stream.
// src: RTTI
void CombatPathT::SaveGame(void* stream)
{
    CombatPath_SaveGame(this, stream);
    {
        _1412382f0_SaveStream s1(stream);
        s1.WritePtr1(ptrObj);
    }
    CombatPathDestinationLocation_SaveGame(&subObj, stream);
    if (state == 8) {
        _1412382f0_SaveStream s2(stream);
        _1412382f0_SmartPtr2 ptr2;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &ptr2);
        s2.WritePtr2(&ptr2);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_66

// @f4 0x141239820
namespace ns_CombatPathRequest_Start_CombatPathUtilities {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};
class CombatPathingRequest : public BSPathingRequest {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        Release(pPtr);
    }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
    T* pPtr;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aRequest);
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


template<class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
private:
    // Member names inferred from the handle lookup and retained reference.
    NiPointer<T> spObject;
    T* pObject;
};
class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;
};

class CombatPathingGoalPolicyFollow;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x141239820
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_Start_CombatPathUtilities

// @f4 0x141239900
namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_Start {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};
class CombatPathingRequest : public BSPathingRequest {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        Release(pPtr);
    }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
    T* pPtr;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aRequest);
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


template<class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
private:
    // Member names inferred from the handle lookup and retained reference.
    NiPointer<T> spObject;
    T* pObject;
};
class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;
};

class CombatPathingRequestMultiGoal;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x141239900
template <>
bool CombatPathRequest<CombatPathingRequestMultiGoal >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_Start

// @f4 0x1412399e0
namespace ns_CombatPathRequestAdapter_PathingRequestFly_Start {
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
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (BSPathingRequest)
// src: modding-community layout (the reference count at 08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    // src: PC_PDB_2019 0x1424c22b0
    virtual void CopyTo(BSPathingRequest* apDest) const;

    long m_uiRefCount;          // 08
};

// src: RTTI (PathingRequestFly: its BSPathingRequest base is at 0; its own members are not used here)
class PathingRequestFly : public BSPathingRequest
{
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
            delete pObject;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.m_pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        T* pOld = m_pObject;
        m_pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
            delete pOld;
        return *this;
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    // Drops the reference the lookup added.
    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatPathingRequestAdapter: a pathing request whose settings are copied into the request
// that is really run)
// src: reasoned layout (the members from 10 to 160 are not used here; the request to run at 168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t unk20;           // 20
    uint64_t unk28;           // 28
    uint64_t unk30;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t unk68;           // 68
    uint64_t unk70;           // 70
    uint64_t unk78;           // 78
    uint64_t unk80;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t unk98;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t unkb0;           // b0
    uint64_t unkb8;           // b8
    uint64_t unkc0;           // c0
    uint64_t unkc8;           // c8
    uint64_t unkd0;           // d0
    uint64_t unkd8;           // d8
    uint64_t unke0;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t unkf8;           // f8
    uint64_t unk100;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t unk118;          // 118
    uint64_t unk120;          // 120
    uint64_t unk128;          // 128
    uint64_t unk130;          // 130
    uint64_t unk138;          // 138
    uint64_t unk140;          // 140
    uint64_t unk148;          // 148
    uint64_t unk150;          // 150
    uint64_t unk158;          // 158
    uint64_t unk160;          // 160
    BSTSmartPointer<PathingRequestFly> spRequest;   // 168
};

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (the members after the handle are not used here)
class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;  // 10
};

// src: PC_PDB_2019 (CombatPathRequest<CombatPathingRequestAdapter>)
// src: reasoned layout (the request it builds at 00)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestAdapter<T>: its CombatPathRequest base is at 0, 8 bytes)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x1412399e0
bool CombatPathRequestAdapter<PathingRequestFly>::Start(CombatPath* apPath)
{
    bool bResult = true;
    // Look up the actor that follows the path.
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Take the request to run and copy the adapter's settings into it.
    // Q14: the request is taken by assignment to an empty pointer; copy-constructing it loads the adapter pointer
    // into the saved register that then holds the request (two instructions differ).
    BSTSmartPointer<PathingRequestFly> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.get());
    // Hand the request to the actor as its pathfinding goal; the start fails without an actor.
    // Q14: the result starts true and is cleared on failure; returning the condition itself compiles to a
    // different block layout and register use (nine bytes shorter).
    if (!spactor.spObject.m_pObject || !spactor.spObject.m_pObject->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFly_Start

// @f4 0x141239b00
namespace ns_CombatPathRequestAdapter_PathingRequestFlyAction_Start {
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
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (BSPathingRequest)
// src: modding-community layout (the reference count at 08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    // src: PC_PDB_2019 0x1424c22b0
    virtual void CopyTo(BSPathingRequest* apDest) const;

    long m_uiRefCount;          // 08
};

// src: RTTI (PathingRequestFly: its BSPathingRequest base is at 0; its own members are not used here)
class PathingRequestFly : public BSPathingRequest
{
};

// src: PC_PDB_2019 0x141239b00 (PathingRequestFlyAction: the request type this adapter is made for)
class PathingRequestFlyAction;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
            delete pObject;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.m_pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        T* pOld = m_pObject;
        m_pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
            delete pOld;
        return *this;
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    // Drops the reference the lookup added.
    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    // src: reasoned name (the looked-up object, or null when the handle found none)
    T* GetObject() const { return spObject.m_pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatPathingRequestAdapter: a pathing request whose settings are copied into the request
// that is really run)
// src: reasoned layout (the members from 10 to 160 are not used here; the request to run at 168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t unk20;           // 20
    uint64_t unk28;           // 28
    uint64_t unk30;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t unk68;           // 68
    uint64_t unk70;           // 70
    uint64_t unk78;           // 78
    uint64_t unk80;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t unk98;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t unkb0;           // b0
    uint64_t unkb8;           // b8
    uint64_t unkc0;           // c0
    uint64_t unkc8;           // c8
    uint64_t unkd0;           // d0
    uint64_t unkd8;           // d8
    uint64_t unke0;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t unkf8;           // f8
    uint64_t unk100;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t unk118;          // 118
    uint64_t unk120;          // 120
    uint64_t unk128;          // 128
    uint64_t unk130;          // 130
    uint64_t unk138;          // 138
    uint64_t unk140;          // 140
    uint64_t unk148;          // 148
    uint64_t unk150;          // 150
    uint64_t unk158;          // 158
    uint64_t unk160;          // 160
    BSTSmartPointer<PathingRequestFly> spRequest;   // 168
};

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (the members after the handle are not used here)
class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;  // 10
};

// src: PC_PDB_2019 (CombatPathRequest<CombatPathingRequestAdapter>)
// src: reasoned layout (the request it builds at 00)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestAdapter<T>: its CombatPathRequest base is at 0, 8 bytes)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x141239b00
bool CombatPathRequestAdapter<PathingRequestFlyAction>::Start(CombatPath* apPath)
{
    bool bResult = true;
    // Look up the actor that follows the path.
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Take the request to run and copy the adapter's settings into it.
    // Q14: the request is taken by assignment to an empty pointer; copy-constructing it loads the adapter pointer
    // into the saved register that then holds the request (two instructions differ).
    BSTSmartPointer<PathingRequestFly> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.get());
    // Hand the request to the actor as its pathfinding goal; the start fails without an actor.
    // Q14: the result starts true and is cleared on failure; returning the condition itself compiles to a
    // different block layout and register use (nine bytes shorter).
    if (!spactor.GetObject() || !spactor.GetObject()->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyAction_Start

// @f4 0x141239c20
namespace ns_CombatPathRequestAdapter_PathingRequestFlyHover_Start {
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
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (BSPathingRequest)
// src: modding-community layout (the reference count at 08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    // src: PC_PDB_2019 0x1424c22b0
    virtual void CopyTo(BSPathingRequest* apDest) const;

    long m_uiRefCount;          // 08
};

// src: RTTI (PathingRequestFly: its BSPathingRequest base is at 0; its own members are not used here)
class PathingRequestFly : public BSPathingRequest
{
};

// src: PC_PDB_2019 0x141239c20 (PathingRequestFlyHover: the request type this adapter is made for)
class PathingRequestFlyHover;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
            delete pObject;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.m_pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        T* pOld = m_pObject;
        m_pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
            delete pOld;
        return *this;
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    // Drops the reference the lookup added.
    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    // src: reasoned name (the looked-up object, or null when the handle found none)
    T* GetObject() const { return spObject.m_pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatPathingRequestAdapter: a pathing request whose settings are copied into the request
// that is really run)
// src: reasoned layout (the members from 10 to 160 are not used here; the request to run at 168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t unk20;           // 20
    uint64_t unk28;           // 28
    uint64_t unk30;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t unk68;           // 68
    uint64_t unk70;           // 70
    uint64_t unk78;           // 78
    uint64_t unk80;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t unk98;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t unkb0;           // b0
    uint64_t unkb8;           // b8
    uint64_t unkc0;           // c0
    uint64_t unkc8;           // c8
    uint64_t unkd0;           // d0
    uint64_t unkd8;           // d8
    uint64_t unke0;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t unkf8;           // f8
    uint64_t unk100;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t unk118;          // 118
    uint64_t unk120;          // 120
    uint64_t unk128;          // 128
    uint64_t unk130;          // 130
    uint64_t unk138;          // 138
    uint64_t unk140;          // 140
    uint64_t unk148;          // 148
    uint64_t unk150;          // 150
    uint64_t unk158;          // 158
    uint64_t unk160;          // 160
    BSTSmartPointer<PathingRequestFly> spRequest;   // 168
};

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (the members after the handle are not used here)
class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;  // 10
};

// src: PC_PDB_2019 (CombatPathRequest<CombatPathingRequestAdapter>)
// src: reasoned layout (the request it builds at 00)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestAdapter<T>: its CombatPathRequest base is at 0, 8 bytes)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x141239c20
bool CombatPathRequestAdapter<PathingRequestFlyHover>::Start(CombatPath* apPath)
{
    bool bResult = true;
    // Look up the actor that follows the path.
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Take the request to run and copy the adapter's settings into it.
    // Q14: the request is taken by assignment to an empty pointer; copy-constructing it loads the adapter pointer
    // into the saved register that then holds the request (two instructions differ).
    BSTSmartPointer<PathingRequestFly> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.get());
    // Hand the request to the actor as its pathfinding goal; the start fails without an actor.
    // Q14: the result starts true and is cleared on failure; returning the condition itself compiles to a
    // different block layout and register use (nine bytes shorter).
    if (!spactor.GetObject() || !spactor.GetObject()->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyHover_Start

// @f4 0x141239d40
namespace ns_CombatPathRequestAdapter_PathingRequestFlyLand_Start {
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
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (BSPathingRequest)
// src: modding-community layout (the reference count at 08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    // src: PC_PDB_2019 0x1424c22b0
    virtual void CopyTo(BSPathingRequest* apDest) const;

    long m_uiRefCount;          // 08
};

// src: RTTI (PathingRequestFly: its BSPathingRequest base is at 0; its own members are not used here)
class PathingRequestFly : public BSPathingRequest
{
};

// src: PC_PDB_2019 0x141239d40 (PathingRequestFlyLand: the request type this adapter is made for)
class PathingRequestFlyLand;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
            delete pObject;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.m_pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        T* pOld = m_pObject;
        m_pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
            delete pOld;
        return *this;
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    // Drops the reference the lookup added.
    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    // src: reasoned name (the looked-up object, or null when the handle found none)
    T* GetObject() const { return spObject.m_pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatPathingRequestAdapter: a pathing request whose settings are copied into the request
// that is really run)
// src: reasoned layout (the members from 10 to 160 are not used here; the request to run at 168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t unk20;           // 20
    uint64_t unk28;           // 28
    uint64_t unk30;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t unk68;           // 68
    uint64_t unk70;           // 70
    uint64_t unk78;           // 78
    uint64_t unk80;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t unk98;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t unkb0;           // b0
    uint64_t unkb8;           // b8
    uint64_t unkc0;           // c0
    uint64_t unkc8;           // c8
    uint64_t unkd0;           // d0
    uint64_t unkd8;           // d8
    uint64_t unke0;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t unkf8;           // f8
    uint64_t unk100;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t unk118;          // 118
    uint64_t unk120;          // 120
    uint64_t unk128;          // 128
    uint64_t unk130;          // 130
    uint64_t unk138;          // 138
    uint64_t unk140;          // 140
    uint64_t unk148;          // 148
    uint64_t unk150;          // 150
    uint64_t unk158;          // 158
    uint64_t unk160;          // 160
    BSTSmartPointer<PathingRequestFly> spRequest;   // 168
};

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (the members after the handle are not used here)
class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;  // 10
};

// src: PC_PDB_2019 (CombatPathRequest<CombatPathingRequestAdapter>)
// src: reasoned layout (the request it builds at 00)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestAdapter<T>: its CombatPathRequest base is at 0, 8 bytes)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x141239d40
bool CombatPathRequestAdapter<PathingRequestFlyLand>::Start(CombatPath* apPath)
{
    bool bResult = true;
    // Look up the actor that follows the path.
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Take the request to run and copy the adapter's settings into it.
    // Q14: the request is taken by assignment to an empty pointer; copy-constructing it loads the adapter pointer
    // into the saved register that then holds the request (two instructions differ).
    BSTSmartPointer<PathingRequestFly> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.get());
    // Hand the request to the actor as its pathfinding goal; the start fails without an actor.
    // Q14: the result starts true and is cleared on failure; returning the condition itself compiles to a
    // different block layout and register use (nine bytes shorter).
    if (!spactor.GetObject() || !spactor.GetObject()->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyLand_Start

// @f4 0x141239e60
namespace ns_CombatPathRequestAdapter_PathingRequestFlyOrbit_Start {
class Actor;
class HandleManager;

// src: PC_PDB_2019 0x1424c22b0 (BSPathingRequest layout: vtable, reference count at 8)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual void CopyTo(BSPathingRequest* apDest) const;

    volatile long uiRefCount;
};

// src: RTTI (PathingRequestFlyOrbit)
class PathingRequestFlyOrbit : public BSPathingRequest
{
};

// src: PC_PDB_2019 0x1424c22b0 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 0x140dae310 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->uiRefCount);
        T* pOld = pObject;
        pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
        return *this;
    }
    ~BSTSmartPointer()
    {
        T* pObj = pObject;
        if (pObj && _InterlockedDecrement(&pObj->uiRefCount) == 0)
            delete pObj;
    }

    T* pObject;
};

// src: PC_PDB_2019 0x140023740 (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long uiRefCount;
};

// src: PC_PDB_2019 0x140dae310 (Actor; handle reference object at 0x20)
class Actor
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);

    void* pVtable00;
    void* pVtable08;
    void* pVtable10;
    void* pVtable18;
    BSHandleRefObject kHandleRef;
};

// src: PC_PDB_2019 0x140023740 (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}

    T* pObject;
};

// src: PC_PDB_2019 0x140023740 (BSUntypedPointerHandle)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    uint32_t uiHandle;
};

// src: PC_PDB_2019 0x140023740 (BSPointerHandle)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped
{
};

// src: PC_PDB_2019 0x140023740 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspOut);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    ~CombatHandlePtrProxy()
    {
        if (spObject.pObject)
            spObject.pObject->kHandleRef.DecRefCount();
    }
    // src: reasoned name (the looked-up object, or null when the handle no longer resolves)
    T* GetObjectPtr() const { return spObject.pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PC_PDB_2019 0x141220400 (CombatPathingRequestAdapter; request pointer at 0x168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint8_t aData[0x158];
    BSTSmartPointer<PathingRequestFlyOrbit> spRequest;
};

// src: PC_PDB_2019 0x141239e60 (CombatPath)
class CombatPath
{
public:
    void* pVtable;
    uint64_t uiCombatObject08;
    BSPointerHandle<Actor> hActor;
};

// src: PC_PDB_2019 0x141239e60 (CombatPathRequest)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;
};

// src: PC_PDB_2019 0x141239e60 (CombatPathRequestAdapter)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x141239e60
bool CombatPathRequestAdapter<PathingRequestFlyOrbit>::Start(CombatPath* apPath)
{
    bool bResult = true;
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Q14: the request pointer is default-constructed, then assigned; copy-constructing it in one step
    // keeps the adapter pointer in rbx instead of rax at the first load.
    BSTSmartPointer<PathingRequestFlyOrbit> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.pObject);
    if (!spactor.GetObjectPtr() || !spactor.GetObjectPtr()->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyOrbit_Start

// @f4 0x142ac0da0
namespace ns_init_bCombatPathSprinting {
// src: PC_PDB_2019 0x142ac0da0: bCombatPathSprinting. One definition, two functions: its dynamic initializer 0x142ac0da0 and its atexit
// destructor 0x142bedbc0.
SettingT<INISettingCollection> bCombatPathSprinting("bCombatPathSprinting:Combat", true);
}   // namespace ns_init_bCombatPathSprinting

// @f4 0x142bedbc0
namespace ns_atexit_bCombatPathSprinting {
// src: PC_PDB_2019 0x142ac0da0: bCombatPathSprinting. One definition, two functions: its dynamic initializer 0x142ac0da0 and its atexit
// destructor 0x142bedbc0.
SettingT<INISettingCollection> bCombatPathSprinting("bCombatPathSprinting:Combat", true);
}   // namespace ns_atexit_bCombatPathSprinting
