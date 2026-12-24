// Functions of game/interface/menus/VATSMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "BSFixedString.h"
#include <intrin.h>
#include "Setting.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "Scaleform_GFx_Value.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include "BSPointerHandle.h"

// @f4 0x140bd3a50
namespace ns_VATSMenu_ctor {
namespace Scaleform {
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie fills its view.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum ScaleModeType {
        kNoScale = 0,
        kShowAll = 1,
        kExactFit = 2,
        kNoBorder = 3,
    };
};
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    const char* QString() const;
    BSFixedString& operator=(const BSFixedString& other);
    const char* data;
};

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kHUDColor3 = 3,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};
// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiColor {
public:
    NiColor(float r, float g, float b) : r(r), g(g), b(b) {}
    float r;
    float g;
    float b;
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableShadedBackground(const NiColor& color, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the arguments and gives it to the pointer.  src: PC_PDB_2019 (bound names)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument1, B& argument2);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
    // Adds an item when there is room.  src: reasoned
    uint32_t Add(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

class UIMessage;
class IMenu;
class HUDModeType;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

// What a message to a menu asks.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};
// The queue of messages to the menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// The alpha of the shaded objects.  src: reasoned
extern float real_3f800000;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint8_t pad08[8];
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};
// A menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;         // +40
    BSFixedString menuName;                                // +48
    BSFixedString customRendererName;                      // +50
    unsigned int menuFlags;                                // +58
    uint8_t pad5C[8];
    uint8_t depthPriority;                                 // +64
    uint8_t pad65[3];
    unsigned int inputContext;                             // +68
    uint8_t pad6C[4];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& buttonBar, const char* name, HUDColorTypes colorType);
    void SetMenuHUDMode(const HUDModeType& mode);

public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;     // +88  src: modding community (CommonLibF4)
    uint8_t pad90[0x50];
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// A mode of the HUD.  src: PC_PDB_2019 (class name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QVATS();
}
// SendHUDMessage::PopHudMode  // src: PC_PDB_2019 0x140ae1ff0 (the Buffout 4 PDB calls it PushHudMode)
void SendHUDMessage_PushHudMode(const HUDModeType& mode);

class MenuOpenCloseEvent;
// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};

// The menu system.  src: PC_PDB_2019 (class name); layout src: reasoned (the menu event source at +18)
class UI {
public:
    uint8_t pad00[0x18];
    BSTEventSource<MenuOpenCloseEvent> menuOpenCloseEventSource;   // +18
};
// The menu system singleton.  src: PC_PDB_2019 (UI* pinstanceS)
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

namespace VATSMenuPrivate {
// The VATS menu's movie object.  src: PC_PDB_2019 (class name)
class VatsMenuObj : public BSGFxShaderFXTarget {
};
}

// The VATS menu.  src: PC_PDB_2019 (class name, bases and field name)
class VATSMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    VATSMenu(const UIMessage& arMessage);
    virtual ~VATSMenu();

    std::unique_ptr<VATSMenuPrivate::VatsMenuObj> pVatsMenuObj;   // +E8
};

// Builds the VATS menu: the HUD's VATS mode, its movie and movie object, kept with the shaded objects, the button
// bar, and the menu events.
// src: PC_PDB_2019 0x140bd3a50
VATSMenu::VATSMenu(const UIMessage&)
{
    MemoryContextScope context(66);
    menuFlags |= 0x818400;
    inputContext = 13;
    depthPriority = 6;
    SendHUDMessage_PushHudMode(HUDMode::QVATS());
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, uiMovie, "VATSMenu", "root1.MenuInstance", Scaleform::GFx::Movie::kExactFit, 0.0f);
    BSGFxObject::make_unique_ptr(pVatsMenuObj, *uiMovie.pObject);
    shaderFXObjects.Add(pVatsMenuObj.get());
    SetUpButtonBar(*pVatsMenuObj, "ButtonHintInstance", kGameplayHUDColor);
    BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->menuOpenCloseEventSource.RegisterSink(this);
}
}   // namespace ns_VATSMenu_ctor

// @f4 0x140bd3fe0
namespace ns_VATSMenu_ProcessMessage {
// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Hide = 3,
    kMessage_ScaleformEvent = 5,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
    kMessageResult_Ignore = 1,
    kMessageResult_PassOn = 2,
};

class IUIMessageData;

// A message to a menu.  src: PC_PDB_2019 (class name and layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};

// The data of a UI message.  src: PC_PDB_2019 (class name)
class IUIMessageData : public UIMessage {
};

class BSString;

// A UI message's data of a string, a name and a value.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4 BSUIMessageData)
class BSUIMessageData : public IUIMessageData {
public:
    BSString* data;               // +18
    BSFixedString fixedData;      // +20
    union {
        bool b;
        float f;
        unsigned int u;
        void* p;
    } data2;                      // +28
};

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound names)
    const BSFixedString& QPauseMenu();
    const BSFixedString& QFavoritesMenu();
    const BSFixedString& QPipboyMenu();
}

// The menu system.  src: PC_PDB_2019 (class name)
class UI {
public:
    // src: PC_PDB_2019 (bound name)
    bool GetMenuOpen(const BSFixedString& menu);
};
// The menu system singleton.  src: PC_PDB_2019 (UI* pinstanceS)
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
// The menu system.  src: reasoned
inline UI* GetUI() { return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; }

// The Pip-Boy.  src: PC_PDB_2019 (class name); layout src: reasoned (the three states the VATS menu checks)
class PipboyManager {
public:
    uint8_t pad00[0x1a8];
    unsigned int unknown1A8;         // +1A8
    uint8_t pad1AC[0x1a];
    bool unknown1C6;                 // +1C6
    bool unknown1C7;                 // +1C7
};
// The Pip-Boy singleton.  src: PC_PDB_2019 (PipboyManager* pinstanceS)
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;

class TESObjectREFR;
class TESForm;

// Instance data of an object (a weapon's own values).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// virtual destructor, the count at +8)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long refCount;           // +08
};

// A weapon's own values.  src: PC_PDB_2019 (class name); layout src: reasoned (the flags at +110)
class TESObjectWEAP {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        uint8_t pad10[0x100];
        unsigned int flags;           // +110
    };
    uint8_t pad00[0x2a8];
    unsigned int flags;               // +2A8, the form's own instance data
};

// A pointer that keeps its object alive with the object's own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = pointer;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
    T* pointer;
};

// A form with its instance data.  src: PC_PDB_2019 (class name); layout src: reasoned (16 bytes)
template <class T>
class BGSObjectInstanceT {
public:
    T* object;
    BSTSmartPointer<TBO_InstanceData> instanceData;
};

// Which hand's equipment.  src: PC_PDB_2019 (class name)
class BGSEquipIndex {
public:
    unsigned int index;
};
// The default equip index.  src: reasoned
extern BGSEquipIndex BGSEquipIndex_DEFAULT;

// Ammunition.  src: PC_PDB_2019 (class name)
class TESAmmo {
public:
    // src: PC_PDB_2019 (bound name)
    static bool GetReloadsWithAmmoRef(const TESAmmo* ammo);
};

// An actor.  src: PC_PDB_2019 (class name)
class Actor {
public:
    // src: PC_PDB_2019 (bound names)
    bool PerformAction(unsigned int action, TESObjectREFR* target);
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex index) const;
    TESAmmo* GetCurrentAmmo(BGSEquipIndex index) const;
    unsigned int GetCurrentAmmoCount(BGSEquipIndex index) const;
};
// The player.  src: reasoned
extern Actor* pPlayer_2;

// The game's default objects.  src: PC_PDB_2019 (enum name)
enum DEFAULT_OBJECT {
    kDefaultObject_ActionReload = 0x6c,   // src: reasoned
};
// src: PC_PDB_2019 (namespace name)
namespace ActionInput {
    // src: PC_PDB_2019 (enum name)
    enum ACTIONPRIORITY {
        kPriority_Queue = 2,              // src: reasoned
    };
}

// The player's controls.  src: PC_PDB_2019 (class name)
class PlayerControls {
public:
    // src: PC_PDB_2019 (bound name)
    bool DoAction(DEFAULT_OBJECT action, ActionInput::ACTIONPRIORITY priority);
};
// The player controls singleton.  src: PC_PDB_2019 (PlayerControls* pinstanceS)
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: PC_PDB_2019 (bound name)
    void Clear(bool freeMemory);
};

// The VATS menu's own parts.  src: PC_PDB_2019 (namespace name)
namespace VATSMenuPrivate {
    // A target VATS can pick.  src: PC_PDB_2019 (struct name)
    struct PotentialVATSTarget;

    // What the menu's states lead to.  src: reasoned (24-byte records, the state's kind at +4)
    struct MenuStateInfo {
        int unknown00;
        int kind;
        uint8_t pad08[0x10];
    };

    // The menu's states.  src: PC_PDB_2019 (enum name)
    enum MenuStateIndex {
        kState_Open = 0,      // src: reasoned
        kState_Close = 6,     // src: reasoned
        kState_CloseFromTarget = 7,  // src: reasoned
    };

    // The VATS menu's movie object.  src: PC_PDB_2019 (class name); layout src: reasoned
    class VatsMenuObj {
    public:
        // src: PC_PDB_2019 (bound names)
        void HandleMessage(UIMessage& message);
        void SetMenuState(MenuStateIndex state);

        uint8_t pad00[0x1238];
        int currentState;             // +1238
        uint8_t pad123C[0x390];
        bool unknown15CC;             // +15CC
    };
}
// The menu state records.  src: reasoned
extern const VATSMenuPrivate::MenuStateInfo MenuStates[];
// The targets VATS can pick.  src: reasoned
extern BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator> VATSMenuPrivate_PotentialTargets;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0xd8];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

struct MenuOpenCloseEvent;

// A receiver of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// The VATS menu.  src: PC_PDB_2019 (class name and layout)
class VATSMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    std::unique_ptr<VATSMenuPrivate::VatsMenuObj> pVatsMenuObj;   // +E8
};

// Whether the message opens VATS on a target.  src: reasoned
__forceinline bool IsTargetMessage(UIMessage& message)
{
    if (message.QData() && static_cast<BSUIMessageData*>(message.QData())->data2.u == 4) {
        return true;
    }
    return false;
}

// Handles a message to the VATS menu: opening it (unless another menu or the Pip-Boy is busy), closing it (through
// its closing state, then a reload when the weapon is empty), and passing updates and movie events to its object.
// src: PC_PDB_2019 0x140bd3fe0
UI_MESSAGE_RESULTS VATSMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = kMessageResult_Handled;
    switch (arMessage.eType) {
    case kMessage_Update:
    case kMessage_ScaleformEvent:
        pVatsMenuObj->HandleMessage(arMessage);
        result = IMenu::ProcessMessage(arMessage);
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    case kMessage_Hide: {
        int state = pVatsMenuObj->currentState;
        if (MenuStates[state].kind != 8) {
            pVatsMenuObj->SetMenuState(state == 5 ? VATSMenuPrivate::kState_CloseFromTarget
                                                  : VATSMenuPrivate::kState_Close);
            result = kMessageResult_Ignore;
        } else if (state != 8) {
            result = kMessageResult_Ignore;
        } else {
            VATSMenuPrivate_PotentialTargets.Clear(true);
            pPlayer_2->PerformAction(0x6f, 0);
            BGSObjectInstanceT<TESObjectWEAP> weapon = pPlayer_2->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
            if (pPlayer_2->GetCurrentAmmo(BGSEquipIndex_DEFAULT) && pPlayer_2->GetCurrentAmmoCount(BGSEquipIndex_DEFAULT) == 0
                && weapon.object
                && !(weapon.instanceData.pointer
                        ? static_cast<bool>((static_cast<TESObjectWEAP::InstanceData*>(weapon.instanceData.pointer)->flags >> 3) & 1)
                        : static_cast<bool>((weapon.object->flags >> 3) & 1))
                && !TESAmmo::GetReloadsWithAmmoRef(pPlayer_2->GetCurrentAmmo(BGSEquipIndex_DEFAULT))) {
                BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(kDefaultObject_ActionReload, ActionInput::kPriority_Queue);
            }
        }
        break;
    }
    case kMessage_Show:
        if (GetUI()->GetMenuOpen(InterfaceStrings::QPauseMenu())
            || GetUI()->GetMenuOpen(InterfaceStrings::QFavoritesMenu())
            || GetUI()->GetMenuOpen(InterfaceStrings::QPipboyMenu())
            || BSTSingletonSDMBase_pinstanceS_PipboyManager->unknown1C6 || BSTSingletonSDMBase_pinstanceS_PipboyManager->unknown1C7 || BSTSingletonSDMBase_pinstanceS_PipboyManager->unknown1A8) {
            result = kMessageResult_Ignore;
            VATSMenuPrivate_PotentialTargets.Clear(true);
        } else {
            pVatsMenuObj->unknown15CC = IsTargetMessage(arMessage);
            pVatsMenuObj->SetMenuState(VATSMenuPrivate::kState_Open);
        }
        break;
    }
    return result;
}
}   // namespace ns_VATSMenu_ProcessMessage

