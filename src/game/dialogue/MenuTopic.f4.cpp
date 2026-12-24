// Functions of game/dialogue/MenuTopic in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x140ca2d00
namespace ns_MenuTopicManager_SetCanSkip {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class HandleManager;

template <unsigned int IndexBits, unsigned int GenerationBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
    Handle handle;
};

template <class T> class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result);
};

class ScopedDialogueActor {
public:
    explicit ScopedDialogueActor(TESObjectREFR* actor) : actor(actor) {}
    ~ScopedDialogueActor()
    {
        if (actor)
            actor->DecRefCount();
    }
    TESObjectREFR* get() const { return actor; }

private:
    TESObjectREFR* actor;
};

class BGSScene {
public:
    void SetDialogueSkippable() { flags |= kDialogueSkippable; }
    void ClearDialogueSkippable() { flags &= ~kDialogueSkippable; }

private:
    enum { kDialogueSkippable = 0x400 };
    char beforeFlags[0xb8];
    uint32_t flags;
};

class PlayerCharacter {
public:
    BGSScene* GetCurrentScene() { return dispatch->getCurrentScene(this); }
    void StartDialogueRotation(TESObjectREFR* target, bool force);
    void EnableDialogueSkipInput() { dialogueInputFlags |= 0x20; }

private:
    struct Dispatch {
        void* beforeGetCurrentScene[0x2e0 / sizeof(void*)];
        BGSScene* (*getCurrentScene)(PlayerCharacter*);
    };
    const Dispatch* dispatch;
    char beforeDialogueInputFlags[0xe00 - sizeof(void*)];
    uint8_t dialogueInputFlags;
};

class MenuTopicManager {
public:
    void SetCanSkip(bool canSkip);

private:
    char beforeDialogueActor[0x14];
    BSPointerHandle<TESObjectREFR> dialogueActorHandle;
    char beforeCanSkip[0x4e - 0x18];
    bool bCanSkip;
    char beforeSkipInputEnabled[0x53 - 0x4f];
    bool bSkipInputEnabled;
    char beforeButtonsVisible[0x55 - 0x54];
    bool bDialogueButtonsVisible;
};

namespace DialogueMenuUtils {
void HideButtons();
}
extern "C" PlayerCharacter* pPlayer_2;
extern "C" MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern "C" SettingT<INISettingCollection> bDialogueSwingCameraNewPlayerInput; // src: STRING "bDialogueSwingCameraNewPlayerInput:Dialogue"

// src: PC_PDB_2019 0x140ca2d00
void MenuTopicManager::SetCanSkip(bool canSkip)
{
    if (canSkip) {
        NiPointer<TESObjectREFR> resolved;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(dialogueActorHandle, resolved);
        ScopedDialogueActor actor(resolved.get());
        if (actor.get() && !bCanSkip && bDialogueSwingCameraNewPlayerInput.uValue.b)
            pPlayer_2->StartDialogueRotation(nullptr, false);
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bSkipInputEnabled = true;
        if (pPlayer_2->GetCurrentScene())
            pPlayer_2->GetCurrentScene()->SetDialogueSkippable();
        bCanSkip = canSkip;
        pPlayer_2->EnableDialogueSkipInput();
        return;
    }
    if (BGSScene* scene = pPlayer_2->GetCurrentScene())
        scene->ClearDialogueSkippable();
    bCanSkip = false;
    BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bSkipInputEnabled = false;
    if (bDialogueButtonsVisible)
        DialogueMenuUtils::HideButtons();
    bDialogueButtonsVisible = false;
}
}   // namespace ns_MenuTopicManager_SetCanSkip

// @f4 0x140ca2e30
namespace ns_MenuTopicManager_TryToInterruptDialogueLine {
class BSHandleRefObject : public NiRefObject {
public:
    void IncRef() { IncRefCount(); }
    void DecRef() {
        long count = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(count & 0x3ff))
            DeleteThis();
    }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { this->value = 0; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  explicit NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &h);
  ~NiPointer() {
    if (ptr)
      ptr->DecRef();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = ptr;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRef();
      ptr = apObject;
      if (pOld)
        pOld->DecRef();
    }
    return *this;
  }
  NiPointer& operator=(const NiPointer& other) {
    if (other.ptr != ptr) {
      T* old = ptr;
      if (other.ptr) other.ptr->IncRef();
      ptr = other.ptr;
      if (old) old->DecRef();
    }
    return *this;
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.value;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned int)spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

