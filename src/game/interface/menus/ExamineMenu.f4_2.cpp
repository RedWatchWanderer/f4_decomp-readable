// Functions of game/interface/menus/ExamineMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <memory>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x140b178e0
namespace ns_ExamineMenu_ctor_WorkbenchMenuBase {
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
    Value() : pObjectInterface(0), Type(0) {}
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
    // Makes a T, held through its base.  src: PC_PDB_2019 (bound name)
    template <class T, class Base, class A>
    static void make_unique_ptr(std::unique_ptr<Base>& pointer, A& argument);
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

// A rectangle.  src: PC_PDB_2019 (struct name); layout src: modding community (CommonLibF4)
template <class T>
struct NiRect {
    T left;
    T right;
    T top;
    T bottom;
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
// A menu.  src: PC_PDB_2019 (class name, bases and field names)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    // src: PC_PDB_2019 (bound name)
    void SetMenuCanBeVisible(bool canBeVisible);

    Scaleform::GFx::Value MenuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;        // +40
    BSFixedString CustomRendererName;                      // +48
    BSFixedString MenuName;                                // +50
    unsigned int uiMenuFlags;                              // +58
    uint8_t pad5C[8];
    unsigned char ucDepthPriority;                         // +64
    uint8_t pad65[3];
    unsigned int eInputContext;                            // +68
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
    // src: PC_PDB_2019 (bound name)
    void SetViewportRect(const NiRect<float>& rect);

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
    // src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: PC_PDB_2019 (cbuffer, uiinitFence)
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// The handle of a game object, without its type.  src: PC_PDB_2019 (class name)
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}
    unsigned int iHandle;
};
// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
};
class TESObjectREFR;
// The empty handle.  src: reasoned
extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

// A counted pointer of the engine's scene objects.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* object = 0) : object(object) {}
    T* object;
};
class NiNode;

// The counting policy of a counted pointer.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
};
// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    // src: PC_PDB_2019 (bound name)
    const BSTSmartPointer& operator=(T* object);
    T* ptr;
};

// The extra data of a form or reference.  src: PC_PDB_2019 (class name)
class ExtraDataList {
public:
    // src: PC_PDB_2019 (bound name)
    ExtraDataList();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    long refCount;           // +00  src: reasoned (the count the smart pointer raises)
    uint8_t pad04[0x24];
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    Allocator allocator;
    BSTArrayBase base;
};

// The 3D models of a menu's items.  src: PC_PDB_2019 (class name); alignment src: reasoned (its offset +110)
class __declspec(align(16)) Inventory3DManager {
public:
    // src: PC_PDB_2019 (bound name)
    Inventory3DManager();
    uint8_t pad000[0x140];
};
class TESContainer;
// A list of the items in a container.  src: PC_PDB_2019 (class name)
class BGSInventoryList {
public:
    // src: PC_PDB_2019 (bound name)
    BGSInventoryList(const TESContainer* container, BSPointerHandle<TESObjectREFR> owner);
    uint8_t pad00[0x80];
};
class TESForm;

// The controller rumble.  src: PC_PDB_2019 (namespace name)
namespace Rumble {
    // Pauses the rumble while it lives.  src: PC_PDB_2019 (class name)
    class AutoRumblePause {
    public:
        // src: PC_PDB_2019 (bound name)
        AutoRumblePause();
        uint8_t pad00;
    };
}

// The events the player's input sends.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // The input contexts.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum INPUT_CONTEXT_ID {
        kContext_Gameplay = 1,
        kContext_Console = 2,
        kContext_Menu = 3,
    };
}
// The map of the game's controls.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound name)
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID context);
};
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;

// The menu helpers.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* soundName);
}
// A mode of the HUD.  src: PC_PDB_2019 (class name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QInspectMode();
}
// The messages to the HUD.  src: PC_PDB_2019 (namespace name)
namespace SendHUDMessage {
    // src: PC_PDB_2019 (bound name)
    void ClearMessages();
}
// SendHUDMessage::PopHudMode  // src: PC_PDB_2019 0x140ae1ff0 (the Buffout 4 PDB calls it PushHudMode)
void SendHUDMessage_PushHudMode(const HUDModeType& mode);

// The VATS screen effect.  src: PC_PDB_2019 (class name)
class VatsEffectControl {
public:
    // src: PC_PDB_2019 (bound name)
    static void Disable(bool immediate);
};
// Whether the VATS screen effect is on.  src: reasoned
extern bool VatsEffectControl_bEffectEnabled;
// Flags the crafting menus clear when one opens.  src: reasoned
extern bool bReverseSort;

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public GameMenuBase {
public:
    // What the menu highlights.  src: PC_PDB_2019 (enum name)
    enum HighlightMode {
    };
    // One mod choice.  src: PC_PDB_2019 (class name)
    class ModChoiceData;

    // src: PC_PDB_2019 (bound name)
    WorkbenchMenuBase(HighlightMode aeHighlightMode);
    virtual ~WorkbenchMenuBase();

    NiPointer<TESObjectREFR> spSharedContainerRef;                                // +E0
    NiPointer<TESObjectREFR> spWorkbenchContainerRef;                             // +E8
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> SharedContainersA;  // +F0
    Inventory3DManager _3DModelManager;                                           // +110
    BGSInventoryList OptimizedAutoBuildInv;                                       // +250
    BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;                // +2D0
    unsigned int uiModChoiceIndex;                                                // +2E8
    unsigned int uiLastModChoiceIndex;                                            // +2EC
    bool bRepairing;                                                              // +2F0
    bool bQueueHide;                                                              // +2F1
    bool bHiding;                                                                 // +2F2
    bool VATSWasEnabled;                                                          // +2F3
    NiPointer<TESObjectREFR> spWorkbenchRef;                                      // +2F8
    BSTSmartPointer<ExtraDataList> spRecipeExtraDataList;                         // +300
    NiPointer<NiNode> spdbItem3DGeometry;                                         // +308
    BSTArray<TESForm*, BSTArrayHeapAllocator> QueuedCraftingComponentsA;          // +310
    uint64_t uiSoundTimer;                                                        // +328
    HighlightMode eHighlightMode;                                                 // +330
    Rumble::AutoRumblePause AutoRumblePause;                                      // +334
    bool bInitialized;                                                            // +335
    bool bSoundsQueued;                                                           // +336
};


