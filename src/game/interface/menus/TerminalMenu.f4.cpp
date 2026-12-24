// Functions of game/interface/menus/TerminalMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140bc6dd0
namespace ns_TerminalMenu_ctor {
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(void* base);

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&static_cast<BSTArrayHeapAllocator&>(*this));
        BSTArrayBase_ctor(&size);
    }
};

class BSFixedString
{
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);

    const char* data;
};

namespace InterfaceStrings
{
const BSFixedString& QTerminalMenu();
}

class HUDModeType;

namespace HUDMode
{
const HUDModeType& QTerminalMode();
}

void SendHUDMessage_PushHudMode(const HUDModeType& mode);

namespace UIUtils
{
void KillScreenEffects();
}

namespace UserEvents
{
enum INPUT_CONTEXT_ID
{
    ICID_TERMINAL = 3,
};
}

class ControlMap
{
public:
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID context);
};

extern ControlMap* BSTSingletonSDMBase_pinstanceS_84;

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_SHOW = 1,
    UI_MESSAGE_HIDE = 3,
};

class UIMessageQueue
{
public:
    static UIMessageQueue* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_35; }

    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);

    static UIMessageQueue* BSTSingletonSDMBase_pinstanceS_35;
};

class UIMessage;

namespace Scaleform
{
template <class C>
class Ptr
{
public:
    Ptr& operator=(C* p)
    {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
    }

    C* pObject;
};

namespace GFx
{
class Movie
{
public:
    enum ScaleModeType
    {
        SM_NoScale,
        SM_ShowAll,
        SM_ExactFit,
        SM_NoBorder,
    };

    void AddRef();
    void Release();
};

class Value
{
public:
    Value() : pObjectInterface(nullptr), Type(0) {}

    void* pObjectInterface;  // 00
    uint32_t Type;           // 08
    void* mValue;            // 10
    uint64_t DataAux;        // 18
};
}  // namespace GFx
}  // namespace Scaleform

extern Scaleform::Ptr<Scaleform::GFx::Movie> TerminalMenuUtils_pHolotapeMovie;
extern __declspec(thread) uint32_t etMemContextS_2;
extern const char BSTScatterTableKernel_deadbeef_188[];

class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void RegisterFunctions();

    char pad08[0x10 - 0x08];
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const void* event);

    bool inputEventHandlingEnabled;  // 08
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    char pad20[0x40 - 0x20];
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;  // 40
    BSFixedString customRendererName;               // 48
    BSFixedString menuName;                         // 50
    uint32_t menuFlags;                             // 58
    char pad5C[0x64 - 0x5C];
    uint8_t depthPriority;  // 64
    char pad65[0x70 - 0x65];
};

class GameMenuBase : public IMenu
{
protected:
    GameMenuBase();

    char pad70[0xE0 - 0x70];
};

class BSScaleformManager
{
public:
    static BSScaleformManager* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_52; }

    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* fileName, const char* menuObjectPath,
                   Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);

    static BSScaleformManager* BSTSingletonSDMBase_pinstanceS_52;
};

class BSScaleformExternalTexture
{
public:
    BSScaleformExternalTexture();
    ~BSScaleformExternalTexture();

    char pad00[0x18];
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : refCount(0) {}

    long refCount;  // 08
};

class IStackCallbackFunctor : public BSIntrusiveRefCounted
{
public:
    virtual ~IStackCallbackFunctor();
};

class TerminalRunResultsCallback : public IStackCallbackFunctor
{
public:
    TerminalRunResultsCallback() : terminalHandle(0xFFFFFFFF), menu(nullptr) {}
    virtual ~TerminalRunResultsCallback();

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    uint32_t terminalHandle;  // 10
    void* menu;               // 18
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(nullptr) {}

    BSTSmartPointer& operator=(T* rhs)
    {
        T* oldPtr = ptr;
        if (rhs != oldPtr) {
            if (rhs) {
                _InterlockedIncrement(&rhs->refCount);
            }
            ptr = rhs;
            if (oldPtr && _InterlockedDecrement(&oldPtr->refCount) == 0) {
                delete oldPtr;
            }
        }
        return *this;
    }

    T* ptr;
};

class TLSValueScope
{
public:
    TLSValueScope(uint32_t value) : oldValue(etMemContextS_2) { etMemContextS_2 = value; }
    ~TLSValueScope() { etMemContextS_2 = oldValue; }

