#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "IMovementInterface.h"
#include <float.h>
#include <math.h>
#include <new>
#include <intrin.h>
#include "shared/BSPathingLockData.h"
#include "types/BSNavmeshInfo.h"

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

extern const float DEG_TO_RAD_ActorMover;  // DEG_TO_RAD
extern const NiPoint3 NiPoint3_INFINITY_POINT3;  // NiPoint3::INFINITY_POINT3
extern SettingT<GameSettingCollection> fDefaultAngleTolerance;

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: the base and IncRef / DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedExchangeAdd(reinterpret_cast<long*>(&uiRefCount), -1) - 1; }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member pPtr; the constructors, the destructor, GetPtr and operator->)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr) RefCountPolicy<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr)
    {
        if (pPtr) RefCountPolicy<T>::Acquire(pPtr);
    }
    template <class TDerived>
    BSTSmartPointer(const BSTSmartPointer<TDerived, RefCountPolicy>& arspOther) : pPtr(arspOther.pPtr)
    {
        if (pPtr) RefCountPolicy<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (this != &arspOther)
        {
            RefCountPolicy<T>::Acquire(arspOther.pPtr);
            RefCountPolicy<T>::Release(pPtr);
            pPtr = arspOther.pPtr;
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class TESRace;
class Actor;
class MovementControllerNPC;

// src: PDB 1.10.155 (class TESForm: primary virtual slots 0 to 73; the size, 0x18)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unknown190();
    virtual void unknown198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    uint8_t pad008[0x10];
};

// src: PDB 1.10.155 (class TESObjectREFR: the base, primary virtual slots 74 to 197 with GetVisualsRace at 0x488; the size, 0x110)
class TESObjectREFR : public TESForm
{
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void unknown260();
    virtual void unknown268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void unknown380();
    virtual void unknown388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void unknown458();
    virtual void unknown460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual TESRace* GetVisualsRace() const;
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void unknown508();
    virtual void unknown510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    uint8_t pad018[0xf8];
};

// src: PDB 1.10.155 (the race data at 0x180 and fAngleTolerance at its 0x54; the size, 0x100)
struct RACE_DATA
{
    uint8_t unknown000[0x54];
    float fAngleTolerance;
    uint8_t LoadEdit[0xa8];
};

// src: PDB 1.10.155 (class TESRace: the base, Data at 0x180; the size, 0x6d8)
class TESRace : public TESForm
{
public:
    uint8_t pad018[0x168];
    RACE_DATA Data;
    uint8_t pad280[0x458];
};

// src: PDB 1.10.155 (class Actor: the primary base, the new virtual slots 198 and 199 with GetHeading at 0x638; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    virtual void PlayPickUpSound();
    virtual float GetHeading() const;

    // src: PC_PDB_2019 0x140d71b70
    unsigned char GetTraversalFlags() const;
    // src: PC_PDB_2019 0x140dadbf0
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;

    uint8_t pad110[0x380];
};

// src: PDB 1.10.155 (class BSPathingCell: the virtual destructor slot and the reference-counted base; the size, 0x10)
class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();
};

// src: PDB 1.10.155 (class MovementControllerNPC: the reference-counted base at 0x8, primary virtual slots 0 to 3 with the overloaded GetInterface)
class MovementControllerNPC : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerNPC();
    virtual void RegisterInterface();
    virtual IMovementInterface* GetInterface(const BSFixedString& arName);
    virtual const IMovementInterface* GetInterface(const BSFixedString& arName) const;
};

class BSPathingRequest;

// src: PDB 1.10.155 (class IMovementSetGoal: the base and SetGoal at virtual slot 1)
class IMovementSetGoal : public IMovementInterface
{
public:
    virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest) = 0;
    virtual void SetRequestRestrictions();
    virtual void SetPath();
    virtual void ClearGoal();
    virtual void ForceRepath();
    virtual void ForcePathFailure();
};

class BSTArrayHeapAllocator;
template <class T, class TAllocator> class BSTArray;

// src: PDB 1.10.155 (class BSPathingLocation: its members; the size, 0x30)
class BSPathingLocation
{
public:
    // src: PC_PDB_2019 0x1424891f0
    BSPathingLocation& operator=(const BSPathingLocation& arLoc);
    // src: PC_PDB_2019 0x1424891c0
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// src: PDB 1.10.155 (class BSPathingStart: Location and Tangent; the size, 0x38)
class BSPathingStart
{
public:
    void SetLocation(const BSPathingLocation& arDestination)
    {
        unsigned char ucClientData = Location.uiClientData;
        Location = arDestination;
        Location.uiClientData = ucClientData;
    }

    BSPathingLocation Location;
    float Tangent;
};

// src: PDB 1.10.155 (struct BSPathingFaceTarget: the enumeration and its members; the size, 0x1c)
struct BSPathingFaceTarget
{
    enum FACE_TARGET_TYPE
    {
        FACE_TARGET_NONE = 0,
        FACE_TARGET_ANGLE = 1,
        FACE_TARGET_POINT = 2,
        FACE_TARGET_POINT_HEADING = 3
    };

