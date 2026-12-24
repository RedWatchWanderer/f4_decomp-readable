// Functions of shared/tesforms/objects/TESFurniture in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "AIProcess.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include "Setting.h"

// @f4 0x140314270
namespace ns_TESFurniture_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[0x15];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    uint8_t pad30[0x38];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

class BGSSoundDescriptorForm;
class TESWaterForm;
// An activator.  src: PC_PDB_2019 (class name, bases and field names)
class TESObjectACTI : public TESBoundAnimObject, public TESFullName, public BGSModelMaterialSwap, public TESMagicTargetForm,
                      public BGSDestructibleObjectForm, public BGSOpenCloseForm, public BGSKeywordForm, public BGSPropertySheet,
                      public BGSForcedLocRefType, public BGSNativeTerminalForm, public BGSNavmeshableObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESObjectACTI();
    virtual ~TESObjectACTI();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    BGSSoundDescriptorForm* pSoundLoop;      // +128
    BGSSoundDescriptorForm* pSoundActivate;  // +130
    TESWaterForm* pWaterForm;                // +138
    uint16_t uiFlags;                        // +140
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// A BSTArray on the heap (of EntryPointData, of BSFurnitureMarker).  src: PC_PDB_2019 (class name BSTArray)
struct FurnitureArray {
    FurnitureArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    // Frees the block and empties the array.  src: reasoned (the game inlines BSTArray::clear)
    void Clear() { if (allocator.data) { allocator.Deallocate(); base.size = 0; } }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// The parents a form can attach to.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSAttachParentArray {
public:
    // src: PC_PDB_2019 (bound name)
    BGSAttachParentArray();
    ~BGSAttachParentArray();
    uint8_t pad00[0x18];
};

// A workbench's type.  src: PC_PDB_2019 (class name); layout src: reasoned (one byte, cleared)
struct WorkbenchData {
    WorkbenchData() : benchType(0) {}
    uint8_t benchType;
};

// A piece of furniture.  src: PC_PDB_2019 (class name); bases src: the game's vtables
class TESFurniture : public TESObjectACTI {
public:
    // src: PC_PDB_2019 (bound name)
    TESFurniture();
    virtual ~TESFurniture();

    FurnitureArray EntryPointDataArray;   // +148  src: PC_PDB_2019 (layout)
    BGSAttachParentArray AttachParents;   // +160  src: PC_PDB_2019 (layout)
    WorkbenchData WBData;                 // +178  src: PC_PDB_2019 (layout)
    uint32_t iFurnFlags;                  // +17C  src: PC_PDB_2019 (layout)
    TESForm* pAssociatedForm;             // +180  src: PC_PDB_2019 (layout)
    FurnitureArray MarkersArray;          // +188  src: PC_PDB_2019 (layout)
};

// Builds empty furniture: no entry points or markers, then the activator's data defaults, and marks it initialized.
// src: PC_PDB_2019 0x140314270
TESFurniture::TESFurniture()
{
    formType = 0x2a;
    iFurnFlags = 0;
    pAssociatedForm = 0;
    MarkersArray.Clear();
    TESObjectACTI::InitializeData();
    SetInitialized(true);
}
}   // namespace ns_TESFurniture_ctor

// @f4 0x140315610
namespace ns_TESFurniture_Activate {
class BGSAction;
class BGSDialogueBranch;
class BGSKeyword;
class MessageMenuManager;
class PlayerCamera;
class TESBoundObject;
class TESIdleForm;
class TESIdleManager;
class TBO_InstanceData;

// Virtual slots omitted by shared headers; PC_PDB_2019 layouts and local call-site bindings.
struct IKeywordFormBase_vtbl
{
    void *pDestructor;
    bool (*HasKeyword)(IKeywordFormBase *apThis, const BGSKeyword *apKeyword,
                       const TBO_InstanceData *apInstanceData);
};

struct IAnimationGraphManagerHolder_vtbl
{
    void *pDestructor;
    bool (*NotifyAnimationGraphImpl)(IAnimationGraphManagerHolder *apThis, const BSFixedString &arEventName);
};

struct ActorState_vtbl
{
    void *pReserved[36];
    int (*QInteractionState)(ActorState *apThis);
};

struct Actor_vtbl
{
    void *pReserved[249];
    void (*OnFurnitureLeft)(Actor *apThis);
};

struct PlayerCharacter_vtbl
{
    void *pReserved[254];
    bool (*IsInCombat)(void *apThis);
};

// Form-type values compared by this activation routine.
enum
{
    kFormTypeKeyword = 4,
    kFormTypeTerminal = 0x37,
    kFormTypeActorReference = 0x41
};

// Workbench types tested during furniture activation.
enum
{
    kWorkbenchWeapons = 2,
    kWorkbenchArmor = 7,
    kWorkbenchPowerArmor = 8
};

// Default-object slots consulted during player furniture activation.
enum
{
    kDefaultObjectActionActivate = 43,
    kDefaultObjectKeywordActivatorFurnitureNoPlayer = 224
};

class BGSDefaultObjectManager : public TESForm
{
  public:
    TESForm *pObjectArray[394];
};

class PlayerCharacter : public Actor
{
  public:
    bool CanPassTime(TESObjectREFR *, bool, bool);
    bool InitiateSitSleepPackage(TESObjectREFR *);

    unsigned char pad_0490[0xa30 - 0x490];
    unsigned int uiJailSentence; // 0xa30
    unsigned char pad_0a34[0xbc0 - 0xa34];
    float fSitHeadingDelta; // 0xbc0
    unsigned char pad_0bc4[0xdfc - 0xbc4];
    unsigned char ucPlayerFlags; // 0xdfc
};

struct WorkbenchData
{
    char cType;
};

class TESFurniture : public TESForm
{
  public:
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    bool IsWorkbench(const TESObjectREFR *) const;

