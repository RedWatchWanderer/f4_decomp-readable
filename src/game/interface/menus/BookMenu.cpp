// Functions of game/interface/menus/BookMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include <stdlib.h>
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x141257680
namespace ns_lambda_3917b636_operator_call_BookMenu {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_BookMenu(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BookMenu

// @f4 0x1412576d0
namespace ns_lambda_4b841932_operator_call_BookMenu {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BookMenu(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BookMenu

// @f4 0x141257890
namespace ns_BookMenu_dtor {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*);

// src: modding community, the mutable string stores 16-bit length and capacity.
struct BSString {
    char* data;
    uint16_t length;
    uint16_t capacity;


};

// src: modding community, the interface uses Scaleform values for movie objects.
namespace Scaleform {
namespace GFx {
struct Value {
    ~Value();

    void* objectInterface;
    uint32_t type;
    uint64_t value;
};

struct Movie;
}
}

void BSScaleformExternalTexture_dtor(Scaleform::GFx::Value*);
inline Scaleform::GFx::Value::~Value() {
    BSScaleformExternalTexture_dtor(this);
}

void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

// src: reasoned name, holds the values exposed to the book movie.
struct BookPageArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() {
        Scaleform::GFx::Value* page = static_cast<Scaleform::GFx::Value*>(data);
        if (page) {
            uint32_t count = size;
            if (count) {
                size_t remaining = count;
                do {
                    page->~Value();
                    ++page;
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
    }

    void Destroy() {
        Clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// src: RTTI and modding community.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct NiPointer {
    NiRefObject* object;

    void Reset() {
        NiRefObject* previous = object;
        if (previous) {
            object = nullptr;
            if (AtomicDecrement(&previous->refCount) == 0) {
                previous->DeleteThis();
            }
        }
    }

    void Release() {
        NiRefObject* previous = object;
        if (previous && AtomicDecrement(&previous->refCount) == 0) {
            previous->DeleteThis();
        }
    }
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

struct MenuVTable;

// src: RTTI.
class SWFToCodeFunctionHandler {
public:
    const MenuVTable* menuVTable;

    uint32_t refCount;
};

class BSInputEventUser {
public:
    const MenuVTable* inputVTable;
    bool inputEnabled;
    uint32_t inputContextState;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    struct MenuObject {
        void* objectInterface;
        uint32_t type;
        uint64_t value;
        void* displayObject;
    };

    MenuObject menuObject;
    Scaleform::GFx::Movie* movie;
    const char* customRendererName;
    const char* menuName;
    uint32_t menuFlags;
    uint32_t advancesWithoutRender;
    uint32_t depthPriority;
    uint32_t inputContext;
    void* menuViewport;
};

class GameMenuBase;
void GameMenuBase_dtor(GameMenuBase*);

class GameMenuBase : public IMenu {
protected:

    BSTArrayHeapAllocator shaderTargetAllocator;
    BSTArrayBase shaderTargetCount;
    void* shaderFilters;
    void* buttonHintBar;
    void* menuDisplay;
    float viewportLeft;
    float viewportRight;
    float viewportTop;
    float viewportBottom;
    void* screenFilter;
    void* colorFilter;
    void* menuRenderTarget;
    void* menuEffect;
    void* filterHolder;
    void* displayState;
};

class SimpleAnimationGraphManagerHolder;
void SimpleAnimationGraphManagerHolder_dtor(SimpleAnimationGraphManagerHolder*);

class SimpleAnimationGraphManagerHolder {
public:
    const MenuVTable* animationVTable;

    void* animationGraphManager;
    void* animationGraphOwner;
};

struct BSAnimationGraphEvent;
template <class Event>
class BSTEventSink {
public:
    const MenuVTable* eventVTable;
};

struct MenuGraphics;
struct AnimationManager;
struct MenuEventSource;
struct MenuEvent;
struct BookMenuRuntime {
    std::aligned_storage<0x1B0, 8>::type runtimeState;
    uint32_t openBookCount;
};

class BookMenu : public GameMenuBase,
                 public SimpleAnimationGraphManagerHolder,
                 public BSTEventSink<BSAnimationGraphEvent> {
public:
    ~BookMenu();

private:
    BookPageArray pages;
    NiPointer bookScene;
    NiPointer pageScene;
};

extern const MenuVTable BookMenu_vftable;
extern const MenuVTable BookMenu_vftable_2;
extern const MenuVTable BookMenu_vftable_3;
extern const MenuVTable BookMenu_vftable_4;
extern const MenuVTable BSTEventSink_BSAnimationGraphEvent_vftable;

extern BookMenu* pBookMenu_2;
extern void* BookMenu_pTextExtra;
extern void* BookMenu_pBookExtraDataList;
extern BSString BookMenu_strBookText;
extern TESObjectREFR* BookMenu_spBookREFR;
extern AnimationManager* BSTSingletonSDMBase_pinstanceS_291;
extern MenuGraphics* BSTSingletonSDMBase_pinstanceS_76;
extern BookMenuRuntime* ImageSpaceManager_pInstance;
extern MenuEventSource* BSTSingletonSDMBase_pinstanceS_35;

void UI3DSceneManager_DetachChild(AnimationManager*, NiRefObject*, unsigned int);
void UI3DSceneManager_PopLightScheme(AnimationManager*, unsigned int);
void* Interface3D_Renderer_GetByName(const char**);
void Interface3D_Renderer_Release(void*);
void* HUDMode_QBookMode();
void SendHUDMessage_PopHudMode(void*);
void PipboyManager_RaisePipboy(MenuGraphics*);
MenuEvent* InterfaceStrings_QVignetteMenu();
void UIMessageQueue_AddMessage(MenuEventSource*, MenuEvent*, unsigned int);

// src: RTTI, the destructor restores the BookMenu vtables before tearing down the book.
BookMenu::~BookMenu() {
    menuVTable = &BookMenu_vftable;
    inputVTable = &BookMenu_vftable_2;
    animationVTable = &BookMenu_vftable_3;
    eventVTable = &BookMenu_vftable_4;
    pBookMenu_2 = nullptr;
    pages.Clear();
    {
        BSString& text = BookMenu_strBookText;
        char* buffer = text.data;
        size_t required = 1;
        char* previous = buffer;
        if (static_cast<uint16_t>(required) > text.capacity) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            buffer = static_cast<char*>(MemoryManager_Instance_cbuffer.Allocate(required, 0, false));
            text.data = buffer;
            size_t allocated = buffer ? required : 0;
            text.capacity = allocated <= UINT16_MAX ? static_cast<uint16_t>(allocated) : UINT16_MAX;
            if (text.capacity < required) {
                required = text.capacity;
            }
        }
        if (buffer) {
            if (required) {
                buffer[0] = '\0';
                text.length = 0;
            } else {
                text.length = 0;
                text.capacity = 0;
                text.data = nullptr;
            }
            if (previous != text.data && previous) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(previous, false);
            }
        }
    }
    BookMenu_pTextExtra = nullptr;
    BookMenu_pBookExtraDataList = nullptr;
    UI3DSceneManager_DetachChild(BSTSingletonSDMBase_pinstanceS_291, bookScene.object, 3);
    bookScene.Reset();
    TESObjectREFR* book = BookMenu_spBookREFR;
    if (book) {
        BookMenu_spBookREFR = nullptr;
        book->DecRefCount();
    }
    UI3DSceneManager_PopLightScheme(BSTSingletonSDMBase_pinstanceS_291, 3);
    void* renderer = Interface3D_Renderer_GetByName(&customRendererName);
    if (renderer) {
        Interface3D_Renderer_Release(renderer);
    }
    SendHUDMessage_PopHudMode(HUDMode_QBookMode());
    if (BSTSingletonSDMBase_pinstanceS_76) {
        PipboyManager_RaisePipboy(BSTSingletonSDMBase_pinstanceS_76);
    }
    --ImageSpaceManager_pInstance->openBookCount;
    MenuEventSource* eventSource = BSTSingletonSDMBase_pinstanceS_35;
    UIMessageQueue_AddMessage(eventSource, InterfaceStrings_QVignetteMenu(), 3);

    pageScene.Release();
    bookScene.Release();
    pages.Destroy();
    eventVTable = &BSTEventSink_BSAnimationGraphEvent_vftable;
    SimpleAnimationGraphManagerHolder_dtor(this);
    GameMenuBase_dtor(this);
}
}   // namespace ns_BookMenu_dtor

// @f4 0x141258300
namespace ns_BookMenu_ShouldHandleEvent {
struct Object;

struct Object
{
	char pad00[0x108];
	unsigned __int64 u108;
};

unsigned char IMenu_ShouldHandleEvent();

unsigned char BookMenu_ShouldHandleEvent(Object* apThis)
{
	if (apThis->u108)
	{
	unsigned char r0 = IMenu_ShouldHandleEvent();
	unsigned __int64 v0 = r0;
	if ((unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_BookMenu_ShouldHandleEvent

// @f4 0x141258330
namespace ns_BookMenu_OnButtonEventRelease {
class TESObjectREFR;

// src: RTTI; PickUpObject is virtual slot 0xEC (+0x760), the slots before it are placeholders
class PlayerCharacter {
public:
    virtual void UnmappedSlot000();
    virtual void UnmappedSlot001();
    virtual void UnmappedSlot002();
    virtual void UnmappedSlot003();
    virtual void UnmappedSlot004();
    virtual void UnmappedSlot005();
    virtual void UnmappedSlot006();
    virtual void UnmappedSlot007();
    virtual void UnmappedSlot008();
    virtual void UnmappedSlot009();
    virtual void UnmappedSlot00A();
    virtual void UnmappedSlot00B();
    virtual void UnmappedSlot00C();
    virtual void UnmappedSlot00D();
    virtual void UnmappedSlot00E();
    virtual void UnmappedSlot00F();
    virtual void UnmappedSlot010();
    virtual void UnmappedSlot011();
    virtual void UnmappedSlot012();
    virtual void UnmappedSlot013();
    virtual void UnmappedSlot014();
    virtual void UnmappedSlot015();
    virtual void UnmappedSlot016();
    virtual void UnmappedSlot017();
    virtual void UnmappedSlot018();
    virtual void UnmappedSlot019();
    virtual void UnmappedSlot01A();
    virtual void UnmappedSlot01B();
    virtual void UnmappedSlot01C();
    virtual void UnmappedSlot01D();
    virtual void UnmappedSlot01E();
    virtual void UnmappedSlot01F();
    virtual void UnmappedSlot020();
    virtual void UnmappedSlot021();
    virtual void UnmappedSlot022();
    virtual void UnmappedSlot023();
    virtual void UnmappedSlot024();
    virtual void UnmappedSlot025();
    virtual void UnmappedSlot026();
    virtual void UnmappedSlot027();
    virtual void UnmappedSlot028();
    virtual void UnmappedSlot029();
    virtual void UnmappedSlot02A();
    virtual void UnmappedSlot02B();
    virtual void UnmappedSlot02C();
    virtual void UnmappedSlot02D();
    virtual void UnmappedSlot02E();
    virtual void UnmappedSlot02F();
    virtual void UnmappedSlot030();
    virtual void UnmappedSlot031();
    virtual void UnmappedSlot032();
    virtual void UnmappedSlot033();
    virtual void UnmappedSlot034();
    virtual void UnmappedSlot035();
    virtual void UnmappedSlot036();
    virtual void UnmappedSlot037();
    virtual void UnmappedSlot038();
    virtual void UnmappedSlot039();
    virtual void UnmappedSlot03A();
    virtual void UnmappedSlot03B();
    virtual void UnmappedSlot03C();
    virtual void UnmappedSlot03D();
    virtual void UnmappedSlot03E();
    virtual void UnmappedSlot03F();
    virtual void UnmappedSlot040();
    virtual void UnmappedSlot041();
    virtual void UnmappedSlot042();
    virtual void UnmappedSlot043();
    virtual void UnmappedSlot044();
    virtual void UnmappedSlot045();
    virtual void UnmappedSlot046();
    virtual void UnmappedSlot047();
    virtual void UnmappedSlot048();
    virtual void UnmappedSlot049();
    virtual void UnmappedSlot04A();
    virtual void UnmappedSlot04B();
    virtual void UnmappedSlot04C();
    virtual void UnmappedSlot04D();
    virtual void UnmappedSlot04E();
    virtual void UnmappedSlot04F();
    virtual void UnmappedSlot050();
    virtual void UnmappedSlot051();
    virtual void UnmappedSlot052();
    virtual void UnmappedSlot053();
    virtual void UnmappedSlot054();
    virtual void UnmappedSlot055();
    virtual void UnmappedSlot056();
    virtual void UnmappedSlot057();
    virtual void UnmappedSlot058();
    virtual void UnmappedSlot059();
    virtual void UnmappedSlot05A();
    virtual void UnmappedSlot05B();
    virtual void UnmappedSlot05C();
    virtual void UnmappedSlot05D();
    virtual void UnmappedSlot05E();
    virtual void UnmappedSlot05F();
    virtual void UnmappedSlot060();
    virtual void UnmappedSlot061();
    virtual void UnmappedSlot062();
    virtual void UnmappedSlot063();
    virtual void UnmappedSlot064();
    virtual void UnmappedSlot065();
    virtual void UnmappedSlot066();
    virtual void UnmappedSlot067();
    virtual void UnmappedSlot068();
    virtual void UnmappedSlot069();
    virtual void UnmappedSlot06A();
    virtual void UnmappedSlot06B();
    virtual void UnmappedSlot06C();
    virtual void UnmappedSlot06D();
    virtual void UnmappedSlot06E();
    virtual void UnmappedSlot06F();
    virtual void UnmappedSlot070();
    virtual void UnmappedSlot071();
    virtual void UnmappedSlot072();
    virtual void UnmappedSlot073();
    virtual void UnmappedSlot074();
    virtual void UnmappedSlot075();
    virtual void UnmappedSlot076();
    virtual void UnmappedSlot077();
    virtual void UnmappedSlot078();
    virtual void UnmappedSlot079();
    virtual void UnmappedSlot07A();
    virtual void UnmappedSlot07B();
    virtual void UnmappedSlot07C();
    virtual void UnmappedSlot07D();
    virtual void UnmappedSlot07E();
    virtual void UnmappedSlot07F();
    virtual void UnmappedSlot080();
    virtual void UnmappedSlot081();
    virtual void UnmappedSlot082();
    virtual void UnmappedSlot083();
    virtual void UnmappedSlot084();
    virtual void UnmappedSlot085();
    virtual void UnmappedSlot086();
    virtual void UnmappedSlot087();
    virtual void UnmappedSlot088();
    virtual void UnmappedSlot089();
    virtual void UnmappedSlot08A();
    virtual void UnmappedSlot08B();
    virtual void UnmappedSlot08C();
    virtual void UnmappedSlot08D();
    virtual void UnmappedSlot08E();
    virtual void UnmappedSlot08F();
    virtual void UnmappedSlot090();
    virtual void UnmappedSlot091();
    virtual void UnmappedSlot092();
    virtual void UnmappedSlot093();
    virtual void UnmappedSlot094();
    virtual void UnmappedSlot095();
    virtual void UnmappedSlot096();
    virtual void UnmappedSlot097();
    virtual void UnmappedSlot098();
    virtual void UnmappedSlot099();
    virtual void UnmappedSlot09A();
    virtual void UnmappedSlot09B();
    virtual void UnmappedSlot09C();
    virtual void UnmappedSlot09D();
    virtual void UnmappedSlot09E();
    virtual void UnmappedSlot09F();
    virtual void UnmappedSlot0A0();
    virtual void UnmappedSlot0A1();
    virtual void UnmappedSlot0A2();
    virtual void UnmappedSlot0A3();
    virtual void UnmappedSlot0A4();
    virtual void UnmappedSlot0A5();
    virtual void UnmappedSlot0A6();
    virtual void UnmappedSlot0A7();
    virtual void UnmappedSlot0A8();
    virtual void UnmappedSlot0A9();
    virtual void UnmappedSlot0AA();
    virtual void UnmappedSlot0AB();
    virtual void UnmappedSlot0AC();
    virtual void UnmappedSlot0AD();
    virtual void UnmappedSlot0AE();
    virtual void UnmappedSlot0AF();
    virtual void UnmappedSlot0B0();
    virtual void UnmappedSlot0B1();
    virtual void UnmappedSlot0B2();
    virtual void UnmappedSlot0B3();
    virtual void UnmappedSlot0B4();
    virtual void UnmappedSlot0B5();
    virtual void UnmappedSlot0B6();
    virtual void UnmappedSlot0B7();
    virtual void UnmappedSlot0B8();
    virtual void UnmappedSlot0B9();
    virtual void UnmappedSlot0BA();
    virtual void UnmappedSlot0BB();
    virtual void UnmappedSlot0BC();
    virtual void UnmappedSlot0BD();
    virtual void UnmappedSlot0BE();
    virtual void UnmappedSlot0BF();
    virtual void UnmappedSlot0C0();
    virtual void UnmappedSlot0C1();
    virtual void UnmappedSlot0C2();
    virtual void UnmappedSlot0C3();
    virtual void UnmappedSlot0C4();
    virtual void UnmappedSlot0C5();
    virtual void UnmappedSlot0C6();
    virtual void UnmappedSlot0C7();
    virtual void UnmappedSlot0C8();
    virtual void UnmappedSlot0C9();
    virtual void UnmappedSlot0CA();
    virtual void UnmappedSlot0CB();
    virtual void UnmappedSlot0CC();
    virtual void UnmappedSlot0CD();
    virtual void UnmappedSlot0CE();
    virtual void UnmappedSlot0CF();
    virtual void UnmappedSlot0D0();
    virtual void UnmappedSlot0D1();
    virtual void UnmappedSlot0D2();
    virtual void UnmappedSlot0D3();
    virtual void UnmappedSlot0D4();
    virtual void UnmappedSlot0D5();
    virtual void UnmappedSlot0D6();
    virtual void UnmappedSlot0D7();
    virtual void UnmappedSlot0D8();
    virtual void UnmappedSlot0D9();
    virtual void UnmappedSlot0DA();
    virtual void UnmappedSlot0DB();
    virtual void UnmappedSlot0DC();
    virtual void UnmappedSlot0DD();
    virtual void UnmappedSlot0DE();
    virtual void UnmappedSlot0DF();
    virtual void UnmappedSlot0E0();
    virtual void UnmappedSlot0E1();
    virtual void UnmappedSlot0E2();
    virtual void UnmappedSlot0E3();
    virtual void UnmappedSlot0E4();
    virtual void UnmappedSlot0E5();
    virtual void UnmappedSlot0E6();
    virtual void UnmappedSlot0E7();
    virtual void UnmappedSlot0E8();
    virtual void UnmappedSlot0E9();
    virtual void UnmappedSlot0EA();
    virtual void UnmappedSlot0EB();
    virtual void PickUpObject(TESObjectREFR* apObject, int aiCount, bool abPlaySound);
};

// src: PDB 1.10.155
class SimpleAnimationGraphManagerHolder {
    // Virtual methods preceding the Boolean graph-variable getter.
    virtual void UnmappedSlot00();
    virtual void UnmappedSlot01();
    virtual void UnmappedSlot02();
    virtual void UnmappedSlot03();
    virtual void UnmappedSlot04();
    virtual void UnmappedSlot05();
    virtual void UnmappedSlot06();
    virtual void UnmappedSlot07();
    virtual void UnmappedSlot08();
    virtual void UnmappedSlot09();
    virtual void UnmappedSlot10();
    virtual void UnmappedSlot11();
    virtual void UnmappedSlot12();
    virtual void UnmappedSlot13();
    virtual void UnmappedSlot14();
    virtual void UnmappedSlot15();
    virtual void UnmappedSlot16();
    virtual void UnmappedSlot17();
    virtual void UnmappedSlot18();
    virtual void UnmappedSlot19();
    virtual void UnmappedSlot20();
protected:
    // src: reasoned from the graph variable query
    virtual bool GetGraphVariableImpl(const BSFixedString& name, bool& value) const;

private:
    void* spAnimationGraphManager;
    void* spAnimationLoadingTask;
};

class BSAnimationGraphEvent;

// src: RTTI
class GameMenuBase {
    // Virtual methods preceding the release handler.
    virtual void UnmappedSlot00();
    virtual void UnmappedSlot01();
    virtual void UnmappedSlot02();
    virtual void UnmappedSlot03();
    virtual void UnmappedSlot04();
    virtual void UnmappedSlot05();
    virtual void UnmappedSlot06();
    virtual void UnmappedSlot07();
    virtual void UnmappedSlot08();
    virtual void UnmappedSlot09();
    virtual void UnmappedSlot10();
    virtual void UnmappedSlot11();
    virtual void UnmappedSlot12();
    virtual void UnmappedSlot13();
    virtual void UnmappedSlot14();
public:
    virtual bool OnButtonEventRelease(const BSFixedString& arEventName);

private:
    char menuState[0xD8];
};

class NiNode;
class BSGeometry;

// src: PC_PDB_2019 0x141258330
class BookMenu : public GameMenuBase,
                 public SimpleAnimationGraphManagerHolder,
                 public BSTEventSink<BSAnimationGraphEvent> {
public:
    virtual bool OnButtonEventRelease(const BSFixedString& arEventName);

protected:
    // src: PC_PDB_2019 0x141258d00
    void AnimatePageFlip(bool nextPage);

private:
    BSTArrayHeapAllocator bookTextureAllocator;
    BSTArrayBase bookTextureArray;
    NiNode* spBookModel;
    BSGeometry* spTextSpecifierGeom;
    unsigned short uiStartAnimating;
    bool bCloseMenu;
    bool bNote;
    bool bBookInitialized;
    unsigned int uiOffsetX;
    unsigned int uiOffsetY;
};

// src: PC_PDB_2019 0x14204cb90
enum UI_MESSAGE_TYPE {
    kHide = 3
};

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type);
};

class BSInputDeviceManager {
public:
    // src: PC_PDB_2019 BSInputDeviceManager::IsGamepadConnected (not bound by name in the symbol map)
    bool QUsingGamepad();
};

namespace UserEvents {
const BSFixedString& QActivate();
}

namespace InterfaceStrings {
const BSFixedString& QBookMenu();
}

extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_116;
extern const BSFixedString strPageFlipping_BookMenu; // src: PC_PDB_2019 strPageFlipping
extern TESObjectREFR* BookMenu_spBookREFR; // src: PDB 1.10.155 spBookREFR
extern PlayerCharacter* pPlayer_2; // src: reasoned player singleton
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_35;

void BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern const char string_999[]; // "PrevPage"
extern const char string_998[]; // "NextPage"
extern const char string_428[]; // "Cancel"
extern const char string_429[]; // "Accept"

extern BSFixedString UserEvents_QPrevPage_PrevPageStr;
extern unsigned int UserEvents_QPrevPage_local_static_guard;
void atexit_UserEvents_QPrevPage_PrevPageStr();
extern BSFixedString UserEvents_QNextPage_NextPageStr;
extern unsigned int UserEvents_QNextPage_local_static_guard;
void atexit_UserEvents_QNextPage_NextPageStr();
extern BSFixedString UserEvents_QCancel_CancelStr;
extern unsigned int UserEvents_QCancel_local_static_guard;
void atexit_UserEvents_QCancel_CancelStr();
extern BSFixedString UserEvents_QAccept_AcceptStr;
extern unsigned int UserEvents_QAccept_local_static_guard;
void atexit_UserEvents_QAccept_AcceptStr();

namespace UserEvents {

inline const BSFixedString& QPrevPage()
{
    const unsigned int initialized = UserEvents_QPrevPage_local_static_guard;
    if ((initialized & 1) == 0) {
        UserEvents_QPrevPage_local_static_guard = initialized | 1;
        BSFixedString_ctor_char(&UserEvents_QPrevPage_PrevPageStr, string_999);
        atexit(atexit_UserEvents_QPrevPage_PrevPageStr);
    }
    return UserEvents_QPrevPage_PrevPageStr;
}

inline const BSFixedString& QNextPage()
{
    const unsigned int initialized = UserEvents_QNextPage_local_static_guard;
    if ((initialized & 1) == 0) {
        UserEvents_QNextPage_local_static_guard = initialized | 1;
        BSFixedString_ctor_char(&UserEvents_QNextPage_NextPageStr, string_998);
        atexit(atexit_UserEvents_QNextPage_NextPageStr);
    }
    return UserEvents_QNextPage_NextPageStr;
}

inline const BSFixedString& QCancel()
{
    const unsigned int initialized = UserEvents_QCancel_local_static_guard;
    if ((initialized & 1) == 0) {
        UserEvents_QCancel_local_static_guard = initialized | 1;
        BSFixedString_ctor_char(&UserEvents_QCancel_CancelStr, string_428);
        atexit(atexit_UserEvents_QCancel_CancelStr);
    }
    return UserEvents_QCancel_CancelStr;
}

inline const BSFixedString& QAccept()
{
    const unsigned int initialized = UserEvents_QAccept_local_static_guard;
    if ((initialized & 1) == 0) {
        UserEvents_QAccept_local_static_guard = initialized | 1;
        BSFixedString_ctor_char(&UserEvents_QAccept_AcceptStr, string_429);
        atexit(atexit_UserEvents_QAccept_AcceptStr);
    }
    return UserEvents_QAccept_AcceptStr;
}

} // namespace UserEvents

// src: PC_PDB_2019 0x141258330
bool BookMenu::OnButtonEventRelease(const BSFixedString& arEventName)
{
    bool bhandled;
    bool banimating = false;
    GetGraphVariableImpl(strPageFlipping_BookMenu, banimating);

    if ((arEventName.pData == UserEvents::QPrevPage().pData ||
         arEventName.pData == UserEvents::QNextPage().pData) &&
        BSTSingletonSDMBase_pinstanceS_116->QUsingGamepad()) {
        bhandled = true;
        AnimatePageFlip(arEventName.pData == UserEvents::QNextPage().pData);
    } else if (arEventName.pData == UserEvents::QCancel().pData && !banimating) {
        UIMessageQueue* messageQueue = BSTSingletonSDMBase_pinstanceS_35;
        messageQueue->AddMessage(InterfaceStrings::QBookMenu(), kHide);
        bhandled = true;
    } else if ((arEventName.pData == UserEvents::QAccept().pData || arEventName.pData == UserEvents::QActivate().pData) &&
               BookMenu_spBookREFR && !banimating && !bCloseMenu) {
        pPlayer_2->PickUpObject(BookMenu_spBookREFR, 1, true);
        UIMessageQueue* messageQueue = BSTSingletonSDMBase_pinstanceS_35;
        messageQueue->AddMessage(InterfaceStrings::QBookMenu(), kHide);
        bhandled = true;
    } else {
        bhandled = false;
    }
    return bhandled;
}
}   // namespace ns_BookMenu_OnButtonEventRelease

// @f4 0x141258550
namespace ns_BookMenu_MapCodeObjectFunctions {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void* target, const char* name, int argument);

// Calls SWFToCodeFunctionHandler_MapCodeMethodToASFunction on target with the name "SetButtonVisibility" and 0.  src: STRING "SetButtonVisibility"
void CallSetButtonVisibility(void* target)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(target, "SetButtonVisibility", 0);
}
}   // namespace ns_BookMenu_MapCodeObjectFunctions

// @f4 0x141258570
namespace ns_BookMenu_Call {
void BookMenu_SetButtonVisibility(char*, uint32_t, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BookMenu_Call(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
    if (value1 == 3) {
        char* value2 = *reinterpret_cast<char**>((arg1 + 0x20));
        uint32_t value3 = *reinterpret_cast<uint32_t*>((value2 + 0x50));
        uint32_t value4 = *reinterpret_cast<uint32_t*>((value2 + 0x30));
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value2 + 0x10));
        BookMenu_SetButtonVisibility(arg0, value5, value4, value3);
    }
}
}   // namespace ns_BookMenu_Call

// @f4 0x141258a20
namespace ns_BookMenu_SetBookVisibility {
extern char* pBookMenu_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BookMenu_SetBookVisibility(uint8_t arg0)
{
    char* value1 = pBookMenu_2;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x118));
        if (value2 != 0) {
            char* value3 = *reinterpret_cast<char**>(value2);
            bool value4 = arg0 == 0;
            (*reinterpret_cast<void (***)(char*, bool)>(value2))[45](value2, value4);
        }
        return;
    }
}
}   // namespace ns_BookMenu_SetBookVisibility

// @f4 0x141259120
namespace ns_BookMenu_GetIMGTagFilename {
// src: PC_PDB_2019 0x141259120 (function name)
// src: PDB 1.10.155 (class, class template, member, method and parameter names and the layout of the stand-in types)

// src: PDB 1.10.155 (class template and members)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();

protected:
    BSTSingletonImplicit();
    ~BSTSingletonImplicit();
};

namespace BSResource
{
    // src: PDB 1.10.155 (class and members)
    class RemapTable : public BSTSingletonImplicit<RemapTable>
    {
    public:
        RemapTable();
        ~RemapTable();

        const char* QTable() const;
        int RemapChar(int aiChar) const { return TableA[aiChar & 0xFF]; }

    private:
        char TableA[256];
    };
}

// src: PC_PDB_2019 0x140127220
char* BSstristr(char*, const char*);

// src: PDB 1.10.155 (class and member)
class BookMenu
{
protected:
    void GetIMGTagFilename(char* astrBookText, unsigned int auiStrLength, unsigned int auiTagOffset, char* astrFilename);
};

// src: PC_PDB_2019 0x141259120
void BookMenu::GetIMGTagFilename(char* astrBookText, unsigned int auiStrLength, unsigned int auiTagOffset, char* astrFilename)
{
    unsigned int uiNameStart = auiTagOffset + 9;
    unsigned int uiNameEnd = 0;

    if (uiNameStart < auiStrLength)
    {
        for (unsigned int uiScan = uiNameStart + 1; uiNameEnd == 0 && uiScan < auiStrLength; ++uiScan)
        {
            if (astrBookText[uiScan] == '\'' || astrBookText[uiScan] == '"')
                uiNameEnd = uiScan;
        }

        if (uiNameEnd != 0)
        {
            for (unsigned int uiScan = uiNameStart + 7; uiScan <= uiNameEnd; ++uiScan)
                astrBookText[uiScan] = (char)BSTSingletonImplicit<BSResource::RemapTable>::QInstance().RemapChar(astrBookText[uiScan]);

            if (BSstristr(astrBookText + uiNameStart, "img://"))
                uiNameStart += 6;

            if (uiNameEnd > uiNameStart + 1)
                strncpy_s(astrFilename, uiNameEnd - uiNameStart - 1 + sizeof(char), astrBookText + uiNameStart + 1, uiNameEnd - uiNameStart - 1);
        }
    }
}
}   // namespace ns_BookMenu_GetIMGTagFilename

// @f4 0x141259210
namespace ns_BookMenu_InitBook {
// The global mode flag.  src: reasoned name
extern "C" char BookMenu_bFromInventory;

// Applies the new selection to the object.  src: reasoned name
extern "C" void BookMenu_SetButtonVisibility(void* aSelf, int a2, int aFlag, int a4);

// Rebuilds the object's state.  src: reasoned name
extern "C" void BookMenu_SetBookText(void* aSelf);

// Applies the selection and rebuilds the state.
// src: reasoned name
void BookMenu_InitBook(void* self, int a2)
{
    int flag = (BookMenu_bFromInventory == 0);
    BookMenu_SetButtonVisibility(self, a2 | -1, flag, -1);
    BookMenu_SetBookText(self);
}
}   // namespace ns_BookMenu_InitBook

// @f4 0x141259710
namespace ns_BookMenu_ProcessEvent {
extern "C" uint32_t BSFixedString_QLength(void* self);
extern "C" bool BGSAnimSoundStateManager_IsAnimSoundTag(void* self, uint32_t value);
extern "C" void* BSFixedString_QString(void* self);
extern "C" void UIUtils_PlayMenuSound_char(void* self);

extern "C" int BookMenu_ProcessEvent(void* self, uint8_t* obj)
{
    uint32_t value = BSFixedString_QLength(obj + 0x10);
    if (BGSAnimSoundStateManager_IsAnimSoundTag(obj + 8, value)) {
        void* p = BSFixedString_QString(obj + 0x10);
        UIUtils_PlayMenuSound_char(p);
    }
    return 1;
}
}   // namespace ns_BookMenu_ProcessEvent

// @f4 0x141259760
namespace ns_BookMenu_SetupAnimEventSinks {
struct Object;
struct BookMenu;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
};

struct BookMenu
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

void BSTEventSource_BSAnimationGraphEvent_RegisterSink(void*, void*, void*);

bool BookMenu_SetupAnimEventSinks(BookMenu* apThis, Object* aspNewGraph)
{
    if (aspNewGraph->m0 != 0)
    {
        if (((uint8_t*)apThis - 0xe0) != 0)
        {
            BSTEventSource_BSAnimationGraphEvent_RegisterSink(&aspNewGraph->m0->m68, &apThis->m18, aspNewGraph->m0);
            return true;
        }
        BSTEventSource_BSAnimationGraphEvent_RegisterSink(&aspNewGraph->m0->m68, 0, aspNewGraph->m0);
        return true;
    }
    return false;
}
}   // namespace ns_BookMenu_SetupAnimEventSinks