// @f4 0x140bd5720
namespace ns_VATSMenuPrivate_GetNumVATSRoundsToFire {
class BGSKeyword;
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};

// Partial declarations. Field names below describe inferred roles.
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
    void* SourceFiles; // TESFileContainer in the pdb
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESObject : public TESForm
{
};

// BoundData, ObjectTemplate, PreviewTransform and SoundTagComponent in the pdb; not used here.
class TESBoundObject : public TESObject
{
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    uint64_t uiUnknown60; // meaning unknown
};

class TESFullName : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
};

class BGSModelMaterialSwap : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
};

class TESIcon : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
};

class TESEnchantableForm : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
};

class BGSEquipType : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
};

class BGSPreloadable : public BaseFormComponent
{
};

class BGSMessageIcon : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
};

class BGSBlockBashData : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
};

class TESDescription : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
    uint64_t uiUnknown8; // meaning unknown
};

class TESObjectWEAP :
    public TESBoundObject,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESIcon,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSEquipType,
    public BGSPreloadable,
    public BGSMessageIcon,
    public BGSPickupPutdownSounds,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
public:
    struct InstanceData : TBO_InstanceData
    {
        uint64_t uiUnknown10; // meaning unknown
        uint64_t uiUnknown18; // meaning unknown
        uint64_t uiUnknown20; // meaning unknown
        uint64_t uiUnknown28; // meaning unknown
        uint64_t uiUnknown30; // meaning unknown
        uint64_t uiUnknown38; // meaning unknown
        uint64_t uiUnknown40; // meaning unknown
        uint64_t uiUnknown48; // meaning unknown
        uint64_t uiUnknown50; // meaning unknown
        uint64_t uiUnknown58; // meaning unknown
        uint64_t uiUnknown60; // meaning unknown
        uint64_t uiUnknown68; // meaning unknown
        uint64_t uiUnknown70; // meaning unknown
        uint64_t uiUnknown78; // meaning unknown
        uint64_t uiUnknown80; // meaning unknown
        uint64_t uiUnknown88; // meaning unknown
        uint64_t uiUnknown90; // meaning unknown
        uint64_t uiUnknown98; // meaning unknown
        uint64_t uiUnknownA0; // meaning unknown
        uint64_t uiUnknownA8; // meaning unknown
        uint64_t uiUnknownB0; // meaning unknown
        uint64_t uiUnknownB8; // meaning unknown
        uint64_t uiUnknownC0; // meaning unknown
        uint64_t uiUnknownC8; // meaning unknown
        uint64_t uiUnknownD0; // meaning unknown
        uint64_t uiUnknownD8; // meaning unknown
        uint64_t uiUnknownE0; // meaning unknown
        uint64_t uiUnknownE8; // meaning unknown
        uint64_t uiUnknownF0; // meaning unknown
        uint64_t uiUnknownF8; // meaning unknown
        uint64_t uiUnknown100; // meaning unknown
        uint64_t uiUnknown108; // meaning unknown
        unsigned int flags;   // +0x110 in the complete class
        uint32_t uiUnknown114; // meaning unknown
        uint64_t uiUnknown118; // meaning unknown
        uint64_t uiUnknown120; // meaning unknown
        uint64_t uiUnknown128; // meaning unknown
        uint32_t uiUnknown130; // meaning unknown
        uint16_t uiUnknown134; // meaning unknown
        uint8_t uiUnknown136; // meaning unknown
        signed char weaponType; // +0x137 in the complete class

        bool IsAutomatic() const
        {
            return ((flags >> 15) & 1) != 0;
        }
    };

    InstanceData weaponData; // +0x198 in the complete class
};

class BGSObjectInstance
{
public:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }
};

template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};

extern BGSKeyword* VATSLongBurstKeyword_pForm;
extern SettingT<INISettingCollection> uVATSNumAutoMeleeHits;
extern SettingT<INISettingCollection> uVATSNumLongBurstShots;
extern SettingT<INISettingCollection> uVATSNumAutoShots;

namespace VATSMenuPrivate
{
    // src: PC_PDB_2019 0x140bd5720
    unsigned int GetNumVATSRoundsToFire(BGSObjectInstanceT<TESObjectWEAP> aWeapon)
    {
        unsigned int rounds = 0;
        TESObjectWEAP* weapon = static_cast<TESObjectWEAP*>(aWeapon.object);
        if (weapon)
        {
            TESObjectWEAP::InstanceData* data =
                static_cast<TESObjectWEAP::InstanceData*>(aWeapon.instanceData);
            if (data ? data->IsAutomatic() : weapon->weaponData.IsAutomatic())
            {
                if (static_cast<unsigned int>(weapon->weaponData.weaponType + 1) <= 7)
                    rounds = uVATSNumAutoMeleeHits.uValue.u;
                else
                    rounds = weapon->HasKeyword(VATSLongBurstKeyword_pForm, data)
                        ? uVATSNumLongBurstShots.uValue.u : uVATSNumAutoShots.uValue.u;
            }
            else
                rounds = 1;
        }
        return rounds;
    }
}
}   // namespace ns_VATSMenuPrivate_GetNumVATSRoundsToFire

// @f4 0x140bd5860
namespace ns_VATSMenuPrivate_GameState_ChangeState {
class Actor;
class ActorValueInfo;
class ActorValue {
public:
  char values[0x2b0];
  ActorValueInfo *pAP_RATE_MULT;
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  virtual float GetPermanentActorValue(const ActorValueInfo &) const;
  virtual float GetBaseActorValue(const ActorValueInfo &) const;
  virtual void SetBaseActorValue(const ActorValueInfo &, float);
};
class ActorState {
public:
  struct Methods {
    void *movementQueries[37];
    bool (*SetInIronSightsImpl)(ActorState *, bool);
  };
  Methods *methods;
  unsigned moveFlags, weaponFlags;
};
class BGSEquipIndex {
public:
  unsigned index;
};
template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &o) : value(o.value) {}
};
template <class T, class Base> class BSPointerHandle : public Base {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
};

class ActorPrimary : public TESForm {
public:
  struct Methods {
    void *actorMethods[201];
    void (*DrawWeaponMagicHands)(Actor *, bool);
  };
};
class Actor : public ActorPrimary, public BSHandleRefObject {
public:
  char referenceState[0x58 - 0x30];
  ActorValueOwner values;
  char animationState[0x128 - 0x60];
  ActorState state;
  char playerState[0xe01 - 0x138];
  unsigned char flags;
  void StopAttack(BGSEquipIndex);
  void Draw(bool value) {
    (*reinterpret_cast<Methods **>(this))->DrawWeaponMagicHands(this, value);
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  void Set(T *value) throw() {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old) {
        BSHandleRefObject *p = old;
        if (!(_InterlockedDecrement(&p->refCount) & 0x3ff))
          p->DeleteThis();
      }
    }
  }
  ~NiPointer() throw() {
    if (ptr) {
      BSHandleRefObject *p = ptr;
      if (!(_InterlockedDecrement(&p->refCount) & 0x3ff))
        p->DeleteThis();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const H &h, NiPointer<T> &out) {
  if (h.value) {
    unsigned index = h.value & 0x1fffff;
    unsigned age = h.value & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    out.Set(static_cast<T *>(entry.object));
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
      out.Set(0);
  } else
    out.Set(0);
  return out.ptr != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                       *this);
  }
};

class PlayerControls {
public:
  char state[0x88];
  bool bAutoMove;
  void ForceReleaseHeldStateHandlers();
};
class PlayerCamera {
public:
  virtual ~PlayerCamera();
  virtual void Update();
  virtual void SetEnabled(bool);
  char cameraState[0x168 - 8];
  float fWorldFOV;
  char cameraFlags[0x1a9 - 0x16c];
  bool bAdjustFOV;
};
class NiNode {
public:
  struct Methods {
    void *sceneUpdates[45];
    void (*SetAppCulled)(NiNode *, bool);
  };
  Methods *methods;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class ProcessLists {
public:
  char timers[64];
  struct : BSTArrayHeapAllocator, BSTArrayBase {
  } HighActorHandleArray;
};
extern Actor *pPlayer_2;
extern PlayerControls *BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern NiNode *ScreenSplatter_spRoot;
extern BGSEquipIndex BGSEquipIndex_INVALID;
extern float fVATSTimeMultTargetSelect_uValue_str;
class TaskQueueInterface {
public:
  void QueueShow1stPerson(bool);
  void QueueCullPlayerGeometry(bool, bool);
};
extern TaskQueueInterface *TaskQueueInterface_pInstance;
namespace ActorSounds {
void StopAllLoopingFireSounds(const Actor &);
}
namespace UIUtils {
void KillScreenEffects();
}
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};
enum HUDMeterType {};
namespace SendHUDMessage {
void SetForceShowMeter(HUDMeterType, bool);
}
namespace VATSMenuPrivate {
enum MenuStateIndex {
  EnterTargeting = 2,
  CommitTargets = 3,
  RestoreFirstPerson = 6,
  ExitTargeting = 8
};
class GameState {
  float fWorldFOV, fActionPointRestoreMult;
  bool bCullFirstPerson, bCullBloodSplatter;

public:
  void ChangeState(MenuStateIndex aeNewState);
};
} // namespace VATSMenuPrivate
// src: PC_PDB_2019 0x140bd5860
void VATSMenuPrivate::GameState::ChangeState(MenuStateIndex aeNewState) {
  switch (aeNewState) {
  case EnterTargeting:
    BSTSingletonSDMBase_pinstanceS_PlayerCamera->bAdjustFOV = false;
    BSTSingletonSDMBase_pinstanceS_PlayerCamera->SetEnabled(false);
    TaskQueueInterface_pInstance->QueueShow1stPerson(true);
    TaskQueueInterface_pInstance->QueueCullPlayerGeometry(true, true);
    SendHUDMessage::SetForceShowMeter(static_cast<HUDMeterType>(4), true);
    SendHUDMessage::SetForceShowMeter(static_cast<HUDMeterType>(0), true);
    SendHUDMessage::SetForceShowMeter(static_cast<HUDMeterType>(2), true);
    SendHUDMessage::SetForceShowMeter(static_cast<HUDMeterType>(1), true);
    pPlayer_2->flags &= ~1;
    pPlayer_2->flags &= ~2;
    {
      Actor *player = pPlayer_2;
      float mult = fVATSTimeMultTargetSelect_uValue_str;
      ActorValueInfo &info =
          *BSTSingletonImplicit<ActorValue>::QInstance().pAP_RATE_MULT;
      player->values.SetBaseActorValue(info, mult * 100.0f);
    }
    BSTSingletonSDMBase_pinstanceS_PlayerControls->bAutoMove = false;
    if (((pPlayer_2->state.weaponFlags >> 1) & 7) != 3)
      pPlayer_2->Draw(true);
    break;
  case CommitTargets: {
    BSTSingletonSDMBase_pinstanceS_PlayerControls->ForceReleaseHeldStateHandlers();
    pPlayer_2->StopAttack(BGSEquipIndex_INVALID);
    ProcessLists *lists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    for (unsigned i = 0; i < lists->HighActorHandleArray.size; ++i) {
      BSPointerHandleSmartPointer<Actor> actor(
          static_cast<ActorHandle *>(lists->HighActorHandleArray.data)[i]);
      if (actor.ptr)
        ActorSounds::StopAllLoopingFireSounds(*actor.ptr);
    }
    UIUtils::KillScreenEffects();
    break;
  }
  case RestoreFirstPerson:
    TaskQueueInterface_pInstance->QueueShow1stPerson(!bCullFirstPerson);
    break;
  case ExitTargeting:
    if (ScreenSplatter_spRoot)
      ScreenSplatter_spRoot->methods->SetAppCulled(ScreenSplatter_spRoot, bCullBloodSplatter);
    BSTSingletonSDMBase_pinstanceS_PlayerCamera->SetEnabled(true);
    BSTSingletonSDMBase_pinstanceS_PlayerCamera->bAdjustFOV = true;
    BSTSingletonSDMBase_pinstanceS_PlayerCamera->fWorldFOV = fWorldFOV;
    SendHUDMessage::SetForceShowMeter(static_cast<HUDMeterType>(4), false);
    SendHUDMessage::SetForceShowMeter(static_cast<HUDMeterType>(0), false);
    SendHUDMessage::SetForceShowMeter(static_cast<HUDMeterType>(2), false);
    SendHUDMessage::SetForceShowMeter(static_cast<HUDMeterType>(1), false);
    pPlayer_2->flags |= 1;
    pPlayer_2->flags |= 2;
    pPlayer_2->state.methods->SetInIronSightsImpl(&pPlayer_2->state,
                                                      false);
    {
      Actor *player = pPlayer_2;
      ActorValueInfo &info =
          *BSTSingletonImplicit<ActorValue>::QInstance().pAP_RATE_MULT;
      player->values.SetBaseActorValue(info, fActionPointRestoreMult);
    }
    break;
  }
}
}   // namespace ns_VATSMenuPrivate_GameState_ChangeState