    unsigned char pad_0020[0xd8 - 0x20];
    IKeywordFormBase keywordForm; // 0xd8
    unsigned char pad_00e0[0x178 - 0xe0];
    WorkbenchData wbData; // 0x178
    unsigned char pad_0179[3];
    unsigned int uiFurnFlags; // 0x17c
};

// src: PC_PDB_2019 NiPointer<TESObjectREFR>, Mathisto layout facts.
template <class T> class NiPointer
{
  public:
    explicit NiPointer(T *object = nullptr) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->BSHandleRefObject::IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->BSHandleRefObject::DecRefCount();
    }
    operator T *() const
    {
        return m_pObject;
    }
    T *m_pObject;
};

// src: PC_PDB_2019 ActionInput/ActionOutput/BGSActionData, Mathisto layout facts.
extern "C" void BSFixedString_ctor_void(BSFixedString *);
extern "C" void BSFixedString_dtor(BSFixedString *);
class ActionInput
{
  public:
    enum ACTIONPRIORITY
    {
        kPriorityImperative,
        kPriorityQueue,
        kPriorityTry
    };
    struct Data
    {
        Data() {}
        Data(float f) : fData(f) {}
        union {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };
    virtual ~ActionInput();
    NiPointer<TESObjectREFR> spRef;
    NiPointer<TESObjectREFR> spTargetRef;
    BGSAction *pAction;
    ACTIONPRIORITY ePriority;
    Data ActionData;

  protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *, Data);
};
class ActionOutput
{
  public:
    ActionOutput()
    {
        BSFixedString_ctor_void(&AnimEvent);
        BSFixedString_ctor_void(&TargetAnimEvent);
        iResult = 0;
        pSequence = nullptr;
        pAnimObjIdle = nullptr;
        uiSequenceIndex = 0;
    }
    ~ActionOutput()
    {
        BSFixedString_dtor(&TargetAnimEvent);
        BSFixedString_dtor(&AnimEvent);
    }
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    TESIdleForm *pSequence;
    const TESIdleForm *pAnimObjIdle;
    unsigned int uiSequenceIndex;
};
class BGSActionData : public ActionInput, public ActionOutput
{
  public:
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *target, BGSAction *action, TESObjectREFR *ref,
                  Data data)
        : ActionInput(priority, target, action, ref, data), ActionOutput(), uiFlags(0)
    {
    }
    virtual ~BGSActionData()
    {
    }
    unsigned int uiFlags;
};