template <class T> NiPointer<T>::NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &h) : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}


class BGSScene;
class AIProcess;
class BGSDialogueBranch;
class BGSLocation;
class BGSAnimationSequencer;
class TESTopicInfo;
class DialogueResponse;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual class BGSLocation * GetEditorLocation() const;
    virtual bool GetEditorLocation(class NiPoint3 &,class NiPoint3 &,class TESForm * &,class TESForm *);
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(class BGSLocation *);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool,bool,class TESTopicInfo *);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int *,unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual class BGSAnimationSequencer * GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual class TESPackage * CheckForCurrentAliasPackage();
    virtual class BGSScene * GetCurrentScene() const;
    virtual void SetCurrentScene(class BGSScene *);
    virtual bool UpdateInDialogue(class DialogueResponse *,bool);
    virtual class BGSDialogueBranch * GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(class BGSDialogueBranch *);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
};
class Actor : public TESObjectREFR {
public:
    char referenceAndActorData[0x2d0];
    AIProcess* pCurrentProcess;
};
enum DIALOGUE_SUBTYPE : int;
enum DIALOGUE_TYPE { kMiscDialogue = 7 };
typedef BSPointerHandle<TESObjectREFR> RefHandle;
class BGSScene { public: RefHandle GetLastSpeaker(); };
class AIProcess {
public:
    bool ProcessGreet(Actor*, DIALOGUE_TYPE, DIALOGUE_SUBTYPE, TESObjectREFR*, BGSDialogueBranch*, bool, bool, bool, bool);
};
extern bool AIProcess_GetDonotInterruptAnimation(const AIProcess*);
extern void AIProcess_QueueDialogueInterrupt(AIProcess*, bool);
namespace BSRandom { float Float(float, float); }
extern Actor* pPlayer_2;
extern float fAICanInterruptGreetingTimer_uValue_str, fAIRandomChancePlayerInterrupt_uValue_str;
class MenuTopicManager {
public:
    char eventInterfaces[0x14];
    RefHandle hSpeaker, hLastSpeaker;
    void* pInputLayer;
    float fReLookTimer, fNotInMenuTimer, fRestartMenuOnFocus, fMenuStart, fButtonShowTimer;
    NiPoint3 CenterPoint;
    unsigned uiNumRefsInScene;
    bool bMenuOpen, bShutMenu, bCanSkip, bShuttingDown, bMenuSlow, bDoneFOV, bLeaveMenuOpen, bShowhelpbutton;
    bool bNeedEnterDialogueAction, bAllowInput;
    void TryToInterruptDialogueLine(DIALOGUE_SUBTYPE);
};

// src: PC_PDB_2019 0x140ca2e30
void MenuTopicManager::TryToInterruptDialogueLine(DIALOGUE_SUBTYPE esubtype) {
    if (bAllowInput || fAICanInterruptGreetingTimer_uValue_str > fMenuStart)
        return;
    RefHandle speaker = hSpeaker;
    NiPointer<TESObjectREFR> spref(speaker);
    if (spref) {
        BGSScene* scene = spref->GetCurrentScene();
        if (scene) {
            NiPointer<TESObjectREFR> spspeak(scene->GetLastSpeaker());
            if (spspeak)
                spref = spspeak;
            if (pPlayer_2->IsTalking()) {
                pPlayer_2->FadeCurrentDialogue();
            } else {
                Actor* actor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.ptr) : 0;
                if (actor && (!actor->pCurrentProcess || AIProcess_GetDonotInterruptAnimation(actor->pCurrentProcess))) {
                    if (actor->pCurrentProcess)
                        AIProcess_QueueDialogueInterrupt(actor->pCurrentProcess, true);
                } else {
                    if (!(BSRandom::Float(0.0f, 100.0f) > fAIRandomChancePlayerInterrupt_uValue_str))
                        pPlayer_2->pCurrentProcess->ProcessGreet(pPlayer_2, kMiscDialogue, esubtype, spref, 0, false, false, false, false);
                    spref->FadeCurrentDialogue();
                    if (actor && actor->pCurrentProcess)
                        AIProcess_QueueDialogueInterrupt(actor->pCurrentProcess, false);
                }
            }
        }
    }
}
}   // namespace ns_MenuTopicManager_TryToInterruptDialogueLine