    uint32_t oldValue;
};

class TerminalMenu : public GameMenuBase
{
public:
    TerminalMenu(const UIMessage& message);

    Scaleform::GFx::Value terminalBase;      // E0
    Scaleform::GFx::Value headerText;        // 100
    Scaleform::GFx::Value bodyText;          // 120
    Scaleform::GFx::Value menuList;          // 140
    Scaleform::GFx::Value imageHolder;       // 160
    Scaleform::GFx::Value buttonHintBar;     // 180
    BSTArray<void*> menuItems;               // 1A0
    BSTArray<void*> bodyItems;               // 1B8
    BSTArray<void*> holotapes;               // 1D0
    char pad1E8[0x1F4 - 0x1E8];
    uint32_t value1F4;                       // 1F4
    uint32_t value1F8;                       // 1F8
    uint32_t value1FC;                       // 1FC
    const char* pageText;                    // 200
    char pad208[0x210 - 0x208];
    void* value210;                          // 210
    BSTSmartPointer<TerminalRunResultsCallback> spRunResultsCallback;  // 218
    BSScaleformExternalTexture imageTexture;  // 220
    uint32_t value238;                       // 238
    uint16_t value23C;                       // 23C
    uint32_t value240;                       // 240
    void* value248;                          // 248
    void* value250;                          // 250
    void* value258;                          // 258
    uint16_t value260;                       // 260
    uint8_t value262;                        // 262
};

// src: PC_PDB_2019 0x140bc6dd0
TerminalMenu::TerminalMenu(const UIMessage&)
    : value1F4(0), value1F8(0), value1FC(0), pageText(BSTScatterTableKernel_deadbeef_188), value210(nullptr), value238(0xFFFFFFFF), value23C(0), value240(0), value248(nullptr),
      value250(nullptr), value258(nullptr), value260(0), value262(0)
{
    customRendererName = InterfaceStrings::QTerminalMenu();
    spRunResultsCallback = new TerminalRunResultsCallback();
    TerminalMenuUtils_pHolotapeMovie = nullptr;
    menuFlags |= 0x8008409;
    BSTSingletonSDMBase_pinstanceS_84->PushInputContext(UserEvents::ICID_TERMINAL);
    if (BSScaleformManager::GetSingleton()->LoadMovie(*this, uiMovie, "TerminalMenu", "root1.TerminalBase_mc", Scaleform::GFx::Movie::SM_ExactFit, 0.0f)) {
        depthPriority = 9;
        SendHUDMessage_PushHudMode(HUDMode::QTerminalMode());
    } else {
        TLSValueScope scope(0x42);
        UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QTerminalMenu(), UI_MESSAGE_HIDE);
    }
    UIUtils::KillScreenEffects();
    UIMessageQueue::GetSingleton()->AddMessage(BSFixedString("TerminalMenuButtons"), UI_MESSAGE_SHOW);
}
}   // namespace ns_TerminalMenu_ctor

// @f4 0x140bc87c0
namespace ns_TerminalMenu_SetMode {
class ExtraDataList;
class TerminalMenu;

namespace detail {
template <class Char, bool CaseSensitive> class BSFixedString;
}

const char* GetTextAfterLocalizationId(const detail::BSFixedString<char, true>& text);

class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* buffer;
    };

    static MemoryManager& Instance();
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class DynamicMemoryManagementPol {
public:
    static void Free(void* memory)
    {
        if (memory)
            MemoryManager::Instance().Deallocate(memory, false);
    }
};

extern const char string_2[];

template <class Char, int StaticSize, class Policy> class BSStringT {
public:
    explicit BSStringT(const Char* text) : data(0), length(0), capacity(0) { Set(text); }
    ~BSStringT() { Policy::Free(data); }

    bool Set(const Char* text, size_t length = 0);
    size_t QLength() const { return length == 0xffff ? static_cast<unsigned int>(strlen(data)) : length; }
    const Char* c_str() const { return data ? data : string_2; }

private:
    Char* data;
    uint16_t length;
    uint16_t capacity;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class BSExtraData {};

class ExtraTextDisplayData : public BSExtraData {
public:
    void ReplaceTagsInString(BSString& text) const;
};

BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList* list);

class ExtraDataList {
public:
    template <class T> T* GetByType() const;
};

