// Functions of game/interface/menus/LockpickingMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <float.h>
#include "TESForm.h"
#include "BSFixedString.h"

// @f4 0x14129c0b0
namespace ns_LockpickingMenu_ctor {
class BGSReverbParameters;
class BGSSoundDescriptorForm;
class BSAudio;
class BSAudioManager;
class BSFixedString;
class BSGFxShaderFXTarget;
class BSISoundDescriptor;
class BSISoundOutputModel;
class BSScaleformManager;
class BSSoundHandle;

class GameMenuBase;
class HUDModeType;
class IMenu;
class MemoryManager;
class UIMessageQueue;
extern void AppResourceCaching_Pause();
extern bool BSScaleformManager_LoadMovie(BSScaleformManager *self, class IMenu &arMenu,
                          void *aspMovie, char const *apMenuName,
                          char const *apMenuObjPath, int aeScaleMode,
                          float afBackgroundAlpha);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
extern void BSGFxObject_make_unique_ptr_BSGFxShaderFXTarget_Scaleform_GFx_Value(void *arPointer, void *arParam1);
extern void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(BSGFxShaderFXTarget *self, int aeColorType,
                          float aBrightness);
extern void GameMenuBase_SetUpButtonBar(GameMenuBase *self,
                          class BSGFxShaderFXTarget &arParentObject,
                          char const *apButtonBarPath, int aeColorType);
extern class HUDModeType const &HUDMode_QLockpickingMode();
extern void SendHUDMessage_PushHudMode(class HUDModeType const &arHUDMode);
extern bool Scaleform_GFx_Value_ObjectInterface_Invoke(void *self, void *pdata, void *presult,
                          char const *name, void *pargs, unsigned __int64 nargs,
                          bool isdobj);
extern unsigned int Rumble_AddContinuousRumble(int aeType, float afIntensity);
extern class BGSSoundDescriptorForm *BGSAudio_GetSoundDescriptor_char(char const *apFormName);
extern class BSAudio &BSAudioManager_QInstance();
extern bool BSAudioManager_GetSoundHandle(BSAudioManager *self, class BSSoundHandle &arHandle,
                          class BSISoundDescriptor const &arDescriptor,
                          float afDistance, unsigned int auiUsageFlags,
                          void *apData);
extern class BGSReverbParameters *BGSAudio_QUIOutputModel();
extern void BSSoundHandle_SetOutputModel(BSSoundHandle *self,
                          class BSISoundOutputModel const *apOutputModel);
extern void GameMenuBase_SetViewportRect(GameMenuBase *self, void *arViewportRect);
extern class BSFixedString const &InterfaceStrings_QVignetteMenu();
extern void UIMessageQueue_AddMessage(UIMessageQueue *self,
                          class BSFixedString const &arMenu, int aeType);
extern void VatsEffectControl_Disable(bool abClearTargets);
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void *self, void *val, void *pobj);

class Value {
public:
  void *pObjectInterface;
  unsigned Type;
  union {
    void *object;
    double number;
  };
  unsigned __int64 dataAux;
  Value() : pObjectInterface(0), Type(0) {}
  void SetNumber(double v) {
    if (IsManagedValue()) {
      Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, object);
      pObjectInterface = 0;
    }
    Type = 5;
    number = v;
  }
  bool IsManagedValue() const { return (Type & 0x40) != 0; }
  ~Value() {
    if (IsManagedValue()) {
      Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, object);
      pObjectInterface = 0;
    }
    Type = 0;
  }
  bool Invoke(const char *name, const Value *args = 0, size_t n = 0) {
    return Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, object, 0, name,
                         const_cast<Value *>(args), n, (Type & 0x8f) == 10);
  }
};
class ShaderTargets : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Add(BSGFxShaderFXTarget *target) {
    unsigned uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned i = AddUninitialized(functor, uiCapacity, sizeof(target));
    BSGFxShaderFXTarget **slot = static_cast<BSGFxShaderFXTarget **>(data) + i;
    if (slot)
      *slot = target;
  }
};
class SWFToCodeFunctionHandler {
  unsigned refCount;

public:
  virtual ~SWFToCodeFunctionHandler();
};
class BSInputEventUser {
  bool enabled;

public:
  virtual ~BSInputEventUser();
};
class BSFixedString {
  const char *value;
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
  Value menuObj;
  void *uiMovie;
  BSFixedString menuName;
  BSFixedString menuPath;
  unsigned menuFlags;
  unsigned inputState, platform;
  unsigned char depthPriority;
  int inputContext;
};
class GameMenuBase : public IMenu {
protected:
  GameMenuBase();
  ShaderTargets shaderTargets;
  BSGFxShaderFXTarget *shaderTarget;
  char effects[80];
};