// @f4 0x140ca3160
namespace ns_MenuTopicManager_OnMenuButtonPress {
// src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t uiRefCount;
};

// The low 10 bits of the count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

// src: RTTI (BaseFormComponent)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// What the reference's slot 0x5c virtual returns; only its flags word is touched here.
struct RefVirtualResult {
    uint64_t unk0;
    uint64_t unk8;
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
    uint32_t uiFlags;
};

// src: RTTI (TESForm)
class TESForm : public BaseFormComponent {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual RefVirtualResult* Unk5C();

    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t unk30[0x2d0];
};

class AIProcess;
class Actor;
class BGSDialogueBranch;

enum DIALOGUE_TYPE {};
enum DIALOGUE_SUBTYPE {};
enum SCENE_ACTION_PLAYER_RESPONSE_TYPE {};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
public:
    AIProcess* currentProcess;  // +0x300
};

// src: RTTI (PlayerCharacter)
class PlayerCharacter : public Actor {
public:
    // src: PC_PDB_2019 0x140eb8c50
    void SetLastDialogueInput(SCENE_ACTION_PLAYER_RESPONSE_TYPE aType);
};

// src: PC_PDB_2019 AIProcess
class AIProcess {
public:
    // src: PC_PDB_2019 0x140e3a4d0
    bool ProcessGreet(Actor* apActor, DIALOGUE_TYPE aType, DIALOGUE_SUBTYPE aSubtype, TESObjectREFR* apTarget,
        BGSDialogueBranch* apBranch, bool a1, bool a2, bool a3, bool a4);
};

// src: PC_PDB_2019 DialogueMenuUtils
namespace DialogueMenuUtils {
    // src: PC_PDB_2019 0x1412ba200
    void HideButtons();
}

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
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

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}

    unsigned int iBits;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
};

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ab60 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// src: PC_PDB_2019 0x14000ac90 (TESObjectREFR)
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

// src: PC_PDB_2019 MenuTopicManager (the base sub-objects are stood in by the leading members)
class MenuTopicManager {
public:
    void* pMenuOpenCloseSinkVtbl;  // +0x00
    void* pPositionPlayerSinkVtbl;  // +0x08
    uint32_t unk10;
    RefHandle hSpeaker;  // +0x14
    RefHandle hLastSpeaker;  // +0x18
    void* pInputLayer;  // +0x20
    float fReLookTimer;  // +0x28
    float fNotInMenuTimer;  // +0x2c
    float fRestartMenuOnFocus;  // +0x30
    float fMenuStart;  // +0x34
    float fButtonShowTimer;  // +0x38
    float CenterPoint[3];  // +0x3c
    uint32_t uiNumRefsInScene;  // +0x48
    bool bMenuOpen;  // +0x4c
    bool bShutMenu;  // +0x4d
    bool bCanSkip;  // +0x4e
    bool bShuttingDown;  // +0x4f
    bool bMenuSlow;  // +0x50
    bool bDoneFOV;  // +0x51
    bool bLeaveMenuOpen;  // +0x52
    bool bShowhelpbutton;  // +0x53
    bool bNeedEnterDialogueAction;  // +0x54
    bool bAllowInput;  // +0x55

    // src: PC_PDB_2019 0x140ca2e30
    void TryToInterruptDialogueLine(DIALOGUE_SUBTYPE aSubtype);
    void OnMenuButtonPress(SCENE_ACTION_PLAYER_RESPONSE_TYPE aType);
};