template <> inline ExtraTextDisplayData* ExtraDataList::GetByType<ExtraTextDisplayData>() const
{
    return static_cast<ExtraTextDisplayData*>(GetTextDisplayDataExtraData(this));
}

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (!(_InterlockedDecrement(&refCount) & 0x3ff))
            DeleteThis();
    }

private:
    long refCount;
};

class TESObjectREFR {
public:
    void DecRefCount() { handleRef.DecRefCount(); }
    const ExtraDataList* GetExtraList() const { return extraData; }

    char formComponents[0x20];
    BSHandleRefObject handleRef;
    char referenceComponents[0xd0];
    ExtraDataList* extraData;
};

// Pointer layout used by the handle manager. Callers release acquired references.
template <class T> class NiPointer {
public:
    NiPointer() : pointer(0) {}

    T* get() const { return pointer; }
    operator T*() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : bits(0) {}

private:
    unsigned int bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    T* Acquire();
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
class HandleManager;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T, class Handle> inline T* BSPointerHandle<T, Handle>::Acquire()
{
    NiPointer<T> reference;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, reference);
    return reference.get();
}

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool Invoke(void* object, Value* result, const char* method, const Value* args, uint64_t count, bool displayObject);
        bool SetMember(void* object, const char* name, const Value& value, bool displayObject);
        void ObjectRelease(Value* value, void* object);
    };

    Value(bool value) : objectInterface(0), type(kBoolean) { data.boolean = value; }
    Value(const char* value) : objectInterface(0), type(kString) { data.string = value; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        type = kUndefined;
    }

    const Value& operator=(const Value& rhs);
    bool Invoke(const char* method, Value* result, const Value* args, uint64_t count) const
    {
        return objectInterface->Invoke(data.object, result, method, args, count, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value) const
    {
        return objectInterface->SetMember(data.object, name, value, IsDisplayObject());
    }

protected:
    bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }
    bool IsManagedValue() const { return ((type >> 6) & 1) != 0; }
    void ReleaseManagedValue()
    {
        objectInterface->ObjectRelease(this, data.object);
        objectInterface = 0;
    }

private:
    enum Type : unsigned int { kUndefined = 0, kBoolean = 2, kString = 6, kDisplayObject = 10, kTypeMask = 0x8f };
    ObjectInterface* objectInterface;
    Type type;
    union {
        void* object;
        bool boolean;
        const char* string;
    } data;
    uint64_t auxiliary;
};
}
}

class BGSLocalizedString {
public:
    void SetString(const char* text);
};

class BGSNote {
public:
    enum Type { kAudio = 1, kProgram = 3 };
    char formComponents[0x100];
    uint8_t type;
};

class PlayerCharacter {
public:
    bool IsHolotapePlaying(BGSNote* tape) const;
    bool PauseHolotape(BGSNote* tape);
};

class BSFixedString {
    const char* data;
};

class TerminalImage {
public:
    virtual ~TerminalImage();

    const BSFixedString& QTexturePath() const { return path; }

private:
    BSFixedString path;
};

class BGSTerminal {
public:
    struct MenuItem {
        enum Flag { kReturnToTop = 1, kRefreshList = 2, kSubmenu = 4, kDisplayText = 8, kDisplayImage = 16 };
        const void* conditions;
        const void* responseText;
        union {
            BGSTerminal* submenu;
            const detail::BSFixedString<char, true>* text;
            const TerminalImage* image;
        };
        const void* entryText;
        uint16_t id;
        uint8_t flags;
    };
};


template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& value);
    unsigned int QSize() const { return size; }
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
    void Clear()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

enum UI_MESSAGE_TYPE { kHide = 3 };
class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type);
};

namespace InterfaceStrings {
const BSFixedString& QTerminalMenu();
}

namespace UIUtils {
void PlayMenuSound(const char* eventName);
}

namespace TerminalMenuUtils {
BGSTerminal* GetTopLevel();
const char* GetLoginScreenText();
BGSNote* GetCurrentHolotape(ObjectRefHandle& tapeHandle, unsigned int& ownerID, unsigned short& uniqueID);
}

namespace HackingGame {
void GenerateGameBoard();
}

namespace TESObjectREFR_Events {
void SendHolotapePlay(TESObjectREFR* tape, TESObjectREFR* terminal, unsigned int ownerID, unsigned short uniqueID);
}