struct NiPoint4 {
  __declspec(align(16)) float q[4];
  NiPoint4() {}
  NiPoint4 &operator=(const NiPoint4 &p) {
    _mm_store_ps(q, _mm_load_ps(p.q));
    return *this;
  }
};
struct NiMatrix3 {
  NiPoint4 row[3];
  NiMatrix3(const NiMatrix3 &p) {
    row[0] = p.row[0];
    row[1] = p.row[1];
    row[2] = p.row[2];
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
extern NiMatrix3 NiMatrix3_IDENTITY;
extern NiPoint3 NiPoint3_ZERO_2;
extern float fLockMaxAngle_uValue_str, fPickMaxAngle_uValue_str;
class BSSoundHandle {
public:
  unsigned id, state;
};
extern BSSoundHandle BSSoundHandle_NullHandle;
extern BSScaleformManager *BSTSingletonSDMBase_pinstanceS_52;
extern UIMessageQueue *BSTSingletonSDMBase_pinstanceS_35;
extern unsigned MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned LockpickingMenu_uiRotateLockRumbleID_S, LockpickingMenu_uiPickDamageRumbleID_S;
struct ImageSpaceManager {
  char effects[0x1b0];
  unsigned disableCount;
};
extern ImageSpaceManager *ImageSpaceManager_pInstance;
extern bool VatsEffectControl_bEffectEnabled, VatsEffectControl_bDepthTestMask;
class NiNode {
public:
  virtual ~NiNode();
  virtual void DeleteThis();
  long refCount;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      DeleteThis();
  }
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  char state[0x140 - 12];
  NiNode(unsigned children);
  static void *operator new(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, n, 16, true);
  }
};
class BSISoundDescriptor {};
class BSISoundOutputModel {
public:
  virtual ~BSISoundOutputModel();
};
struct SoundForm {
  virtual ~SoundForm();
  char data[24];
};
class BGSSoundDescriptorForm {
public:
  char form[32];
  BSISoundDescriptor sound;
};
class BGSReverbParameters : public SoundForm, public BSISoundOutputModel {};
class BSAudioManager {};
class BSAudio : public BSAudioManager {};
struct NiNodePtr {
  NiNode *ptr;
  NiNodePtr() : ptr(0) {}
  void operator=(NiNode *p) {
    NiNode *old = ptr;
    if (old != p) {
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
  }
};
class UIMessage;
class NiControllerManager;
class NiControllerSequence;
class LockpickingMenu : public GameMenuBase {
public:
  NiMatrix3 OrigPickRotate;
  NiPoint3 OrigPickTranslate;
  NiControllerManager *pLockAnimManager;
  NiControllerSequence *pLockIntroAnim, *pLockRotateAnim;
  NiControllerManager *pPickAnimManager;
  NiControllerSequence *pPickIntroAnim, *pPickBendAnim, *pPickBreakAnim,
      *pCurrPickAnim, *pCurrLockAnim;
  void *hLockModel, *hPickModel;
  NiNodePtr spLockRoot;
  float fCurrPickAnimElapsedSecs, fCurrLockAnimElapsedSecs, fPickAngle,
      fLockAngle, fLockDamagePickAngle, fPickBreakSecs;
  BSSoundHandle hPickTensionSound;
  float fSweetSpotCenter, fSweetSpotLength, fPartialPickLength;
  unsigned uiPicksBroken;
  bool bModelsInit, bAnimating, bTurningLock, bMenuCleanedUp,
      bTutorialMenuOpening, bCrimeDetected, VATSWasEnabled, VATSDepthTestMask;
  LockpickingMenu(const UIMessage &);
  virtual ~LockpickingMenu();
};
// src: PC_PDB_2019 0x14129c0b0
LockpickingMenu::LockpickingMenu(const UIMessage &)
    : OrigPickRotate(NiMatrix3_IDENTITY), OrigPickTranslate(NiPoint3_ZERO_2),
      pLockAnimManager(0), pLockIntroAnim(0), pLockRotateAnim(0),
      pPickAnimManager(0), pPickIntroAnim(0), pPickBendAnim(0),
      pPickBreakAnim(0), pCurrPickAnim(0), pCurrLockAnim(0), hLockModel(0),
      hPickModel(0), fCurrPickAnimElapsedSecs(FLT_MAX),
      fCurrLockAnimElapsedSecs(FLT_MAX), fPickAngle(0), fLockAngle(0),
      fLockDamagePickAngle(fLockMaxAngle_uValue_str), fPickBreakSecs(0),
      hPickTensionSound(BSSoundHandle_NullHandle), fSweetSpotCenter(0),
      fSweetSpotLength(0), fPartialPickLength(0), uiPicksBroken(0),
      bModelsInit(false), bAnimating(false), bTurningLock(false),
      bMenuCleanedUp(false), bTutorialMenuOpening(false), bCrimeDetected(false),
      VATSWasEnabled(false), VATSDepthTestMask(false) {
  menuFlags |= 0x408021;
  AppResourceCaching_Pause();
  if (BSScaleformManager_LoadMovie(BSTSingletonSDMBase_pinstanceS_52, *this, &uiMovie, "LockpickingMenu",
                    "root1.LockpickingMenu_mc", 3, 0.0f)) {
    spLockRoot = new NiNode(0);
    BSGFxObject_make_unique_ptr_BSGFxShaderFXTarget_Scaleform_GFx_Value(&shaderTarget, &menuObj);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(shaderTarget, 2, 1.0f);
    shaderTargets.Add(shaderTarget);
    GameMenuBase_SetUpButtonBar(this, *shaderTarget, "ButtonHintBar_mc", 2);
    inputContext = 12;
    SendHUDMessage_PushHudMode(HUDMode_QLockpickingMode());
    Value params[2];
    params[0].SetNumber(-fPickMaxAngle_uValue_str);
    params[1].SetNumber(fPickMaxAngle_uValue_str);
    menuObj.Invoke("SetPickMinMax", params, 2);
    if (LockpickingMenu_uiRotateLockRumbleID_S == ~0u)
      LockpickingMenu_uiRotateLockRumbleID_S = Rumble_AddContinuousRumble(1, 0);
    if (LockpickingMenu_uiPickDamageRumbleID_S == ~0u)
      LockpickingMenu_uiPickDamageRumbleID_S = Rumble_AddContinuousRumble(0, 0);
    BGSSoundDescriptorForm *desc = BGSAudio_GetSoundDescriptor_char("UILockpickingPickTensionLPM");
    if (desc) {
      const BSISoundDescriptor &sound = desc->sound;
      BSAudioManager_GetSoundHandle(&BSAudioManager_QInstance(), hPickTensionSound, sound, 0, 0, 0);
      BSSoundHandle_SetOutputModel(&hPickTensionSound, BGSAudio_QUIOutputModel());
    }
    menuObj.Invoke("InitLockpickingMenu");
    struct Rect {
      float left, right, top, bottom;
    } renderArea = {0.05f, 0.95f, 0.05f, 0.95f};
    GameMenuBase_SetViewportRect(this, &renderArea);
    UIMessageQueue *queue = BSTSingletonSDMBase_pinstanceS_35;
    UIMessageQueue_AddMessage(queue, InterfaceStrings_QVignetteMenu(), 1);
    ++ImageSpaceManager_pInstance->disableCount;
    if (VatsEffectControl_bEffectEnabled) {
      VatsEffectControl_Disable(false);
      VATSWasEnabled = true;
      VATSDepthTestMask = VatsEffectControl_bDepthTestMask;
    }
  }
}
}   // namespace ns_LockpickingMenu_ctor