class TESBoundObject;
class NiAVObject;
class BGSKeyword;
class BGSComponent;

// One item of an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    // src: PC_PDB_2019 (bound name)
    BGSInventoryItem(TESBoundObject* object, ExtraDataList* extraData, unsigned int count);
    uint8_t pad00[0x10];
};

// The menus' view of an inventory.  src: PC_PDB_2019 (class name)
class InventoryUserUIInterface {
public:
    // src: PC_PDB_2019 (bound name)
    InventoryUserUIInterface();
    uint8_t pad00[0x80];
};

// The menus' inventory handles.  src: PC_PDB_2019 (namespace name)
namespace InventoryInterface {
    class Handle;
}
// InventoryInterface::Handle::Handle  // src: PC_PDB_2019 0x1401a34b0
void InventoryInterface_Handle_ctor_uint(InventoryInterface::Handle* handle, const unsigned int& id);
namespace InventoryInterface {
    // A handle to one item of an inventory.  src: PC_PDB_2019 (class name); layout src: reasoned
    class Handle {
    public:
        explicit Handle(const unsigned int& id) { InventoryInterface_Handle_ctor_uint(this, id); }
        unsigned int id;
    };
}
// The empty item handle.  src: reasoned
extern const unsigned int InventoryInterface_Handle_INVALID_HANDLE;

// The empty entry that ends every hash map's chains.  src: PC_PDB_2019 (deadbeef); use src: modding community
// (CommonLibF4: the sentinel)
extern void* BSTScatterTableKernel_deadbeef;
// A hash map of numbers.  src: PC_PDB_2019 (class name BSTHashMap); layout src: modding community (CommonLibF4)
struct ScrappableItemsHashMap {
    struct Entry;
    ScrappableItemsHashMap() : capacity(0), free(0), good(0), sentinel(&BSTScatterTableKernel_deadbeef), entries(0) {}

    uint8_t pad00[0xc];
    uint32_t capacity;     // +0C
    uint32_t free;         // +10
    uint32_t good;         // +14
    void* sentinel;        // +18
    uint64_t pad20;
    Entry* entries;        // +28
};

// A counted pointer that counts the object at +0.  src: PC_PDB_2019 (class name BSTSmartPointer)
class ExtraDataListPointer {
public:
    explicit ExtraDataListPointer(ExtraDataList* object) : ptr(object)
    {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    ExtraDataList* ptr;
};

// A loaded model.  src: PC_PDB_2019 (class name BSResource::RHandleType); layout src: reasoned
class ModelHandle {
public:
    ModelHandle() : entry(0) {}
    void* entry;
};
// A mod.  src: PC_PDB_2019 (namespace names)
namespace BGSMod {
    namespace Attachment {
        class Mod;
    }
}
class BSInputEnableLayer;

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and field names)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    ExamineMenu(WorkbenchMenuBase::HighlightMode aeHighlightMode);
    virtual ~ExamineMenu();

private:
    // src: PC_PDB_2019 (bound name)
    void SetUpExamineMenu();

public:
    // Gathers the components of the items.  src: PC_PDB_2019 (class name); layout src: reasoned
    class ComponentBuilderFunctor {
    public:
        ComponentBuilderFunctor() : count(0) {}
        BSTArray<BGSComponent*, BSTArrayHeapAllocator> components;   // +00
        uint64_t pad18;
        unsigned int count;                                           // +20
    };
    // Where the inspect mode is.  src: PC_PDB_2019 (enum name)
    enum INSPECT_MODE_STATE {
        kInspect_Off = 0,
    };

    ComponentBuilderFunctor ComponentFunctor;                       // +340
    INSPECT_MODE_STATE eInspectModeState;                           // +368
    unsigned int InventorySource;                                   // +36C
    InventoryUserUIInterface InvInterface;                          // +370
    InventoryInterface::Handle hModItem;                            // +3F0
    unsigned int ModStack;                                          // +3F4
    ScrappableItemsHashMap ScrappableItemsMap;                      // +3F8
    BSTArray<void*, BSTArrayHeapAllocator> ScrappingArrayA;         // +428
    BSTArray<void*, BSTArrayHeapAllocator> SlotObjects;             // +440
    ExtraDataListPointer spExtraDataList;                           // +458
    unsigned int uiSlotObjectIndex;                                 // +460
    Scaleform::GFx::Value ButtonAnimBase;                           // +468
    Scaleform::GFx::Value ItemList;                                 // +488
    Scaleform::GFx::Value ItemNameTextField;                        // +4A8
    Scaleform::GFx::Value ItemInfoList;                             // +4C8
    Scaleform::GFx::Value ModChoiceList;                            // +4E8
    Scaleform::GFx::Value ModSlotList;                              // +508
    Scaleform::GFx::Value CurrentModsList;                          // +528
    BGSInventoryItem ModdedInventoryItem;                           // +548
    bool bQueueItemHighlight;                                       // +558
    float ZoomDistance;                                             // +55C
    float LastFrameDelta;                                           // +560
    float MenuCursorLeftPct;                                        // +564
    float MenuCursorRightPct;                                       // +568
    float MenuCursorTopPct;                                         // +56C
    float MenuCursorBottomPct;                                      // +570
    BSTArray<BGSComponent*, BSTArrayHeapAllocator> QueuedSoundArray;  // +578
    ModelHandle hattachPointSource3D;                               // +590
    const BGSMod::Attachment::Mod* pNullMod;                        // +598
    Scaleform::GFx::Value RequirementsList;                         // +5A0
    Scaleform::GFx::Value ItemSelectList;                           // +5C0
    const BGSKeyword* pKeyword;                                     // +5E0
    bool bQueueChangeCameraPosition;                                // +5E8
    bool bReturnToInspect;                                          // +5E9
    bool bHighlightStoredItem;                                      // +5EA
    bool bTextEntry;                                                // +5EB
    bool bVirtualKeyboardPendingEvt;                                // +5EC
    bool InspectMode;                                               // +5ED
    bool InspectingSingleItem;                                      // +5EE
    bool InspectingFeaturedItem;                                    // +5EF
    bool ShowFeaturedItemMessage;                                   // +5F0
    char renameItemTo[260];                                         // +5F1
    char renameItemCancelState[260];                                // +6F5
    BSTSmartPointer<BSInputEnableLayer> spInputLayer;               // +800
};