// @f4 0x1412597b0
namespace ns_BookMenu_ModifyInitialAnimationStateImpl {
extern char strOpen[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BookMenu_ModifyInitialAnimationStateImpl(char* p0)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    (*reinterpret_cast<void (***)(char*, char*)>(p0))[1](p0, strOpen);
}
}   // namespace ns_BookMenu_ModifyInitialAnimationStateImpl

// @f4 0x1412597d0
namespace ns_BookMenu_BackgroundTaskFinishedLoading {
// Reasoned: hands the object at 0x38 to IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject_bool (with the flag set) when there is one.
struct BookMenu_BackgroundTaskFinishedLoading_Owner
{
    void IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject_bool(void* object, bool flag);
    void BookMenu_BackgroundTaskFinishedLoading();

    uint8_t unk00[0x38];
    void*   object; // 0x38
};

void BookMenu_BackgroundTaskFinishedLoading_Owner::BookMenu_BackgroundTaskFinishedLoading()
{
    if (object)
        IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject_bool(object, true);
}
}   // namespace ns_BookMenu_BackgroundTaskFinishedLoading

// @f4 0x1412597f0
namespace ns_lambda_98fab872_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_98fab872_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_98fab872_ctor

// @f4 0x141259800
namespace ns_lambda_98fab872_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_98fab872_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_98fab872_operator_call