// Jail callback ABI: IMessageBoxCallback layout and the local construction site.
struct ServeJailTimeCallback
{
    ServeJailTimeCallback();
    const void *const *__vftable;
    unsigned int uiRefCount;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

class ObjectRefHandleVal : public ObjectRefHandle
{
  public:
    ObjectRefHandleVal()
    {
        iBits = 0;
    }
    ObjectRefHandleVal(const ObjectRefHandleVal &arOther)
    {
        iBits = arOther.iBits;
    }
    ObjectRefHandleVal &operator=(const ObjectRefHandleVal &arOther)
    {
        iBits = arOther.iBits;
        return *this;
    }
};

struct TESObjectREFR_HandleAccessor : TESObjectREFR
{
    ObjectRefHandleVal TESObjectREFR_GetHandle();
};

struct AIProcess_HandleAccessor : AIProcess
{
    ObjectRefHandleVal AIProcess_GetOccupiedFurniture() const;
};

// Native named services whose owning shared headers are not shipped yet.
template <class T> class BSTSingletonImplicit
{
  public:
    static T &QInstance();
};
class TESIdleManager
{
  public:
    TESIdleForm *GetIdleToPlay(BGSActionData *);
};
class PlayerCamera
{
  public:
    void StartFurnitureMode(const TESObjectREFR *);
};
class IMessageBoxCallback;
enum WARNING_TYPES
{
    kWarningServeJailTime = 0x1a
};
class MessageMenuManager
{
  public:
    void CreateYesNoMessage(const char *, const char *, IMessageBoxCallback *, WARNING_TYPES, bool, bool);
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface
{
  public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &, NiPointer<T> &);
};

extern PlayerCharacter *pPlayer_2;
extern Actor *TESObjectREFR_pPlayerRefr;
extern TESForm *KeywordCanUseThisFurnitureForCombatDO_SC_pForm;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_6;
extern TESIdleManager *BSTSingletonSDMBase_pinstanceS_30;
extern MessageMenuManager *BSTSingletonSDMBase_pinstanceS_39;
extern const unsigned int BSUntypedPointerHandle_21_5_hNull;
extern const char *sCombatCannotActivate_uValue_str;
extern const char *sModMenuNoWeaponsToMod_uValue_str;
extern const char *sModMenuNoArmorToMod_uValue_str;
extern const char *sModMenuNoPowerArmorToMod_uValue_str;
extern const char *sServeSentenceQuestion_uValue_str;
extern const char string_2[];
extern const void *const ServeJailTimeCallback_vftable[];

extern "C" BGSKeyword *PowerArmor_GetFurnitureKeyword();

extern "C" ObjectRefHandle *TESObjectREFR_GetHandle(TESObjectREFR *apThis, ObjectRefHandle *apOut);
namespace TESObjectREFR_Events
{
void SendOnPlayerUseWorkBench(const NiPointer<TESObjectREFR> &);
}
extern "C" bool TESObjectREFR_HasUsersOtherThan(const TESObjectREFR *apRef, Actor *apActor, bool abCheckPlayer);
extern "C" bool TESObjectREFR_IsFurniture(const TESObjectREFR *apRef);

namespace SendHUDMessage
{
void ShowHUDMessage(const char *, const char *, bool, bool);
}
extern "C" bool AIProcess_ProcessGreet_AIProcess_High(AIProcess *apThis, Actor *apActor, int aeTopicType, int aeTopicSubtype,
                              TESObjectREFR *apTarget, BGSDialogueBranch *apBranch, bool abUnk1, bool abUnk2,
                              bool abUnk3, bool abUnk4);
extern "C" ObjectRefHandle *AIProcess_GetOccupiedFurniture(const AIProcess *apThis, ObjectRefHandle *apOut);

inline ObjectRefHandleVal CallProcessOccupied(const AIProcess *apProcess)
{
    ObjectRefHandleVal h;
    return *static_cast<ObjectRefHandleVal *>(AIProcess_GetOccupiedFurniture(apProcess, &h));
}
inline ObjectRefHandleVal CallGetOccupiedFurniture(const AIProcess *apProcess)
{
    return CallProcessOccupied(apProcess);
}


class SitWaitMenu
{
  public:
    static void OnExitFurniture();
};
// Native by-value handle arguments are indirect; the current shared handle omits that copy ABI.
void SleepWaitMenu_ToggleOpenSleepWaitMenu(ObjectRefHandleVal aHandle, bool abSleeping);
namespace UIUtils
{
bool HasRequiredInventoryForCraftingMenu(TESObjectREFR *);
}
extern "C" unsigned int BSFixedString_QLength(const BSFixedString *apThis);

void *operator new(size_t);
inline ServeJailTimeCallback::ServeJailTimeCallback() : __vftable(ServeJailTimeCallback_vftable), uiRefCount(0)
{
}

namespace
{
typedef bool (*HasKeywordFunction)(IKeywordFormBase *, const BGSKeyword *, const TBO_InstanceData *);
// The real keyword virtual slot, until the shared interface declares its signature.
inline HasKeywordFunction &KeywordFunctionSlot(IKeywordFormBase *form)
{
    return (*reinterpret_cast<IKeywordFormBase_vtbl **>(form))->HasKeyword;
}

inline bool HasKeyword(const IKeywordFormBase &arForm, const BGSKeyword *apKeyword)
{
    IKeywordFormBase_vtbl *pVtable = *reinterpret_cast<IKeywordFormBase_vtbl *const *>(&arForm);
    return pVtable->HasKeyword(const_cast<IKeywordFormBase *>(&arForm), apKeyword, nullptr);
}

inline bool NotifyAnimationGraph(IAnimationGraphManagerHolder *apHolder, const BSFixedString &arEventName)
{
    IAnimationGraphManagerHolder_vtbl *pVtable =
        *reinterpret_cast<IAnimationGraphManagerHolder_vtbl *const *>(apHolder);
    return pVtable->NotifyAnimationGraphImpl(apHolder, arEventName);
}

inline int QInteractionState(Actor *apActor)
{
    ActorState *pState = static_cast<ActorState *>(apActor);
    ActorState_vtbl *pVtable = *reinterpret_cast<ActorState_vtbl *const *>(pState);
    return pVtable->QInteractionState(pState);
}

inline void NotifyFurnitureLeft(Actor *apActor)
{
    Actor_vtbl *pVtable = *reinterpret_cast<Actor_vtbl *const *>(apActor);
    pVtable->OnFurnitureLeft(apActor);
}

inline bool IsPlayerInCombat(PlayerCharacter *apPlayer)
{
    PlayerCharacter_vtbl *pVtable = *reinterpret_cast<PlayerCharacter_vtbl *const *>(apPlayer);
    return pVtable->IsInCombat(apPlayer);
}

// The keyword a form holds for the combat check, or null when it is not a keyword.
inline const BGSKeyword *GetKeywordOf(TESForm *apForm)
{
    return apForm != nullptr && apForm->cFormType == kFormTypeKeyword
               ? reinterpret_cast<const BGSKeyword *>(apForm)
               : nullptr;
}

// The furniture a reference points at.
inline TESFurniture *GetFurnitureOf(const TESObjectREFR *apRef)
{
    return reinterpret_cast<TESFurniture *>(apRef->data.pObjectReference);
}
} // namespace

// src: PC_PDB_2019 0x140315610
bool TESFurniture::Activate(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef, TESBoundObject *,
                            int aiActionData)
{
    if (apActionRef != nullptr)
    {
        Actor *pActor =
            apActionRef->cFormType == kFormTypeActorReference ? static_cast<Actor *>(apActionRef) : nullptr;
        if (pActor != nullptr)
        {

            TESObjectREFR *apTarget = apItemActivated;
            bool bBlockedByCombat = false;
            bool bResult = false;
            bool bStartCamera;

            if (pActor == pPlayer_2 && QInteractionState(pActor) == 0)
            {
                if (IsWorkbench(apTarget))
                {
                    if (IsPlayerInCombat(pPlayer_2))
                    {
                        if (!HasKeyword(*reinterpret_cast<const IKeywordFormBase *>(
                                            reinterpret_cast<const char *>(apTarget) + 0x50),
                                        GetKeywordOf(KeywordCanUseThisFurnitureForCombatDO_SC_pForm)))
                        {
                            SendHUDMessage::ShowHUDMessage(sCombatCannotActivate_uValue_str, nullptr, true, true);
                            goto done;
                        }
                    }

                    if (!UIUtils::HasRequiredInventoryForCraftingMenu(apTarget) && TESObjectREFR_IsFurniture(apTarget))
                    {
                        switch (GetFurnitureOf(apTarget)->wbData.cType)
                        {
                        case kWorkbenchPowerArmor:
                            SendHUDMessage::ShowHUDMessage(sModMenuNoPowerArmorToMod_uValue_str, nullptr, true, true);
                            break;
                        case kWorkbenchArmor:
                            SendHUDMessage::ShowHUDMessage(sModMenuNoArmorToMod_uValue_str, nullptr, true, true);
                            break;
                        case kWorkbenchWeapons:
                            SendHUDMessage::ShowHUDMessage(sModMenuNoWeaponsToMod_uValue_str, nullptr, true, true);
                            break;
                        default:
                            break;
                        }
                        goto done;
                    }
                }
                else if (KeywordFunctionSlot(&keywordForm)(&keywordForm, PowerArmor_GetFurnitureKeyword(), nullptr) &&
                         TESObjectREFR_HasUsersOtherThan(apTarget, pActor, false))
                {
                    goto done;
                }
            }

            if (pActor == TESObjectREFR_pPlayerRefr)
                AIProcess_ProcessGreet_AIProcess_High(pActor->pCurrentProcess, pActor, 7, 0x79, apTarget, nullptr, false, false,
                              false, false);

            bStartCamera = false;
            if (QInteractionState(pActor) == 0 && pActor == TESObjectREFR_pPlayerRefr)
            {
                if ((uiFurnFlags & 0x80000000u) > 0)
                {
                    if (pPlayer_2->uiJailSentence > 0 && (pPlayer_2->ucPlayerFlags & 0x80u) == 0)
                    {
                        ServeJailTimeCallback *pCallback = new ServeJailTimeCallback;
                        BSTSingletonSDMBase_pinstanceS_39->CreateYesNoMessage(string_2, sServeSentenceQuestion_uValue_str,
                                                          reinterpret_cast<IMessageBoxCallback *>(pCallback),
                                                          kWarningServeJailTime, false, false);
                    }
                    else if (pPlayer_2->CanPassTime(apTarget, true, false))
                    {
                        SleepWaitMenu_ToggleOpenSleepWaitMenu(static_cast<TESObjectREFR_HandleAccessor *>(apTarget)->TESObjectREFR_GetHandle(), true);
                    }
                }
                else
                {
                    pPlayer_2->fSitHeadingDelta = 0.0f;

                    if (!HasKeyword(
                            keywordForm,
                            reinterpret_cast<const BGSKeyword *>(
                                BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance()
                                    .pObjectArray[kDefaultObjectKeywordActivatorFurnitureNoPlayer])))
                    {
                        if (IsPlayerInCombat(pPlayer_2) &&
                            !KeywordFunctionSlot(&keywordForm)(&keywordForm, PowerArmor_GetFurnitureKeyword(), nullptr) &&
                            !HasKeyword(*reinterpret_cast<const IKeywordFormBase *>(
                                            reinterpret_cast<const char *>(apTarget) + 0x50),
                                        GetKeywordOf(KeywordCanUseThisFurnitureForCombatDO_SC_pForm)) &&
                            cFormType != kFormTypeTerminal)
                        {
                            bBlockedByCombat = true;
                        }
                        else
                        {
                            bStartCamera = pPlayer_2->InitiateSitSleepPackage(apTarget);
                        }
                    }
                    else
                    {
                        if (apTarget != nullptr)
                        {
                            BGSAction *pAction = reinterpret_cast<BGSAction *>(
                                BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance()
                                    .pObjectArray[kDefaultObjectActionActivate]);

                            BGSActionData actionInput(ActionInput::kPriorityTry, apTarget, pAction, nullptr,
                                                      0.0f);

                            BSTSingletonSDMBase_pinstanceS_30->GetIdleToPlay(&actionInput);
                            if (BSFixedString_QLength(&actionInput.AnimEvent) != 0)
                                NotifyAnimationGraph(&static_cast<IAnimationGraphManagerHolder &>(*apTarget),
                                                     actionInput.AnimEvent);
                        }
                    }
                }
            }
            else if ((pActor->nInteractingState & 3) != 0)
            {
                if (pActor == TESObjectREFR_pPlayerRefr)
                {
                    bStartCamera = true;
                    pPlayer_2->fSitHeadingDelta = 0.0f;
                    SitWaitMenu::OnExitFurniture();

                    AIProcess *pProcess = pPlayer_2->pCurrentProcess;
                    ObjectRefHandleVal ahFurniture(pProcess != nullptr ? ObjectRefHandleVal(static_cast<const AIProcess_HandleAccessor *>(pProcess)->AIProcess_GetOccupiedFurniture()) : ObjectRefHandleVal(*reinterpret_cast<const ObjectRefHandleVal *>(&BSUntypedPointerHandle_21_5_hNull)));

                    NiPointer<TESObjectREFR> spoccupiedFurniture;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                        ahFurniture, spoccupiedFurniture);
                    if (spoccupiedFurniture != nullptr)
                        apTarget = spoccupiedFurniture;
                }

                NotifyFurnitureLeft(pActor);
            }

            if (bStartCamera)
            {
                if (IsWorkbench(apTarget))
                {
                    TESObjectREFR_Events::SendOnPlayerUseWorkBench(NiPointer<TESObjectREFR>(apTarget));
                }
                BSTSingletonSDMBase_pinstanceS_6->StartFurnitureMode(apTarget);
            }

            bResult = true;
            if (bBlockedByCombat)
            {
                SendHUDMessage::ShowHUDMessage(sCombatCannotActivate_uValue_str, nullptr, true, true);
                bResult = false;
            }
        done:
            return bResult;
        }
    }
    return false;
}
}   // namespace ns_TESFurniture_Activate