// @f4 0x140bd8680
namespace ns_VATSMenuPrivate_VatsMenuObj_SelectPart {
class NiAVObject;
class TaskQueueInterface;
class VatsEffectTarget;

// src: PC_PDB_2019 NiPointer<T>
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

    NiPointer& operator=(const NiPointer& arPtr)
    {
        T* pOld = m_pObject;
        T* pNew = arPtr.m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 NiAVObject
class NiAVObject : public NiRefObject
{
};

// src: PC_PDB_2019 TESObjectREFR (TESForm at +0x0, BSHandleRefObject at +0x20; slot 140 at +0x460 is Get3D)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460); src: PC_PDB_2019 0x140405e50
};

// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

// src: PC_PDB_2019 TaskQueueInterface
class TaskQueueInterface
{
public:
    void QueueVATSEffectDisable();   // 0x140d5e2c0
    void QueueVATSEffectHighlight(const BSTSmartPointer<VatsEffectTarget>& aspTarget, const NiPointer<NiAVObject>& asp3D);   // 0x140d5e100
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // TaskQueueInterface::pInstance

namespace UIUtils
{
    void PlayMenuSound(const char* apSoundName);   // 0x1412be320
}

// Scaleform::GFx::Value::ObjectInterface::ObjectRelease (0x1420b9c80); ObjectInterface is forward-declared in Scaleform_GFx_Value.h
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Scaleform::GFx::Value::ObjectInterface* apThis, Scaleform::GFx::Value* apVal, void* apObj);

// src: PC_PDB_2019 BSGFxObject
class BSGFxObject : public Scaleform::GFx::Value
{
public:
    bool Invoke(const char* apName, Scaleform::GFx::Value* apResult, const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);   // 0x1420f0a60
};

// src: PC_PDB_2019 BSTArray<T, BSTArrayHeapAllocator> and BSTSmallArray<T, N>
namespace VATSMenuContainers
{
    template <class T>
    class HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    public:
        T& operator[](unsigned int auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    };

    template <class T, unsigned int N>
    class SmallArray
    {
    public:
        T* QBuffer() { return (uiCapacity & 0x80000000) ? reinterpret_cast<T*>(&pHeapBuffer) : pHeapBuffer; }
        T& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }

        unsigned int uiCapacity;    // 0x00
        union
        {
            T* pHeapBuffer;         // 0x08
            char cLocalBuffer[N * sizeof(T)];
        };
        unsigned int size;          // 0x08 + N * sizeof(T)
    };
}

namespace VATSMenuPrivate
{
    // src: PC_PDB_2019 VATSMenuPrivate::TargetHeading
    struct TargetHeading
    {
        unsigned int uiTargetIndex;   // 0x00
        float fHeading;               // 0x04
    };

    // src: PC_PDB_2019 VATSMenuPrivate::PartInfo (0x38 bytes)
    struct PartInfo
    {
        void* pPart;                                          // 0x00
        NiPointer<NiAVObject> spPartObj;                      // 0x08
        BSTSmartPointer<VatsEffectTarget> spVatsEffectTarget; // 0x10
        unsigned int OcclusionResults[2];                     // 0x18
        void* hPartRaycast;                                   // 0x20
        float fPercentVisible;                                // 0x28
        float fChanceToHit;                                   // 0x2c
        float fChanceToHitMod;                                // 0x30
        bool bChanceUIDirty;                                  // 0x34
    };

    // src: PC_PDB_2019 VATSMenuPrivate::VatsMenuObj (fields read by SelectPart and GetCurrentTarget)
    class VatsMenuObj
    {
    public:
        // src: PC_PDB_2019 VATSMenuPrivate::VatsMenuObj::FXPartInfo
        class FXPartInfo
        {
        public:
            void SetSelected(bool abSelected);   // 0x140be87a0
        };

        virtual ~VatsMenuObj();

        void SelectPart(unsigned int auiPartIndex);

    private:
        bool GetCurrentTarget(NiPointer<TESObjectREFR>& arspTarget);   // 0x140bdb7a0
        void RefreshActions(bool abUpdate);                            // 0x140bdd3e0

    public:
        BSGFxObject kRootObject;                                             // 0x008 (BSGFxShaderFXTarget subobject)
        unsigned char kBaseAndCameraStorage[0x220 - 0x28];                   // 0x028..0x220
        VATSMenuContainers::HeapArray<NiPointer<TESObjectREFR> > TargetsA;   // 0x220
        VATSMenuContainers::HeapArray<TargetHeading> TargetsByHeadingA;      // 0x238
        unsigned char kBodyPartTargetableA[0x280 - 0x250];                   // 0x250..0x280
        VATSMenuContainers::SmallArray<FXPartInfo*, 16> FXPartsA;            // 0x280 (size at 0x308)
        VATSMenuContainers::SmallArray<PartInfo, 16> TargetBodyPartsA;       // 0x310 (size at 0x698)
        unsigned char kQueuedActions[0x1230 - 0x6a0];                        // 0x6a0..0x1230
        unsigned int uiHeadingTargetIndex;                                   // 0x1230
        unsigned int uiSelectedPartIndex;                                    // 0x1234
        unsigned char kStateAndTimers[0x15ce - 0x1238];                      // 0x1238..0x15ce
        bool bCameraFocusedOnPart;                                           // 0x15ce
    };

    static inline bool IsManagedGFxValue(const Scaleform::GFx::Value& arVal)
    {
        return (arVal.Type & Scaleform::GFx::Value::VTC_ManagedBit) != 0;
    }

    // src: PC_PDB_2019 0x140bd8680
    void VatsMenuObj::SelectPart(unsigned int auiPartIndex)
    {
        NiPointer<TESObjectREFR> spcurrentTarget;
        NiPointer<NiAVObject> sptarget3D;
        if (GetCurrentTarget(spcurrentTarget))
            sptarget3D = spcurrentTarget->Get3D();

        bCameraFocusedOnPart = false;
        if (auiPartIndex < TargetBodyPartsA.size && uiSelectedPartIndex != auiPartIndex)
        {
            TaskQueueInterface_pInstance->QueueVATSEffectDisable();
            if (uiSelectedPartIndex < FXPartsA.size)
                FXPartsA[uiSelectedPartIndex]->SetSelected(false);
            uiSelectedPartIndex = auiPartIndex;
            if (auiPartIndex < FXPartsA.size)
                FXPartsA[auiPartIndex]->SetSelected(true);
            TaskQueueInterface_pInstance->QueueVATSEffectHighlight(TargetBodyPartsA[uiSelectedPartIndex].spVatsEffectTarget, sptarget3D);
            UIUtils::PlayMenuSound("UIVATSSelectPart");
            RefreshActions(true);

            Scaleform::GFx::Value selectedPartIndex;
            selectedPartIndex.pObjectInterface = 0;
            selectedPartIndex.Type = Scaleform::GFx::Value::VT_UInt;
            selectedPartIndex.mValue.UIValue = uiSelectedPartIndex;
            kRootObject.Invoke("SetSelectedPart", 0, &selectedPartIndex, 1);
            if (IsManagedGFxValue(selectedPartIndex))
            {
                Scaleform_GFx_Value_ObjectInterface_ObjectRelease(selectedPartIndex.pObjectInterface, &selectedPartIndex, selectedPartIndex.mValue.pData);
                selectedPartIndex.pObjectInterface = 0;
            }
            selectedPartIndex.Type = Scaleform::GFx::Value::VT_Undefined;
        }
    }

    // src: PC_PDB_2019 0x140bdb7a0
    // @f4-second-body 0x140bdb7a0
    bool VatsMenuObj::GetCurrentTarget(NiPointer<TESObjectREFR>& arspTarget)
    {
        if (uiHeadingTargetIndex < TargetsByHeadingA.size)
            arspTarget = TargetsA[TargetsByHeadingA[uiHeadingTargetIndex].uiTargetIndex];
        else
            arspTarget = 0;
        return arspTarget != 0;
    }
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_SelectPart

// @f4 0x140bda7e0
namespace ns_VATSMenuPrivate_VatsMenuObj_CollectTargetableParts {
class NiAVObject : public NiRefObject {};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &other) {
    T *object = other.m_pObject;
    if (object)
      object->IncRefCount();
    m_pObject = object;
  }
  void Release(T *object) {
    if (object)
      object->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &other) {
    T *old = m_pObject;
    T *next = other.m_pObject;
    if (old != next) {
      if (next)
        next->IncRefCount();
      m_pObject = next;
      Release(old);
    }
    return *this;
  }
  ~NiPointer() { Release(m_pObject); }
  operator T *() const { return m_pObject; }
};

class BGSKeyword;
extern BGSKeyword *VATSRestrictedTarget_DO_pForm;
// The keyword subobject takes a keyword and a context in its second virtual slot.
class KeywordInterface {
public:
  virtual ~KeywordInterface();
  virtual bool HasKeyword(BGSKeyword *, void *);
};
// The reference returns its scene object through virtual slot 140.
static inline NiAVObject *Get3D(TESObjectREFR *ref) {
  typedef NiAVObject *(*Getter)(TESObjectREFR *);
  return (*reinterpret_cast<Getter **>(ref))[140](ref);
}
class BGSBodyPart;
class BGSBodyPartData {
public:
  template <class F> void ForEachPart(const F &);
};
extern BGSBodyPartData *Actor_GetBodyPartData(const Actor *self);
namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    bool RemoveElements(void *, unsigned, int);
    void ObjectRelease(Value *, void *);
  };
  ObjectInterface *pObjectInterface;
  unsigned type;
  void *pData;
  unsigned __int64 dataAux;
  Value() : pObjectInterface(0), type(0) {}
  bool HasFlag(unsigned bit) const { return (type >> bit) & 1; }
  ~Value() {
    if (HasFlag(6))
      pObjectInterface->ObjectRelease(this, pData);
  }
};
} // namespace GFx
} // namespace Scaleform
class BSGFxObject;
// The call passes the address of the local array value.
extern bool BSGFxObject_GetMember_Scaleform(BSGFxObject *, const char *, Scaleform::GFx::Value *);
class VatsEffectTarget {
public:
  long refCount;
  char targetData[0xa8 - 4];
  VatsEffectTarget(NiAVObject *);
  ~VatsEffectTarget();
  void AddTargetObject(const NiPointer<NiAVObject> &);
  long IncRef() { return _InterlockedIncrement(&refCount); }
  long DecRef() { return _InterlockedDecrement(&refCount); }
  static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
  static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  __forceinline BSTSmartPointer(T *p) : ptr(p) {
    if (ptr)
      ptr->IncRef();
  }
  __forceinline ~BSTSmartPointer() {
    if (ptr && ptr->DecRef() == 0)
      delete ptr;
  }
  __forceinline BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (rhs.ptr != ptr) {
      T *old = ptr;
      if (rhs.ptr)
        rhs.ptr->IncRef();
      ptr = rhs.ptr;
      if (old && old->DecRef() == 0)
        delete old;
    }
    return *this;
  }
  T *operator->() const { return ptr; }
};

template <int N> class BSTSmallArrayHeapAllocator {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heapStorage;
    unsigned char localStorage[N];
  };
  void *QBuffer() { return local ? (void *)localStorage : heapStorage; }
};

template <class T> inline T *ArrayData(BSTArray<T, BSTArrayHeapAllocator> &array) {
  return static_cast<T *>(array.data);
}