// Builds the examine menu on the crafting menu base: its lists, item, values and flags, then sets it up.
// src: PC_PDB_2019 0x140b178e0
ExamineMenu::ExamineMenu(WorkbenchMenuBase::HighlightMode aeHighlightMode)
    : WorkbenchMenuBase(aeHighlightMode), eInspectModeState(kInspect_Off), InventorySource(0), hModItem(InventoryInterface_Handle_INVALID_HANDLE),
      ModStack(0), spExtraDataList(new ExtraDataList()), uiSlotObjectIndex(0),
      ModdedInventoryItem(0, spExtraDataList.ptr, 1), bQueueItemHighlight(false), ZoomDistance(0.0f),
      LastFrameDelta(0.0f), pNullMod(0), bQueueChangeCameraPosition(false), bReturnToInspect(false),
      bHighlightStoredItem(false), bTextEntry(false), bVirtualKeyboardPendingEvt(false), InspectMode(false),
      InspectingSingleItem(false), InspectingFeaturedItem(false), ShowFeaturedItemMessage(true)
{
    SetUpExamineMenu();
}
}   // namespace ns_ExamineMenu_ctor_WorkbenchMenuBase

// @f4 0x140b17b00
namespace ns_ExamineMenu_dtor {
class BSFixedString;
class UI {
public:
  bool GetMenuOpen(const BSFixedString &);
};
class BSFixedString;
class MenuCursor;
class BGSInventoryInterface;
class ControlMap;
class PipboyManager;
class PlayerCharacter;
class BSInputDeviceManager;
class BSKeyboardDevice;
struct BSKeyboardDeviceVirtuals {
  void *slots0[8];
  void (*Unk08)(BSKeyboardDevice *, bool);
};
class BSKeyboardDevice {
public:
  BSKeyboardDeviceVirtuals *pVirtuals;
  void Unk08(bool abValue) { pVirtuals->Unk08(this, abValue); }
};
class BSInputEnableLayer;
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern MenuCursor *BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
struct InputState {
  char controls[0x251];
  bool active;
};
extern InputState *BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern BSInputDeviceManager *BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern bool Main_bGameSystemsShouldUpdate;
extern PipboyManager *BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern PlayerCharacter *pPlayer_2;
extern ControlMap *BSTSingletonSDMBase_pinstanceS_ControlMap;
extern BSFixedString const &InterfaceStrings_QPipboyMenu();
class InventoryUserUIInterface;
extern void InventoryUserUIInterface_QueueListUpdate(InventoryUserUIInterface *);
extern void MenuCursor_SetCursorConstraints(MenuCursor *, float, float, float, float);
extern void BGSInventoryInterface_SetPlayerHasTakenStack(BGSInventoryInterface *, const unsigned &, unsigned);
extern BSKeyboardDevice *BSInputDeviceManager_QGamepad(BSInputDeviceManager *);
extern unsigned BSInputEnableLayer_DecRef(BSInputEnableLayer *);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(void *, void *, bool);
extern void PipboyManager_RaisePipboy(PipboyManager *);
extern void PlayerCharacter_UpdatePipboyRadNeedle(PlayerCharacter *);
extern void ExamineConfirmMenu_SetConfirmCallback(void *);
extern void ControlMap_SetTextEntryMode(ControlMap *, bool);
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *);
extern void BSResource_EntryQueue_Push_NiNode(void *, void *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
extern void ExtraDataList_dtor(void *);
extern void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(void *);
extern void InventoryInterface_Handle_dtor(void *);
extern void BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear(void *, bool);
extern void BSTEventSource_InvInterfaceStateChangeEvent_dtor(void *);

inline void FreeMemory(void *memory) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, memory, false);
}
struct InputLayerPointer {
  BSInputEnableLayer *ptr;
  void clear() {
    BSInputEnableLayer *old = ptr;
    if (old) {
      ptr = 0;
      if (!BSInputEnableLayer_DecRef(old))
        FreeMemory(old);
    }
  }
  ~InputLayerPointer() {
    BSInputEnableLayer *old = ptr;
    if (old && !BSInputEnableLayer_DecRef(old))
      FreeMemory(old);
  }
};
namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    void ObjectRelease(Value *, void *);
  };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  void *object;
  unsigned __int64 DataAux;
  bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
  ~Value() {
    if (IsManagedValue()) {
      pObjectInterface->ObjectRelease(this, object);
      pObjectInterface = 0;
    }
    Type = 0;
  }
};
} // namespace GFx
} // namespace Scaleform
template <class T> struct MenuArray : BSTArrayHeapAllocator, BSTArrayBase {
  ~MenuArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};