extern TerminalMenu* HackingGame_pmenu;
extern BGSTerminal* TerminalMenuUtils_pTerminalObj;
extern BGSTerminal* TerminalMenuUtils_pDefaultTerminalObj;
extern NiPointer<TESObjectREFR> TerminalMenuUtils_spTerminalRef;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_35;
extern const char* sTerminalPasswordRequired_uValue_str;
extern Scaleform::GFx::Value HackingGame_TerminalMenuObj;
extern BSString HackingGame_strGameBoard;
extern PlayerCharacter* pPlayer_2;
extern const char* sPlayTape_uValue_str;
extern const char* sStopTape_uValue_str;
extern BGSLocalizedString TerminalMenuUtils_holotapeMenuItemHandler;
extern const char* sPleaseWaitHolotape_uValue_str;

namespace TerminalMenuUtils {
inline void CopyWithoutCarriageReturns(char* destination, const char* source)
{
    if (source) {
        do {
            const char character = *source;
            if (!character)
                break;
            if (character != '\r')
                *destination++ = character;
        } while (++source);
    }
    *destination = '\0';
}

inline void StripCarriageReturns(BSString& text)
{
    MemoryManager::AutoScrapBuffer scratch(text.QLength() + 1, 8);
    CopyWithoutCarriageReturns(static_cast<char*>(scratch.buffer), text.c_str());
    text.Set(static_cast<const char*>(scratch.buffer));
}

inline void PrepareTextForDisplay(BSString& text)
{
    StripCarriageReturns(text);
    if (!TerminalMenuUtils_spTerminalRef)
        return;

    const ExtraDataList* extraData = TerminalMenuUtils_spTerminalRef->GetExtraList();
    if (ExtraTextDisplayData* displayData = extraData->GetByType<ExtraTextDisplayData>())
        displayData->ReplaceTagsInString(text);
}
}

class TerminalMenu {
public:
    enum Mode {
        kDefault = 0,
        kHacking = 1,
        kLogin = 2,
        kMenu = 3,
        kText = 4,
        kImage = 5,
        kHolotape = 6,
        kWaitingForResponse = 7,
        kModeCount = 8
    };

    enum Element { kHeader = 0, kWelcome = 1, kBody = 2 };

    void SetMode(Mode nextMode);
    unsigned int GetSelectedIndex() const;
    void PopulateList();
    void SetHeaderText();
    void SetResponseText(const char* response, unsigned int duration);
    void SetWelcomeText();
    void SetDisplayText(const char* text);
    void SetDisplayImage(const BSFixedString& path);
    void ActivateList(bool active);
    void SetElementVisibility(Element element, bool visible);
    void UpdateBackButtonText();

private:
    struct ListItem {
        const BGSTerminal::MenuItem* item;
        const BGSTerminal* owner;
    };

    char menuInterfaces[0x20];
    Scaleform::GFx::Value root;
    char menuMovieState[0x160];
    BSTArray<ListItem> menuItems;
    char responseHistory[0x18];
    BSTArray<BGSTerminal*> terminalHistory;
    char actionState[0x58];
    Mode mode;
    char timers[0x1e];
    bool skipProgramLoadDelay;
};