// @f4 0x140316230
namespace ns_TESFurniture_HandleMultiActorFurniture {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    long uiRefCount;             // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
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
    NiPointer& operator=(const NiPointer& aspObject)
    {
        if (m_pObject != aspObject.m_pObject)
        {
            T* pOld = m_pObject;
            if (aspObject.m_pObject)
                aspObject.m_pObject->IncRefCount();
            m_pObject = aspObject.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class BSIntrusiveRefCounted
{
public:
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BSAnimationGraphEvent;
class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    bool AddDependentManager(const BSTSmartPointer<BSAnimationGraphManager>& arspManager, bool abFirst);   // param name a guess
    bool RemoveDependentManager(const BSTSmartPointer<BSAnimationGraphManager>& arspManager);
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void UnknownVirtual08();   // placeholder, not used here
    virtual void UnknownVirtual10();   // placeholder, not used here
    virtual void UnknownVirtual18();   // placeholder, not used here
    virtual bool UnknownVirtual20(BSTSmartPointer<BSAnimationGraphManager>& arspGraphManager) const;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspGraphManager) const
    {
        return UnknownVirtual20(arspGraphManager);
    }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;      // +08
    unsigned int iFormFlags;           // +10
    unsigned int iFormID;              // +14
    unsigned short sInGameFormFlags;   // +18
    unsigned char cFormType;           // +1A
};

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

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const Handle& ahHandle) : Handle(ahHandle) {}
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the null handle (real name unknown)

class Actor;

// Only the bases up to the one this function uses.
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    BSPointerHandle<Actor> GetMarkerUser(unsigned int auiMarker, bool abCheckPackage) const;   // param names are guesses
};

