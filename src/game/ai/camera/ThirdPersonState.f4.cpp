// Functions of game/ai/camera/ThirdPersonState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x141252fd0
namespace ns_ThirdPersonState_UpdateRotation {
class NiMatrix3 {
public:
  float entry[3][4];
};
class NiAVObject {
public:
  char sceneObject[0x70];
  NiMatrix3 worldRotation;
};
class NiQuaternion {
public:
  float w, x, y, z;
  void FromRotation(const NiMatrix3 &);
  void FromEulerAnglesXYZ(float, float, float);
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if ((count & 0x3ff) == 0)
      DeleteThis();
  }
};
class BGSKeyword;
class TBO_InstanceData;
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(BGSKeyword *, const TBO_InstanceData *) const;
};
class ExtraDataList {
public:
  TBO_InstanceData *GetInstanceData() const;
};
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class AIProcess;

class Actor;
struct ActorMethods {
  void *formMethods[139];
  NiAVObject *(*Get3D)(Actor *, bool);
  void *referenceMethods[59];
  float (*GetHeading)(Actor *);
  void *actorMethods[77];
  bool (*ShouldPivotToFaceCamera)(Actor *);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char eventSinks[0x20];
  IKeywordFormBase keywords;
  char referenceData[0xa8];
  ExtraDataList *spExtraList;
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x1f8];
  AIProcess *currentProcess;
  AIProcess *GetCurrentProcess() const { return currentProcess; }
  bool UseScreenSpaceMovement() const;
  float GetLooking() const;
  void SetLooking(float);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
};
class PlayerCamera {
public:
  bool GetCameraTarget(NiPointer<Actor> &) const;
};
extern __declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle *,
                                              NiPointer<TESObjectREFR> &);
extern RefHandle *AIProcess_GetCurrentFurniture(const AIProcess *, unsigned *);
extern BGSKeyword *Chargen3rdPersonCamera_pForm;
extern Actor *TESObjectREFR_pPlayerRefr;