struct InventoryEntries {
  BSTArrayHeapAllocator storage;
  BSTArrayBase elements;
  ~InventoryEntries() {
    BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear(this, true);
    BSTArrayBase_dtor(&elements);
    BSTArrayHeapAllocator_dtor(&storage);
  }
};
struct ChangeEvents {
  char state[0x60];
  ~ChangeEvents() { BSTEventSource_InvInterfaceStateChangeEvent_dtor(this); }
};
class InventoryUserUIInterface {
  ChangeEvents events;
  InventoryEntries entries;
  unsigned char state[8];
};
struct ModItemHandle {
  unsigned id;
  ~ModItemHandle() { InventoryInterface_Handle_dtor(this); }
};
struct ScrapMap {
  char policy[8], table[40];
  ~ScrapMap() { BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(table); }
};
class BGSInventoryItem {
  char state[16];

public:
  ~BGSInventoryItem();
};
struct ExtraDataList {
  long refCount;
};
struct ExtraListPtr {
  ExtraDataList *ptr;
  ~ExtraListPtr() {
    ExtraDataList *old = ptr;
    if (old && !_InterlockedDecrement(&old->refCount)) {
      ExtraDataList_dtor(old);
      FreeMemory(old);
    }
  }
};
struct ModelEntry;
struct ModelQueue {
  unsigned lock;
  ModelEntry *head, **tail;
};
extern void BSResource_EntryQueue_Push_NiNode(void *, void *);
struct ReleaseQueue {
  ModelQueue buckets[512];
  volatile unsigned step;
  void PushAbsolute(ModelEntry *entry, unsigned n) {
    BSResource_EntryQueue_Push_NiNode(&buckets[n % 512], entry);
  }
  void Push(ModelEntry *entry, unsigned delay) {
    PushAbsolute(entry, step + delay);
  }
};
struct ModelDatabase {
  char cacheAndStreamer[0x88700];
  ReleaseQueue queue;
};
extern ModelDatabase *BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *);

struct ModelHandle {
  ModelEntry *entry;
  ~ModelHandle() {
    ModelEntry *current = entry;
    if (current) {
      ModelDatabase *db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(current))
        db->queue.Push(current, 511);
    }
  }
};
class SWFToCodeFunctionHandler {
public:
  virtual ~SWFToCodeFunctionHandler();
  void *movie;
};
class BSInputEventUser {
public:
  virtual ~BSInputEventUser();
};
class WorkbenchMenuBase : public SWFToCodeFunctionHandler,
                          public BSInputEventUser {
public:
  char menuState[0x120 - 0x18];
  unsigned char menuFlags;
  char workbenchState[0x340 - 0x121];
  virtual ~WorkbenchMenuBase();
};
class ExamineMenu : public WorkbenchMenuBase {
public:
  MenuArray<void *> componentItems;
  char componentState[0x370 - 0x358];
  InventoryUserUIInterface InvInterface;
  ModItemHandle hModItem;
  unsigned ModStack;
  ScrapMap ScrappableItemsMap;
  MenuArray<void *> ScrappingArrayA, SlotObjects;
  ExtraListPtr spExtraDataList;
  unsigned uiSlotObjectIndex;
  Scaleform::GFx::Value ButtonAnimBase, ItemList, ItemNameTextField,
      ItemInfoList, ModChoiceList, ModSlotList, CurrentModsList;
  BGSInventoryItem ModdedInventoryItem;
  bool bQueueItemHighlight;
  float ZoomDistance, LastFrameDelta, MenuCursorLeftPct, MenuCursorRightPct,
      MenuCursorTopPct, MenuCursorBottomPct;
  MenuArray<void *> QueuedSoundArray;
  ModelHandle hattachPointSource3D;
  void *pNullMod;
  Scaleform::GFx::Value RequirementsList, ItemSelectList;
  void *pKeyword;
  bool bQueueChangeCameraPosition, bReturnToInspect, bHighlightStoredItem,
      bTextEntry, bVirtualKeyboardPendingEvt, InspectMode, InspectingSingleItem,
      InspectingFeaturedItem, ShowFeaturedItemMessage;
  char renameItemTo[260], renameItemCancelState[260];
  InputLayerPointer spInputLayer;
  virtual ~ExamineMenu();
};
// src: PC_PDB_2019 0x140b17b00
ExamineMenu::~ExamineMenu() {
  UI *ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
  if (ui->GetMenuOpen(InterfaceStrings_QPipboyMenu()))
    InventoryUserUIInterface_QueueListUpdate(&InvInterface);
  menuFlags &= ~0x20;
  MenuCursor_SetCursorConstraints(BSTSingletonSDMBase_pinstanceS_MenuCursor, MenuCursorLeftPct, MenuCursorRightPct,
                MenuCursorTopPct, MenuCursorBottomPct);
  if (InspectingFeaturedItem)
    BGSInventoryInterface_SetPlayerHasTakenStack(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, hModItem.id, ModStack);
  BSTSingletonSDMBase_pinstanceS_PlayerControls->active = false;
  BSInputDeviceManager_QGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)->Unk08(true);
  spInputLayer.clear();
  ZoomDistance = 0.0f;
  if (Main_bGameSystemsShouldUpdate && BSTSingletonSDMBase_pinstanceS_PipboyManager)
    PipboyManager_RaisePipboy(BSTSingletonSDMBase_pinstanceS_PipboyManager);
  PlayerCharacter_UpdatePipboyRadNeedle(pPlayer_2);
  ExamineConfirmMenu_SetConfirmCallback(0);
  if (bTextEntry)
    ControlMap_SetTextEntryMode(BSTSingletonSDMBase_pinstanceS_ControlMap, false);
}
}   // namespace ns_ExamineMenu_dtor

// @f4 0x140b19860
namespace ns_ExamineMenu_CreateAutoBuildArray {
class BGSConstructibleObject;
class TESForm;
class TESBoundObject;
class ScrapHeap;
class ExamineMenu;

namespace Scaleform {
namespace GFx {
class Value;
}
}

namespace BGSTypedFormValuePair {
union SharedVal;
}

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

// The shared base declaration does not yet expose these members.
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

protected:
    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* element) : element(element) {}
    const T& operator*() const { return *element; }
    BSTArrayConstIterator& operator++()
    {
        ++element;
        return *this;
    }
    bool operator!=(const BSTArrayConstIterator& other) const { return element != other.element; }