// @f4 0x14129cb70
namespace ns_LockpickingMenu_OpenLockpickingMenu {
// src: PC_PDB_2019 0x14129cb70

enum MEM_CONTEXT
{
    MEM_CONTEXT_LOCKPICKING = 0x42
};

// Thread-local active memory allocation context (.tls + 0x9c0).
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

struct AutoMemContext
{
    AutoMemContext(MEM_CONTEXT aeContext)
    {
        m_eOldContext = etMemContextS_2;
        etMemContextS_2 = aeContext;
    }

    ~AutoMemContext()
    {
        etMemContextS_2 = m_eOldContext;
    }

    MEM_CONTEXT m_eOldContext;
};

enum LOCK_LEVEL
{
    LOCK_LEVEL_INACCESSIBLE = 4
};

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_SHOW = 1
};

class TESObjectREFR;
class TESBoundObject;

struct REFR_LOCK
{
    LOCK_LEVEL GetLockLevel(TESObjectREFR* apRef) const;
    bool IsBroken() const;
};

class BSExtraData
{
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    uint16_t flags;
    uint8_t type;
};

class ExtraLock : public BSExtraData
{
public:
    REFR_LOCK* pLock;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    virtual ~BGSDefaultObjectManager();
    TESForm* pDefaultObjects[8];
    TESBoundObject* pMasterKey;                              // +0x48
};