// MenuTopicManager::pinstanceS
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
// The player.
extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 0x140ca3160
void MenuTopicManager::OnMenuButtonPress(SCENE_ACTION_PLAYER_RESPONSE_TYPE aType)
{
    NiPointer<TESObjectREFR> spref;
    const RefHandle hRef = hSpeaker;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);
    {
        NiPointer<TESObjectREFR> spSpeaker;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hSpeaker, spSpeaker);
    }

    DIALOGUE_SUBTYPE eSubtype = (DIALOGUE_SUBTYPE)0x73;
    switch (aType) {
    case 0:
        eSubtype = (DIALOGUE_SUBTYPE)0x71;
        break;
    case 1:
        eSubtype = (DIALOGUE_SUBTYPE)0x72;
        break;
    case 2:
        eSubtype = (DIALOGUE_SUBTYPE)0x73;
        break;
    case 3:
        eSubtype = (DIALOGUE_SUBTYPE)0x74;
        break;
    }

    if (!bAllowInput) {
        TryToInterruptDialogueLine(eSubtype);
    } else if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bAllowInput) {
        pPlayer_2->SetLastDialogueInput(aType);
        RefVirtualResult* pResult = pPlayer_2->Unk5C();
        if (pResult) {
            pResult->uiFlags &= ~0x400;
        }
        bCanSkip = false;
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bShowhelpbutton = false;
        if (bAllowInput) {
            DialogueMenuUtils::HideButtons();
        }
        bAllowInput = false;
    } else {
        pPlayer_2->currentProcess->ProcessGreet(pPlayer_2, (DIALOGUE_TYPE)7, eSubtype, spref, nullptr, false, false, false, false);
    }
}
}   // namespace ns_MenuTopicManager_OnMenuButtonPress

// @f4 0x140ca3f50
namespace ns_MenuTopicManager_SpeakerShutMenu {
// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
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

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BGSScene;
class TESTopicInfo;

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual bool SetDialoguewithPlayer(bool abFlag, bool abForce, TESTopicInfo* apInfo);
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual BGSScene* GetCurrentScene() const;
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3A0();
    virtual void Unk3A8();
    virtual void Unk3B0();
    virtual void Unk3B8();
    virtual void Unk3C0();
    virtual void Unk3C8();
    virtual void Unk3D0();
    virtual void Unk3D8();
    virtual void Unk3E0();
    virtual void Unk3E8();
    virtual void Unk3F0();
    virtual void Unk3F8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual void Unk460();
    virtual void Unk468();
    virtual void Unk470();
    virtual void Unk478();
    virtual void Unk480();
    virtual void Unk488();
    virtual void Unk490();
    virtual void Unk498();
    virtual void Unk4A0();
    virtual void Unk4A8();
    virtual void Unk4B0();
    virtual void Unk4B8();
    virtual void Unk4C0();
    virtual void Unk4C8();
    virtual void Unk4D0();
    virtual void Unk4D8();
    virtual void Unk4E0();
    virtual void Unk4E8();
    virtual void Unk4F0();
    virtual void Unk4F8();
    virtual void Unk500();
    virtual void Unk508();
    virtual void Unk510();
    virtual void Unk518();
    virtual void Unk520();
    virtual void Unk528();
    virtual void Unk530();
    virtual void Unk538();
    virtual void Unk540();
    virtual void Unk548();
    virtual void Unk550();
    virtual void Unk558();
    virtual void Unk560();
    virtual void Unk568();
    virtual void Unk570();
    virtual void Unk578();
    virtual void Unk580();
    virtual void Unk588();
    virtual void Unk590();
    virtual void Unk598();
    virtual void Unk5A0();
    virtual void Unk5A8();
    virtual void Unk5B0();
    virtual void Unk5B8();
    virtual void Unk5C0();
    virtual void Unk5C8();
    virtual void Unk5D0();
    virtual void Unk5D8();
    virtual void Unk5E0();
    virtual void Unk5E8();
    virtual void Unk5F0();
    virtual void Unk5F8();
    virtual void Unk600();
    virtual void Unk608();
    virtual void Unk610();
    virtual void Unk618();
    virtual void Unk620();
    virtual void Unk628();
    virtual void Unk630();
    virtual void Unk638();
    virtual void Unk640();
    virtual void Unk648();
    virtual void Unk650();
    virtual void Unk658();
    virtual void Unk660();
    virtual void Unk668();
    virtual void Unk670();
    virtual void Unk678();
    virtual void Unk680();
    virtual void Unk688();
    virtual void Unk690();
    virtual void Unk698();
    virtual void Unk6A0();
    virtual void Unk6A8();
    virtual void Unk6B0();
    virtual void Unk6B8();
    virtual void Unk6C0();
    virtual void Unk6C8();
    virtual void Unk6D0();
    virtual void Unk6D8();
    virtual void Unk6E0();
    virtual void Unk6E8();
    virtual void Unk6F0();
    virtual void Unk6F8();
    virtual void Unk700();
    virtual void Unk708();
    virtual void Unk710();
    virtual void Unk718();
    virtual void Unk720();
    virtual void Unk728();
    virtual void Unk730();
    virtual void Unk738();
    virtual void Unk740();
    virtual void Unk748();
    virtual void Unk750();
    virtual void Unk758();
    virtual void Unk760();
    virtual void Unk768();
    virtual void Unk770();
    virtual void Unk778();
    virtual void Unk780();
    virtual void Unk788();
    virtual void Unk790();
    virtual void Unk798();
    virtual void Unk7A0();
    virtual void Unk7A8();
    virtual void Unk7B0();
    virtual void Unk7B8();
    virtual void Unk7C0();
    virtual void Unk7C8();
    virtual void Unk7D0();
    virtual void Unk7D8();
    virtual void Unk7E0();
    virtual void Unk7E8();
    virtual bool IsInCombat() const;

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

class TESObjectREFR;

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


class TESTopicInfo;
class IAIWorldLocation;
class Actor;

// src: PC_PDB_2019 (BGSScene)
class BGSScene
{
public:
    // The walk-away flag, inherited from the template scene.
    bool QPlayerDialogueScene() const;
    void SetPlayerWalkAway(bool abWalkAway);
    void StartWalkAway();