// @f4 0x141259880
namespace ns_lambda_bfef8d31_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_bfef8d31_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_bfef8d31_operator_call

// @f4 0x141259900
namespace ns_lambda_70ef4a16_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_70ef4a16_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_70ef4a16_operator_call

// @f4 0x141259980
namespace ns_lambda_a041e186_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_Streamer_RescheduleEntry_TES(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a041e186_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES(BSTSingletonSDMBase_pinstanceS_16 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_a041e186_operator_call

// @f4 0x141259a00
namespace ns_lambda_c463fb3b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c463fb3b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_c463fb3b_operator_call

// @f4 0x141259a90
namespace ns_lambda_1a9be0f5_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1a9be0f5_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_1a9be0f5_operator_call

// @f4 0x141259ae0
namespace ns_lambda_1a9be0f5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1a9be0f5_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_1a9be0f5_helper_func_cdecl

// @f4 0x141259b40
namespace ns_lambda_fdbaee6b_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_fdbaee6b_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_fdbaee6b_operator_call

// @f4 0x141259b90
namespace ns_lambda_fdbaee6b_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fdbaee6b_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_fdbaee6b_helper_func_cdecl

// @f4 0x141259bf0
namespace ns_lambda_bcedc675_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_bcedc675_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_bcedc675_operator_call

// @f4 0x141259c10
namespace ns_lambda_bcedc675_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* owner, void* entry);

bool lambda_bcedc675_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, entry);
    return true;
}
}   // namespace ns_lambda_bcedc675_helper_func_cdecl