    FACE_TARGET_TYPE eType;
    NiPoint3 Point;
    float fAngle;
    float fAngleToleranceCCW;
    float fAngleToleranceCW;
};

// src: PDB 1.10.155 (class BSPathingGoal: its members; the size, 0x50)
class BSPathingGoal
{
public:
    void SetLocation(const BSPathingLocation& aDestination)
    {
        unsigned char ucClientData = Location.uiClientData;
        Location = aDestination;
        Location.uiClientData = ucClientData;
    }

    // src: PC_PDB_2019 0x1425035e0
    void SetFaceTarget(const BSPathingFaceTarget& arTarget);

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};


// src: PDB 1.10.155 (class BSPathingActorAttributes: ucTraversalFlags at 0x1c; the size, 0x20)
class BSPathingActorAttributes
{
public:
    void SetTraversalFlags(const unsigned char aucTraversalFlags) { ucTraversalFlags = aucTraversalFlags; }

    float fRadius;
    float fHeight;
    float fFloatHeight;
    uint8_t pad00c[4];
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;
    unsigned int uiData;
    unsigned char ucTraversalFlags;
    uint8_t pad01d[3];
};

// src: PDB 1.10.155 (class BSPathingRequest: the reference-counted base, Start, Goal and ActorAttributes at their offsets; the size, 0x140)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    void SetOrigin(const BSPathingLocation& arOrigin) { Start.SetLocation(arOrigin); }
    void SetDestination(const BSPathingLocation& aDestination) { Goal.SetLocation(aDestination); }
    void SetTraversalFlags(const unsigned char aucTraversalFlags) { ActorAttributes.SetTraversalFlags(aucTraversalFlags); }

    uint8_t pad00c[4];
    BSPathingStart Start;
    BSPathingGoal Goal;
    uint8_t InitLoadGame[0x28];
    BSPathingActorAttributes ActorAttributes;
    uint8_t GetRandomAnim[0x60];
};

// src: PDB 1.10.155 (class PathingRequestRotate: the base; the size, 0x140)
class PathingRequestRotate : public BSPathingRequest
{
public:
    // src: PC_PDB_2019 0x140798090
    PathingRequestRotate();
};

// src: PDB 1.10.155 (class Pathing: MakePathingLocation)
class Pathing
{
public:
    // src: PC_PDB_2019 0x140768570
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;  // the Pathing singleton's instance pointer
extern const BSFixedString IMovementSetGoal_TypeString;  // IMovementSetGoal::TypeString

// src: PDB 1.10.155 (class ActorMover: pActor at 0x8; the size, 0x10)
class ActorMover
{
public:
    virtual ~ActorMover();

    bool RequestRotateActor(float afTargetAngle, float afAngleTolerance);

    Actor* pActor;
};

// src: PC_PDB_2019 0x140f1fc80
bool ActorMover::RequestRotateActor(float afTargetAngle, float afAngleTolerance)
{
    if (afAngleTolerance == FLT_MIN)
    {
        if (pActor->GetVisualsRace())
            afAngleTolerance = DEG_TO_RAD_ActorMover * pActor->GetVisualsRace()->Data.fAngleTolerance;
        else
            afAngleTolerance = fDefaultAngleTolerance.Float();
    }

    float fAngleDifference = pActor->GetHeading() - afTargetAngle;
    const float fMinimumAngle = -3.14159274f;
    const float fMaximumAngle = 3.14159274f;
    if (fAngleDifference > fMaximumAngle)
        fAngleDifference = fmodf(fAngleDifference - fMinimumAngle, fMaximumAngle - fMinimumAngle) + fMinimumAngle;
    else if (fAngleDifference < fMinimumAngle)
        fAngleDifference = fmodf(fAngleDifference - fMinimumAngle, fMaximumAngle - fMinimumAngle) + fMaximumAngle;

    bool bResult = false;
    if (fabsf(fAngleDifference) > afAngleTolerance)
    {
        BSTSmartPointer<PathingRequestRotate, BSTSmartPointerIntrusiveRefCount> spRequest = new PathingRequestRotate;
        spRequest->SetTraversalFlags(pActor->GetTraversalFlags());
        spRequest->SetOrigin(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pActor));
        spRequest->SetDestination(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pActor));

        BSPathingFaceTarget faceTarget;
        faceTarget.eType = BSPathingFaceTarget::FACE_TARGET_ANGLE;
        faceTarget.Point = NiPoint3_INFINITY_POINT3;
        faceTarget.fAngle = afTargetAngle;
        faceTarget.fAngleToleranceCCW = afAngleTolerance;
        faceTarget.fAngleToleranceCW = afAngleTolerance;
        spRequest->Goal.SetFaceTarget(faceTarget);

        const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& rspController = pActor->QMovementControllerNPC();  // the controller smart pointer returned by the actor
        MovementControllerNPC* pController = rspController.GetPtr();  // Q14: the controller pointer, kept for the bytes (the PDB lists no such local); 732 B with it (exact), 727 B without
        BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spController = rspController;
        if (pController)
        {
            IMovementSetGoal* pSetGoal = static_cast<IMovementSetGoal*>(spController->GetInterface(IMovementSetGoal_TypeString));
            if (pSetGoal)
                pSetGoal->SetGoal(spRequest);
        }

        bResult = true;
    }

    return bResult;
}