class TESObjectREFR : public TESForm
{
public:
    REFR_LOCK* GetLock() const;
    ExtraLock* GetExtraLock();
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
};

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apMessage, const char* apSound, bool abImmediate, bool abForce);
}

namespace InterfaceStrings
{
    const BSFixedString& QLockpickingMenu();
}

class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);
};

class LockpickingMenu
{
public:
    static void OpenLockpickingMenu(TESObjectREFR* apLockedRef);
};

extern const char* sImpossibleLock_uValue_str;
extern const char* sOutOfLockpicks_uValue_str;
extern TESBoundObject* pLockpick;
extern TESObjectREFR* pPlayer_2;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_35;
extern TESObjectREFR* LockpickingMenu_pLockTarget_S;
extern LOCK_LEVEL LockpickingMenu_eLockLevel_S;
extern uint64_t uiUnlockDoorDelayTimer;

void LockpickingMenu::OpenLockpickingMenu(TESObjectREFR* apLockedRef)
{
    AutoMemContext kMemContext(MEM_CONTEXT_LOCKPICKING);

    if (apLockedRef)
    {
        ExtraLock* pExtraLock = apLockedRef->GetExtraLock();
        LOCK_LEVEL eLevel;
        if (pExtraLock)
        {
            eLevel = pExtraLock->pLock->GetLockLevel(apLockedRef);
        }
        else
        {
            eLevel = apLockedRef->GetLock()->GetLockLevel(apLockedRef);
        }
        TESBoundObject* pKey = BGSDefaultObjectManager::QInstance().pMasterKey;

        if (pExtraLock && (eLevel == LOCK_LEVEL_INACCESSIBLE || pExtraLock->pLock->IsBroken()))
        {
            SendHUDMessage::ShowHUDMessage(sImpossibleLock_uValue_str, "DRSLocked", true, true);
        }
        else
        {
            if (pPlayer_2->GetInventoryObjectCount(pLockpick) != 0 ||
                (pKey && pPlayer_2->GetInventoryObjectCount(pKey) != 0))
            {
                LockpickingMenu_pLockTarget_S = apLockedRef;
                UIMessageQueue* pQueue = BSTSingletonSDMBase_pinstanceS_35;
                LockpickingMenu_eLockLevel_S = eLevel;
                uiUnlockDoorDelayTimer = 0;
                pQueue->AddMessage(InterfaceStrings::QLockpickingMenu(), UI_MESSAGE_SHOW);
            }
            else
            {
                SendHUDMessage::ShowHUDMessage(sOutOfLockpicks_uValue_str, "DRSLocked", true, true);
            }
        }
    }
}
}   // namespace ns_LockpickingMenu_OpenLockpickingMenu