namespace VATSMenuPrivate {
struct TargetHeading {
  unsigned index;
  float heading;
};

struct PartInfo {
  const BGSBodyPart *pPart;
  NiPointer<NiAVObject> spPartObj;
  BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> spVatsEffectTarget;
  char displayState[0x38 - 0x18];
};
class FXPartInfo {
public:
  virtual ~FXPartInfo();
};
typedef BSTArray<PartInfo, BSTSmallArrayHeapAllocator<896>> PartArray;
class VatsMenuObj {
  char displayBase[8];

public:
  char displayObject[0x220 - 8];
  BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> TargetsA;
  BSTArray<TargetHeading, BSTArrayHeapAllocator> TargetsByHeadingA;
  char headingState[0x280 - 0x250];
  BSTArray<FXPartInfo *, BSTSmallArrayHeapAllocator<128>> FXPartsA;
  PartArray TargetBodyPartsA;
  char QueuedActions[0x1230 - 0x6a0];
  unsigned uiHeadingTargetIndex;
  unsigned uiSelectedPartIndex;
  char shaderState[0x15ac - 0x1238];
  float fPartChanceUpdateTimer;
  char timers[0x15cf - 0x15b0];
  bool bMeleeAttacking;

private:
  void CollectTargetableParts();
};
} // namespace VATSMenuPrivate
using namespace VATSMenuPrivate;
struct lambda_eef387d645cbda73c6cac67e00eaf5b4 {
  VatsMenuObj *menu;
  const bool &brestricted;
  Actor *&ptargetActor;
  NiPointer<NiAVObject> &sptarget3D;
  bool operator()(const BGSBodyPart &) const;
};
extern BGSBodyPart *BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(const BGSBodyPartData *, int);
extern void BSTArray_DestructItems_PartInfo(PartArray *, unsigned, unsigned);
// The array receives a null part and a copy of the scene pointer by value.
extern unsigned BSTArray_Add_PartInfo_896(PartArray *, decltype(nullptr), NiPointer<NiAVObject>);
extern float fVATSPartChanceUpdateSec_uValue_str;
extern const char str_PartInfos[];
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 66; }
  ~MemoryContext() { etMemContextS = previous; }
};

// The menu object precedes the output reference in the member call.
// @f4-second-body 0x140bdb7a0
bool VATSMenuPrivate_VatsMenuObj_GetCurrentTarget(VATSMenuPrivate::VatsMenuObj *self, NiPointer<TESObjectREFR> &aspTarget) {
  if (self->uiHeadingTargetIndex < self->TargetsByHeadingA.size) {
    unsigned index = ArrayData(self->TargetsByHeadingA)[self->uiHeadingTargetIndex].index;
    aspTarget = ArrayData(self->TargetsA)[index];
  } else if (aspTarget.m_pObject) {
    TESObjectREFR *old = aspTarget.m_pObject;
    aspTarget.m_pObject = nullptr;
    aspTarget.Release(old);
  }
  return aspTarget != nullptr;
}

// src: PC_PDB_2019 0x140bda7e0
void VatsMenuObj::CollectTargetableParts() {
  MemoryContext context;
  Scaleform::GFx::Value gfxpartInfosA;
  BSGFxObject_GetMember_Scaleform(reinterpret_cast<BSGFxObject *>(displayObject), str_PartInfos, &gfxpartInfosA);
  gfxpartInfosA.pObjectInterface->RemoveElements(gfxpartInfosA.pData, 0, -1);
  if (FXPartsA.QBuffer()) {
    unsigned count = FXPartsA.size;
    FXPartInfo **it = static_cast<FXPartInfo **>(FXPartsA.QBuffer());
    if (count) {
      size_t n = count;
      do {
        delete *it;
        ++it;
      } while (--n);
    }
    FXPartsA.size = 0;
  }
  uiSelectedPartIndex = ~0u;
  fPartChanceUpdateTimer = fVATSPartChanceUpdateSec_uValue_str;
  auto &targetParts = TargetBodyPartsA;
  if (targetParts.QBuffer()) {
    BSTArray_DestructItems_PartInfo(&targetParts, 0, targetParts.size);
    targetParts.size = 0;
  }
  NiPointer<TESObjectREFR> sptarget;
  if (VATSMenuPrivate_VatsMenuObj_GetCurrentTarget(this, sptarget)) {
    Actor *ptargetActor =
        sptarget.m_pObject->cFormType == 65 ? static_cast<Actor *>(sptarget.m_pObject) : 0;
    BGSBodyPartData *parts = ptargetActor ? Actor_GetBodyPartData(ptargetActor) : 0;
    NiPointer<NiAVObject> sptarget3D(Get3D(sptarget));
    if (sptarget3D.m_pObject) {
      if (parts) {
        bool brestricted =
            reinterpret_cast<KeywordInterface *>(static_cast<IKeywordFormBase *>(sptarget.m_pObject))
                ->HasKeyword(VATSRestrictedTarget_DO_pForm, 0);
        lambda_eef387d645cbda73c6cac67e00eaf5b4 collector = {this, brestricted, ptargetActor,
                                                             sptarget3D};
        if (bMeleeAttacking) {
          if (BGSBodyPart *part = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(parts, 1))
            collector(*part);
        }
        parts->ForEachPart(collector);
      } else {
        unsigned index = BSTArray_Add_PartInfo_896(&targetParts, nullptr, sptarget3D);
        BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> effect(
            new VatsEffectTarget(0));
        effect->AddTargetObject(sptarget3D);
        static_cast<PartInfo *>(targetParts.QBuffer())[index].spVatsEffectTarget = effect;
      }
    }
  }
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_CollectTargetableParts

// @f4 0x140bdabc0
namespace ns_VATSMenuPrivate_VatsMenuObj_FindNewPartSelection {
// src: PC_PDB_2019 0x140bdabc0

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

namespace VATSMenuPrivate {

class VatsMenuObj {
public:
    enum ArrayIterDirection { kForward = 0, kBackward = 1 };

    unsigned int FindNewPartSelection(ArrayIterDirection aeIterDir);

private:
    bool GetCurrentTarget(NiPointer<TESObjectREFR>& arspTarget);

    uint8_t unk0000[0x698];
    unsigned int uiPartCount;
    uint8_t unk069c[0x1234 - 0x069c];
    int iSelectedPart;
};

// Wraps an index into [0, count).
inline int WrapIndex(int aiIndex, int aiCount)
{
    if (aiCount > 0) {
        if (aiIndex < 0)
            aiIndex = aiCount - (-1 - aiIndex) % aiCount - 1;
        else if (aiIndex >= aiCount)
            aiIndex = aiIndex % aiCount;
    }
    return aiIndex;
}

// The next body part to select from the current one in the given direction (-1 when there is no target).
unsigned int VatsMenuObj::FindNewPartSelection(ArrayIterDirection aeIterDir)
{
    unsigned int uiNewPart = 0xffffffff;
    NiPointer<TESObjectREFR> spTarget;
    GetCurrentTarget(spTarget);
    if (spTarget && uiPartCount) {
        int iStep = aeIterDir == kForward ? 1 : -1;
        for (unsigned int i = 1; i < uiPartCount && uiNewPart == 0xffffffff; ++i)
            uiNewPart = WrapIndex(iSelectedPart + iStep * (int)i, (int)uiPartCount);
        return uiNewPart;
    }
    return 0xffffffff;
}

}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_FindNewPartSelection

// @f4 0x140bde050
namespace ns_VATSMenuPrivate_VatsMenuObj_RefreshActionPointMeter {
struct BSFixedString {
  const char *data;
  BSFixedString(const char *);
};
struct UIMessage {
  virtual ~UIMessage();
  unsigned char messageFields[16];

protected:
  UIMessage();
};
struct HUDDataBase : UIMessage {
  BSFixedString name;
  unsigned type;
  HUDDataBase() : name(0), type(2) {}
  virtual ~HUDDataBase();
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_64_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[];
template <class T, unsigned N> struct SmallArray {
  unsigned capacity;
  union {
    T *heap;
    unsigned __int64 alignment;
    char storage[sizeof(T) * N];
  } buffer;
  BSTArrayBase count;
  SmallArray() {
    capacity = 0x80000000;
    BSTArrayBase_ctor(&count);
  }
  __forceinline T *data() {
    return capacity & 0x80000000 ? reinterpret_cast<T *>(buffer.storage)
                                 : buffer.heap;
  }
  __forceinline unsigned PushBack(const T &cost) {
    struct AllocatorFunctor {
      void *table, *allocator;
    } f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_64_vftable, this};
    unsigned index = this->count.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        this->capacity & 0x7fffffff, sizeof(T));
    f.table = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u)
      new (this->data() + index) T(cost);
    return index;
  }
};
struct HUDActionPointData : HUDDataBase {
  SmallArray<float, 16> SegmentWidths;
  HUDActionPointData() {}
  virtual ~HUDActionPointData();
};
class ActorValueInfo;
struct ActorValueOwner {
  virtual ~ActorValueOwner();
  virtual float current(const ActorValueInfo &);
  virtual float maximum(const ActorValueInfo &);
};
class Actor {
public:
  char actorBases[0x58];
  ActorValueOwner values;
};
class MemoryManager;
class UIMessageQueue;
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern __declspec(thread) unsigned etMemContextS;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern Actor *pPlayer_2;
extern const ActorValueInfo &Actor_GetActionCostActorValue(const Actor *);
struct VATS {
  char state[0x2c8];
  bool canAttack;
};
extern VATS *BSTSingletonSDMBase_pinstanceS_FavoritesManager;
extern float fVATSAPCostStimpak_uValue_str;
extern UIMessageQueue *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern const BSFixedString &InterfaceStrings_QHUDMenu();
extern void UIMessageQueue_AddMessage_HUDActionPointData(UIMessageQueue *, const BSFixedString &, int, void *);
namespace VATSMenuPrivate {
struct ActionInfo {
  char target[0x24];
  float cost;
  char actionFields[0x10];
};
class VatsMenuObj {
  char menuFields[0x6a0];
  SmallArray<SmallArray<ActionInfo, 3>, 16> QueuedActions;
  unsigned uiHeadingTargetIndex, uiSelectedPartIndex, eStateIndex;
  void RefreshActionPointMeter();
};
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x42; }
  ~MemoryContext() { etMemContextS = previous; }
};
// src: PC_PDB_2019 0x140bde050
void VatsMenuObj::RefreshActionPointMeter() {
  MemoryContext context;
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  void *storage =
      MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                    sizeof(HUDActionPointData), 0, false);
  HUDActionPointData *phudData = storage ? new (storage) HUDActionPointData : 0;
  HUDActionPointData *message = phudData;
  Actor *player = pPlayer_2;
  float maxAP = player->values.maximum(Actor_GetActionCostActorValue(player));
  player = pPlayer_2;
  float ap = player->values.current(Actor_GetActionCostActorValue(player));
  if (maxAP > 0) {
    if (eStateIndex != 5) {
      for (unsigned i = 0; i < QueuedActions.count.size; ++i) {
        SmallArray<ActionInfo, 3> &actions = QueuedActions.data()[i];
        for (unsigned j = 0; j < actions.count.size; ++j) {
          float width = actions.data()[j].cost * (1.0f / maxAP);
          if (message->SegmentWidths.count.size < 16)
            message->SegmentWidths.PushBack(width);
          ap -= actions.data()[j].cost;
        }
      }
    }
    BSTSingletonSDMBase_pinstanceS_FavoritesManager->canAttack = ap > fVATSAPCostStimpak_uValue_str;
  }
  UIMessageQueue *queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
  UIMessageQueue_AddMessage_HUDActionPointData(queue, InterfaceStrings_QHUDMenu(), 0, &phudData);
  delete phudData;
}
} // namespace VATSMenuPrivate
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_RefreshActionPointMeter

// @f4 0x140bde6e0
namespace ns_VATSMenu_lambda_d574a3c9_operator_call {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;
class ExtraDataList;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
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

    T* m_pObject;
};