    char pad000[0x28];
    unsigned int m_uFlags;
    char pad02c[0x84];
    BGSScene* pTemplateScene;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    void ClearDialogHeadTrackTarget(Actor* apActor, bool abClearAll);
    bool CheckforNewPackage(Actor* apActor, bool abForce);
    void ClearCurrentDataforProcess(Actor* apActor);
    const IAIWorldLocation* GetSandboxLocation() const;
    void SetProcedureEvalTimer(float afTime);
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    void ResetGreetingTimer();
    void ForceDetect(Actor* apTarget, bool abForce, float afTime);
    bool IsInSittingSleepingState(bool abCheckFurniture);

    char pad030[0x2a0];
    unsigned int m_uFlags;
    char pad2d4[0x2c];
    AIProcess* pCurrentProcess;
    char pad308[0x138];
    unsigned int uiFlags2;
};

// src: PC_PDB_2019 (BGSSaveLoadGame)
class BGSSaveLoadGame
{
public:
    char pad000[0x360];
    unsigned int iGlobalFlags;
};

namespace DialogueMenuUtils
{
void CloseMenu();
}

// src: PC_PDB_2019 (MenuTopicManager)
class MenuTopicManager
{
public:
    void SpeakerShutMenu(TESObjectREFR* apRef, BGSScene* apCurrentScene, bool abShutMenu);

private:
    void ClearData();

public:
    char pad000[0x14];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSpeaker;
    char pad018[0x34];
    bool bMenuOpen;
    char pad04d[0x2];
    bool bShuttingDown;
    char pad050[0x3];
    bool bShowhelpbutton;
    char pad054[0x2];
    bool b3rdPersonCameraReady;
};

extern Actor* pPlayer_2;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern BGSSaveLoadGame* pSaveLoadGame;
// How long the speaker keeps track of the player after the menu closes.
extern const float real_bf800000;

// src: PC_PDB_2019 0x140ca3f50
void MenuTopicManager::SpeakerShutMenu(TESObjectREFR* apRef, BGSScene* apCurrentScene, bool abShutMenu)
{
    BGSScene* pPlayerScene = pPlayer_2->GetCurrentScene();
    if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen)
        return;
    if (pPlayerScene && apCurrentScene != pPlayerScene && apCurrentScene)
        return;