// @f4 0x141259c40
namespace ns_lambda_afd48ea8_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool lambda_afd48ea8_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, handle);
    return true;
}
}   // namespace ns_lambda_afd48ea8_operator_call

// @f4 0x141259c60
namespace ns_lambda_afd48ea8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* owner, void* entry);

bool lambda_afd48ea8_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, entry);
    return true;
}
}   // namespace ns_lambda_afd48ea8_helper_func_cdecl

// @f4 0x141259cb0
namespace ns_lambda_3931d931_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_3931d931_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_3931d931_operator_call

// @f4 0x141259cd0
namespace ns_lambda_3931d931_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_3931d931_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_3931d931_helper_func_cdecl

// @f4 0x141259d20
namespace ns_BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_ctor

// @f4 0x141259d40
namespace ns_TMenuFactory_BookMenu_g_pBookMenuNameA_ctor {
struct BookMenuRegistration;
struct UIRegistry;
struct UIRegistryStorage;
struct MenuOpenContext;
struct Menu;

extern UIRegistry* BSTSingletonSDMBase_pinstanceS_26;
extern UIRegistryStorage BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UIRegistry* UI_ctor(UIRegistryStorage* storage);
Menu* TMenuFactory_BookMenu_g_pBookMenuNameA_CreateMenu();
void UI_RegisterMenu(UIRegistry* registry, const char* name, Menu* (*create)(), MenuOpenContext* context);

inline UIRegistry* GetMenuRegistry()
{
    UIRegistry* registry = BSTSingletonSDMBase_pinstanceS_26;
    if (!registry)
    {
        registry = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_26 = registry;
    }
    return registry;
}

BookMenuRegistration* TMenuFactory_BookMenu_g_pBookMenuNameA_ctor(BookMenuRegistration* registration, MenuOpenContext* context)
{
    UI_RegisterMenu(GetMenuRegistry(), "BookMenu", TMenuFactory_BookMenu_g_pBookMenuNameA_CreateMenu, context);
    return registration;
}
}   // namespace ns_TMenuFactory_BookMenu_g_pBookMenuNameA_ctor