class TESForm
{
public:
    // Placeholders for virtual slots this function does not use (keep the slot offsets).
    virtual void Unused000(), Unused008(), Unused010(), Unused018(), Unused020(), Unused028();
    virtual void Unused030(), Unused038(), Unused040(), Unused048(), Unused050(), Unused058();
    virtual void Unused060(), Unused068(), Unused070(), Unused078(), Unused080(), Unused088();
    virtual void Unused090(), Unused098(), Unused0A0(), Unused0A8(), Unused0B0(), Unused0B8();
    virtual void Unused0C0(), Unused0C8(), Unused0D0(), Unused0D8(), Unused0E0(), Unused0E8();
    virtual void Unused0F0(), Unused0F8(), Unused100(), Unused108(), Unused110(), Unused118();
    virtual void Unused120(), Unused128(), Unused130(), Unused138(), Unused140(), Unused148();
    virtual void Unused150(), Unused158(), Unused160(), Unused168(), Unused170(), Unused178();
    virtual void Unused180(), Unused188(), Unused190(), Unused198(), Unused1A0(), Unused1A8();
    virtual void Unused1B0(), Unused1B8(), Unused1C0(), Unused1C8(), Unused1D0(), Unused1D8();
    virtual void Unused1E0(), Unused1E8(), Unused1F0(), Unused1F8(), Unused200(), Unused208();
    virtual void Unused210(), Unused218(), Unused220(), Unused228(), Unused230(), Unused238();
    virtual void Unused240(), Unused248();

    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // Placeholders for the TESObjectREFR virtual slots before IsDead (keep the slot offsets).
    virtual void Unused250(), Unused258(), Unused260(), Unused268(), Unused270(), Unused278();
    virtual void Unused280(), Unused288(), Unused290(), Unused298(), Unused2A0(), Unused2A8();
    virtual void Unused2B0(), Unused2B8(), Unused2C0(), Unused2C8(), Unused2D0(), Unused2D8();
    virtual void Unused2E0(), Unused2E8(), Unused2F0(), Unused2F8(), Unused300(), Unused308();
    virtual void Unused310(), Unused318(), Unused320(), Unused328(), Unused330(), Unused338();
    virtual void Unused340(), Unused348(), Unused350(), Unused358(), Unused360(), Unused368();
    virtual void Unused370(), Unused378(), Unused380(), Unused388(), Unused390(), Unused398();
    virtual void Unused3A0(), Unused3A8(), Unused3B0(), Unused3B8(), Unused3C0(), Unused3C8();
    virtual void Unused3D0(), Unused3D8(), Unused3E0(), Unused3E8(), Unused3F0(), Unused3F8();
    virtual void Unused400(), Unused408(), Unused410(), Unused418(), Unused420(), Unused428();
    virtual void Unused430(), Unused438(), Unused440(), Unused448(), Unused450(), Unused458();
    virtual void Unused460(), Unused468(), Unused470(), Unused478(), Unused480(), Unused488();
    virtual void Unused490(), Unused498(), Unused4A0(), Unused4A8(), Unused4B0(), Unused4B8();
    virtual void Unused4C0(), Unused4C8(), Unused4D0(), Unused4D8(), Unused4E0(), Unused4E8();
    virtual void Unused4F0(), Unused4F8(), Unused500(), Unused508(), Unused510(), Unused518();
    virtual void Unused520(), Unused528(), Unused530(), Unused538(), Unused540(), Unused548();
    virtual void Unused550(), Unused558(), Unused560(), Unused568(), Unused570(), Unused578();
    virtual void Unused580(), Unused588(), Unused590(), Unused598(), Unused5A0(), Unused5A8();
    virtual void Unused5B0(), Unused5B8(), Unused5C0(), Unused5C8(), Unused5D0(), Unused5D8();
    virtual void Unused5E0(), Unused5E8(), Unused5F0(), Unused5F8();
    virtual bool IsDead(bool abNotEssential) const;   // +0x600
};

// One slot of the global reference handle table (names are guesses).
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


class VATSCommand
{
public:
    uint32_t uiUnknown0;                  // meaning unknown
    uint32_t uiAction;                    // +0x04
    BSPointerHandle<TESObjectREFR> hTarget;   // +0x08
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class VATS
{
public:
    static bool IsValidForCritical(const VATSCommand& arCommand);   // 0x140fe0300
};

bool ActionPoints_IsAttackAction(unsigned int auiAction);   // ActionPoints::IsMeleeAttackAction

namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct lambda_d574a3c9249452263a2d7de9a7e87a4f
{
    bool* pbValidForCritical;
    int* piMeleeNotDead;
    int* piCount;

    BSContainer::ForEachResult operator()(const BSTSmartPointer<VATSCommand>& aspCommand) const;
};

// src: PC_PDB_2019 0x140bde6e0
BSContainer::ForEachResult lambda_d574a3c9249452263a2d7de9a7e87a4f::operator()(const BSTSmartPointer<VATSCommand>& aspCommand) const
{
    if (!*pbValidForCritical)
        *pbValidForCritical = VATS::IsValidForCritical(*aspCommand.pPtr);
    if (ActionPoints_IsAttackAction(aspCommand.pPtr->uiAction))
    {
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aspCommand.pPtr->hTarget, sptarget);
        if (sptarget && !sptarget->IsDead(false))
            ++*piMeleeNotDead;
    }
    ++*piCount;
    return BSContainer::kContinue;
}
}   // namespace ns_VATSMenu_lambda_d574a3c9_operator_call

// @f4 0x140be0710
namespace ns_UIMessageQueue_AddMessage_HUDActionPointData {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapData;
        char localData[Size];
    };
};

struct Object {
    virtual ~Object();
};

struct SmallArray {
    BSTSmallArrayHeapAllocator<512> allocator;
    BSTArrayBase base;
};

struct Container {
    char field_000[8];
    SmallArray array;
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, int spin);
void UIMessage_SetMenuAndType(Object* object, void* source, int count);