class Actor : public TESObjectREFR
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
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
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T>& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
    using NiPointer<T>::operator=;
};

class BSStringPool { public: struct Entry; };

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

class BGSAction;

class ActionInput
{
public:
    enum ACTIONPRIORITY : int;
    struct Data
    {
        Data(float afValue) : fValue(afValue) {}
        float fValue;   // name is a guess
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData);

public:
    NiPointer<TESObjectREFR> spRef;         // +08 name is a guess
    NiPointer<TESObjectREFR> spTargetRef;   // +10 name is a guess
    BGSAction* pAction;                     // +18 name is a guess
    ACTIONPRIORITY ePriority;               // +20 name is a guess
    Data data;                              // +24 name is a guess
};

class ActionOutput
{
public:
    ActionOutput() : uiUnknown10(0), pUnknown18(0), pUnknown20(0), uiUnknown28(0) {}

    BSFixedString strEvent;         // +00 name is a guess
    BSFixedString strSecondEvent;   // +08 name is a guess
    uint32_t uiUnknown10;           // meaning unknown
    void* pUnknown18;               // meaning unknown (zeroed as a pointer)
    void* pUnknown20;               // meaning unknown (zeroed as a pointer)
    uint32_t uiUnknown28;           // meaning unknown
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aData), uiUnknown58(0)
    {
    }
    virtual ~BGSActionData() {}

    uint32_t uiUnknown58;   // meaning unknown
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aData)
    {
    }

    virtual bool DoIt();
};

extern BGSAction* FurnitureNoLongerFullAction_pForm;   // the action sent to each other user (real name unknown)
extern BGSAction* FurnitureFullAction_pForm;   // the action sent to the lead user (real name unknown)

// The base classes below only place TESFurniture's fields at their real offsets (PC_PDB_2019 layouts of
// TESObjectACTI and TESBoundObject); the members of the small components are not used here.
class TESObject : public TESForm
{
};

namespace BGSMod
{
    namespace Template
    {
        class Template;

        class Items : public BaseFormComponent
        {
        public:
            BSTArray<Template*> Templates;   // +08 name is a guess
        };
    }
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class BGSSoundTagComponent : public BaseFormComponent
{
};

class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint32_t uiUnknown08;   // meaning unknown
    };

    BOUND_DATA BoundData;                     // +20
    BGSMod::Template::Items ObjectTemplate;   // +30
    BGSPreviewTransform PreviewTransform;     // +50
    BGSSoundTagComponent SoundTagComponent;   // +60
};

class TESBoundAnimObject : public TESBoundObject
{
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class TESModel : public BaseFormComponent
{
public:
    BSFixedString cModel;     // +08
    uint64_t uiUnknown10;     // meaning unknown
    uint64_t uiUnknown18;     // meaning unknown
    uint64_t uiUnknown20;     // meaning unknown
    uint32_t uiUnknown28;     // meaning unknown
};

class BGSModelMaterialSwap : public TESModel
{
public:
    uint64_t uiUnknown30;   // meaning unknown
    uint32_t uiUnknown38;   // meaning unknown
};

class TESMagicTargetForm
{
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class BGSOpenCloseForm : public BaseFormComponent
{
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint32_t uiUnknown18;   // meaning unknown
};

class BGSPropertySheet : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class BGSForcedLocRefType : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class BGSNativeTerminalForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class BGSNavmeshableObject
{
};

class BGSSoundDescriptorForm;
class TESWaterForm;

class TESObjectACTI : public TESBoundAnimObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public TESMagicTargetForm,
                      public BGSDestructibleObjectForm,
                      public BGSOpenCloseForm,
                      public BGSKeywordForm,
                      public BGSPropertySheet,
                      public BGSForcedLocRefType,
                      public BGSNativeTerminalForm,
                      public BGSNavmeshableObject
{
public:
    BGSSoundDescriptorForm* pSoundLoop;       // +128
    BGSSoundDescriptorForm* pSoundActivate;   // +130
    TESWaterForm* pWaterForm;                 // +138
    unsigned short uiFlags;                   // +140
};

template <unsigned int N>
class BGSTypedKeywordValueArray
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint32_t uiUnknown08;   // meaning unknown
};

class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2>
{
};

struct WorkbenchData
{
    uint32_t uiUnknown00;   // meaning unknown
};

struct BSFurnitureMarker;

class TESFurniture : public TESObjectACTI
{
public:
    struct EntryPointData;