// @f4 0x141259da0
namespace ns_LocationRotationInterpolator_ctor {
void* LocationRotationInterpolator_ctor(void* value)
{
    return value;
}
}   // namespace ns_LocationRotationInterpolator_ctor

// @f4 0x141259db0
namespace ns_BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_dtor {
extern void BSScaleformExternalTexture_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSScaleformExternalTexture_dtor(data);
                data += 0x18;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_dtor

// @f4 0x141259e30
namespace ns_BSResource_RemapTable_dtor {
// Does nothing (an empty override or callback).
void BSResource_RemapTable_dtor()
{
}
}   // namespace ns_BSResource_RemapTable_dtor

// @f4 0x141259e40
namespace ns_BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_operator_index {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_operator_index(Entry18** apThis, unsigned int auiIndex)
{
	return &(*apThis)[auiIndex];
}
}   // namespace ns_BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_operator_index

// @f4 0x141259e80
namespace ns_BookMenu_scalar_deleting_dtor {
extern "C" void BookMenu_dtor(void *obj);

struct AllocatorStub
{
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
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *BookMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::BookMenu_scalar_deleting_dtor(unsigned int flag)
{
    BookMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_BookMenu_scalar_deleting_dtor

// @f4 0x141259f30
namespace ns_BSTArray_AddUninitialized_BookMenu {
struct BSScaleformExternalTexture;  // BSScaleformExternalTexture

// BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>
struct BSScaleformExternalTextureArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScaleformExternalTextureArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSScaleformExternalTexture) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BookMenu

// @f4 0x141259f70
namespace ns_BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_Clear {
struct Element
{
    void BSScaleformExternalTexture_dtor() throw();
    char pad[0x18];
};

class Array : public BSTArrayHeapAllocator
{
public:
    void BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_Clear(bool freeMemory);

    BSTArrayBase base;      // 0x10
};

void Array::BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_Clear(bool freeMemory)
{
    Element* element = (Element*)data;
    if (element)
    {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i)
            element[i].BSScaleformExternalTexture_dtor();
        if (freeMemory)
            Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_Clear

// @f4 0x141259fe0
namespace ns_BSTArray_ConstructDefaultItems_BookMenu {
void BSScaleformExternalTexture_ctor(void* item);

struct Item
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ItemArray
{
    Item* items;
};

void BSTArray_ConstructDefaultItems_BookMenu(ItemArray* array, uint32_t index, uint32_t count)
{
    Item* item = &array->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item != 0)
            BSScaleformExternalTexture_ctor(item);
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BookMenu

// @f4 0x14125a0b0
namespace ns_BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_DestructItems {
void BSScaleformExternalTexture_dtor(void* element);

struct Element24
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ElementTable
{
    Element24* items;
};

void BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_DestructItems(ElementTable* table, uint32_t index, uint32_t count)
{
    Element24* item = &table->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSScaleformExternalTexture_dtor(item);
        ++item;
    }
}
}   // namespace ns_BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_DestructItems

// @f4 0x14125a100
namespace ns_LocationRotationInterpolator_GetLocation {
inline NiPoint3 operator-(const NiPoint3& a, const NiPoint3& b)
{
    NiPoint3 result = { a.x - b.x, a.y - b.y, a.z - b.z };
    return result;
}

inline NiPoint3 operator*(const NiPoint3& value, float factor)
{
    NiPoint3 result = { value.x * factor, value.y * factor, value.z * factor };
    return result;
}

inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    NiPoint3 result = { a.x + b.x, a.y + b.y, a.z + b.z };
    return result;
}

extern "C" float LocationRotationInterpolator_GetPercent();

namespace
{
class LocationRotationInterpolator
{
public:
    void GetLocation(NiPoint3& arLocation);

    NiPoint3 start;
    NiPoint3 end;
};

// src: PC_PDB_2019 0x14125a100
void LocationRotationInterpolator::GetLocation(NiPoint3& arLocation)
{
    const NiPoint3 delta = end - start;
    const float factor = LocationRotationInterpolator_GetPercent();
    arLocation = start + delta * factor;
}
}
}   // namespace ns_LocationRotationInterpolator_GetLocation

// @f4 0x14125a190
namespace ns_LocationRotationInterpolator_GetOffsetMult {
// A value that moves between two ends as a progress goes from 0 to 1 (its ends at +0x38 and +0x3C).
struct Interpolator
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	float m_start;
	float m_end;

	float LocationRotationInterpolator_GetPercent();
	float LocationRotationInterpolator_GetOffsetMult();
};

// The value at the present progress: start + (end - start) * progress.
float Interpolator::LocationRotationInterpolator_GetOffsetMult()
{
	float progress = LocationRotationInterpolator_GetPercent();
	return (m_end - m_start) * progress + m_start;
}
}   // namespace ns_LocationRotationInterpolator_GetOffsetMult

// @f4 0x14125a2b0
namespace ns_LocationRotationInterpolator_GetRotation {
struct RotationQuat
{
    float w;
    float x;
    float y;
    float z;
};

struct Interp
{
    uint8_t unk00[0x18];
    RotationQuat rotations[2];
};

float LocationRotationInterpolator_GetPercent(Interp* interpolator);
void NiQuaternion_Slerp(RotationQuat* result, float percent, RotationQuat* from, RotationQuat* to);

// Interpolates the rotation between the two stored quaternions, at the fraction LocationRotationInterpolator_GetPercent returns.
void LocationRotationInterpolator_GetRotation(Interp* self, RotationQuat* out)
{
    NiQuaternion_Slerp(out, LocationRotationInterpolator_GetPercent(self), &self->rotations[0], &self->rotations[1]);
}
}   // namespace ns_LocationRotationInterpolator_GetRotation

// @f4 0x14125a2f0
namespace ns_LocationRotationInterpolator_GetScale {
// A value that moves between two ends as a progress goes from 0 to 1.
struct Interpolator
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	float m_start;
	float m_end;

	float LocationRotationInterpolator_GetPercent();
	float LocationRotationInterpolator_GetScale();
};

// The value at the present progress: start + (end - start) * progress.
float Interpolator::LocationRotationInterpolator_GetScale()
{
	float progress = LocationRotationInterpolator_GetPercent();
	return (m_end - m_start) * progress + m_start;
}
}   // namespace ns_LocationRotationInterpolator_GetScale

// @f4 0x14125a350
namespace ns_BSTSingletonImplicit_BSResource_RemapTable_QInstance {
struct LS { volatile long v; };
extern LS BSTSingletonImplicit_BSResource_RemapTable_QInstance_initBarrier;
extern "C" {
    extern int BSTSingletonImplicit_BSResource_RemapTable_QInstance_local_static_guard;
    extern char BSTSingletonImplicit_BSResource_RemapTable_QInstance_instance;
    extern char atexit_BSTSingletonImplicit_instance_BookMenu;
    void BSResource_RemapTable_ctor(void*);
    void atexit_atonexit(void*);
    __declspec(dllimport) void __stdcall Sleep(uint32_t);
}

class Factory {
public:
    void* BSTSingletonImplicit_BSResource_RemapTable_QInstance();
};

void* Factory::BSTSingletonImplicit_BSResource_RemapTable_QInstance()
{
    long state = BSTSingletonImplicit_BSResource_RemapTable_QInstance_initBarrier.v;
    if (state != 2) {
        long old = _InterlockedCompareExchange(&BSTSingletonImplicit_BSResource_RemapTable_QInstance_initBarrier.v, 1, 0);
        state = old;
        if (old == 1) {
            for (uint32_t i = 0; ; ) {
                if (i < 10000) { ++i; Sleep(0); }
                else Sleep(1);
                state = BSTSingletonImplicit_BSResource_RemapTable_QInstance_initBarrier.v;
                if (state != 1) break;
            }
        }
    }
    int flags = BSTSingletonImplicit_BSResource_RemapTable_QInstance_local_static_guard;
    void* obj = &BSTSingletonImplicit_BSResource_RemapTable_QInstance_instance;
    if (!(flags & 1)) {
        flags |= 1;
        BSTSingletonImplicit_BSResource_RemapTable_QInstance_local_static_guard = flags;
        BSResource_RemapTable_ctor(obj);
        atexit_atonexit(&atexit_BSTSingletonImplicit_instance_BookMenu);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_BSResource_RemapTable_QInstance_initBarrier.v = 2;
    }
    return obj;
}
}   // namespace ns_BSTSingletonImplicit_BSResource_RemapTable_QInstance

// @f4 0x14125a410
namespace ns_UserEvents_QNextPage {
extern int UserEvents_QNextPage_local_static_guard;
extern unsigned char UserEvents_QNextPage_NextPageStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QNextPage_NextPageStr();

void* UserEvents_QNextPage()
{
    if ((UserEvents_QNextPage_local_static_guard & 1) == 0)
    {
        UserEvents_QNextPage_local_static_guard = UserEvents_QNextPage_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QNextPage_NextPageStr, "NextPage");
        atexit_atonexit(atexit_UserEvents_QNextPage_NextPageStr);
    }
    return UserEvents_QNextPage_NextPageStr;
}
}   // namespace ns_UserEvents_QNextPage

// @f4 0x14125a470
namespace ns_UserEvents_QPrevPage {
struct Obj { uint8_t unknown0[8]; };
extern int UserEvents_QPrevPage_local_static_guard;
extern Obj UserEvents_QPrevPage_PrevPageStr;
extern void* atexit_UserEvents_QPrevPage_PrevPageStr;
void BSFixedString_ctor_char(Obj* obj, const char* name);
void atexit_atonexit(void* reg);
// Returns the singleton, constructing it on first use.
Obj* UserEvents_QPrevPage()
{
    if (!(UserEvents_QPrevPage_local_static_guard & 1)) {
        UserEvents_QPrevPage_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QPrevPage_PrevPageStr, "PrevPage");
        atexit_atonexit(&atexit_UserEvents_QPrevPage_PrevPageStr);
    }
    return &UserEvents_QPrevPage_PrevPageStr;
}
}   // namespace ns_UserEvents_QPrevPage

// @f4 0x14125a4e0
namespace ns_LocationRotationInterpolator_StartInterpolation {
struct Int3 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

union FloatBits {
    float value;
    uint32_t bits;
};

struct Vector4 {
    FloatBits x;
    FloatBits y;
    FloatBits z;
    FloatBits w;
    float Dot(const Vector4& q) const { return x.value * q.x.value + y.value * q.y.value + z.value * q.z.value + w.value * q.w.value; }
};

struct State {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    Vector4 direction;
    Vector4 opposite;
    float unk38;
    float unk3c;
    float unk40;
    float unk44;
    uint32_t unk48;
    float unk4c;
    float unk50;
    bool unk54;
};

extern uint64_t appTimer_uiLastTime;

void NiQuaternion_FromRotation(Vector4* out, const Int3* in);
Vector4* NiQuaternion_operator_sub(Vector4* value, Vector4* scratch);

void LocationRotationInterpolator_StartInterpolation(State* state,
                               const Int3* sourceA,
                               const Int3* sourceB,
                               const Int3* sourceC,
                               const Int3* sourceD,
                               float value1, float value2,
                               float value3, float value4,
                               uint32_t value5, float value6)
{
    state->unk00 = sourceA->x;
    state->unk04 = sourceA->y;
    state->unk08 = sourceA->z;
    NiQuaternion_FromRotation(&state->direction, sourceB);

    state->unk0c = sourceC->x;
    state->unk10 = sourceC->y;
    state->unk14 = sourceC->z;
    NiQuaternion_FromRotation(&state->opposite, sourceD);

    float dot = state->opposite.Dot(state->direction);
    if (!(dot >= 0.0f)) {
        Vector4 scratch;
        Vector4* result = NiQuaternion_operator_sub(&state->opposite, &scratch);
        state->opposite.x.bits = result->x.bits;
        state->opposite.y.bits = result->y.bits;
        state->opposite.z.bits = result->z.bits;
        state->opposite.w.bits = result->w.bits;
    }

    state->unk38 = value1;
    state->unk3c = value2;
    state->unk40 = value3;
    state->unk48 = value5;
    state->unk54 = false;
    state->unk4c = value6;
    state->unk44 = value4;
    state->unk50 = (float)appTimer_uiLastTime;
}
}   // namespace ns_LocationRotationInterpolator_StartInterpolation

// @f4 0x142bf0380
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BookMenu {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BookMenu

// @f4 0x142bf03e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu

// @f4 0x142bf03f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_2

// @f4 0x142bf0400
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_3

// @f4 0x142bf0410
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_4

// @f4 0x142bf0420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_5

// @f4 0x142bf0430
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BookMenu_6

// @f4 0x142bf0440
namespace ns_atexit_BookMenu_spBookREFR {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> BookMenu_spBookREFR;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void atexit_BookMenu_spBookREFR()
{
    BookMenu_spBookREFR.~NiPointer<ReferenceObject>();
}
}   // namespace ns_atexit_BookMenu_spBookREFR

// @f4 0x142bf0470
namespace ns_atexit_BookMenu_strBookText {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BookMenu_strBookText;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_BookMenu_strBookText()
{
    void* rbx = BookMenu_strBookText;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        BookMenu_strBookText = 0;
    }
}
}   // namespace ns_atexit_BookMenu_strBookText

// @f4 0x142bf04d0
namespace ns_atexit_UserEvents_QNextPage_NextPageStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QNextPage_NextPageStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QNextPage_NextPageStr() { BSFixedString_dtor(&UserEvents_QNextPage_NextPageStr); }
}   // namespace ns_atexit_UserEvents_QNextPage_NextPageStr