private:
    const T* element;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }

    typedef BSTArrayConstIterator<T> const_iterator;
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }

    const_iterator begin() const
    {
        if (!this->size)
            return const_iterator(nullptr);
        return const_iterator(static_cast<const T*>(this->data));
    }

    const_iterator end() const
    {
        if (!this->size)
            return const_iterator(nullptr);
        return const_iterator(static_cast<const T*>(this->data) + this->size);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    ~BSScrapArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class BGSInventoryList {
    uint64_t inventoryState[0x80 / sizeof(uint64_t)];
};

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> > RequiredItems;
typedef BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> > AvailableComponents;

class WorkbenchMenuBase {
public:
    bool GenerateBestRecipe(RequiredItems* required, const BGSInventoryList& inventory,
                            AvailableComponents& available);

protected:
    struct ModChoiceData {
        TESForm* result;
        BGSConstructibleObject* recipe;
        RequiredItems* requiredItems;
        uint64_t conditionState[4];
    };

    uint64_t menuState[0x250 / sizeof(uint64_t)];
    BGSInventoryList optimizedAutoBuildInventory;
    BSTArray<ModChoiceData> modChoices;
    unsigned int selectedModChoice;
};

// The out-of-line call operator of the component visitor.
struct AutoBuildVisitor {
    ExamineMenu* menu;
    const AvailableComponents* available;
    unsigned int* satisfiedCount;
    Scaleform::GFx::Value* output;
    bool* visitedComponent;

    BSContainer::ForEachResult operator()(TESForm* form, unsigned int requiredCount) const;
};

extern "C" BSContainer::ForEachResult ExamineMenu_lambda_9c81b566_operator_call(const AutoBuildVisitor& visitor, TESForm* form,
                                                     unsigned int requiredCount);

union BGSTypedFormValuePair::SharedVal {
    unsigned int count;
    float value;
};

inline BSContainer::ForEachResult AutoBuildVisitor::operator()(TESForm* form, unsigned int requiredCount) const
{
    return ExamineMenu_lambda_9c81b566_operator_call(*this, form, requiredCount);
}

namespace BGSTypedFormValuePair {
template <class Visitor>
void ForEachPair(const Visitor& visitor, const RequiredItems* items)
{
    if (!items)
        return;

    for (const auto& item : *items) {
        if (visitor(item.first, item.second.count) == BSContainer::kStop)
            break;
    }
}
}

class ExamineMenu : public WorkbenchMenuBase {
public:
    unsigned int CreateAutoBuildArray(Scaleform::GFx::Value& output);
};

// src: PC_PDB_2019 0x140b19860
unsigned int ExamineMenu::CreateAutoBuildArray(Scaleform::GFx::Value& output)
{
    unsigned int satisfiedCount = 0;
    if (modChoices[selectedModChoice].recipe) {
        AvailableComponents available;
        GenerateBestRecipe(modChoices[selectedModChoice].requiredItems, optimizedAutoBuildInventory, available);

        bool visitedComponent = false;
        AutoBuildVisitor visitor;
        visitor.menu = this;
        visitor.available = &available;
        visitor.satisfiedCount = &satisfiedCount;
        visitor.visitedComponent = &visitedComponent;
        const RequiredItems* requiredItems = modChoices[selectedModChoice].requiredItems;
        visitor.output = &output;
        BGSTypedFormValuePair::ForEachPair(visitor, requiredItems);
    }
    return satisfiedCount;
}
}   // namespace ns_ExamineMenu_CreateAutoBuildArray

// @f4 0x140b1ec30
namespace ns_ExamineMenu_ConsumeSelectedItems {
// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_dtor(BSTArrayBase* array);

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

class ScrapHeap;

// A BSTArray in scrap memory.  src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    __forceinline ~BSScrapArray()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    __forceinline void DestructItems(uint32_t start, uint32_t count)
    {
        T* item = static_cast<T*>(data) + start;
        for (uint32_t i = 0; i < count; ++i, ++item) {
            item->~T();
        }
    }
    T* GetData() const { return static_cast<T*>(data); }
    T* begin() const { return size == 0 ? 0 : GetData(); }
    T* end() const { return size == 0 ? 0 : GetData() + size; }

    // Visits each element while the functor goes on.  src: PC_PDB_2019 (template name)
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        T* it = begin();
        T* last = end();
        for (; it != last; ++it) {
            BSContainer::ForEachResult result = functor(*it);
            if (result != BSContainer::kContinue) {
                return result;
            }
        }
        return BSContainer::kContinue;
    }
};


class TESForm;
class TESBoundObject;
class TESObjectREFR;
class BGSSoundDescriptorForm;

// A pair of values.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() const { return static_cast<T*>(this->data); }
    T* begin() const { return size == 0 ? 0 : GetData(); }
    T* end() const { return size == 0 ? 0 : GetData() + size; }
};

// Forms with typed values, as kept in a recipe.  src: PC_PDB_2019 (class name)
class BGSTypedFormValuePair {
public:
    // The value of a pair.  src: PC_PDB_2019 (class name)
    union SharedVal {
        unsigned int i;
        float f;
    };
};
typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> RecipeComponentArray;

// The items of a reference.  src: PC_PDB_2019 (class name)
class BGSInventoryList {
public:
    uint8_t pad00[0x80];
};

// The workbench helpers.  src: PC_PDB_2019 (namespace name)
namespace nsWorkbenchUtils {
    // src: PC_PDB_2019 (bound name)
    void GiveSpareChangeToPlayer(RecipeComponentArray* requiredItems,
        BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& usedItems, TESObjectREFR& container, bool silent);
}