extern void BSWrap(float &, float, float);
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
class NiNode;
class TESCameraState {
public:
  virtual ~TESCameraState();
  virtual bool ShouldHandleEvent(const class InputEvent *);
  virtual void HandleEvent(const class ButtonEvent *);
  virtual void HandleEvent(const class CharacterEvent *);
  virtual void HandleEvent(const class MouseMoveEvent *);
  virtual void HandleEvent(const class CursorMoveEvent *);
  virtual void HandleEvent(const class ThumbstickEvent *);
  virtual void HandleEvent(const class DeviceConnectEvent *);
  virtual void HandleEvent(const class KinectEvent *);
  virtual void Begin();
  virtual void End();
  virtual void
  Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &);
  virtual void GetRotation(NiQuaternion &) const;
  virtual void GetTranslation(NiPoint3 &) const;
  virtual void SaveGame(class BGSSaveFormBuffer *);
  virtual void LoadGame(class BGSLoadFormBuffer *);
  virtual void Revert();
  char cameraState[0x10];
  PlayerCamera *camera;
  unsigned eID;
};
struct NiPoint2 {
  float x, y;
};
class ThirdPersonState : public TESCameraState {
public:
  virtual void ProcessWeaponDrawnChange(bool);
  virtual bool GetFreeRotationMode() const;
  virtual void SetFreeRotationMode(bool, bool);
  NiQuaternion Rotation, AnimationRotation;
  NiPoint3 Translation, PreCollisionTranslation, TargetShoulderOffset,
      CurrentShoulderOffset;
  NiPoint3 AnimationTranslation, LastTranslation, RootOffset,
      SideOffsetCollisionBlend, NearestHit, NearestHitDir;
  NiPoint2 FreeRotation;
  BSFixedString AnimatedBoneName;
  NiAVObject *p3rdPersonCameraObj;
  NiNode *p3rdPersonFOVControl;
  NiAVObject *spAnimatedBone;
  float fTargetZoomOffset, fCurrentZoomOffset, fTargetYaw, fCurrentYaw;
  float fCameraHeightAdjust, fSavedZoomOffset, fPitchZoomOffset, fZoomChange;
  NiPoint2 _StartTogglePOVFreeRot;
  float fCollisionRecoveryFactor, fSavedCollisionPercent, fAnimationBlend,
      fAnimationBlendDirection;
  float fSearchDistanceBlend, fSearchLastCameraYaw;
  bool bFreeRotationEnabled, bZoomingInto1st, bShow3rdPersonModel,
      bPreserveRotation, bAnimatorMode;
  bool bApplyOffsets;

protected:
  virtual void UpdateRotation();
  void UpdateOffsets();
};
// src: PC_PDB_2019 0x141252fd0
void ThirdPersonState::UpdateRotation() {
  NiPointer<Actor> sptarget;
  if (camera->GetCameraTarget(sptarget)) {
    if (eID == 7) {
      NiAVObject *root = (*reinterpret_cast<ActorMethods **>(sptarget.ptr))
                             ->Get3D(sptarget.ptr, false);
      if (root)
        Rotation.FromRotation(root->worldRotation);
      sptarget.ptr->SetLooking(0.0f);
    } else {
      float pitch = 0.0f;
      fTargetYaw =
          (*reinterpret_cast<ActorMethods **>(sptarget.ptr))
                  ->ShouldPivotToFaceCamera(sptarget.ptr)
              ? fCurrentYaw
              : (sptarget.ptr->UseScreenSpaceMovement() && eID != 5
                     ? 0.0f
                     : (*reinterpret_cast<ActorMethods **>(sptarget.ptr))
                           ->GetHeading(sptarget.ptr));
      UpdateOffsets();
      unsigned furnitureHandle;
      const RefHandle *furniture =
          AIProcess_GetCurrentFurniture(sptarget.ptr->GetCurrentProcess(), &furnitureHandle);
      NiPointer<TESObjectREFR> spfurniture;
      BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(furniture, spfurniture);
      TESObjectREFR *ref = spfurniture.ptr;
      bool specialFurniture = false;
      if (ref && Chargen3rdPersonCamera_pForm) {
        IKeywordFormBase &keywords = ref->keywords;
        TBO_InstanceData *instance = ref->spExtraList->GetInstanceData();
        specialFurniture = keywords.HasKeyword(Chargen3rdPersonCamera_pForm, instance);
      }
      if (!specialFurniture && bApplyOffsets) {
        pitch = sptarget.ptr == TESObjectREFR_pPlayerRefr ? sptarget.ptr->GetLooking()
                                              : FreeRotation.y;
        if (GetFreeRotationMode() && bApplyOffsets) {
          fTargetYaw += FreeRotation.x;
          fCurrentYaw = fTargetYaw;
          BSWrap(fCurrentYaw, 0, 6.28318548f);
        }
      }
      Rotation.FromEulerAnglesXYZ(pitch, 0.0f, fCurrentYaw);
    }
  }
}
}   // namespace ns_ThirdPersonState_UpdateRotation