    b3rdPersonCameraReady = false;
    NiPointer<TESObjectREFR> spspeaker;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hSpeaker, spspeaker);
    if (!spspeaker)
        return;

    spspeaker->SetDialoguewithPlayer(false, false, 0);
    pPlayer_2->pCurrentProcess->ClearDialogHeadTrackTarget(pPlayer_2, false);

    Actor* pActor = 0;
    if (apRef)
        pActor = (apRef->cFormType == 0x41) ? static_cast<Actor*>(apRef) : 0;
    if (!pActor)
        pActor = (spspeaker->cFormType == 0x41) ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spspeaker)) : 0;

    if (!static_cast<bool>((pSaveLoadGame->iGlobalFlags >> 1) & 1) && pActor && pActor->pCurrentProcess && !static_cast<bool>((pActor->iFormFlags >> 11) & 1)
        && !static_cast<bool>((pActor->iFormFlags >> 5) & 1))
    {
        pActor->m_uFlags &= ~0x1000;
        pActor->ResetGreetingTimer();
        pActor->ForceDetect(pPlayer_2, false, real_bf800000);
        if (!pActor->IsInCombat() && !static_cast<bool>((pActor->uiFlags2 >> 4) & 1) && pActor->pCurrentProcess->CheckforNewPackage(pActor, true))
        {
            pActor->pCurrentProcess->ClearCurrentDataforProcess(pActor);
            if (!pActor->IsInSittingSleepingState(false) || !pActor->pCurrentProcess->GetSandboxLocation())
                pActor->pCurrentProcess->SetProcedureEvalTimer(0.0f);
        }
    }

    if (pPlayerScene)
    {
        BGSScene* pTemplate = pPlayerScene->pTemplateScene;
        bool bWalkAway = pTemplate ? pTemplate->QPlayerDialogueScene() : ((pPlayerScene->uiFlags >> 5) & 1) != 0;
        if (bWalkAway)
        {
            bool bNoWalkAwayDialogue = pTemplate ? static_cast<bool>((pTemplate->uiFlags >> 6) & 1) : static_cast<bool>((pPlayerScene->uiFlags >> 6) & 1);
            if (!bNoWalkAwayDialogue)
            {
                if (!static_cast<bool>((pPlayerScene->m_uFlags >> 9) & 1))
                    pPlayerScene->SetPlayerWalkAway(true);
                pPlayerScene->StartWalkAway();
            }
        }
    }

    ClearData();
    if (abShutMenu)
    {
        DialogueMenuUtils::CloseMenu();
        bShuttingDown = true;
        bShowhelpbutton = false;
    }
}
}   // namespace ns_MenuTopicManager_SpeakerShutMenu

// @f4 0x140ca46e0
namespace ns_MenuTopicManager_FinishLoadGame {
// src: PC_PDB_2019 0x140ca46e0 (function name, local name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, slots, bases, layouts)

class TESObjectREFR;
class BGSLoadGameBuffer;
class BGSScene;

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

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 73 of the forms' table; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases, slots 74 to 91, GetCurrentScene and SetCurrentScene in slots 92 and 93)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 (the response this function sets, with its value)
enum SCENE_ACTION_PLAYER_RESPONSE_TYPE
{
    SAPR_NONE = 4
};

// src: PDB 1.10.155 (base, SetLastDialogueInput)
class PlayerCharacter : public Actor
{
public:
    void SetLastDialogueInput(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeInput);
};

// pPlayer (src: PDB 1.10.155), the global pointer to the player, not named in the shared map
extern NiPointer<PlayerCharacter> pPlayer_2;

// src: PDB 1.10.155 (members, FinishLoadGame; the size, 0x60)
class MenuTopicManager
{
public:
    void FinishLoadGame(BGSLoadGameBuffer*);

private:
    uint8_t unknown000[0x14];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSpeaker;
    uint8_t unknown018[0x34];
    bool bMenuOpen;
    uint8_t unknown04d[0x13];
};

// After a load with the dialogue menu open, clears the player's last dialogue input and gives the player the scene the
// speaker is in; with no speaker left, the menu counts as closed. The load buffer is unnamed in the PDB and unused.
void MenuTopicManager::FinishLoadGame(BGSLoadGameBuffer*)
{
    if (bMenuOpen)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > speaker(hSpeaker);
        pPlayer_2->SetLastDialogueInput(SAPR_NONE);
        if (speaker)
            pPlayer_2->SetCurrentScene(speaker->GetCurrentScene());
        else
            bMenuOpen = false;
    }
}
}   // namespace ns_MenuTopicManager_FinishLoadGame