    void HandleMultiActorFurniture(TESObjectREFR& arFurnitureRef, TESObjectREFR& arInteractingRefr, bool abEntering) const;

    BSTArray<EntryPointData*> EntryPointDataArray;   // +148 (element type simplified)
    BGSAttachParentArray AttachParents;              // +160
    WorkbenchData WBData;                            // +178
    unsigned int iFurnFlags;                         // +17C
    TESForm* pAssociatedForm;                        // +180
    BSTArray<BSFurnitureMarker*> MarkersArray;       // +188 (element type simplified)
};

static_assert(sizeof(TESObjectACTI) == 0x148, "TESObjectACTI size");
static_assert(offsetof(TESFurniture, iFurnFlags) == 0x17c, "iFurnFlags offset");
static_assert(offsetof(TESFurniture, MarkersArray) == 0x188, "MarkersArray offset");

// src: PC_PDB_2019 0x140316230
void TESFurniture::HandleMultiActorFurniture(TESObjectREFR& arFurnitureRef, TESObjectREFR& arInteractingRefr, bool abEntering) const
{
    if (!((iFurnFlags >> 24) & 1))   // flag bit 24, name unknown: furniture shared by several actors
        return;

    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spleadRefr(BSUntypedPointerHandle_21_5_hNull);
    BSTSmartPointer<BSAnimationGraphManager> spleadAnimGraphMgr;

    for (unsigned int i = 0; i < MarkersArray.size; ++i)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(arFurnitureRef.GetMarkerUser(i, true));
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(spactor ? spactor->GetHandle() : BSUntypedPointerHandle_21_5_hNull);
        if (!spref && !abEntering)
            spref = &arInteractingRefr;
        if (spref)
        {
            if (!spleadRefr)
            {
                spleadRefr = spref;
                spref->GetAnimationGraphManager(spleadAnimGraphMgr);
            }
            else
            {
                BSTSmartPointer<BSAnimationGraphManager> spanimGraphMgr;
                if (spleadAnimGraphMgr && spref->GetAnimationGraphManager(spanimGraphMgr))
                {
                    if (abEntering)
                        spleadAnimGraphMgr->AddDependentManager(spanimGraphMgr, false);
                    else
                        spleadAnimGraphMgr->RemoveDependentManager(spanimGraphMgr);
                }
            }

            if (!abEntering && spref != &arInteractingRefr)
            {
                TESActionData actionData(ActionInput::ACTIONPRIORITY(2), spref, FurnitureNoLongerFullAction_pForm, &arFurnitureRef, 0.0f);
                actionData.DoIt();
            }
        }
    }

    if (spleadRefr && abEntering)
    {
        TESActionData actionData(ActionInput::ACTIONPRIORITY(2), spleadRefr, FurnitureFullAction_pForm, &arFurnitureRef, 0.0f);
        actionData.DoIt();
    }
}
}   // namespace ns_TESFurniture_HandleMultiActorFurniture

// @f4 0x1403165e0
namespace ns_TESFurniture_HandleMultiActorFurnitureFullOnLoad {
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long refCount;
};

template <class Event> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

struct BSTSmartPointerIntrusiveRefCount;

class BSAnimationGraphManager;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    T *pOld = pObject;
    if (pOld && _InterlockedDecrement(&pOld->refCount) == 0)
      delete pOld;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
  T *pObject;
};

class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  long refCount;
  bool AddDependentManager(
      const BSTSmartPointer<BSAnimationGraphManager,
                            BSTSmartPointerIntrusiveRefCount> &aspGraphManager,
      bool abLinkChannelsC);
};

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const void *arEventName);
  virtual void EventSuccessfullyProcessed();
  virtual void ModifyInitialAnimationState(bool abState);
  virtual bool GetAnimationGraphManagerImpl(
      BSTSmartPointer<BSAnimationGraphManager> &aspGraphManager) const;
  bool GetAnimationGraphManager(
      BSTSmartPointer<BSAnimationGraphManager> &aspGraphManager) const {
    return GetAnimationGraphManagerImpl(aspGraphManager);
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};

extern BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { uiHandle = BSUntypedPointerHandle_21_5_hNull.uiHandle; }
  BSPointerHandle(const BSPointerHandle &arRhs) { uiHandle = arRhs.uiHandle; }
};

class Actor;

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {
public:
  BSPointerHandle<Actor> GetMarkerUser(unsigned int aiMarkerIndex,
                                       bool abIgnoreReservations) const;
};

class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
  NiPointer() : pObject(0) {}
  ~NiPointer() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &arRhs) {
    T *pOld = pObject;
    if (pOld != arRhs.pObject) {
      if (arRhs.pObject)
        arRhs.pObject->IncRefCount();
      pObject = arRhs.pObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  void Set(T *value) {
    T *old = pObject;
    if (old != value) {
      if (value)
        value->IncRefCount();
      pObject = value;
      if (old)
        old->DecRefCount();
    }
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
  T *pObject;
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) {
    if (aHandle.uiHandle) {
      unsigned index = aHandle.uiHandle & 0x1fffff;
      unsigned age = aHandle.uiHandle & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(spSmartPointerOut.pObject->refCount) >> 11) != index)
        spSmartPointerOut.Set(0);
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.pObject != 0;
  }
};

struct BSFurnitureMarker;

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  unsigned int size() const { return BSTArrayBase::size; }
};

class TESObjectACTI : public TESForm {
public:
  char actiData[0x148 - 0x20];
};