struct SpinLockGuard {
    BSSpinLock* lock;
    SpinLockGuard(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Hands an object to a helper, then appends it to the container's array under the lock.
void UIMessageQueue_AddMessage_HUDActionPointData(Container* self, void* source, int count, Object** objectSlot)
{
    SpinLockGuard guard(&self->lock);
    UIMessage_SetMenuAndType(*objectSlot, source, count);
    Object* object = *objectSlot;
    *objectSlot = 0;
    SmallArray* array = &self->array;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    Object** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<Object**>(&array->allocator.localData) : static_cast<Object**>(array->allocator.heapData);
    Object** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
}   // namespace ns_UIMessageQueue_AddMessage_HUDActionPointData

// @f4 0x140be0af0
namespace ns_BSTArray_ConditionalRemove_BSTSmallArray {
struct Element
{
    uint8_t data[0xb8];
};

struct Iterator
{
    Iterator(Element* p) : ptr(p) {}
    ~Iterator() {}
    bool operator!=(const Iterator& other) const { return ptr != other.ptr; }

    Element* ptr;
};

struct Visitor;

int VATSMenu_lambda_4f0f5ded_operator_call(Visitor* visitor, Element* element, bool* remove);

// Small array with inline storage (flag bit 31 of the first word), 0xB8-byte elements.
struct ElementArray
{
    Element* Data() { return (capacityAndFlags & 0x80000000) ? storage.local : storage.heap; }
    Element* data()
    {
        if (capacityAndFlags & 0x80000000)
            return storage.local;
        return storage.heap;
    }
    Iterator begin() { return Iterator(size == 0 ? 0 : data()); }
    Iterator end() { return Iterator(size == 0 ? 0 : data() + size); }

    void BSTArray_Remove_BSTSmallArray(uint32_t index, uint32_t count);
    void BSTArray_RemoveFast_BSTSmallArray(uint32_t index, uint32_t count);
    void BSTArray_ConditionalRemove_BSTSmallArray(Visitor* visitor, bool keepOrder);

    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        Element* heap;
        Element local[16];
    } storage;                          // 0x08
    uint32_t size;                      // 0xB88
};

void ElementArray::BSTArray_ConditionalRemove_BSTSmallArray(Visitor* visitor, bool keepOrder)
{
    Iterator it = begin();
    int result = 1;
    while (it != end() && result == 1)
    {
        bool remove = false;
        result = VATSMenu_lambda_4f0f5ded_operator_call(visitor, it.ptr, &remove);
        if (remove)
        {
            int64_t offset;
            if (keepOrder)
            {
                offset = it.ptr - ((capacityAndFlags & 0x80000000) ? storage.local : storage.heap);
                BSTArray_RemoveFast_BSTSmallArray((uint32_t)offset, 1);
            }
            else
            {
                offset = it.ptr - ((capacityAndFlags & 0x80000000) ? storage.local : storage.heap);
                BSTArray_Remove_BSTSmallArray((uint32_t)offset, 1);
            }
            it = Iterator(size == 0 ? 0 : ((capacityAndFlags & 0x80000000) ? storage.local : storage.heap) + (uint32_t)offset);
        }
        else
            ++it.ptr;
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_BSTSmallArray

// @f4 0x140be17c0
namespace ns_BSTArray_ForEach_lambda_2136b742 {
struct Element
{
    uint8_t data[0x38];
};

struct Iterator
{
    Iterator(Element* p) : ptr(p) {}
    ~Iterator() {}
    bool operator!=(const Iterator& other) const { return ptr != other.ptr; }

    Element* ptr;
};

extern void* BSTSingletonSDMBase_pinstanceS_VATS;
void VATS_RemoveLastCommand(void* object) throw();

// Small array with inline storage (flag bit 31 of the first word), 0x38-byte elements.
struct ElementArray
{
    Element* data()
    {
        if (capacityAndFlags & 0x80000000)
            return storage.local;
        return storage.heap;
    }
    Iterator begin() { return Iterator(size == 0 ? 0 : data()); }
    Iterator end() { return Iterator(size == 0 ? 0 : data() + size); }

    int BSTArray_ForEach_lambda_2136b742();

    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        Element* heap;
        Element local[3];
    } storage;                          // 0x08
    uint32_t size;                      // 0xB0
};

int ElementArray::BSTArray_ForEach_lambda_2136b742()
{
    Iterator it = begin();
    Iterator last = end();
    for (; it != last; ++it.ptr)
        VATS_RemoveLastCommand(BSTSingletonSDMBase_pinstanceS_VATS);
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_2136b742

// @f4 0x140be21c0
namespace ns_Projectile_Manager_ForEachProjectile_lambda_0e8115cd {
// Projectile_Manager_ForEachProjectile_lambda_0e8115cd: appends an item to up to three lists while holding the
// object's spin lock.

struct ItemList {
    void* data[3];
};

struct ItemContainer {
    void* vftable;
    ItemList list1;
    ItemList list2;
    ItemList list3;
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTArray_ForEach_lambda_95bba1a9(ItemList* list, void** item);

struct LockGuard {
    BSSpinLock* lock;

    explicit LockGuard(BSSpinLock* value) : lock(value) {
        BSSpinLock_Lock(lock, 0);
    }

    ~LockGuard() {
        if (lock) {
            lock->Unlock();
        }
    }
};

void Projectile_Manager_ForEachProjectile_lambda_0e8115cd(ItemContainer* self, void* item, bool flag1, bool flag2, bool flag3) {
    LockGuard guard(&self->lock);

    void* value = item;

    if (flag1) {
        BSTArray_ForEach_lambda_95bba1a9(&self->list1, &value);
    }
    if (flag2) {
        BSTArray_ForEach_lambda_95bba1a9(&self->list2, &value);
    }
    if (flag3) {
        BSTArray_ForEach_lambda_95bba1a9(&self->list3, &value);
    }
}
}   // namespace ns_Projectile_Manager_ForEachProjectile_lambda_0e8115cd

// @f4 0x140be2260
namespace ns_Projectile_Manager_ForEachProjectile_lambda_e70009a0 {
// Projectile_Manager_ForEachProjectile_lambda_e70009a0: appends an item to up to three lists while holding the
// object's spin lock.

struct ItemList {
    void* data[3];
};

struct ItemContainer {
    void* vftable;
    ItemList list1;
    ItemList list2;
    ItemList list3;
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTArray_ForEach_lambda_2022b34b(ItemList* list, void** item);

struct LockGuard {
    BSSpinLock* lock;

    explicit LockGuard(BSSpinLock* value) : lock(value) {
        BSSpinLock_Lock(lock, 0);
    }

    ~LockGuard() {
        if (lock) {
            lock->Unlock();
        }
    }
};

void Projectile_Manager_ForEachProjectile_lambda_e70009a0(ItemContainer* self, void* item, bool flag1, bool flag2, bool flag3) {
    LockGuard guard(&self->lock);

    void* value = item;

    if (flag1) {
        BSTArray_ForEach_lambda_2022b34b(&self->list1, &value);
    }
    if (flag2) {
        BSTArray_ForEach_lambda_2022b34b(&self->list2, &value);
    }
    if (flag3) {
        BSTArray_ForEach_lambda_2022b34b(&self->list3, &value);
    }
}
}   // namespace ns_Projectile_Manager_ForEachProjectile_lambda_e70009a0

// @f4 0x140be2440
namespace ns_ProcessLists_ForHighProcessArray_lambda_ad3e34fb {
class HandleManager;

namespace ActorSounds {
    void StopAllLoopingFireSounds(const Actor& aActor);
}

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;


template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject) apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

struct BSHandleEntry {
    unsigned int uiHandleInfo;
    unsigned int pad04;
    BSHandleRefObject* pObject;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
template <>
inline bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
    const ActorHandle& arHandle,
    NiPointer<Actor>& arSmartPointer)
{
    unsigned int uiHandle = arHandle.iBits;
    if (uiHandle != 0) {
        unsigned int uiIndex = uiHandle & 0x1fffff;
        unsigned int uiAge = uiHandle & 0x3e00000;
        BSHandleEntry* pEntry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        BSHandleRefObject* pRef = pEntry->pObject;
        Actor* pObj = pRef ? static_cast<Actor*>(pRef) : 0;
        arSmartPointer = pObj;
        unsigned int uiInfo = pEntry->uiHandleInfo;
        if (((uiInfo >> 26) & 1) == 0 || (uiInfo & 0x3e00000) != uiAge || (arSmartPointer->m_uiRefCount >> 11) != uiIndex) {
            arSmartPointer = 0;
        }
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}


class ProcessLists {
public:
    void ForHighProcessArray(struct lambda_ad3e34fb834fad1a6d9eb334b1bca9fe& aVisitor) const;

    void* unk00;
    void* unk08;
    void* unk10;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    ActorHandle hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    unsigned char pad039[3];
    float fSecondsPassedNoProcess;
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;
};


struct lambda_ad3e34fb834fad1a6d9eb334b1bca9fe {
    bool operator()(const ActorHandle& arHandle) const {
        NiPointer<Actor> spActor; BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arHandle, spActor); if (spActor.m_pObject) { ActorSounds::StopAllLoopingFireSounds(*spActor.m_pObject); } return true;
    }
};


// src: PC_PDB_2019 0x140be2440
void ProcessLists::ForHighProcessArray(lambda_ad3e34fb834fad1a6d9eb334b1bca9fe& aVisitor) const {
    bool bContinue = true;
    for (uint32_t i = 0; i < HighActorHandleArray.size && bContinue; ++i) {
        bContinue = aVisitor(static_cast<const ActorHandle*>(HighActorHandleArray.data)[i]);
    }
}
}   // namespace ns_ProcessLists_ForHighProcessArray_lambda_ad3e34fb

// @f4 0x140be29c0
namespace ns_BSGFxObject_make_unique_ptr_VATSMenuPrivate {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

namespace Scaleform {
namespace GFx {

// A movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateString  src: PC_PDB_2019 (bound name)
    void CreateString(class Value* value, const char* string);
};

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VTC_ManagedBit = 0x40,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;

protected:
    // Leaves the value unset, for the game's GFxValue, whose constructor does not initialise it.  src: reasoned
    // (the game's code stores nothing before passing a new GFxValue to GetChildElement)
    struct NoInit {};
    Value(NoInit) {}
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() : Scaleform::GFx::Value(NoInit()) {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds (0x38 bytes: the value and its display data).  src: PC_PDB_2019 (class name);
// size src: reasoned (BSTSmallArrayHeapAllocator<0x118> holds five)
class BSGFxObject : public GFxValue {
public:
    // The game's heap for its movie objects.  src: reasoned (the allocation in make_unique_ptr)
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    // Makes a T from the argument and gives it to the pointer.  src: PC_PDB_2019 (bound name)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);

    // BSGFxObject::BSGFxObject  // src: PC_PDB_2019 (bound name)
    BSGFxObject(const Scaleform::GFx::Value& value);
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
    // BSGFxObject::GetMemberFloat  // src: PC_PDB_2019 0x1420f1020
    float GetMemberFloat(const char* name) const;
    // BSGFxObject::GetParentMovie  // src: PC_PDB_2019 (bound name)
    Scaleform::GFx::Movie& GetParentMovie();
    // BSGFxObject::Invoke  src: PC_PDB_2019 (bound name)
    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, uint32_t argCount);

    uint8_t displayData[0x18];
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    // How a display object is created inside its parent.  src: PC_PDB_2019 (struct name); size src: reasoned
    struct DisplayObjectInit {
        uint8_t pad00[0x110];
    };

    // BSGFxDisplayObject::BSGFxDisplayObject  src: PC_PDB_2019 (bound name)
    BSGFxDisplayObject(const Scaleform::GFx::Value& value);
    virtual ~BSGFxDisplayObject();
    // BSGFxDisplayObject::SetText  src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
    uint8_t pad40[0x10];
};

struct ApplyColorUpdateEvent;
template <class Event> class BSTEventSource;
enum BSEventNotifyControl {
    kContinue = 0,
};

// A receiver of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// The HUD colours.  src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kPlayerSetColor = 3,
    kPowerArmorColorOnly = 4,
    kWarningColor = 5,
    kAltWarningColor = 6,
    kCustomColor = 7,
};

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    // src: PC_PDB_2019 (bound name)
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

namespace VATSMenuPrivate {
    // The VATS menu's movie root.  src: PC_PDB_2019 (class name); size src: reasoned (the allocation)
    class VatsMenuObj : public BSGFxShaderFXTarget {
    public:
        // src: PC_PDB_2019 (bound name)
        VatsMenuObj(Scaleform::GFx::Movie& movie);
        virtual ~VatsMenuObj();

        uint8_t padB0[0x1530];
    };
}

// src: PC_PDB_2019 0x140be29c0
template <>
void BSGFxObject::make_unique_ptr<VATSMenuPrivate::VatsMenuObj, Scaleform::GFx::Movie>(
    std::unique_ptr<VATSMenuPrivate::VatsMenuObj>& pointer, Scaleform::GFx::Movie& argument)
{
    pointer = std::unique_ptr<VATSMenuPrivate::VatsMenuObj>(new VATSMenuPrivate::VatsMenuObj(argument));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_VATSMenuPrivate

// @f4 0x140be3550
namespace ns_BSTValueEventSource_ShowingVATSCritAnim_ctor {
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    BSTOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            value = a_value;
        } else {
            value = a_value;
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

template <class E>
class BSTValueRequestEvent;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const T& a_event, void* a_source) = 0;
};

template <class T>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<T>* a_sink);
};

namespace BSTGlobalEvent {
template <class T>
class EventSource {
public:
    explicit EventSource(void* a_owner);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint8_t unk00[0x10];
    BSTEventSource<T> source;   // +0x10
};
}

class ShowingVATSCritAnim;

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim[];
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

template <class E>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<E> > {
public:
    explicit BSTValueEventSource(const bool& arValue);
    virtual int ProcessEvent(const BSTValueRequestEvent<E>& a_event, void* a_source);
    void BroadcastEvent();

    BSTOptional<bool> OptionalValue;   // +0x08
    BSSpinLock DataLock;                // +0xc
};

// src: PC_PDB_2019 0x140be3550
// Starts with the given value, registers itself for value requests with the global event source, then broadcasts.
template <>
BSTValueEventSource<ShowingVATSCritAnim>::BSTValueEventSource(const bool& arValue)
{
    OptionalValue = arValue;
    DataLock.owningThread = 0;
    DataLock.lockCount = 0;
    DataLock;   // the game reads the new lock back once (its count is volatile)
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim) BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim->source.RegisterSink(this);
    BroadcastEvent();
}
}   // namespace ns_BSTValueEventSource_ShowingVATSCritAnim_ctor

// @f4 0x140be38d0
namespace ns_VATSMenuPrivate_VatsMenuObj_FXPartInfo_ctor {
namespace Scaleform {
namespace GFx {

// A movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateString  src: PC_PDB_2019 (bound name)
    void CreateString(class Value* value, const char* string);
};

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VTC_ManagedBit = 0x40,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;

protected:
    // Leaves the value unset, for the game's GFxValue, whose constructor does not initialise it.  src: reasoned
    // (the game's code stores nothing before passing a new GFxValue to GetChildElement)
    struct NoInit {};
    Value(NoInit) {}
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() : Scaleform::GFx::Value(NoInit()) {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds (0x38 bytes: the value and its display data).  src: PC_PDB_2019 (class name);
// size src: reasoned (BSTSmallArrayHeapAllocator<0x118> holds five)
class BSGFxObject : public GFxValue {
public:
    // BSGFxObject::BSGFxObject  // src: PC_PDB_2019 (bound name)
    BSGFxObject(const Scaleform::GFx::Value& value);
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
    // BSGFxObject::GetMemberFloat  // src: PC_PDB_2019 0x1420f1020
    float GetMemberFloat(const char* name) const;
    // BSGFxObject::GetParentMovie  // src: PC_PDB_2019 (bound name)
    Scaleform::GFx::Movie& GetParentMovie();
    // BSGFxObject::Invoke  src: PC_PDB_2019 (bound name)
    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, uint32_t argCount);

    uint8_t displayData[0x18];
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    // How a display object is created inside its parent.  src: PC_PDB_2019 (struct name); size src: reasoned
    struct DisplayObjectInit {
        uint8_t pad00[0x110];
    };

    virtual ~BSGFxDisplayObject();
    uint8_t pad40[0x10];
};

struct ApplyColorUpdateEvent;
template <class Event> class BSTEventSource;
enum BSEventNotifyControl {
    kContinue = 0,
};

// A receiver of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// The HUD colours.  src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kPlayerSetColor = 3,
    kPowerArmorColorOnly = 4,
    kWarningColor = 5,
    kAltWarningColor = 6,
    kCustomColor = 7,
};

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    // src: PC_PDB_2019 (bound name)
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// The HUD modes a HUD part shows in.  src: PC_PDB_2019 (struct name)
struct HUDModeInitParams;

// One part of the HUD.  src: PC_PDB_2019 (class name); size src: reasoned (the first member of each part at +0xF8)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    // HUDComponentBase::HUDComponentBase  // src: PC_PDB_2019 0x140a22a70
    HUDComponentBase(const Scaleform::GFx::Value& value, const char* name, const HUDModeInitParams& params);

    uint8_t padB0[0x48];
};

// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // BSFixedString::QString  src: PC_PDB_2019 (bound name)
    const char* QString() const;

    void* data;
};

// Changes a display object's display info and writes it back when it goes out of scope.  src: PC_PDB_2019 (class
// name); size src: reasoned (the frame)
class BSGFxDisplayObjectScopedUpdate {
public:
    // src: PC_PDB_2019 (bound names)
    BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject& object);
    ~BSGFxDisplayObjectScopedUpdate();
    void SetVisible(bool visible);

    uint8_t pad00[0x1d0];
};

// The alphas of the part's filters and background.  src: reasoned
extern float fVATSBackgroundRectScale_uValue_str;

namespace VATSMenuPrivate {
    // The VATS menu's movie root.  src: PC_PDB_2019 (class name)
    class VatsMenuObj {
    public:
        // One body part VATS can target.  src: PC_PDB_2019 (class name); layout src: PC_PDB_2019
        class FXPartInfo : public BSGFxShaderFXTarget {
        public:
            // What a part is created with.  src: PC_PDB_2019 (struct name, layout)
            struct PartInfoInit : BSGFxDisplayObject::DisplayObjectInit {
                BSFixedString pName;      // +110
                float fHealth;     // +118
                bool bOffsetPosition;     // +11C
            };

            FXPartInfo(BSGFxDisplayObject& arParentObject, const PartInfoInit& arPartInfoInit);
            BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