// The player.  src: PC_PDB_2019 (PlayerCharacter* pinstanceS)
extern TESObjectREFR* pPlayer_2;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name, virtual order and layout)
class WorkbenchMenuBase : public IMenu {
public:
    // One possible modification.  src: PC_PDB_2019 (class name); layout src: reasoned (0x38 bytes)
    struct ModChoiceData {
        const void* mod;                         // +00
        void* recipe;                            // +08
        RecipeComponentArray* requiredItems;     // +10
        uint8_t pad18[0x20];
    };

    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    // The selected modification, if any.  src: reasoned (it returns the entry of ModChoiceArray at
    // uiModChoiceIndex)
    virtual ModChoiceData* GetCurrentModChoiceData();

    // src: PC_PDB_2019 (bound names)
    bool GenerateBestRecipe(RecipeComponentArray* requiredItems, const BGSInventoryList& inventory,
        BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& itemsToUse);
    void QueueCraftingComponent(TESForm* component);
    void StartCraftingSoundLoop(const BGSSoundDescriptorForm* sound);

protected:
    // src: PC_PDB_2019 (bound names)
    void RemoveItemFromWorkshopContainers(TESBoundObject* object, unsigned int count);
    void UpdateOptimizedAutoBuildInv();

public:
    uint8_t pad08[0xe0];
    TESObjectREFR* spWorkbenchContainerRef;     // +E8  (a NiPointer<TESObjectREFR>)
    uint8_t padF0[0x160];
    BGSInventoryList OptimizedAutoBuildInv;     // +250
    uint8_t pad2D0[0x70];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (bound name)
    void ConsumeSelectedItems(bool abAutobuild, const BGSSoundDescriptorForm* apConsumeSound);
};

// Uses up the components of the selected recipe: picks the best items for it, gives back the spare change, removes
// the items from the workshop containers, queues the crafting sounds of the components and refreshes the
// auto-build inventory.
// src: PC_PDB_2019 0x140b1ec30
void ExamineMenu::ConsumeSelectedItems(bool abAutobuild, const BGSSoundDescriptorForm* apConsumeSound)
{
    BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> > itemsToUse;
    GenerateBestRecipe(GetCurrentModChoiceData()->requiredItems, OptimizedAutoBuildInv, itemsToUse);
    TESObjectREFR* container = spWorkbenchContainerRef ? spWorkbenchContainerRef : pPlayer_2;
    nsWorkbenchUtils::GiveSpareChangeToPlayer(GetCurrentModChoiceData()->requiredItems, itemsToUse, *container, false);
    BSTTuple<TESBoundObject*, unsigned int>* it = itemsToUse.begin();
    BSTTuple<TESBoundObject*, unsigned int>* last = itemsToUse.end();
    for (; it != last; ++it) {
        RemoveItemFromWorkshopContainers(it->first, it->second);
    }
    RecipeComponentArray* components = GetCurrentModChoiceData()->requiredItems;
    if (components) {
        BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>* it = components->begin();
        BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>* end = components->end();
        for (; it != end; ++it) {
            QueueCraftingComponent(it->first);
        }
    }
    if (apConsumeSound) {
        StartCraftingSoundLoop(apConsumeSound);
    }
    UpdateOptimizedAutoBuildInv();
}
}   // namespace ns_ExamineMenu_ConsumeSelectedItems

// @f4 0x140b1edc0
namespace ns_ExamineMenu_UpdateItemCard {
namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(0) {}
    ~Value()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsNull() const { return (Type & 0x8F) == 1; }
    bool IsDisplayObject() const { return (Type & 0x8F) == 0xA; }

    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* presult = 0, const Value* pargs = 0, unsigned __int64 nargs = 0)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        bool BValue;
    } mValue;
    unsigned __int64 DataAux;
};

}
}

class TESBoundObject;

class TBO_InstanceData {
public:
    virtual void DeleteThis(uint32_t auiFlags);

    volatile long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0)
            pPtr->DeleteThis(1);
    }

    T* pPtr;
};

template <class T>
class BSTInstanceDataPointer {
public:
    BSTInstanceDataPointer() : pPtr(0) {}
    ~BSTInstanceDataPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0)
            p->DeleteThis(1);
    }

    T* pPtr;
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* pStackData;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& aHandleID) const;
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

template <class T, uint32_t N>
class BSTSmallArray {
public:
    const T* QBuffer() const
    {
        if (uiLocal & 0x80000000)
            return (const T*)&Buffer;
        return Buffer.pData;
    }
    const T& operator[](uint32_t i) const { return QBuffer()[i]; }

    uint32_t uiLocal;
    union {
        T* pData;
        T Local[N];
    } Buffer;
    uint32_t uiSize;
};

struct InventoryUserUIInterfaceEntry {
    uint32_t HandleID;
    BSTSmallArray<uint16_t, 4> StackIndex;
};

extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

template <class A, class B>
struct BSTTuple {
    BSTTuple(A a, B b) : first(a), second(b) {}
    BSTTuple(const BSTTuple& r) : first(r.first), second(r.second) {}

    A first;
    B second;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void push_back(const T& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF)
        {
            T* p = (T*)data + index;
            if (p)
                new (p) T(item);
        }
    }

    static void BSTArrayBase_ctor(BSTArrayBase* apArray);
    static void BSTArrayBase_dtor(BSTArrayBase* apArray);
};

namespace InventoryUserUIUtils {
void PopulateItemCardInfo_Helper(Scaleform::GFx::Value& arInfoObj, const BGSInventoryItem& arItem, uint32_t auiStackIndex, BSScrapArray<BSTTuple<const BGSInventoryItem*, uint32_t> >& arComparisonItems, bool abForceUpdate);
}

void BGSObjectInstanceExtra_CreateBaseInstanceData(const void* apObject, TESBoundObject* apBase, void* apOut);