class TESFurniture : public TESObjectACTI {
public:
  char furnData[0x188 - 0x148];
  BSTArray<BSFurnitureMarker> MarkersArray;
  void HandleMultiActorFurnitureFullOnLoad(TESObjectREFR &arFurnitureRef) const;
};

__forceinline NiPointer<Actor>
ResolveActor(const BSPointerHandle<Actor> &aHandle) {
  NiPointer<Actor> spActor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      aHandle, spActor);
  return spActor;
}

// src: PC_PDB_2019 0x1403165e0
void TESFurniture::HandleMultiActorFurnitureFullOnLoad(
    TESObjectREFR &arFurnitureRef) const {
  NiPointer<Actor> spleadRefr;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      BSPointerHandle<Actor>(), spleadRefr);
  BSTSmartPointer<BSAnimationGraphManager> spleadAnimGraphMgr;

  for (unsigned int i = 0; i < MarkersArray.size(); ++i) {
    NiPointer<Actor> spactor =
        ResolveActor(arFurnitureRef.GetMarkerUser(i, true));

    if (spactor) {
      if (!spleadRefr) {
        spleadRefr = spactor;
        spactor->GetAnimationGraphManager(spleadAnimGraphMgr);
      } else {
        BSTSmartPointer<BSAnimationGraphManager> spanimGraphMgr;
        if (spleadAnimGraphMgr &&
            spactor->GetAnimationGraphManager(spanimGraphMgr))
          spleadAnimGraphMgr->AddDependentManager(spanimGraphMgr, false);
      }
    }
  }
}
}   // namespace ns_TESFurniture_HandleMultiActorFurnitureFullOnLoad

// @f4 0x140316780
namespace ns_TESFurniture_HandleMultiActorFurnitureFullRevert {
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long refCount;
};

template <class Event> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

struct BSTSmartPointerIntrusiveRefCount;

class BSAnimationGraphManager;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    T *pOld = pObject;
    if (pOld && _InterlockedDecrement(&pOld->refCount) == 0)
      delete pOld;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
  T *pObject;
};

class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  long refCount;
  bool RemoveDependentManager(
      const BSTSmartPointer<BSAnimationGraphManager,
                            BSTSmartPointerIntrusiveRefCount> &aspGraphManager);
};

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const void *arEventName);
  virtual void EventSuccessfullyProcessed();
  virtual void ModifyInitialAnimationState(bool abState);
  virtual bool GetAnimationGraphManagerImpl(
      BSTSmartPointer<BSAnimationGraphManager> &aspGraphManager) const;
  bool GetAnimationGraphManager(
      BSTSmartPointer<BSAnimationGraphManager> &aspGraphManager) const {
    return GetAnimationGraphManagerImpl(aspGraphManager);
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};

extern BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { uiHandle = BSUntypedPointerHandle_21_5_hNull.uiHandle; }
  BSPointerHandle(const BSPointerHandle &arRhs) { uiHandle = arRhs.uiHandle; }
};

class Actor;

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {
public:
  BSPointerHandle<Actor> GetMarkerUser(unsigned int aiMarkerIndex,
                                       bool abIgnoreReservations) const;
};

class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
  NiPointer() : pObject(0) {}
  ~NiPointer() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &arRhs) {
    T *pOld = pObject;
    if (pOld != arRhs.pObject) {
      if (arRhs.pObject)
        arRhs.pObject->IncRefCount();
      pObject = arRhs.pObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  void Set(T *value) {
    T *old = pObject;
    if (old != value) {
      if (value)
        value->IncRefCount();
      pObject = value;
      if (old)
        old->DecRefCount();
    }
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
  T *pObject;
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) {
    if (aHandle.uiHandle) {
      unsigned index = aHandle.uiHandle & 0x1fffff;
      unsigned age = aHandle.uiHandle & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(spSmartPointerOut.pObject->refCount) >> 11) != index)
        spSmartPointerOut.Set(0);
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.pObject != 0;
  }
};

struct BSFurnitureMarker;

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  unsigned int size() const { return BSTArrayBase::size; }
};

class TESObjectACTI : public TESForm {
public:
  char actiData[0x148 - 0x20];
};

class TESFurniture : public TESObjectACTI {
public:
  char furnData[0x188 - 0x148];
  BSTArray<BSFurnitureMarker> MarkersArray;
  void HandleMultiActorFurnitureFullRevert(TESObjectREFR &arFurnitureRef) const;
};

__forceinline NiPointer<Actor>
ResolveActor(const BSPointerHandle<Actor> &aHandle) {
  NiPointer<Actor> spActor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      aHandle, spActor);
  return spActor;
}

// src: PC_PDB_2019 0x140316780
void TESFurniture::HandleMultiActorFurnitureFullRevert(
    TESObjectREFR &arFurnitureRef) const {
  NiPointer<Actor> spleadRefr;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      BSPointerHandle<Actor>(), spleadRefr);
  BSTSmartPointer<BSAnimationGraphManager> spleadAnimGraphMgr;

  for (unsigned int i = 0; i < MarkersArray.size(); ++i) {
    NiPointer<Actor> spactor =
        ResolveActor(arFurnitureRef.GetMarkerUser(i, true));

    if (spactor) {
      if (!spleadRefr) {
        spleadRefr = spactor;
        spactor->GetAnimationGraphManager(spleadAnimGraphMgr);
      } else {
        BSTSmartPointer<BSAnimationGraphManager> spanimGraphMgr;
        if (spleadAnimGraphMgr &&
            spactor->GetAnimationGraphManager(spanimGraphMgr))
          spleadAnimGraphMgr->RemoveDependentManager(spanimGraphMgr);
      }
    }
  }
}
}   // namespace ns_TESFurniture_HandleMultiActorFurnitureFullRevert