            BSGFxShaderFXTarget TintedContainer;   // +0B0
            BSGFxShaderFXTarget TargetBracketsInstance;    // +160
            bool bSelected;                         // +210
        };
    };
}

// Creates the part's movie clip, colours it and its brackets, and passes the part's name, health and placement to
// the movie.  src: PC_PDB_2019 0x140be38d0
VATSMenuPrivate::VatsMenuObj::FXPartInfo::FXPartInfo(BSGFxDisplayObject& arParentObject, const PartInfoInit& arPartInfoInit)
    : BSGFxShaderFXTarget(arParentObject, arPartInfoInit),
      TintedContainer(GetMemberObjectByPath("GraphicInstance.TintedContainer")),
      TargetBracketsInstance(GetMemberObjectByPath("GraphicInstance.TargetBracketsInstance")),
      bSelected(false)
{
    TintedContainer.CreateAndSetFiltersToHUD(kGameplayHUDColor, 1.0f);
    TargetBracketsInstance.CreateAndSetFiltersToHUD(kWarningColor, 1.0f);
    shaderFXObjects.Add(&TintedContainer);
    shaderFXObjects.Add(&TargetBracketsInstance);

    Scaleform::GFx::Value nameValue;
    Scaleform::GFx::Movie& movie = GetParentMovie();
    movie.CreateString(&nameValue, arPartInfoInit.pName.QString());
    Invoke("SetName", 0, &nameValue, 1);
    Scaleform::GFx::Value healthValue(arPartInfoInit.fHealth);
    Invoke("SetHealthPercent", 0, &healthValue, 1);
    Scaleform::GFx::Value offsetValue(arPartInfoInit.bOffsetPosition);
    Invoke("SetOffsetPosition", 0, &offsetValue, 1);

    BSGFxDisplayObjectScopedUpdate update(*this);
    update.SetVisible(false);
    TintedContainer.EnableShadedBackground(kBackgroundColorStandard, fVATSBackgroundRectScale_uValue_str);
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_FXPartInfo_ctor

// @f4 0x140be4600
namespace ns_HUDActionPointData_dtor {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

class UIMessage {
public:
    virtual ~UIMessage();
    uint8_t pad08[0x10];
};

class IUIMessageData : public UIMessage {
public:
    virtual ~IUIMessageData() {}
};

extern "C" void BSTArrayBase_dtor(BSTArrayBase*);

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacityAndFlags;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t localBuf[0x40];
    };
    __forceinline void* GetData() {
        return (capacityAndFlags & 0x80000000) ? static_cast<void*>(localBuf) : heapPtr;
    }
};

struct SmallArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
    ~SmallArray() {
        if (GetData()) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

struct __declspec(novtable) DerivedMsg : IUIMessageData {
    ~DerivedMsg();
    BSFixedString str18;
    uint64_t pad20;
    SmallArray arr28;
};

DerivedMsg::~DerivedMsg() {}
}   // namespace ns_HUDActionPointData_dtor

// @f4 0x140be59c0
namespace ns_BSTArray_Add_3_2944 {
// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// The allocator of a BSTSmallArray: a heap block or N bytes of local storage.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* heap;
        uint8_t local[N];
    };
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_2944_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019 BSTArray (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(const BSTArray& aSource);
};

// A BSTArray with local storage for N items.  src: PC_PDB_2019 BSTSmallArray
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

class TESObjectREFR;
class BGSBodyPart;
class NiAVObject;

namespace VATSMenuPrivate {

// One VATS action entry (56 bytes).  src: PC_PDB_2019 VATSMenuPrivate::ActionInfo
struct ActionInfo {
    TESObjectREFR* spTarget;
    const BGSBodyPart* pPart;
    NiAVObject* spAimObj;
    uint32_t eAction;
    uint32_t uiNumRoundsToFire;
    uint32_t uiLoadedAmmoCount;
    float fActionPointCost;
    float fChanceToHit;
    float fDamageMult;
    bool bAttackSuccess;
    bool bCritical;
};

} // namespace VATSMenuPrivate

typedef BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> Unknown_Item;

// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>, BSTSmallArrayHeapAllocator<2944> >.  src: PC_PDB_2019 (layout)
class Unknown_Array : public BSTSmallArrayHeapAllocator<2944>, public BSTArrayBase {
public:
    Unknown_Item* GetData()
    {
        Unknown_Item* pData;
        if (capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<Unknown_Item*>(&local);
        } else {
            pData = static_cast<Unknown_Item*>(heap);
        }
        return pData;
    }

    // BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>, BSTSmallArrayHeapAllocator<2944> >::Add.
    // src: PC_PDB_2019 0x140be59c0
    uint32_t BSTArray_Add_3_2944(const Unknown_Item& aValue);
};

uint32_t Unknown_Array::BSTArray_Add_3_2944(const Unknown_Item& aValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_2944_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacityAndFlag & 0x7fffffff, sizeof(Unknown_Item));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (GetData() + index) Unknown_Item(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_3_2944

// @f4 0x140be5f20
namespace ns_BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_Clear {
// src: PC_PDB_2019 0x140be5f20
// void BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168> >::Clear(bool abFreeMemory)
// (Game/Interface/Menus/VATSMenu.cpp): releases each action's references and, when asked, frees the storage.

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

// src: modding community (NiPointer<T>)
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

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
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

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

namespace VATSMenuPrivate {

// src: PC_PDB_2019 (VATSMenuPrivate::ActionInfo, reduced)
struct ActionInfo
{
    NiPointer<TESObjectREFR> spTarget;   // 00
    void* pAction;                       // 08
    NiPointer<NiRefObject> spEffect;     // 10
    char unk18[0x38 - 0x18];
};

}   // namespace VATSMenuPrivate

template void BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168> >::Clear(bool abFreeMemory);
}   // namespace ns_BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_Clear

// @f4 0x140be6270
namespace ns_BSTValueEventSource_ShowingVATSCritAnim_ClearValue {
// Under the object's spin lock, clears the pending flag and runs the update helper.

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct Owner {
    uint64_t unk00;
    uint8_t unk08;
    bool pending;
    uint16_t unk0A;
    BSSpinLock lock;
};

void BSTValueEventSource_ShowingVATSCritAnim_BroadcastEvent(Owner* self);

struct Locker {
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSTValueEventSource_ShowingVATSCritAnim_ClearValue(Owner* self)
{
    Locker locker(&self->lock);
    if (self->pending) {
        self->pending = false;
    }
    BSTValueEventSource_ShowingVATSCritAnim_BroadcastEvent(self);
}
}   // namespace ns_BSTValueEventSource_ShowingVATSCritAnim_ClearValue

// @f4 0x140be6330
namespace ns_TMenuFactory_VATSMenu_VATSMenuPrivate_VATSMenuName_CreateMenu {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class VATSMenu : public IMenu {
public:
    // VATSMenu::VATSMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    VATSMenu* VATSMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
namespace VATSMenuPrivate {
extern char* VATSMenuName;
}

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a VATSMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<VATSMenu, &VATSMenuPrivate::VATSMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0xF0);  // sizeof(VATSMenu)
    if (memory) {
        return static_cast<VATSMenu*>(memory)->VATSMenu_ctor(message);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_VATSMenu_VATSMenuPrivate_VATSMenuName_CreateMenu

// @f4 0x140be6580
namespace ns_BSTArray_DestructItems_3_2944 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

protected:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class NiAVObject : public NiRefObject {};

class TESForm {
protected:
    virtual ~TESForm();
    unsigned char formData[0x18];
};
class BGSBodyPart;
namespace ActionPoints { enum Action : int; }
namespace VATSMenuPrivate {
    struct ActionInfo {
        NiPointer<TESObjectREFR> spTarget;
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spAimObj;
        ActionPoints::Action eAction;
        unsigned uiNumRoundsToFire, uiLoadedAmmoCount;
        float fActionPointCost, fChanceToHit, fDamageMult;
        bool bAttackSuccess, bCritical;
    };
}

class BSTSmallArrayHeapAllocatorCore {
protected:
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
    union {
        void* heap;
        unsigned char local[8];
    } Buffer;
    void* GetData() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
};
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore *self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);
template<unsigned Bytes> class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
    unsigned char remainingInlineStorage[Bytes - 8];
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }

};

template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

typedef BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> ActionList;
template<>
class BSTArray<ActionList, BSTSmallArrayHeapAllocator<2944> > : public BSTSmallArrayHeapAllocator<2944>, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTArray<ActionList, BSTSmallArrayHeapAllocator<2944> > ActionListArray;

// src: PC_PDB_2019 0x140be6580
void ActionListArray::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    ActionList* next = static_cast<ActionList*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next->GetData()) {
            using VATSMenuPrivate::ActionInfo;
            const unsigned count = next->size;
            ActionInfo* action = next->GetData();
            for (unsigned j = 0; j < count; ++j, ++action)
                action->~ActionInfo();
            BSTSmallArrayHeapAllocatorCore_Deallocate(next);
            next->size = 0;
        }
        BSTArrayBase_dtor(next);
        next->~ActionList();
    }
}
}   // namespace ns_BSTArray_DestructItems_3_2944

// @f4 0x140be76f0
namespace ns_BSTValueEventSource_ShowingVATSCritAnim_ProcessEvent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct ValueEvent {
    uint8_t value;
    bool valid;

    ValueEvent() : valid(false) {}
    explicit ValueEvent(uint8_t a_value) : value(a_value), valid(true) {}
};

struct ValueSink {
    virtual ~ValueSink();
    virtual int ProcessEvent(const ValueEvent& event, void* source);
};

struct ValueSource {
    uint64_t unk00;
    uint8_t value;
    bool hasValue;
    BSSpinLock lock;
};

struct LockScope {
    BSSpinLock* lock;
    explicit LockScope(BSSpinLock* a_lock) : lock(a_lock) { BSSpinLock_Lock(lock, 0); }
    ~LockScope()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

// Sends the source's current value (or an empty event when it has none) to one sink under the source's lock.
int BSTValueEventSource_ShowingVATSCritAnim_ProcessEvent(ValueSource* self, ValueSink** sink)
{
    LockScope guard(&self->lock);
    ValueSink* target = *sink;
    if (self->hasValue) {
        target->ProcessEvent(ValueEvent(self->value), 0);
    } else {
        target->ProcessEvent(ValueEvent(), 0);
    }
    return 0;
}
}   // namespace ns_BSTValueEventSource_ShowingVATSCritAnim_ProcessEvent

// @f4 0x140be87a0
namespace ns_VATSMenuPrivate_VatsMenuObj_FXPartInfo_SetSelected {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// A Scaleform object the game holds.  src: modding community (Buffout 4 PDB)
class BSGFxObject : public Scaleform::GFx::Value {
public:
    // BSGFxObject::Invoke  // src: modding community (Buffout 4 PDB)
    bool Invoke(const char* name, Scaleform::GFx::Value* result, Scaleform::GFx::Value* args, uint32_t count);
};

namespace VATSMenuPrivate {
// The VATS menu's movie object.  src: modding community (Buffout 4 PDB)
struct VatsMenuObj {
    // One body part shown in VATS.  src: modding community (Buffout 4 PDB)
    struct FXPartInfo {
        // VATSMenuPrivate::VatsMenuObj::FXPartInfo::SetSelected  // src: modding community (Buffout 4 PDB)
        void SetSelected(bool select);