// @f4 0x142bf04e0
namespace ns_atexit_UserEvents_QPrevPage_PrevPageStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QPrevPage_PrevPageStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QPrevPage_PrevPageStr() { BSFixedString_dtor(&UserEvents_QPrevPage_PrevPageStr); }
}   // namespace ns_atexit_UserEvents_QPrevPage_PrevPageStr

// @f4 0x142bf08f0
namespace ns_atexit_BSTSingletonImplicit_instance_BookMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_BSResource_RemapTable_QInstance_instance;
void BSResource_RemapTable_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_BookMenu() { BSResource_RemapTable_dtor(&BSTSingletonImplicit_BSResource_RemapTable_QInstance_instance); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BookMenu

// @f4 0x142bf0900
namespace ns_atexit_strClose {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strClose;
void BSFixedString_dtor(void *object);

void atexit_strClose() { BSFixedString_dtor(&strClose); }
}   // namespace ns_atexit_strClose

// @f4 0x142bf0910
namespace ns_atexit_strNext {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strNext_BookMenu;
void BSFixedString_dtor(void *object);

void atexit_strNext() { BSFixedString_dtor(&strNext_BookMenu); }
}   // namespace ns_atexit_strNext

// @f4 0x142bf0920
namespace ns_atexit_strOpen {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strOpen;
void BSFixedString_dtor(void *object);

void atexit_strOpen() { BSFixedString_dtor(&strOpen); }
}   // namespace ns_atexit_strOpen

// @f4 0x142bf0930
namespace ns_atexit_strPageFlipping {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPageFlipping_BookMenu;
void BSFixedString_dtor(void *object);

void atexit_strPageFlipping() { BSFixedString_dtor(&strPageFlipping_BookMenu); }
}   // namespace ns_atexit_strPageFlipping

// @f4 0x142bf0940
namespace ns_atexit_strPrevious {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPrevious_BookMenu;
void BSFixedString_dtor(void *object);

void atexit_strPrevious() { BSFixedString_dtor(&strPrevious_BookMenu); }
}   // namespace ns_atexit_strPrevious