class ExamineMenu {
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
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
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
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual const void* GetCurrentObjectExtra();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void UpdateModdedInventoryItem();

protected:
    virtual void UpdateItemCard(bool abCompare);

    int GetSelectedIndex() const;
    bool GetCurrentModSelected();
    void GetInitialInstanceData(BSTSmartPointer<TBO_InstanceData>& arspData);

    const BGSInventoryItem* GetModdedInventoryItem()
    {
        if (!ModdedInventoryItem.pObject)
            UpdateModdedInventoryItem();
        return ModdedInventoryItem.pObject ? &ModdedInventoryItem : 0;
    }

public:
    char pad08[0x18];
    Scaleform::GFx::Value MenuObj;
    char pad40[0x2f8 - 0x40];
    void* pCompareItem;
    char pad300[0x3d0 - 0x300];
    InventoryUserUIInterfaceEntry* pEntries;
    uint32_t uiCapacity;
    uint32_t uiPad3dc;
    uint32_t uiEntryCount;
    uint32_t uiPad3e4;
    bool bEntriesLocked;
    char pad3e9[0x4c8 - 0x3e9];
    Scaleform::GFx::Value ItemInfoList;
    char pad4e8[0x548 - 0x4e8];
    BGSInventoryItem ModdedInventoryItem;
};

void ExamineMenu::UpdateItemCard(bool abCompare)
{
    bool bCompare = abCompare;
    if (!pCompareItem)
        bCompare = false;
    Scaleform::GFx::Value infoObj;
    ItemInfoList.GetMember("InfoObj", &infoObj);
    int iIndex = GetSelectedIndex();
    const InventoryUserUIInterfaceEntry* pEntry;
    if (!bEntriesLocked && iIndex >= 0 && (uint32_t)iIndex < uiEntryCount)
        pEntry = &pEntries[(uint32_t)iIndex];
    else
        pEntry = &InventoryUserUIInterface_INVALID_ENTRY;
    const BGSInventoryItem* pItem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(pEntry->HandleID);
    bool bModSelected = GetCurrentModSelected();
    BSTInstanceDataPointer<TBO_InstanceData> spcurrentExtra;
    const void* pExtra = GetCurrentObjectExtra();
    const BGSInventoryItem* pModded = GetModdedInventoryItem();
    if (pExtra && pModded)
        BGSObjectInstanceExtra_CreateBaseInstanceData(pExtra, pModded->pObject, &spcurrentExtra);
    BSTSmartPointer<TBO_InstanceData> spinitialExtra;
    GetInitialInstanceData(spinitialExtra);
    const BGSInventoryItem* pCurrent = GetModdedInventoryItem();
    if (!infoObj.IsNull() && pCurrent && pItem)
    {
        BSScrapArray<BSTTuple<const BGSInventoryItem*, uint32_t> > comparisonItems;
        if (bCompare && !bModSelected)
            comparisonItems.push_back(BSTTuple<const BGSInventoryItem*, uint32_t>(pItem, pEntry->StackIndex[0]));
        else
            comparisonItems.push_back(BSTTuple<const BGSInventoryItem*, uint32_t>(pCurrent, 0));
        InventoryUserUIUtils::PopulateItemCardInfo_Helper(infoObj, *GetModdedInventoryItem(), 0, comparisonItems, true);
    }
    MenuObj.Invoke("RefreshItemCard");
}
}   // namespace ns_ExamineMenu_UpdateItemCard

// @f4 0x140b213c0
namespace ns_ExamineMenu_ShouldShowModSlot {
// A reference-counted object; the low 10 bits of the count are references from handles.  src: PC_PDB_2019 (class
// name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

// A record of the game's data.  src: PC_PDB_2019 (class name)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x18];
};

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: BSHandleRefObject at
// +20)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : ptr(other.ptr)
    {
        T* object = other.ptr;
        if (object) {
            object->IncRefCount();
        }
        ptr = object;
    }
    ~NiPointer()
    {
        if (ptr) {
            ptr->DecRefCount();
        }
    }
    T* ptr;
};

class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: PC_PDB_2019 0x141b10d50 (called by placeholder: BSTArray.h does not declare
// it)
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
    uint32_t itemSize);
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_dtor(BSTArrayBase* array);

// A BSTArray in scrap memory.  src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit BSScrapArray(uint32_t count)
    {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void DestructItems(uint32_t start, uint32_t count)
    {
        T* item = static_cast<T*>(data) + start;
        for (uint32_t i = 0; i < count; ++i, ++item) {
            item->~T();
        }
    }
    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (static_cast<T*>(data) + index) T(value);
        }
    }
};

class BGSKeyword;

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 (class name)
    class Stack;
    // src: PC_PDB_2019 (bound name)
    const Stack* GetStackAt(unsigned int index) const;
};

// The interface helpers.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    bool ShouldShowModSlot(const BGSKeyword* keyword, const BGSInventoryItem* item, const BGSInventoryItem::Stack* stack,
        const BSScrapArray<NiPointer<TESObjectREFR> >& containers);
}

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }

    unsigned int handle;                     // +00
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t pad0C;
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10
    uint32_t stackCount;                     // +18
    uint32_t pad1C;
};
// The entry used for an index out of range.  src: reasoned
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    // The entry at an index, or the empty one.  src: reasoned
    const InventoryUserUIInterfaceEntry& GetEntry(int index) const
    {
        return !updating && index >= 0 && unsigned int(index) < entryCount ? entries[unsigned int(index)]
                                                                            : InventoryUserUIInterface_INVALID_ENTRY;
    }

    uint8_t pad00[0x60];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint32_t pad74;
    bool updating;                            // +78
    uint8_t pad79[7];
};

// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound name)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0xd8];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    NiPointer<TESObjectREFR> spSharedContainerRef;    // +E0
    uint8_t padE8[0x258];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (bound names)
    virtual bool ShouldShowModSlot(const BGSKeyword* apKeyword);
    int GetSelectedIndex() const;