// @f4 0x142a9ab70
namespace ns_init_bDialogueActiveRefRequired {
// src: PC_PDB_2019 0x142a9ab70: bDialogueActiveRefRequired. One definition, two functions: its dynamic initializer 0x142a9ab70 and its atexit
// destructor 0x142bd7360.
SettingT<INISettingCollection> bDialogueActiveRefRequired("bDialogueActiveRefRequired:Dialogue", true);
}   // namespace ns_init_bDialogueActiveRefRequired

// @f4 0x142a9abd0
namespace ns_init_bDialogueSwingCameraNewPlayerInput {
// src: PC_PDB_2019 0x142a9abd0: bDialogueSwingCameraNewPlayerInput. One definition, two functions: its dynamic initializer 0x142a9abd0 and its atexit
// destructor 0x142bd73a0.
SettingT<INISettingCollection> bDialogueSwingCameraNewPlayerInput("bDialogueSwingCameraNewPlayerInput:Dialogue", false);
}   // namespace ns_init_bDialogueSwingCameraNewPlayerInput

// @f4 0x142a9ac30
namespace ns_init_bDialogueUseFrustrumCheckNotPick {
// src: PC_PDB_2019 0x142a9ac30: bDialogueUseFrustrumCheckNotPick. One definition, two functions: its dynamic initializer 0x142a9ac30 and its atexit
// destructor 0x142bd73e0.
SettingT<INISettingCollection> bDialogueUseFrustrumCheckNotPick("bDialogueUseFrustrumCheckNotPick:Dialogue", true);
}   // namespace ns_init_bDialogueUseFrustrumCheckNotPick

// @f4 0x142bd7360
namespace ns_atexit_bDialogueActiveRefRequired {
// src: PC_PDB_2019 0x142a9ab70: bDialogueActiveRefRequired. One definition, two functions: its dynamic initializer 0x142a9ab70 and its atexit
// destructor 0x142bd7360.
SettingT<INISettingCollection> bDialogueActiveRefRequired("bDialogueActiveRefRequired:Dialogue", true);
}   // namespace ns_atexit_bDialogueActiveRefRequired

// @f4 0x142bd73a0
namespace ns_atexit_bDialogueSwingCameraNewPlayerInput {
// src: PC_PDB_2019 0x142a9abd0: bDialogueSwingCameraNewPlayerInput. One definition, two functions: its dynamic initializer 0x142a9abd0 and its atexit
// destructor 0x142bd73a0.
SettingT<INISettingCollection> bDialogueSwingCameraNewPlayerInput("bDialogueSwingCameraNewPlayerInput:Dialogue", false);
}   // namespace ns_atexit_bDialogueSwingCameraNewPlayerInput

// @f4 0x142bd73e0
namespace ns_atexit_bDialogueUseFrustrumCheckNotPick {
// src: PC_PDB_2019 0x142a9ac30: bDialogueUseFrustrumCheckNotPick. One definition, two functions: its dynamic initializer 0x142a9ac30 and its atexit
// destructor 0x142bd73e0.
SettingT<INISettingCollection> bDialogueUseFrustrumCheckNotPick("bDialogueUseFrustrumCheckNotPick:Dialogue", true);
}   // namespace ns_atexit_bDialogueUseFrustrumCheckNotPick