// @f4 0x140316b40
namespace ns_TESFurniture_GetOrAddContainer {
// TESFurniture::GetOrAddContainer (0x140316b40): the furniture's container, made and filed on first use.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

class TESContainer
{
public:
    TESContainer();

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    char cPad00[0x18];
};

class TESFurniture
{
public:
    TESContainer* GetOrAddContainer();
};

// the containers of furniture that hold items
extern BSTHashMap<TESFurniture*, TESContainer*> AllFurnitureContainersMap;

// src: PC_PDB_2019 0x140316b40
TESContainer* TESFurniture::GetOrAddContainer()
{
    TESContainer* pcont = 0;
    AllFurnitureContainersMap.GetValue(this, pcont);
    if (!pcont)
    {
        pcont = new TESContainer;
        AllFurnitureContainersMap.SetAt(this, pcont);
    }
    return pcont;
}
}   // namespace ns_TESFurniture_GetOrAddContainer

// @f4 0x140318a80
namespace ns_ConcreteObjectFormFactory_TESFurniture_42_22_3_ctor {
// The constructor of ConcreteObjectFormFactory<TESFurniture, 42, 22, 3>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 42 (0x2a); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESFurniture;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_140318a80 {
public:
    IFormFactory_140318a80(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_140318a80();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_140318a80* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_140318a80 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_140318a80(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESFurniture, 42, 22, 3>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESFurniture_42_22_3_ctor

// @f4 0x140318eb0
namespace ns_ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_dtor {
// The destructor of ConcreteFormFactory<TESFurniture, 42>: clears the factory slot of form type 42 (0x2a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESFurniture;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESFurniture, 42>::ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_dtor();
}   // namespace ns_ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_dtor

// @f4 0x140318f10
namespace ns_ConcreteObjectFormFactory_TESFurniture_42_22_3_dtor {
// The destructor of ConcreteFormFactory<TESFurniture, 42>: clears the factory slot of form type 42 (0x2a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESFurniture;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESFurniture_42_22_3_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESFurniture_42_22_3_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESFurniture, 42>::ConcreteObjectFormFactory_TESFurniture_42_22_3_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESFurniture_42_22_3_dtor

// @f4 0x1429c3b00
namespace ns_init_bShowFurnitureEntryMarker {
// src: PC_PDB_2019 0x1429c3b00: bShowFurnitureEntryMarker. One definition, two functions: its dynamic initializer 0x1429c3b00 and its atexit
// destructor 0x142b63f80.
SettingT<INISettingCollection> bShowFurnitureEntryMarker("bShowFurnitureEntryMarkers:AI", true);
}   // namespace ns_init_bShowFurnitureEntryMarker

// @f4 0x1429c3b60
namespace ns_init_bShowFurnitureExitMarker {
// src: PC_PDB_2019 0x1429c3b60: bShowFurnitureExitMarker. One definition, two functions: its dynamic initializer 0x1429c3b60 and its atexit
// destructor 0x142b63fc0.
SettingT<INISettingCollection> bShowFurnitureExitMarker("bShowFurnitureExitMarkers:AI", true);
}   // namespace ns_init_bShowFurnitureExitMarker

// @f4 0x1429c3bc0
namespace ns_init_bSkipFurnitureMarkerVisualization {
// src: PC_PDB_2019 0x1429c3bc0: bSkipFurnitureMarkerVisualization. One definition, two functions: its dynamic initializer 0x1429c3bc0 and its atexit
// destructor 0x142b64000.
SettingT<INISettingCollection> bSkipFurnitureMarkerVisualization("bSkipFurnitureMarkerVisualization", false);
}   // namespace ns_init_bSkipFurnitureMarkerVisualization

// @f4 0x142b63f80
namespace ns_atexit_bShowFurnitureEntryMarker {
// src: PC_PDB_2019 0x1429c3b00: bShowFurnitureEntryMarker. One definition, two functions: its dynamic initializer 0x1429c3b00 and its atexit
// destructor 0x142b63f80.
SettingT<INISettingCollection> bShowFurnitureEntryMarker("bShowFurnitureEntryMarkers:AI", true);
}   // namespace ns_atexit_bShowFurnitureEntryMarker

// @f4 0x142b63fc0
namespace ns_atexit_bShowFurnitureExitMarker {
// src: PC_PDB_2019 0x1429c3b60: bShowFurnitureExitMarker. One definition, two functions: its dynamic initializer 0x1429c3b60 and its atexit
// destructor 0x142b63fc0.
SettingT<INISettingCollection> bShowFurnitureExitMarker("bShowFurnitureExitMarkers:AI", true);
}   // namespace ns_atexit_bShowFurnitureExitMarker

// @f4 0x142b64000
namespace ns_atexit_bSkipFurnitureMarkerVisualization {
// src: PC_PDB_2019 0x1429c3bc0: bSkipFurnitureMarkerVisualization. One definition, two functions: its dynamic initializer 0x1429c3bc0 and its atexit
// destructor 0x142b64000.
SettingT<INISettingCollection> bSkipFurnitureMarkerVisualization("bSkipFurnitureMarkerVisualization", false);
}   // namespace ns_atexit_bSkipFurnitureMarkerVisualization

// @f4 0x142b64040
namespace ns_atexit_sFurnitureFactory {
// Destroys the global ConcreteFormFactory<TESFurniture, 42>: clears the factory slot of form type 42 (0x2a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESFurniture;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESFurniture (form type 42).
extern ConcreteFormFactory<TESFurniture, 42> sFurnitureFactory;

// Destroys the global factory at shutdown.
void atexit_sFurnitureFactory()
{
    sFurnitureFactory.ConcreteFormFactory<TESFurniture, 42>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sFurnitureFactory