public:
    uint8_t pad340[0x30];
    InventoryUserUIInterface InvInterface;            // +370  src: PC_PDB_2019 (field name)
};

// Whether the mod slot of a keyword is shown for the selected item, given the shared container.
// src: PC_PDB_2019 0x140b213c0
bool ExamineMenu::ShouldShowModSlot(const BGSKeyword* apKeyword)
{
    const InventoryUserUIInterfaceEntry& entry = InvInterface.GetEntry(GetSelectedIndex());
    const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(entry.handle);
    const BGSInventoryItem::Stack* stack = item ? item->GetStackAt(entry.GetFirstStack()) : 0;
    BSScrapArray<NiPointer<TESObjectREFR> > containerToEvalA(1);
    containerToEvalA.PushBack(spSharedContainerRef);
    return UIUtils::ShouldShowModSlot(apKeyword, item, stack, containerToEvalA);
}
}   // namespace ns_ExamineMenu_ShouldShowModSlot

// @f4 0x140b29550
namespace ns_ExamineMenu_lambda_14f0d974_operator_call {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The core of BSTSmallArrayHeapAllocator<8>: the capacity, a "local storage" bit, then the heap block or the
// local items.  src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
struct Unknown_SmallAllocator {
    uint32_t capacity : 31;
    uint32_t local : 1;
    void* data;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown_SmallFunctor {
    const void* const* vtable;
    Unknown_SmallAllocator* allocator;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_ScrapFunctor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase,
// BSTSmallArrayHeapAllocatorCore::Deallocate)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTSmallArrayHeapAllocatorCore_Deallocate(Unknown_SmallAllocator* allocator) throw();

// A BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >.
struct Unknown_IndexArray {
    Unknown_IndexArray()
    {
        allocator.capacity = 0;
        allocator.local = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_IndexArray()
    {
        if (allocator.local || allocator.data) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    uint16_t* GetData()
    {
        uint16_t* pData;
        if (allocator.local) {
            pData = reinterpret_cast<uint16_t*>(&allocator.data);
        } else {
            pData = static_cast<uint16_t*>(allocator.data);
        }
        return pData;
    }

    void Add(const uint16_t& item)
    {
        Unknown_SmallFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint16_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&GetData()[index]) uint16_t(item);
        }
    }

    Unknown_SmallAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >::BSTArray(const BSTArray&).  src: f4decomp_symbols.json
Unknown_IndexArray* BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(Unknown_IndexArray* array, const Unknown_IndexArray& aCopy);

// src: f4decomp_symbols.json
class ExtraDataList {
public:
    bool CompareListForUI(const ExtraDataList& other) const;
};

// A BSTSmartPointer<ExtraDataList>.
class Unknown_ExtraPtr {
public:
    ExtraDataList& operator*() const { return *pointer; }
    ExtraDataList* operator->() const { return pointer; }

    ExtraDataList* pointer;
};

// A stack of an inventory item: its extra data at 0x18.  src: PC_PDB_2019 (BGSInventoryItem::Stack)
class Unknown_Stack {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Unknown_ExtraPtr extra;
};

// One entry of the list being built: a stack and the indices that share its extra data.
struct Unknown_EntryInfo {
    const Unknown_Stack* stack;
    Unknown_IndexArray indices;
};

// A position in the list.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_EntryInfo* item) : item(item) {}
    Unknown_EntryInfo& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_EntryInfo* item;
};

// A BSScrapArray of entries.
struct Unknown_EntryArray {
    Unknown_Iterator begin()
    {
        Unknown_EntryInfo* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown_EntryInfo*>(allocator.data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_EntryInfo* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_EntryInfo*>(allocator.data) + base.size;
        }
        return Unknown_Iterator(last);
    }

    void Add(const Unknown_EntryInfo& item)
    {
        Unknown_ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_EntryInfo));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_EntryInfo* slot = static_cast<Unknown_EntryInfo*>(allocator.data) + index;
            if (slot) {
                slot->stack = item.stack;
                BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(&slot->indices, item.indices);
            }
        }
    }

    Unknown_ScrapAllocator allocator;
    BSTArrayBase base;
};

class Unknown_Item;

// The object asked whether an item belongs in the list.
class Unknown_Filter {
public:
    virtual void Unk000();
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
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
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
    virtual void Unk1a0();
    virtual bool Unk1a8(const Unknown_Item& item, uint16_t index);

    bool Accepts(const Unknown_Item& item, uint16_t index) { return Unk1a8(item, index); }
};

// The lambda's captures, all by reference.
struct Unknown_Lambda {
    uint32_t ExamineMenu_lambda_14f0d974_operator_call(const Unknown_Stack& arStack) const;

    Unknown_EntryArray* entries;
    uint16_t* index;
    Unknown_Filter** filter;
    Unknown_Item* item;
};

// Adds the index of the stack to every entry whose extra data the comparison does not reject; when there is none
// and the filter accepts the item, starts a new entry for the stack. Moves on to the next index.
// src: PC_PDB_2019 0x140b29550
uint32_t Unknown_Lambda::ExamineMenu_lambda_14f0d974_operator_call(const Unknown_Stack& arStack) const
{
    bool found = false;
    for (auto& entry : *entries) {
        if (!arStack.extra->CompareListForUI(*entry.stack->extra)) {
            entry.indices.Add(*index);
            found = true;
        }
    }
    if (!found) {
        if ((*filter)->Accepts(*item, *index)) {
            Unknown_EntryInfo newEntryInfo;
            newEntryInfo.stack = &arStack;
            newEntryInfo.indices.Add(*index);
            entries->Add(newEntryInfo);
        }
    }
    ++*index;
    return 1;
}
}   // namespace ns_ExamineMenu_lambda_14f0d974_operator_call