// @f4 0x141255850
namespace ns_lambda_e67d1fa2_operator_call {
class HandleManager;
class TESObjectCELL;
class Actor;
class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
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

// src: RTTI (TESBoundObject: TESForm at 0; the base object a reference is made from)
class TESBoundObject : public TESForm
{
};

// src: RTTI (TESObjectACTI: TESBoundObject at 0; its members are not used here)
class TESObjectACTI : public TESBoundObject
{
};

// src: RTTI (TESFurniture: TESObjectACTI at 0; its own members are not used here)
class TESFurniture : public TESObjectACTI
{
public:
    // src: PC_PDB_2019 0x1403151f0
    bool IsWorkbench(const TESObjectREFR* apRef) const;
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14047c9a0
    bool IsFurniture() const;

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESBoundObject* pObjectReference;       // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    void* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    // src: modding-community layout (the two flag words of ActorState)
    uint32_t uiActorStateFlags08;           // 130
    uint32_t uiActorStateFlags0C;           // 134
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    void* pEditorLocation;                  // 2f8  BGSLocation*
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (NiPointer<Actor>, NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    BSScopedHandleRef() {}
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            static_cast<BSHandleRefObject*>(this->m_pObject)->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (PlayerCamera)
class PlayerCamera
{
public:
    // src: PC_PDB_2019 0x14124d2e0
    bool GetCameraTarget(NiPointer<Actor>& arspTarget) const;
};

// src: PC_PDB_2019 0x140e75370 (AIProcess::GetOccupiedFurniture)
unsigned int* AIProcess_GetCurrentFurnitureHandle(void* apProcess, unsigned int* apResult);

// src: PC_PDB_2019 (PlayerCamera::pinstanceS)
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_6;

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/Camera/ThirdPersonState.cpp; it captures nothing)
struct lambda_e67d1fa224bd436ede4ab2cd71bd6b6f
{
    bool operator()() const;
};

// src: PC_PDB_2019 0x141255850
// Tells whether the camera's target actor is using a workbench.
bool lambda_e67d1fa224bd436ede4ab2cd71bd6b6f::operator()() const
{
    bool bResult = false;
    // Ask the player camera for the actor it follows.
    BSScopedHandleRef<Actor> spcameraTarget;
    PlayerCamera* pCamera = BSTSingletonSDMBase_pinstanceS_6;
    if (pCamera && pCamera->GetCameraTarget(spcameraTarget)) {
        AIProcess* pProcess = spcameraTarget->pCurrentProcess;
        if (pProcess) {
            // Find the furniture the actor occupies; the process hands its handle back through a buffer.
            unsigned int uiHandle;
            const BSPointerHandle<TESObjectREFR>* phFurniture =
                reinterpret_cast<const BSPointerHandle<TESObjectREFR>*>(
                    AIProcess_GetCurrentFurnitureHandle(pProcess, &uiHandle));
            // Q14: the lookup fills a plain pointer that a second holder takes over; one holder handed straight to the
            // lookup is read back from the stack after every call, and the code differs from the game's.
            BSScopedHandleRef<TESObjectREFR> spfurniture(LookupRefByHandle(*phFurniture));
            // It counts when the reference is a furniture whose base object is a workbench.
            TESFurniture* pFurniture = 0;
            if (spfurniture && spfurniture->IsFurniture())
                pFurniture = static_cast<TESFurniture*>(spfurniture->pObjectReference);
            bResult = pFurniture && pFurniture->IsWorkbench(spfurniture);
        }
    }
    return bResult;
}
}   // namespace ns_lambda_e67d1fa2_operator_call

// @f4 0x142ac5010
namespace ns_init_bApplyCameraNodeAnimations_G {
// src: PC_PDB_2019 0x142ac5010: bApplyCameraNodeAnimations_G. One definition, two functions: its dynamic initializer 0x142ac5010 and its atexit
// destructor 0x142bef8d0.
SettingT<INISettingCollection> bApplyCameraNodeAnimations_G("bApplyCameraNodeAnimations:Camera", true);
}   // namespace ns_init_bApplyCameraNodeAnimations_G

// @f4 0x142ac5070
namespace ns_init_bReturnTo1stPersonFromVanity {
// src: PC_PDB_2019 0x142ac5070: bReturnTo1stPersonFromVanity. One definition, two functions: its dynamic initializer 0x142ac5070 and its atexit
// destructor 0x142bef910.
SettingT<INISettingCollection> bReturnTo1stPersonFromVanity("bReturnTo1stPersonFromVanity:Camera", false);
}   // namespace ns_init_bReturnTo1stPersonFromVanity

// @f4 0x142ac5cd0
namespace ns_init_fThumbstickZoomSpeed_G {
// src: PC_PDB_2019 0x142ac5cd0: fThumbstickZoomSpeed_G. One definition, two functions: its dynamic initializer 0x142ac5cd0 and its atexit
// destructor 0x142beffe0.
SettingT<INISettingCollection> fThumbstickZoomSpeed_G("fThumbstickZoomSpeed:Camera", 0.05f);
}   // namespace ns_init_fThumbstickZoomSpeed_G

// @f4 0x142ac5e20
namespace ns_init_fVertibirdVanityModeMaxDist_G {
// src: PC_PDB_2019 0x142ac5e20: fVertibirdVanityModeMaxDist_G. One definition, two functions: its dynamic initializer 0x142ac5e20 and its atexit
// destructor 0x142bf00a0.
SettingT<INISettingCollection> fVertibirdVanityModeMaxDist_G("fVertibirdVanityModeMaxDist:Camera", 2000.0f);
}   // namespace ns_init_fVertibirdVanityModeMaxDist_G

// @f4 0x142bef8d0
namespace ns_atexit_bApplyCameraNodeAnimations_G {
// src: PC_PDB_2019 0x142ac5010: bApplyCameraNodeAnimations_G. One definition, two functions: its dynamic initializer 0x142ac5010 and its atexit
// destructor 0x142bef8d0.
SettingT<INISettingCollection> bApplyCameraNodeAnimations_G("bApplyCameraNodeAnimations:Camera", true);
}   // namespace ns_atexit_bApplyCameraNodeAnimations_G

// @f4 0x142bef910
namespace ns_atexit_bReturnTo1stPersonFromVanity {
// src: PC_PDB_2019 0x142ac5070: bReturnTo1stPersonFromVanity. One definition, two functions: its dynamic initializer 0x142ac5070 and its atexit
// destructor 0x142bef910.
SettingT<INISettingCollection> bReturnTo1stPersonFromVanity("bReturnTo1stPersonFromVanity:Camera", false);
}   // namespace ns_atexit_bReturnTo1stPersonFromVanity

// @f4 0x142bef960
namespace ns_atexit_f3rdPersonAimDist {
// src: PC_PDB_2019 0x142ac50d0: f3rdPersonAimDist. One definition, two functions: its dynamic initializer 0x142ac50d0 and its atexit
// destructor 0x142bef960.
SettingT<INISettingCollection> f3rdPersonAimDist("f3rdPersonAimDist:Camera", 30.0f);
}   // namespace ns_atexit_f3rdPersonAimDist

// @f4 0x142bef9a0
namespace ns_atexit_f3rdPersonAimDollySpeed {
// src: PC_PDB_2019 0x142ac5140: f3rdPersonAimDollySpeed. One definition, two functions: its dynamic initializer 0x142ac5140 and its atexit
// destructor 0x142bef9a0.
SettingT<INISettingCollection> f3rdPersonAimDollySpeed("f3rdPersonAimDollySpeed:Camera", 6.0f);
}   // namespace ns_atexit_f3rdPersonAimDollySpeed

// @f4 0x142bef9e0
namespace ns_atexit_f3rdPersonAimFOV {
// src: PC_PDB_2019 0x142ac51b0: f3rdPersonAimFOV. One definition, two functions: its dynamic initializer 0x142ac51b0 and its atexit
// destructor 0x142bef9e0.
SettingT<INISettingCollection> f3rdPersonAimFOV("f3rdPersonAimFOV:Camera", 50.0f);
}   // namespace ns_atexit_f3rdPersonAimFOV

// @f4 0x142befa20
namespace ns_atexit_f3rdPersonAimFOVAnimateSec {
// src: PC_PDB_2019 0x142ac5220: f3rdPersonAimFOVAnimateSec. One definition, two functions: its dynamic initializer 0x142ac5220 and its atexit
// destructor 0x142befa20.
SettingT<INISettingCollection> f3rdPersonAimFOVAnimateSec("f3rdPersonAimFOVAnimateSec:Camera", 0.15f);
}   // namespace ns_atexit_f3rdPersonAimFOVAnimateSec

// @f4 0x142befa60
namespace ns_atexit_f3rdPersonPowerArmorCameraAdjust {
// src: PC_PDB_2019 0x142ac5290: f3rdPersonPowerArmorCameraAdjust. One definition, two functions: its dynamic initializer 0x142ac5290 and its atexit
// destructor 0x142befa60.
SettingT<INISettingCollection> f3rdPersonPowerArmorCameraAdjust("f3rdPersonPowerArmorCameraAdjust:Camera", -6.0f);
}   // namespace ns_atexit_f3rdPersonPowerArmorCameraAdjust

// @f4 0x142befaa0
namespace ns_atexit_fCameraRecoveryMult_G {
// src: PC_PDB_2019 0x142ac5320: fCameraRecoveryMult_G. One definition, two functions: its dynamic initializer 0x142ac5320 and its atexit
// destructor 0x142befaa0.
SettingT<INISettingCollection> fCameraRecoveryMult_G("fCameraRecoveryMult:Camera", 0.9f);
}   // namespace ns_atexit_fCameraRecoveryMult_G

// @f4 0x142befae0
namespace ns_atexit_fChaseCameraMaxAngle_G {
// src: PC_PDB_2019 0x142ac5390: fChaseCameraMaxAngle_G. One definition, two functions: its dynamic initializer 0x142ac5390 and its atexit
// destructor 0x142befae0.
SettingT<INISettingCollection> fChaseCameraMaxAngle_G("fChaseCameraMaxAngle:Camera", 30.0f);
}   // namespace ns_atexit_fChaseCameraMaxAngle_G

// @f4 0x142befb20
namespace ns_atexit_fChaseCameraSpeed_G {
// src: PC_PDB_2019 0x142ac5400: fChaseCameraSpeed_G. One definition, two functions: its dynamic initializer 0x142ac5400 and its atexit
// destructor 0x142befb20.
SettingT<INISettingCollection> fChaseCameraSpeed_G("fChaseCameraSpeed:Camera", 10.0f);
}   // namespace ns_atexit_fChaseCameraSpeed_G

// @f4 0x142befb60
namespace ns_atexit_fCollisionRecoverySpeed_G {
// src: PC_PDB_2019 0x142ac5470: fCollisionRecoverySpeed_G. One definition, two functions: its dynamic initializer 0x142ac5470 and its atexit
// destructor 0x142befb60.
SettingT<INISettingCollection> fCollisionRecoverySpeed_G("fCollisionRecoverySpeed:Camera", 3.0f);
}   // namespace ns_atexit_fCollisionRecoverySpeed_G

// @f4 0x142befba0
namespace ns_atexit_fFreeRotationDialogueSpeed_G {
// src: PC_PDB_2019 0x142ac54e0: fFreeRotationDialogueSpeed_G. One definition, two functions: its dynamic initializer 0x142ac54e0 and its atexit
// destructor 0x142befba0.
SettingT<INISettingCollection> fFreeRotationDialogueSpeed_G("fFreeRotationDialogueSpeed:Camera", 0.1f);
}   // namespace ns_atexit_fFreeRotationDialogueSpeed_G

// @f4 0x142befbe0
namespace ns_atexit_fFreeRotationSpeed_G {
// src: PC_PDB_2019 0x142ac5550: fFreeRotationSpeed_G. One definition, two functions: its dynamic initializer 0x142ac5550 and its atexit
// destructor 0x142befbe0.
SettingT<INISettingCollection> fFreeRotationSpeed_G("fFreeRotationSpeed:Camera", 3.0f);
}   // namespace ns_atexit_fFreeRotationSpeed_G

// @f4 0x142befc20
namespace ns_atexit_fMinCurrentZoom_G {
// src: PC_PDB_2019 0x142ac5600: fMinCurrentZoom_G. One definition, two functions: its dynamic initializer 0x142ac5600 and its atexit
// destructor 0x142befc20.
SettingT<INISettingCollection> fMinCurrentZoom_G("fMinCurrentZoom:Camera", 0.0f);
}   // namespace ns_atexit_fMinCurrentZoom_G

// @f4 0x142befc60
namespace ns_atexit_fMouseWheelZoomIncrement_G {
// src: PC_PDB_2019 0x142ac5670: fMouseWheelZoomIncrement_G. One definition, two functions: its dynamic initializer 0x142ac5670 and its atexit
// destructor 0x142befc60.
SettingT<INISettingCollection> fMouseWheelZoomIncrement_G("fMouseWheelZoomIncrement:Camera", 0.075f);
}   // namespace ns_atexit_fMouseWheelZoomIncrement_G

// @f4 0x142befca0
namespace ns_atexit_fMouseWheelZoomMinDelta_G {
// src: PC_PDB_2019 0x142ac56e0: fMouseWheelZoomMinDelta_G. One definition, two functions: its dynamic initializer 0x142ac56e0 and its atexit
// destructor 0x142befca0.
SettingT<INISettingCollection> fMouseWheelZoomMinDelta_G("fMouseWheelZoomMinDelta:Camera", 0.005f);
}   // namespace ns_atexit_fMouseWheelZoomMinDelta_G

// @f4 0x142befce0
namespace ns_atexit_fMouseWheelZoomSpeed_G {
// src: PC_PDB_2019 0x142ac5750: fMouseWheelZoomSpeed_G. One definition, two functions: its dynamic initializer 0x142ac5750 and its atexit
// destructor 0x142befce0.
SettingT<INISettingCollection> fMouseWheelZoomSpeed_G("fMouseWheelZoomSpeed:Camera", 3.0f);
}   // namespace ns_atexit_fMouseWheelZoomSpeed_G

// @f4 0x142befd20
namespace ns_atexit_fOverShoulderCombatAddY_G {
// src: PC_PDB_2019 0x142ac57c0: fOverShoulderCombatAddY_G. One definition, two functions: its dynamic initializer 0x142ac57c0 and its atexit
// destructor 0x142befd20.
SettingT<INISettingCollection> fOverShoulderCombatAddY_G("fOverShoulderCombatAddY:Camera", 0.0f);
}   // namespace ns_atexit_fOverShoulderCombatAddY_G

// @f4 0x142befd60
namespace ns_atexit_fOverShoulderCombatPosX_G {
// src: PC_PDB_2019 0x142ac5830: fOverShoulderCombatPosX_G. One definition, two functions: its dynamic initializer 0x142ac5830 and its atexit
// destructor 0x142befd60.
SettingT<INISettingCollection> fOverShoulderCombatPosX_G("fOverShoulderCombatPosX:Camera", 0.0f);
}   // namespace ns_atexit_fOverShoulderCombatPosX_G

// @f4 0x142befda0
namespace ns_atexit_fOverShoulderCombatPosZ_G {
// src: PC_PDB_2019 0x142ac58a0: fOverShoulderCombatPosZ_G. One definition, two functions: its dynamic initializer 0x142ac58a0 and its atexit
// destructor 0x142befda0.
SettingT<INISettingCollection> fOverShoulderCombatPosZ_G("fOverShoulderCombatPosZ:Camera", 0.0f);
}   // namespace ns_atexit_fOverShoulderCombatPosZ_G

// @f4 0x142befde0
namespace ns_atexit_fOverShoulderMeleeCombatAddY_G {
// src: PC_PDB_2019 0x142ac5910: fOverShoulderMeleeCombatAddY_G. One definition, two functions: its dynamic initializer 0x142ac5910 and its atexit
// destructor 0x142befde0.
SettingT<INISettingCollection> fOverShoulderMeleeCombatAddY_G("fOverShoulderMeleeCombatAddY:Camera", 0.0f);
}   // namespace ns_atexit_fOverShoulderMeleeCombatAddY_G

// @f4 0x142befe20
namespace ns_atexit_fOverShoulderMeleeCombatPosX_G {
// src: PC_PDB_2019 0x142ac5980: fOverShoulderMeleeCombatPosX_G. One definition, two functions: its dynamic initializer 0x142ac5980 and its atexit
// destructor 0x142befe20.
SettingT<INISettingCollection> fOverShoulderMeleeCombatPosX_G("fOverShoulderMeleeCombatPosX:Camera", 0.0f);
}   // namespace ns_atexit_fOverShoulderMeleeCombatPosX_G

// @f4 0x142befe60
namespace ns_atexit_fOverShoulderMeleeCombatPosZ_G {
// src: PC_PDB_2019 0x142ac59f0: fOverShoulderMeleeCombatPosZ_G. One definition, two functions: its dynamic initializer 0x142ac59f0 and its atexit
// destructor 0x142befe60.
SettingT<INISettingCollection> fOverShoulderMeleeCombatPosZ_G("fOverShoulderMeleeCombatPosZ:Camera", 0.0f);
}   // namespace ns_atexit_fOverShoulderMeleeCombatPosZ_G

// @f4 0x142befea0
namespace ns_atexit_fOverShoulderOffsetCollisionScalar_G {
// src: PC_PDB_2019 0x142ac5a60: fOverShoulderOffsetCollisionScalar_G. One definition, two functions: its dynamic initializer 0x142ac5a60 and its atexit
// destructor 0x142befea0.
SettingT<INISettingCollection> fOverShoulderOffsetCollisionScalar_G("fOverShoulderOffsetCollisionScalar:Camera", 0.3f);
}   // namespace ns_atexit_fOverShoulderOffsetCollisionScalar_G

// @f4 0x142befee0
namespace ns_atexit_fOverShoulderPosX_G {
// src: PC_PDB_2019 0x142ac5ad0: fOverShoulderPosX_G. One definition, two functions: its dynamic initializer 0x142ac5ad0 and its atexit
// destructor 0x142befee0.
SettingT<INISettingCollection> fOverShoulderPosX_G("fOverShoulderPosX:Camera", 0.0f);
}   // namespace ns_atexit_fOverShoulderPosX_G

// @f4 0x142beff20
namespace ns_atexit_fOverShoulderPosZ_G {
// src: PC_PDB_2019 0x142ac5b40: fOverShoulderPosZ_G. One definition, two functions: its dynamic initializer 0x142ac5b40 and its atexit
// destructor 0x142beff20.
SettingT<INISettingCollection> fOverShoulderPosZ_G("fOverShoulderPosZ:Camera", 0.0f);
}   // namespace ns_atexit_fOverShoulderPosZ_G

// @f4 0x142beff60
namespace ns_atexit_fPitchZoomOutMaxDist_G {
// src: PC_PDB_2019 0x142ac5bb0: fPitchZoomOutMaxDist_G. One definition, two functions: its dynamic initializer 0x142ac5bb0 and its atexit
// destructor 0x142beff60.
SettingT<INISettingCollection> fPitchZoomOutMaxDist_G("fPitchZoomOutMaxDist:Camera", 100.0f);
}   // namespace ns_atexit_fPitchZoomOutMaxDist_G

// @f4 0x142beffa0
namespace ns_atexit_fShoulderDollySpeed_G {
// src: PC_PDB_2019 0x142ac5c20: fShoulderDollySpeed_G. One definition, two functions: its dynamic initializer 0x142ac5c20 and its atexit
// destructor 0x142beffa0.
SettingT<INISettingCollection> fShoulderDollySpeed_G("fShoulderDollySpeed:Camera", 3.0f);
}   // namespace ns_atexit_fShoulderDollySpeed_G

// @f4 0x142beffe0
namespace ns_atexit_fThumbstickZoomSpeed_G {
// src: PC_PDB_2019 0x142ac5cd0: fThumbstickZoomSpeed_G. One definition, two functions: its dynamic initializer 0x142ac5cd0 and its atexit
// destructor 0x142beffe0.
SettingT<INISettingCollection> fThumbstickZoomSpeed_G("fThumbstickZoomSpeed:Camera", 0.05f);
}   // namespace ns_atexit_fThumbstickZoomSpeed_G

// @f4 0x142bf0020
namespace ns_atexit_fVanityModeMaxDist_G {
// src: PC_PDB_2019 0x142ac5d40: fVanityModeMaxDist_G. One definition, two functions: its dynamic initializer 0x142ac5d40 and its atexit
// destructor 0x142bf0020.
SettingT<INISettingCollection> fVanityModeMaxDist_G("fVanityModeMaxDist:Camera", 150.0f);
}   // namespace ns_atexit_fVanityModeMaxDist_G

// @f4 0x142bf0060
namespace ns_atexit_fVanityModeMinDist_G {
// src: PC_PDB_2019 0x142ac5db0: fVanityModeMinDist_G. One definition, two functions: its dynamic initializer 0x142ac5db0 and its atexit
// destructor 0x142bf0060.
SettingT<INISettingCollection> fVanityModeMinDist_G("fVanityModeMinDist:Camera", 0.0f);
}   // namespace ns_atexit_fVanityModeMinDist_G

// @f4 0x142bf00a0
namespace ns_atexit_fVertibirdVanityModeMaxDist_G {
// src: PC_PDB_2019 0x142ac5e20: fVertibirdVanityModeMaxDist_G. One definition, two functions: its dynamic initializer 0x142ac5e20 and its atexit
// destructor 0x142bf00a0.
SettingT<INISettingCollection> fVertibirdVanityModeMaxDist_G("fVertibirdVanityModeMaxDist:Camera", 2000.0f);
}   // namespace ns_atexit_fVertibirdVanityModeMaxDist_G

// @f4 0x142bf00e0
namespace ns_atexit_fVertibirdVanityModeMinDist_G {
// src: PC_PDB_2019 0x142ac5e90: fVertibirdVanityModeMinDist_G. One definition, two functions: its dynamic initializer 0x142ac5e90 and its atexit
// destructor 0x142bf00e0.
SettingT<INISettingCollection> fVertibirdVanityModeMinDist_G("fVertibirdVanityModeMinDist:Camera", 975.0f);
}   // namespace ns_atexit_fVertibirdVanityModeMinDist_G