// src: terminal menu symbol, corroborated by the mode transitions
void TerminalMenu::SetMode(Mode nextMode)
{
    switch (nextMode) {
    case kMenu:
        switch (mode) {
        case kMenu:
        case kWaitingForResponse: {
            const unsigned int itemCount = menuItems.QSize();
            if (GetSelectedIndex() < itemCount) {
                const BGSTerminal::MenuItem* item = menuItems[GetSelectedIndex()].item;
                if ((item->flags & BGSTerminal::MenuItem::kSubmenu) && item->submenu) {
                    BGSTerminal* submenu = item->submenu;
                    terminalHistory.Add(TerminalMenuUtils_pTerminalObj);
                    TerminalMenuUtils_pTerminalObj = submenu;
                    PopulateList();
                } else if (item->flags & BGSTerminal::MenuItem::kReturnToTop) {
                    if (TerminalMenuUtils_pDefaultTerminalObj) {
                        UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_35;
                        queue->AddMessage(InterfaceStrings::QTerminalMenu(), kHide);
                    } else {
                        TerminalMenuUtils_pTerminalObj = TerminalMenuUtils::GetTopLevel();
                        terminalHistory.Clear();
                        PopulateList();
                    }
                } else if (item->flags & BGSTerminal::MenuItem::kRefreshList) {
                    PopulateList();
                }
            }
            break;
        }
        case kDefault:
        case kHacking:
        case kLogin:
        case kHolotape:
            switch (mode) {
            case kHacking: {
                Scaleform::GFx::Value displayMode(false);
                root.Invoke("SetDisplayMode", 0, &displayMode, 1);
                break;
            }
            case kLogin:
                SetResponseText(0, 5000);
                break;
            case kHolotape:
                SetHeaderText();
                break;
            }
            SetWelcomeText();
            PopulateList();
            break;
        default:
            UIUtils::PlayMenuSound("UITerminalCharEnter");
            SetResponseText(0, 5000);
            PopulateList();
            break;
        }
        break;
    case kText: {
        const unsigned int itemCount = menuItems.QSize();
        if (GetSelectedIndex() < itemCount) {
            const BGSTerminal::MenuItem* item = menuItems[GetSelectedIndex()].item;
            if ((item->flags & BGSTerminal::MenuItem::kDisplayText) && item->text) {
                const char* localizedText = GetTextAfterLocalizationId(*item->text);
                if (localizedText) {
                    BSString text(localizedText);
                    TerminalMenuUtils::PrepareTextForDisplay(text);
                    SetDisplayText(text.c_str());
                    ActivateList(false);
                }
            }
        }
        break;
    }
    case kImage: {
        const unsigned int itemCount = menuItems.QSize();
        if (GetSelectedIndex() < itemCount) {
            const BGSTerminal::MenuItem* item = menuItems[GetSelectedIndex()].item;
            if ((item->flags & BGSTerminal::MenuItem::kDisplayImage) && item->image) {
                SetDisplayImage(item->image->QTexturePath());
                ActivateList(false);
            }
        }
        break;
    }
    case kWaitingForResponse:
        ActivateList(false);
        break;
    case kHacking:
        root.SetMember("welcomeText", sTerminalPasswordRequired_uValue_str);
        ActivateList(false);
        HackingGame_pmenu = this;
        HackingGame_TerminalMenuObj = root;
        HackingGame::GenerateGameBoard();
        {
            Scaleform::GFx::Value displayMode(true);
            root.Invoke("SetDisplayMode", 0, &displayMode, 1);
        }
        SetDisplayText(HackingGame_strGameBoard.c_str());
        break;
    case kHolotape: {
        ObjectRefHandle tapeHandle;
        unsigned int ownerID = 0;
        unsigned short uniqueID = 0;
        BGSNote* tape = TerminalMenuUtils::GetCurrentHolotape(tapeHandle, ownerID, uniqueID);
        if (tape) {
            if (tape->type == BGSNote::kAudio && pPlayer_2->IsHolotapePlaying(tape)) {
                TerminalMenuUtils_holotapeMenuItemHandler.SetString(pPlayer_2->PauseHolotape(tape) ? sStopTape_uValue_str : sPlayTape_uValue_str);
                nextMode = kMenu;
            } else {
                if (tape->type == BGSNote::kProgram && TerminalMenuUtils_pTerminalObj)
                    terminalHistory.Add(TerminalMenuUtils_pTerminalObj);
                UIUtils::PlayMenuSound("UITerminalHolotapeProgramLoad");
                SetElementVisibility(kHeader, false);
                SetElementVisibility(kWelcome, false);
                SetElementVisibility(kBody, false);
                ActivateList(false);
                SetResponseText(sPleaseWaitHolotape_uValue_str, skipProgramLoadDelay ? 0 : 2000);
                TESObjectREFR* tapeRef = tapeHandle.Acquire();
                TESObjectREFR_Events::SendHolotapePlay(tapeRef, TerminalMenuUtils_spTerminalRef.get(), ownerID, uniqueID);
                if (tapeRef)
                    tapeRef->DecRefCount();
            }
        }
        if (nextMode == kMenu)
            PopulateList();
        break;
    }
    case kLogin:
        SetElementVisibility(kWelcome, false);
        ActivateList(false);
        SetDisplayText(TerminalMenuUtils::GetLoginScreenText());
        break;
    }

    if (nextMode < kModeCount) {
        mode = nextMode;
        UpdateBackButtonText();
    }
}
}   // namespace ns_TerminalMenu_SetMode