        uint8_t pad000[0x8];  // src: reasoned (the part's object starts at +0x8)
        BSGFxObject object;
        uint8_t pad028[0x1e8];  // src: reasoned (the selected flag is at +0x210)
        bool selected;
    };
};
}

// Selects or deselects the part, and tells its movie clip.  src: modding community (Buffout 4 PDB)
void VATSMenuPrivate::VatsMenuObj::FXPartInfo::SetSelected(bool select)
{
    if (selected != select) {
        selected = select;
        Scaleform::GFx::Value arg(select);
        object.Invoke("SetSelected", 0, &arg, 1);
    }
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_FXPartInfo_SetSelected

// @f4 0x140be8b90
namespace ns_BSTValueEventSource_ShowingVATSCritAnim_SetValueIfDifferent {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTValueEventSource_ShowingVATSCritAnim_BroadcastEvent(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool BSTValueEventSource_ShowingVATSCritAnim_SetValueIfDifferent(LockedValue* object, const uint8_t* newValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *newValue);
    if (changed) {
        object->value = *newValue;
        if (!hadValue)
            object->hasValue = 1;
        BSTValueEventSource_ShowingVATSCritAnim_BroadcastEvent(object);
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_ShowingVATSCritAnim_SetValueIfDifferent

// @f4 0x142a8d240
namespace ns_init_uVATSMouseLimbPickEdgeSwitch {
// src: PC_PDB_2019 0x142a8d240: uVATSMouseLimbPickEdgeSwitch. One definition, two functions: its dynamic initializer 0x142a8d240 and its atexit
// destructor 0x142bd19c0.
SettingT<INISettingCollection> uVATSMouseLimbPickEdgeSwitch("uVATSMouseLimbPickEdgeSwitch:Interface", 20u);
}   // namespace ns_init_uVATSMouseLimbPickEdgeSwitch

// @f4 0x142a8d2a0
namespace ns_init_uVATSNumAutoMeleeHits {
// src: PC_PDB_2019 0x142a8d2a0: uVATSNumAutoMeleeHits. One definition, two functions: its dynamic initializer 0x142a8d2a0 and its atexit
// destructor 0x142bd1a00.
SettingT<INISettingCollection> uVATSNumAutoMeleeHits("uVATSNumAutoMeleeHits:VATS", 7u);
}   // namespace ns_init_uVATSNumAutoMeleeHits

// @f4 0x142a8d300
namespace ns_init_uVATSNumAutoShots {
// src: PC_PDB_2019 0x142a8d300: uVATSNumAutoShots. One definition, two functions: its dynamic initializer 0x142a8d300 and its atexit
// destructor 0x142bd1a40.
SettingT<INISettingCollection> uVATSNumAutoShots("uVATSNumAutoShots:VATS", 3u);
}   // namespace ns_init_uVATSNumAutoShots

// @f4 0x142a8d360
namespace ns_init_uVATSNumLongBurstShots {
// src: PC_PDB_2019 0x142a8d360: uVATSNumLongBurstShots. One definition, two functions: its dynamic initializer 0x142a8d360 and its atexit
// destructor 0x142bd1a80.
SettingT<INISettingCollection> uVATSNumLongBurstShots("uVATSNumLongBurstShots:VATS", 10u);
}   // namespace ns_init_uVATSNumLongBurstShots

// @f4 0x142bd1440
namespace ns_atexit_fVATSAPCostStimpak {
// src: PC_PDB_2019 0x142a8c8a0: fVATSAPCostStimpak. One definition, two functions: its dynamic initializer 0x142a8c8a0 and its atexit
// destructor 0x142bd1440.
SettingT<GameSettingCollection> fVATSAPCostStimpak("fVATSAPCostStimpak", 20.0f);
}   // namespace ns_atexit_fVATSAPCostStimpak

// @f4 0x142bd14c0
namespace ns_atexit_fVATSBackgroundRectScale {
// src: PC_PDB_2019 0x142a8c980: fVATSBackgroundRectScale. One definition, two functions: its dynamic initializer 0x142a8c980 and its atexit
// destructor 0x142bd14c0.
SettingT<INISettingCollection> fVATSBackgroundRectScale("fVATSBackgroundRectScale:Interface", 1.0f);
}   // namespace ns_atexit_fVATSBackgroundRectScale

// @f4 0x142bd1500
namespace ns_atexit_fVATSEnterSec {
// src: PC_PDB_2019 0x142a8c9f0: fVATSEnterSec. One definition, two functions: its dynamic initializer 0x142a8c9f0 and its atexit
// destructor 0x142bd1500.
SettingT<INISettingCollection> fVATSEnterSec("fVATSEnterSec:VATS", 0.0f);
}   // namespace ns_atexit_fVATSEnterSec

// @f4 0x142bd1540
namespace ns_atexit_fVATSExitSec {
// src: PC_PDB_2019 0x142a8ca60: fVATSExitSec. One definition, two functions: its dynamic initializer 0x142a8ca60 and its atexit
// destructor 0x142bd1540.
SettingT<INISettingCollection> fVATSExitSec("fVATSExitSec:VATS", 0.0f);
}   // namespace ns_atexit_fVATSExitSec

// @f4 0x142bd1580
namespace ns_atexit_fVATSFreeLookFOVPercent {
// src: PC_PDB_2019 0x142a8cad0: fVATSFreeLookFOVPercent. One definition, two functions: its dynamic initializer 0x142a8cad0 and its atexit
// destructor 0x142bd1580.
SettingT<INISettingCollection> fVATSFreeLookFOVPercent("fVATSFreeLookFOVPercent:VATS", 0.6f);
}   // namespace ns_atexit_fVATSFreeLookFOVPercent

// @f4 0x142bd15c0
namespace ns_atexit_fVATSInitialTargetAngleWeight {
// src: PC_PDB_2019 0x142a8cb40: fVATSInitialTargetAngleWeight. One definition, two functions: its dynamic initializer 0x142a8cb40 and its atexit
// destructor 0x142bd15c0.
SettingT<INISettingCollection> fVATSInitialTargetAngleWeight("fVATSInitialTargetAngleWeight:VATS", 10.0f);
}   // namespace ns_atexit_fVATSInitialTargetAngleWeight

// @f4 0x142bd1600
namespace ns_atexit_fVATSInputFreeLookDelay {
// src: PC_PDB_2019 0x142a8cbb0: fVATSInputFreeLookDelay. One definition, two functions: its dynamic initializer 0x142a8cbb0 and its atexit
// destructor 0x142bd1600.
SettingT<INISettingCollection> fVATSInputFreeLookDelay("fVATSInputFreeLookDelay:VATS", 0.5f);
}   // namespace ns_atexit_fVATSInputFreeLookDelay

// @f4 0x142bd1640
namespace ns_atexit_fVATSLongBurstFakeShotFreq {
// src: PC_PDB_2019 0x142a8cc20: fVATSLongBurstFakeShotFreq. One definition, two functions: its dynamic initializer 0x142a8cc20 and its atexit
// destructor 0x142bd1640.
SettingT<INISettingCollection> fVATSLongBurstFakeShotFreq("fVATSLongBurstFakeShotFreq:VATS", 0.5f);
}   // namespace ns_atexit_fVATSLongBurstFakeShotFreq

// @f4 0x142bd1680
namespace ns_atexit_fVATSMouseLimbPickMinimumPrecision {
// src: PC_PDB_2019 0x142a8cc90: fVATSMouseLimbPickMinimumPrecision. One definition, two functions: its dynamic initializer 0x142a8cc90 and its atexit
// destructor 0x142bd1680.
SettingT<INISettingCollection> fVATSMouseLimbPickMinimumPrecision("fVATSMouseLimbPickMinimumPrecision:Interface", 0.9985f);
}   // namespace ns_atexit_fVATSMouseLimbPickMinimumPrecision

// @f4 0x142bd16c0
namespace ns_atexit_fVATSOcclusionQueryIssueSec {
// src: PC_PDB_2019 0x142a8cd00: fVATSOcclusionQueryIssueSec. One definition, two functions: its dynamic initializer 0x142a8cd00 and its atexit
// destructor 0x142bd16c0.
SettingT<INISettingCollection> fVATSOcclusionQueryIssueSec("fVATSOcclusionQueryIssueSec:VATS", 0.5f);
}   // namespace ns_atexit_fVATSOcclusionQueryIssueSec

// @f4 0x142bd1700
namespace ns_atexit_fVATSOffscreenPartFocusDelay {
// src: PC_PDB_2019 0x142a8cd70: fVATSOffscreenPartFocusDelay. One definition, two functions: its dynamic initializer 0x142a8cd70 and its atexit
// destructor 0x142bd1700.
SettingT<INISettingCollection> fVATSOffscreenPartFocusDelay("fVATSOffscreenPartFocusDelay:VATS", 1.5f);
}   // namespace ns_atexit_fVATSOffscreenPartFocusDelay

// @f4 0x142bd1740
namespace ns_atexit_fVATSPartChanceUpdateSec {
// src: PC_PDB_2019 0x142a8cde0: fVATSPartChanceUpdateSec. One definition, two functions: its dynamic initializer 0x142a8cde0 and its atexit
// destructor 0x142bd1740.
SettingT<INISettingCollection> fVATSPartChanceUpdateSec("fVATSPartChanceUpdateSec:VATS", 2.0f);
}   // namespace ns_atexit_fVATSPartChanceUpdateSec

// @f4 0x142bd1780
namespace ns_atexit_fVATSPartSelectDistanceWeight {
// src: PC_PDB_2019 0x142a8ce50: fVATSPartSelectDistanceWeight. One definition, two functions: its dynamic initializer 0x142a8ce50 and its atexit
// destructor 0x142bd1780.
SettingT<INISettingCollection> fVATSPartSelectDistanceWeight("fVATSPartSelectDistanceWeight:VATS", 0.3f);
}   // namespace ns_atexit_fVATSPartSelectDistanceWeight

// @f4 0x142bd17c0
namespace ns_atexit_fVATSPlayerCachedNavmeshLocationMaxDistance {
// src: PC_PDB_2019 0x142a8cec0: fVATSPlayerCachedNavmeshLocationMaxDistance. One definition, two functions: its dynamic initializer 0x142a8cec0 and its atexit
// destructor 0x142bd17c0.
SettingT<INISettingCollection> fVATSPlayerCachedNavmeshLocationMaxDistance("fVATSPlayerCachedNavmeshLocationMaxDistance:VATS", 100.0f);
}   // namespace ns_atexit_fVATSPlayerCachedNavmeshLocationMaxDistance

// @f4 0x142bd1800
namespace ns_atexit_fVATSPotentialTargetRaycastDist {
// src: PC_PDB_2019 0x142a8cf30: fVATSPotentialTargetRaycastDist. One definition, two functions: its dynamic initializer 0x142a8cf30 and its atexit
// destructor 0x142bd1800.
SettingT<INISettingCollection> fVATSPotentialTargetRaycastDist("fVATSPotentialTargetRaycastDist:VATS", 3500.0f);
}   // namespace ns_atexit_fVATSPotentialTargetRaycastDist

// @f4 0x142bd1840
namespace ns_atexit_fVATSTargetSelectSec {
// src: PC_PDB_2019 0x142a8cfa0: fVATSTargetSelectSec. One definition, two functions: its dynamic initializer 0x142a8cfa0 and its atexit
// destructor 0x142bd1840.
SettingT<INISettingCollection> fVATSTargetSelectSec("fVATSTargetSelectSec:VATS", 0.5f);
}   // namespace ns_atexit_fVATSTargetSelectSec

// @f4 0x142bd1880
namespace ns_atexit_fVATSTargetUpdateSec {
// src: PC_PDB_2019 0x142a8d010: fVATSTargetUpdateSec. One definition, two functions: its dynamic initializer 0x142a8d010 and its atexit
// destructor 0x142bd1880.
SettingT<INISettingCollection> fVATSTargetUpdateSec("fVATSTargetUpdateSec:VATS", 1.0f);
}   // namespace ns_atexit_fVATSTargetUpdateSec

// @f4 0x142bd18c0
namespace ns_atexit_fVATSThumbstickSelectionAngle {
// src: PC_PDB_2019 0x142a8d080: fVATSThumbstickSelectionAngle. One definition, two functions: its dynamic initializer 0x142a8d080 and its atexit
// destructor 0x142bd18c0.
SettingT<INISettingCollection> fVATSThumbstickSelectionAngle("fVATSThumbstickSelectionAngle:VATS", 80.0f);
}   // namespace ns_atexit_fVATSThumbstickSelectionAngle

// @f4 0x142bd1900
namespace ns_atexit_fVATSThumbstickSelectionAnglePower {
// src: PC_PDB_2019 0x142a8d0f0: fVATSThumbstickSelectionAnglePower. One definition, two functions: its dynamic initializer 0x142a8d0f0 and its atexit
// destructor 0x142bd1900.
SettingT<INISettingCollection> fVATSThumbstickSelectionAnglePower("fVATSThumbstickSelectionAnglePower:VATS", 1.8f);
}   // namespace ns_atexit_fVATSThumbstickSelectionAnglePower

// @f4 0x142bd1940
namespace ns_atexit_fVATSWaitIntroDelay {
// src: PC_PDB_2019 0x142a8d160: fVATSWaitIntroDelay. One definition, two functions: its dynamic initializer 0x142a8d160 and its atexit
// destructor 0x142bd1940.
SettingT<INISettingCollection> fVATSWaitIntroDelay("fVATSWaitIntroDelay:VATS", 0.1f);
}   // namespace ns_atexit_fVATSWaitIntroDelay

// @f4 0x142bd1980
namespace ns_atexit_fVATSWaitWeaponSightedRelease {
// src: PC_PDB_2019 0x142a8d1d0: fVATSWaitWeaponSightedRelease. One definition, two functions: its dynamic initializer 0x142a8d1d0 and its atexit
// destructor 0x142bd1980.
SettingT<INISettingCollection> fVATSWaitWeaponSightedRelease("fVATSWaitWeaponSightedRelease:VATS", 0.5f);
}   // namespace ns_atexit_fVATSWaitWeaponSightedRelease

// @f4 0x142bd19c0
namespace ns_atexit_uVATSMouseLimbPickEdgeSwitch {
// src: PC_PDB_2019 0x142a8d240: uVATSMouseLimbPickEdgeSwitch. One definition, two functions: its dynamic initializer 0x142a8d240 and its atexit
// destructor 0x142bd19c0.
SettingT<INISettingCollection> uVATSMouseLimbPickEdgeSwitch("uVATSMouseLimbPickEdgeSwitch:Interface", 20u);
}   // namespace ns_atexit_uVATSMouseLimbPickEdgeSwitch

// @f4 0x142bd1a00
namespace ns_atexit_uVATSNumAutoMeleeHits {
// src: PC_PDB_2019 0x142a8d2a0: uVATSNumAutoMeleeHits. One definition, two functions: its dynamic initializer 0x142a8d2a0 and its atexit
// destructor 0x142bd1a00.
SettingT<INISettingCollection> uVATSNumAutoMeleeHits("uVATSNumAutoMeleeHits:VATS", 7u);
}   // namespace ns_atexit_uVATSNumAutoMeleeHits

// @f4 0x142bd1a40
namespace ns_atexit_uVATSNumAutoShots {
// src: PC_PDB_2019 0x142a8d300: uVATSNumAutoShots. One definition, two functions: its dynamic initializer 0x142a8d300 and its atexit
// destructor 0x142bd1a40.
SettingT<INISettingCollection> uVATSNumAutoShots("uVATSNumAutoShots:VATS", 3u);
}   // namespace ns_atexit_uVATSNumAutoShots

// @f4 0x142bd1a80
namespace ns_atexit_uVATSNumLongBurstShots {
// src: PC_PDB_2019 0x142a8d360: uVATSNumLongBurstShots. One definition, two functions: its dynamic initializer 0x142a8d360 and its atexit
// destructor 0x142bd1a80.
SettingT<INISettingCollection> uVATSNumLongBurstShots("uVATSNumLongBurstShots:VATS", 10u);
}   // namespace ns_atexit_uVATSNumLongBurstShots
