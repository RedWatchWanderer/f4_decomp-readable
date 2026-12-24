// Functions of game/interface/menus/PauseMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <windows.h>
#include "MemoryManager.h"
#include <string.h>
#include <stdint.h>

// @f4 0x140b7e5c0
namespace ns_PauseMenu_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* PauseMenu_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_PauseMenu_lambda_3763db3e_ctor

// @f4 0x140b7e5e0
namespace ns_PauseMenu_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool PauseMenu_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::PauseMenu_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_PauseMenu_lambda_3763db3e_operator_call

// @f4 0x140b7e620
namespace ns_PauseMenu_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* PauseMenu_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_PauseMenu_lambda_3917b636_ctor

// @f4 0x140b7e630
namespace ns_PauseMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PauseMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PauseMenu_lambda_3917b636_operator_call

// @f4 0x140b7e680
namespace ns_PauseMenu_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PauseMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PauseMenu_lambda_4b841932_operator_call

// @f4 0x140b7ec60
namespace ns_PauseMenu_dtor {
struct PauseMenu;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;

struct PauseMenu
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    uint8_t pad18[0x1e8];
    unsigned char m200;
    uint8_t pad201[0x27];
    Object12* m228;
    Object11* m230;
    Object10* m238;
    Object9* m240;
    Object8* m248;
    Object7* m250;
    Object6* m258;
    unsigned char m260;
    unsigned char m261;
    unsigned char m262;
    unsigned char m263;
    unsigned char m264;
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18;
    uint8_t pad20[0x190];
    int m1b0;
};

struct Object3
{
    uint8_t pad0[0x220];
    Object4* m220;
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object5
{
    void* m0;
    volatile unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
};

struct Object6
{
    virtual void* vf0(int);
};

struct Object7
{
    virtual void* vf0(int);
};

struct Object8
{
    virtual void* vf0(int);
};

struct Object9
{
    virtual void* vf0(int);
};

struct Object10
{
    virtual void* vf0(int);
};

struct Object11
{
    virtual void* vf0(int);
};

struct Object12
{
    virtual void* vf0(int);
};

extern Object2* ImageSpaceManager_pInstance;
extern int BSGraphics_gState_TaaDisableCounter;
extern unsigned char PauseMenu_vftable_SWFToCodeFunctionHandler[];
extern unsigned char PauseMenu_vftable_BSInputEventUser[];
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern void* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern void* BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;

void* VatsEffectControl_Enable(int, int);
void* BackgroundScreenModel_Hide(void*);
void* HUDMode_QPauseMode();
void* SendHUDMessage_PopHudMode(void*);
void StartMenuBase_dtor(void*);
void* PlayerCamera_SetAllowAutoVanityMode(void*, unsigned char);
void* Inventory3DManager_SetAllRenderingDisabled(int);
void* UISaveLoadManager_Shutdown(void*);
void* Rumble_AutoRumblePause_dtor(void*);
void* ControlMap_PopInputContext(void*, int);
void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, Object5*, void*);

void PauseMenu_dtor(PauseMenu* apThis)
{
    apThis->m0 = (void*)PauseMenu_vftable_SWFToCodeFunctionHandler;
    apThis->m10 = (void*)PauseMenu_vftable_BSInputEventUser;
    Inventory3DManager_SetAllRenderingDisabled(0);
    BackgroundScreenModel_Hide(BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel);
    if (apThis->m263 != 0)
    {
        VatsEffectControl_Enable(0, apThis->m264);
    }
    if (apThis->m262 != 0)
    {
        ImageSpaceManager_pInstance->m18->m220->m8 = 1;
    }
    --ImageSpaceManager_pInstance->m1b0;
    --BSGraphics_gState_TaaDisableCounter;
    PlayerCamera_SetAllowAutoVanityMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 1);
    if (BSTSingletonSDMBase_pinstanceS_UISaveLoadManager != 0)
    {
        UISaveLoadManager_Shutdown(BSTSingletonSDMBase_pinstanceS_UISaveLoadManager);
    }
    void* result6 = HUDMode_QPauseMode();
    SendHUDMessage_PopHudMode(result6);
    Object5* sub = (Object5*)&apThis->m200;
    uint8_t flags = (uint8_t)(sub->m8 >> 6);
    if ((flags & 1) != 0)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(sub->m0, sub, sub->m10);
        sub->m0 = 0;
    }
    sub->m8 = 0;
    ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, 0x15);
    Rumble_AutoRumblePause_dtor(&apThis->m260);
    if (apThis->m258 != 0)
    {
        apThis->m258->vf0(1);
    }
    if (apThis->m250 != 0)
    {
        apThis->m250->vf0(1);
    }
    if (apThis->m248 != 0)
    {
        apThis->m248->vf0(1);
    }
    if (apThis->m240 != 0)
    {
        apThis->m240->vf0(1);
    }
    if (apThis->m238 != 0)
    {
        apThis->m238->vf0(1);
    }
    if (apThis->m230 != 0)
    {
        apThis->m230->vf0(1);
    }
    if (apThis->m228 != 0)
    {
        apThis->m228->vf0(1);
    }
    StartMenuBase_dtor(apThis);
}
}   // namespace ns_PauseMenu_dtor

// @f4 0x140b7f560
namespace ns_PauseMenu_AdvanceMovie {
// src: reasoned name unknown; kept as the placeholder.

struct PauseMenu
{
    uint8_t unk00[0x265];
    uint8_t quitToMainMenu;  // +0x265
    uint8_t quitToDesktop;   // +0x266
};

void StartMenuBase_AdvanceMovie(PauseMenu* menu);
void BGSSaveLoadManager_QueueSaveLoadTask(void* manager, int mode);
void* InterfaceStrings_QMainMenu();
void* InterfaceStrings_QPauseMenu();
void BSUIMessageData_SendUIStringMessage(void* queue, int type, const void* arg);
void BSFixedString_ctor_char(void* str, const char* text);
int atexit_atonexit(void (*fn)());
void atexit_QQuitToDesktop_QuitToDesktopStr();

extern uint8_t nsPauseMenu_QueueSurvivalForceSave;
extern void* pSaveLoadManager;
extern uint32_t QQuitToDesktop_local_static_guard;   // init guard for the string below
extern void* QQuitToDesktop_QuitToDesktopStr;      // "QuitToDesktop" fixed string

void PauseMenu_AdvanceMovie(PauseMenu* menu)
{
    StartMenuBase_AdvanceMovie(menu);
    if (nsPauseMenu_QueueSurvivalForceSave) {
        BGSSaveLoadManager_QueueSaveLoadTask(pSaveLoadManager, 2);
        nsPauseMenu_QueueSurvivalForceSave = 0;
    }
    if (menu->quitToMainMenu)
        BSUIMessageData_SendUIStringMessage(InterfaceStrings_QPauseMenu(), 6, InterfaceStrings_QMainMenu());
    if (menu->quitToDesktop) {
        uint32_t guard = QQuitToDesktop_local_static_guard;
        if (!(guard & 1)) {
            QQuitToDesktop_local_static_guard = guard | 1;
            BSFixedString_ctor_char(&QQuitToDesktop_QuitToDesktopStr, "QuitToDesktop");
            atexit_atonexit(atexit_QQuitToDesktop_QuitToDesktopStr);
        }
        BSUIMessageData_SendUIStringMessage(InterfaceStrings_QPauseMenu(), 6, &QQuitToDesktop_QuitToDesktopStr);
    }
}
}   // namespace ns_PauseMenu_AdvanceMovie

// @f4 0x140b7f630
namespace ns_PauseMenu_MapCodeObjectFunctions {
void StartMenuBase_MapCodeObjectFunctions(void*);
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void PauseMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "PopulateHelpTopics", 0x35);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "RequestHelpTitle", 0x36);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "RequestHelpText", 0x37);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "DoQuicksave", 0x38);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onQuitToDesktopPress", 0x39);
    StartMenuBase_MapCodeObjectFunctions(apArg1);
}
}   // namespace ns_PauseMenu_MapCodeObjectFunctions

// @f4 0x140b7f6c0
namespace ns_PauseMenu_Call {
class BSFixedString;

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Array = 9,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }

    __forceinline void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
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
};

class Movie;

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Hide = 3,
    kMessage_UserEvent = 6,
};

// The queue of messages to menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The message queue singleton.  src: reasoned
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// A message that carries a string.  src: PC_PDB_2019 (class name)
class BSUIMessageData {
public:
    // src: PC_PDB_2019 (bound name)
    static void SendUIStringMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, const BSFixedString& text);
};

namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound names)
    const BSFixedString& QPauseMenu();
    const BSFixedString& QMainMenu();
}
// src: PC_PDB_2019 (bound name)
const BSFixedString& QQuitToDesktop();

namespace Workshop {
    // src: PC_PDB_2019 (bound name)
    void ForceCloseWorkshop();
}

// Saves and loads games.  src: PC_PDB_2019 (class name)
class BGSSaveLoadManager {
public:
    // A task the manager runs on its own thread.  src: PC_PDB_2019 (enum name)
    enum QUEUED_TASK {
        kQuickSave = 8,  // src: reasoned (the pause menu queues it, then closes)
    };
    // src: PC_PDB_2019 (bound names)
    bool IsSavingAllowed() const;
    void QueueSaveLoadTask(QUEUED_TASK task);
};
// The save/load manager singleton.  src: reasoned
extern BGSSaveLoadManager* pSaveLoadManager;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name); virtual order src: PC_PDB_2019 (the vtable's names) and modding community
// (CommonLibF4 IMenu)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage();
    virtual void AdvanceMovie(float timeDelta, uint64_t time);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText();
    virtual void SetIsTopButtonBar(bool isTopButtonBar);
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool pauseMenuShowing);
    virtual bool CanHandleWhenDisabled();
    virtual bool OnButtonEventRelease();
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
};

// The menu the main menu and the pause menu share.  src: PC_PDB_2019 (class name)
class StartMenuBase : public IMenu {
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void DoLoadGame(int index);
protected:
    // src: PC_PDB_2019 (bound name)
    void OnSaveLoadPress(Scaleform::GFx::Value& entry, unsigned char kind, bool confirmed);
};

// The pause menu.  src: PC_PDB_2019 (class name)
class PauseMenu : public StartMenuBase {
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void DoLoadGame(int index);
protected:
    // src: PC_PDB_2019 (bound names)
    void DoSaveGame(int index);
    void PopulateHelpTopics(Scaleform::GFx::Value& topics);
    void GetHelpTitle(unsigned int index, Scaleform::GFx::Value* result);
    void GetHelpText(unsigned int index, Scaleform::GFx::Value* result);
};

// Handles a call from the pause menu's movie: the base menu's calls first, then the pause menu's own (close, quit,
// save, load, help pages, quick save, and whether the game is paused).
// src: PC_PDB_2019 0x140b7f6c0
void PauseMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    StartMenuBase::Call(params);
    switch (static_cast<int>(reinterpret_cast<intptr_t>(params.pUserData))) {
    case 0: {
            UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            queue->AddMessage(InterfaceStrings::QPauseMenu(), kMessage_Hide);
        }
        break;
    case 15:
        BSUIMessageData::SendUIStringMessage(InterfaceStrings::QPauseMenu(), kMessage_UserEvent, InterfaceStrings::QMainMenu());
        break;
    case 57:
        BSUIMessageData::SendUIStringMessage(InterfaceStrings::QPauseMenu(), kMessage_UserEvent, QQuitToDesktop());
        break;
    case 6:
    case 8:
        if (params.ArgCount == 2 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_Array
            && params.pArgs[1].GetType() == Scaleform::GFx::Value::VT_UInt) {
            OnSaveLoadPress(params.pArgs[0], static_cast<unsigned char>(params.pArgs[1].GetUInt()), false);
        }
        break;
    case 9:
        if (params.ArgCount == 1 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_Int) {
            DoSaveGame(params.pArgs[0].GetInt());
        }
        break;
    case 11:
        if (params.ArgCount == 1 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_Int) {
            Workshop::ForceCloseWorkshop();
            DoLoadGame(params.pArgs[0].GetInt());
        }
        break;
    case 53:
        if (params.ArgCount == 1 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_Array) {
            PopulateHelpTopics(params.pArgs[0]);
        }
        break;
    case 54:
        if (params.ArgCount == 1 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_UInt) {
            GetHelpTitle(params.pArgs[0].GetUInt(), params.pRetVal);
        }
        break;
    case 55:
        if (params.ArgCount == 1 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_UInt) {
            GetHelpText(params.pArgs[0].GetUInt(), params.pRetVal);
        }
        break;
    case 56:
        if (pSaveLoadManager && pSaveLoadManager->IsSavingAllowed()) {
            pSaveLoadManager->QueueSaveLoadTask(BGSSaveLoadManager::kQuickSave);
        }
        {
            UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            queue->AddMessage(InterfaceStrings::QPauseMenu(), kMessage_Hide);
        }
        break;
    case 42:
        params.pRetVal->SetBoolean(true);
        break;
    }
}
}   // namespace ns_PauseMenu_Call

// @f4 0x140b7fce0
namespace ns_PauseMenu_CheckIfSaveLoadPossible {
extern void* pSaveLoadManager;
extern void* pPlayer_2;
extern uint8_t bStroud_uValue_str;
extern uint32_t StartMenuBase_DLC_DataVersion;
extern uint8_t TESTrackedEvents_strSurvivalDenied;
extern __declspec(thread) uint32_t etMemContextS;

bool BGSSaveLoadManager_IsSavingAllowed(void*) throw();
int PlayerCharacter_GetDifficultyLevel(void*) throw();
bool BGSSaveLoadManager_IsLoadingAllowed(void*) throw();
bool BGSSaveLoadManager_HasSaveGames(void*) throw();
void MiscStatManager_QueryStat(void*, uint32_t*) throw();
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, uint64_t) throw();
void Scaleform_GFx_Value_ObjectInterface_Invoke(void*, uint64_t, void*, const char*, void*, uint64_t, bool) throw();
void Scaleform_GFx_Value_ObjectInterface_SetMember(void*, uint64_t, const char*, void*, bool) throw();

struct GFxValue
{
    void* pObjectInterface;
    uint32_t type;
    union
    {
        uint64_t u64;
        bool BValue;
    } mValue;
    uint64_t pad_18;

    GFxValue() throw() : pObjectInterface(0), type(0) {}
    GFxValue(bool b) throw() : pObjectInterface(0), type(2) { mValue.BValue = b; }

    bool IsManagedValue() const throw()
    {
        return ((type >> 6) & 1) != 0;
    }

    void ReleaseManagedValue() throw()
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.u64);
        pObjectInterface = 0;
    }

    void Destroy() throw()
    {
        if (IsManagedValue())
        {
            ReleaseManagedValue();
        }
        type = 0;
    }

    void SetBoolean(bool b) throw()
    {
        if (IsManagedValue())
        {
            ReleaseManagedValue();
        }
        type = 2;
        mValue.BValue = b;
    }

    bool IsDisplayObject() const throw()
    {
        return (type & 0x8f) == 0xa;
    }

    void Invoke(const char* name, void* presult, const GFxValue* pargs, uint64_t nargs) throw()
    {
        Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, mValue.u64, presult, name, (void*)pargs, nargs, IsDisplayObject());
    }

    void SetMember(const char* name, const GFxValue& val) throw()
    {
        Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, mValue.u64, name, (void*)&val, IsDisplayObject());
    }
};

static inline void DestroyArray(GFxValue* arr, int count) throw()
{
    GFxValue* p = arr + count;
    int i = count - 1;
    do
    {
        --p;
        p->Destroy();
        --i;
    } while (i >= 0);
}

struct TlsGuard
{
    uint32_t prev;
    TlsGuard(uint32_t val) throw() : prev(etMemContextS) { etMemContextS = val; }
    ~TlsGuard() throw() { etMemContextS = prev; }
};

struct MenuObj
{
    uint8_t pad[0x20];
    GFxValue movie;

    void PauseMenu_CheckIfSaveLoadPossible();
};

void MenuObj::PauseMenu_CheckIfSaveLoadPossible()
{
    GFxValue args[2];
    args[0].SetBoolean(!BGSSaveLoadManager_IsSavingAllowed(pSaveLoadManager) || PlayerCharacter_GetDifficultyLevel(pPlayer_2) == 6);
    args[1].SetBoolean(!BGSSaveLoadManager_IsLoadingAllowed(pSaveLoadManager) || !BGSSaveLoadManager_HasSaveGames(pSaveLoadManager));

    {
        TlsGuard guard(0x42);

        movie.Invoke("afterSaveLoadCheck", 0, args, 2);

        if (bStroud_uValue_str != 0 && StartMenuBase_DLC_DataVersion >= 1)
        {
            uint32_t count = 0;
            MiscStatManager_QueryStat(&TESTrackedEvents_strSurvivalDenied, &count);
            GFxValue val(count == 0);
            movie.SetMember("isSurvivalAvailable", val);
            val.Destroy();
        }
    }

    DestroyArray(args, 2);
}
}   // namespace ns_PauseMenu_CheckIfSaveLoadPossible

// @f4 0x140b7fef0
namespace ns_PauseMenu_DoLoadGame {
void UISaveLoadManager_LoadSavedGame(char*, uint32_t);
void IMenu_SetMenuCanBeVisible(char*, uint32_t);
extern char* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PauseMenu_DoLoadGame(char* arg0, uint32_t arg1)
{
    *reinterpret_cast<uint8_t*>((arg0 + 0x261)) = 0x0;
    IMenu_SetMenuCanBeVisible(arg0, 0);
    char* value2 = BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
    UISaveLoadManager_LoadSavedGame(value2, arg1);
}
}   // namespace ns_PauseMenu_DoLoadGame

// @f4 0x140b7ff20
namespace ns_PauseMenu_DoSaveGame {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
void UISaveLoadManager_SaveNewGame(unsigned __int64);
void UISaveLoadManager_OverwriteSave(unsigned __int64, unsigned int);
unsigned __int64 InterfaceStrings_QPauseMenu();
void UIMessageQueue_AddMessage(unsigned __int64, unsigned __int64, unsigned int);

void PauseMenu_DoSaveGame(void*, unsigned int auiArg1)
{
	unsigned __int64 v0 = BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
	if (!(unsigned int)auiArg1)
	{
	UISaveLoadManager_SaveNewGame(v0);
	}
	else
	{
	UISaveLoadManager_OverwriteSave(v0, (unsigned int)auiArg1 - 1);
	}
	unsigned __int64 v1 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
	unsigned __int64 r2 = InterfaceStrings_QPauseMenu();
	UIMessageQueue_AddMessage(v1, r2, 3);
}
}   // namespace ns_PauseMenu_DoSaveGame

// @f4 0x140b7ff70
namespace ns_PauseMenu_QuitToMainMenu {
// Prints a shutdown banner.  src: STRING "SHUTDOWN CLEAN"
extern "C" void Main_SendUptimeEvent(const char* message);

// Runs the object's shutdown step.  src: reasoned name
extern "C" void IMenu_SetMenuCanBeVisible(void* object, uint32_t flags);

// Tests whether the streaming manager can flush its data.  src: reasoned name
extern "C" bool BGSSaveLoadManager_IsSavingAllowed(void* manager);

// Asks the streaming manager to flush the given flags.  src: reasoned name
extern "C" void BGSSaveLoadManager_QueueSaveLoadTask(void* manager, uint32_t flags);

// Returns the current thread token passed to the queue operation.  src: reasoned name
extern "C" void* InterfaceStrings_QPauseMenu();

// Queues work on the asynchronous task object.  src: reasoned name
extern "C" void UIMessageQueue_AddMessage(void* task, void* token, uint32_t priority);

// The shutdown banner string.  src: STRING "SHUTDOWN CLEAN"
extern "C" uint8_t bSaveGameOnQuitToMainMenu_uValue_str[];
extern "C" uint8_t StartMenuBase_QuittingToMainMenu[];
extern "C" uint8_t Main_bGameSystemsShouldUpdate[];
extern "C" uint8_t* pSaveLoadManager;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern "C" uint8_t* appMain;

// The object being shut down: a completion byte at 0x261.  src: reasoned name
struct ShutdownTarget {
    char pad00[0x261];
    uint8_t field261;  // 0x261
};

// Records the clean-shutdown banner, stops the object and flushes the streaming manager.  src: reasoned name
void PerformCleanShutdown(ShutdownTarget* self)
{
    Main_SendUptimeEvent("SHUTDOWN CLEAN");

    Main_bGameSystemsShouldUpdate[0] = 0;
    self->field261 = 0;
    IMenu_SetMenuCanBeVisible(self, 0);

    if (bSaveGameOnQuitToMainMenu_uValue_str[0] != 0 && pSaveLoadManager != NULL && BGSSaveLoadManager_IsSavingAllowed(pSaveLoadManager))
    {
        BGSSaveLoadManager_QueueSaveLoadTask(pSaveLoadManager, 0x4000);
        void* task = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        void* token = InterfaceStrings_QPauseMenu();
        UIMessageQueue_AddMessage(task, token, 3);
        StartMenuBase_QuittingToMainMenu[0] = 1;
        return;
    }

    appMain[0x25] = 1;
    StartMenuBase_QuittingToMainMenu[0] = 1;
}
}   // namespace ns_PauseMenu_QuitToMainMenu

// @f4 0x140b80290
namespace ns_PauseMenu_PopulateHelpTopics {
class TESForm;

namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

namespace nsPauseMenu {
    class PopulateHelpFunctor {
    public:
        void* unk00;
        void* unk08;
        uint32_t unk10;

        BSContainer::ForEachResult operator()(TESForm* form);
    };
}

struct FormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    TESForm** begin() {
        if (size == 0) {
            return nullptr;
        }
        return reinterpret_cast<TESForm**>(data);
    }
    TESForm** end() {
        if (size == 0) {
            return nullptr;
        }
        return reinterpret_cast<TESForm**>(data) + size;
    }
};

struct FormList {
    uint8_t pad00[0x20];
    FormArray forms;
};

class BGSDefaultObjectManager {
public:
    uint8_t pad00[0x20];
    FormList* objects[1];
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern "C" bool BSInputDeviceManager_IsGamepadConnected(void*);

struct ArgObj {
    uint64_t pad00;
    uint32_t flags08;
};

struct PauseMenuObj {
    uint8_t pad00[0x40];
    void* unk40;
};

void PauseMenu_PopulateHelpTopics(PauseMenuObj* self, ArgObj* arg) {
    int32_t objIdx = BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) ? 0xE5 : 0xE4;
    FormList* list = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().objects[objIdx];
    if (list && (arg->flags08 & 0x8F) == 9) {
        nsPauseMenu::PopulateHelpFunctor fn;
        fn.unk00 = self->unk40;
        fn.unk08 = arg;
        fn.unk10 = 0;
        TESForm** it = list->forms.begin();
        TESForm** end = list->forms.end();
        for (; it != end; ++it) {
            if (fn(*it) == BSContainer::kAbort) {
                break;
            }
        }
    }
}
}   // namespace ns_PauseMenu_PopulateHelpTopics

// @f4 0x140b80350
namespace ns_PauseMenu_GetHelpTitle {
namespace Scaleform { namespace GFx {
class Value {
public:
    enum ValueType { VT_String = 0x06 };
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* data) throw();
    };
    bool IsManagedValue() const { return ((uint32_t)Type >> 6) & 1; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion { double number; const char* pString; void* pData; } mValue;
    uint64_t DataAux;
};
} }

class BSInputDeviceManager;
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
bool BSInputDeviceManager_IsGamepadConnected(BSInputDeviceManager* mgr);

class TitleSource {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3();
    virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7();
    virtual const char* GetTitle();
};

class TESForm {
public:
    char pad00[0x20];
    TitleSource title;
};

class BGSListForm {
public:
    TESForm* GetItemAtFormListIndex(uint32_t auiIndex);
};

class BGSDefaultObjectManager {
public:
    char pad00[0x20];
    BGSListForm* lists[1];
    static BGSDefaultObjectManager& QInstance();
};

template <class T> class BSTSingletonImplicit { public: static T& QInstance(); };

class StartMenuBase { public: char pad[552]; };

class PauseMenu : public StartMenuBase {
protected:
    void GetHelpTitle(uint32_t auiIndex, Scaleform::GFx::Value* apReturnVal);
};

// src: PC_PDB_2019 0x140b80350
void PauseMenu::GetHelpTitle(uint32_t auiIndex, Scaleform::GFx::Value* apReturnVal)
{
    int index = (BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) ? 1 : 0) + 0xe4;
    BGSListForm* list = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().lists[index];
    if (!list)
        return;
    TESForm* form = list->GetItemAtFormListIndex(auiIndex);
    if (!form)
        return;
    const char* text = form->title.GetTitle();
    if (apReturnVal->IsManagedValue()) {
        apReturnVal->pObjectInterface->ObjectRelease(apReturnVal, apReturnVal->mValue.pData);
        apReturnVal->pObjectInterface = 0;
    }
    apReturnVal->Type = Scaleform::GFx::Value::VT_String;
    apReturnVal->mValue.pString = text;
}
}   // namespace ns_PauseMenu_GetHelpTitle

// @f4 0x140b803f0
namespace ns_PauseMenu_GetHelpText {
struct Movie;
struct Form;
struct ListForm;

struct DefaultObjects
{
    uint8_t pad0[0x20];
    ListForm* items[1];
};

struct PauseMenu
{
    uint8_t pad0[0x40];
    Movie* movie;
    void GetHelpText(unsigned int auiIndex, void* apReturnVal);
};

extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
bool BSInputDeviceManager_IsGamepadConnected(void*);
DefaultObjects* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
Form* BGSListForm_GetItemAtFormListIndex(ListForm*, unsigned int);
void BSFixedString_ctor(void*);
unsigned int BGSMessage_GetConvertedDescription(Form*, void*);
const char* BSFixedString_QString(void*);
void UIUtils_CreateManagedString(Movie*, void*, const char*);
void BSFixedString_dtor(void*) throw();

void PauseMenu::GetHelpText(unsigned int auiIndex, void* apReturnVal)
{
    int idx = BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) ? 0xe5 : 0xe4;
    uint8_t* mgr = (uint8_t*)BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    ListForm* list = *(ListForm**)(mgr + (int64_t)idx * 8 + 0x20);
    if (list)
    {
        Form* form = BGSListForm_GetItemAtFormListIndex(list, auiIndex);
        if (form)
        {
            void* messtext[1];
            BSFixedString_ctor(messtext);
            BGSMessage_GetConvertedDescription(form, messtext);
            Movie* m = movie;
            UIUtils_CreateManagedString(m, apReturnVal, BSFixedString_QString(messtext));
            BSFixedString_dtor(messtext);
        }
    }
}
}   // namespace ns_PauseMenu_GetHelpText

// @f4 0x140b804a0
namespace ns_SetToSurvivalConfirm {
struct RefCounted
{
    virtual void unk00(int flags) = 0;

    long refCount;
};

struct LocalState
{
    uint64_t unk00;
    RefCounted* ref;
};

struct HugeObject;

typedef void (*BigVtableFunc)(HugeObject*, LocalState*);

struct HugeObject
{
    BigVtableFunc* unk00;
};

struct TargetObject
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual bool unk28(bool flag);
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();

    char buffer[0x104];
};

extern "C" HugeObject* pPlayer_2;
extern "C" uint8_t nsPauseMenu_QueueSurvivalForceSave;
extern "C" TargetObject* SettingT_INIPrefSettingCollection_pCollection;

extern "C" void PlayerCharacter_SetDifficultyLevel(HugeObject*, uint32_t, uint32_t, uint8_t);
extern "C" void BGSObjectInstance_ctor_TESForm(LocalState*, uint32_t, uint32_t);
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void* InterfaceStrings_QRefreshMenu();
extern "C" void* InterfaceStrings_QPauseMenu();
extern "C" void BSUIMessageData_SendUIStringMessage(void*, uint32_t, void*);

void SetToSurvivalConfirm(uint8_t mode)
{
    if (mode == 1)
    {
        PlayerCharacter_SetDifficultyLevel(pPlayer_2, 6, 0, mode);

        LocalState local;
        BGSObjectInstance_ctor_TESForm(&local, 0, 0);
        pPlayer_2->unk00[0x960 / 8](pPlayer_2, &local);

        RefCounted* ref = local.ref;
        if (ref != 0 && _InterlockedDecrement(&ref->refCount) == 0)
            ref->unk00(1);

        nsPauseMenu_QueueSurvivalForceSave = 1;

        void* firstResult = InterfaceStrings_QRefreshMenu();
        BSUIMessageData_SendUIStringMessage(InterfaceStrings_QPauseMenu(), 0, firstResult);
    }

    SettingT_INIPrefSettingCollection_InitCollection();
    TargetObject* oldObj = SettingT_INIPrefSettingCollection_pCollection;
    SettingT_INIPrefSettingCollection_InitCollection();
    char* source = &oldObj->buffer[0];
    TargetObject* newObj = SettingT_INIPrefSettingCollection_pCollection;

    if (source != 0)
    {
        char* destination = &newObj->buffer[0];
        if (source != destination)
            strcpy_s(destination, 0x104, source);
    }
    else
    {
        newObj->buffer[0] = 0;
    }

    if (!newObj->unk28(true))
        return;

    newObj->unk40();
    return newObj->unk30();
}
}   // namespace ns_SetToSurvivalConfirm

// @f4 0x140b805a0
namespace ns_PauseMenu_lambda_e13a1ee2_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool PauseMenu_lambda_e13a1ee2_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_PauseMenu_lambda_e13a1ee2_operator_call

// @f4 0x140b80620
namespace ns_PauseMenu_lambda_18b7d32f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PauseMenu_lambda_18b7d32f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PauseMenu_lambda_18b7d32f_operator_call

// @f4 0x140b806a0
namespace ns_PauseMenu_lambda_b2b5d316_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PauseMenu_lambda_b2b5d316_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PauseMenu_lambda_b2b5d316_operator_call

// @f4 0x140b80720
namespace ns_PauseMenu_lambda_915b11d6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool PauseMenu_lambda_915b11d6_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PauseMenu_lambda_915b11d6_operator_call

// @f4 0x140b807a0
namespace ns_PauseMenu_lambda_72221f39_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool PauseMenu_lambda_72221f39_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PauseMenu_lambda_72221f39_operator_call

// @f4 0x140b80830
namespace ns_PauseMenu_lambda_2bb5805a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PauseMenu_lambda_2bb5805a_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_PauseMenu_lambda_2bb5805a_operator_call

// @f4 0x140b80850
namespace ns_PauseMenu_lambda_2bb5805a_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PauseMenu_lambda_2bb5805a_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_PauseMenu_lambda_2bb5805a_helper_func_cdecl

// @f4 0x140b808a0
namespace ns_PauseMenu_lambda_34ce40a1_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PauseMenu_lambda_34ce40a1_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PauseMenu_lambda_34ce40a1_operator_call

// @f4 0x140b808f0
namespace ns_PauseMenu_lambda_34ce40a1_helper_func_cdecl {
// Streamed resource entry; the load state is in bits 28-30 of a word other threads update.
struct ResourceEntry
{
    uint8_t pad00[0xc];
    volatile uint32_t stateFlags;  // 0x0c

    uint32_t GetState() const { return stateFlags & 0x70000000; }
};

struct ResourceQueue;

// Resource manager; its pending queue is at 0x100.
struct ResourceManager
{
    uint8_t pad000[0x100];
    uint8_t pendingQueue[8];  // 0x100
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* queue, ResourceEntry* entry);

// Visitor: requeues entries whose state is 1 or 2; always continues.
bool PauseMenu_lambda_34ce40a1_helper_func_cdecl(ResourceEntry** entryPointer)
{
    ResourceManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    ResourceEntry* entry = *entryPointer;
    uint32_t state = entry->GetState();
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pendingQueue, entry);
        state = entry->GetState();  // re-read after queuing
    }
    return true;
}
}   // namespace ns_PauseMenu_lambda_34ce40a1_helper_func_cdecl

// @f4 0x140b80950
namespace ns_PauseMenu_lambda_c2b34ffc_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PauseMenu_lambda_c2b34ffc_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PauseMenu_lambda_c2b34ffc_operator_call

// @f4 0x140b809a0
namespace ns_PauseMenu_lambda_c2b34ffc_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PauseMenu_lambda_c2b34ffc_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PauseMenu_lambda_c2b34ffc_helper_func_cdecl

// @f4 0x140b80a00
namespace ns_PauseMenu_lambda_b5c3790d_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool PauseMenu_lambda_b5c3790d_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_PauseMenu_lambda_b5c3790d_operator_call

// @f4 0x140b80a20
namespace ns_PauseMenu_lambda_b5c3790d_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PauseMenu_lambda_b5c3790d_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, sink);
    return true;
}
}   // namespace ns_PauseMenu_lambda_b5c3790d_helper_func_cdecl

// @f4 0x140b80a50
namespace ns_PauseMenu_lambda_213a5019_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool PauseMenu_lambda_213a5019_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}
}   // namespace ns_PauseMenu_lambda_213a5019_operator_call

// @f4 0x140b80a70
namespace ns_PauseMenu_lambda_213a5019_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PauseMenu_lambda_213a5019_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, sink);
    return true;
}
}   // namespace ns_PauseMenu_lambda_213a5019_helper_func_cdecl

// @f4 0x140b80c70
namespace ns_BGSListForm_ForEachInList_nsPauseMenu_PopulateHelpFunctor {
struct Entry;
struct Visitor;

uint32_t nsPauseMenu_PopulateHelpFunctor_operator_call(Visitor* visitor, Entry* entry);

struct Owner
{
    void BGSListForm_ForEachInList_nsPauseMenu_PopulateHelpFunctor(Visitor* visitor);

    uint8_t               unk00[0x20];
    BSTArrayHeapAllocator entries;    // 0x20, Entry*
    BSTArrayBase          entryCount; // 0x30
};

// Hands each entry to the visitor in turn, stopping at the first one it rejects.
void Owner::BGSListForm_ForEachInList_nsPauseMenu_PopulateHelpFunctor(Visitor* visitor)
{
    Entry** it = entryCount.size == 0 ? NULL : (Entry**)entries.data;
    Entry** end = entryCount.size == 0 ? NULL : (Entry**)entries.data + entryCount.size;
    for (; it != end; ++it)
    {
        if (!nsPauseMenu_PopulateHelpFunctor_operator_call(visitor, *it))
        {
            break;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_nsPauseMenu_PopulateHelpFunctor

// @f4 0x140b80cf0
namespace ns_BSGFxObject_make_unique_ptr_Value_25 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_25(Holder* target, void* first, void* second)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, first, second) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_25

// @f4 0x140b80db0
namespace ns_BSGFxObject_make_unique_ptr_Value_33 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_33(Holder* target, void* first, void* second)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, first, second) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_33

// @f4 0x140b80e70
namespace ns_BSGFxObject_make_unique_ptr_Value_43 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_43(Holder* target, void* first, void* second)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, first, second) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_43

// @f4 0x140b80f30
namespace ns_BSGFxObject_make_unique_ptr_Value_45 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_45(Holder* target, void* first, void* second)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, first, second) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_45

// @f4 0x140b80ff0
namespace ns_BSGFxObject_make_unique_ptr_Value_48 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_48(Holder* target, void* first, void* second)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, first, second) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_48

// @f4 0x140b810b0
namespace ns_BSGFxObject_make_unique_ptr_Value_55 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_55(Holder* target, void* first, void* second)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, first, second) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_55

// @f4 0x140b81180
namespace ns_TMenuFactory_PauseMenu_g_pPauseMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_PauseMenu_g_pPauseMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PauseMenu creator with the UI, creating the UI on first use.  src: STRING "PauseMenu"
Registration* TMenuFactory_PauseMenu_g_pPauseMenuNameA_ctor(Registration* registration, Argument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "PauseMenu", TMenuFactory_PauseMenu_g_pPauseMenuNameA_CreateMenu, argument);
    return registration;
}
}   // namespace ns_TMenuFactory_PauseMenu_g_pPauseMenuNameA_ctor

// @f4 0x140b81210
namespace ns_BSUIMessageData_ctor {
void BSFixedString_ctor(char*);
void UIMessage_ctor(char*);
extern char BSUIMessageData_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSUIMessageData_ctor(char* arg0)
{
    UIMessage_ctor(arg0);
    *reinterpret_cast<char**>((arg0 + 0x18)) = 0;
    *reinterpret_cast<char**>(arg0) = BSUIMessageData_vftable;
    BSFixedString_ctor((arg0 + 0x20));
    *reinterpret_cast<uint32_t*>((arg0 + 0x28)) = 0x0;
    return arg0;
}
}   // namespace ns_BSUIMessageData_ctor

// @f4 0x140b81310
namespace ns_BSUIMessageData_dtor {
struct Object;
struct Type1_18;

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Type1_18* p18;
	BSFixedString k20;
};

struct Type1_18
{
	unsigned __int64 u0;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSUIMessageData_vftable[];
extern void* IUIMessageData_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void UIMessage_dtor(Object*);

void BSUIMessageData_dtor(Object* apThis)
{
	Type1_18* v0 = apThis->p18;
	apThis->pVtable = BSUIMessageData_vftable;
	if (v0)
	{
	unsigned __int64 v1 = v0->u0;
	if (v1)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v1, false);
	v0->u0 = 0;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(v0, false);
	}
	apThis->k20.~BSFixedString();
	apThis->pVtable = IUIMessageData_vftable;
	UIMessage_dtor(apThis);
}
}   // namespace ns_BSUIMessageData_dtor

// @f4 0x140b81450
namespace ns_ExitSurvivalModeCallback_operator_call {
// The game-side manager reached through a global.  src: reasoned name
struct Manager {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    virtual void m26();
    virtual void m27();
    virtual void m28();
    virtual void m29();
    virtual void m30();
    virtual void m31();
    virtual void m32();
    virtual void m33();
    virtual void m34();
    virtual void m35();
    virtual void m36();
    virtual void m37();
    virtual void m38();
    virtual void m39();
    virtual void m40();
    virtual void m41();
    virtual void m42();
    virtual void m43();
    virtual void m44();
    virtual void m45();
    virtual void m46();
    virtual void m47();
    virtual void m48();
    virtual void m49();
    virtual void m50();
    virtual void m51();
    virtual void m52();
    virtual void m53();
    virtual void m54();
    virtual void m55();
    virtual void m56();
    virtual void m57();
    virtual void m58();
    virtual void m59();
    virtual void m60();
    virtual void m61();
    virtual void m62();
    virtual void m63();
    virtual void m64();
    virtual void m65();
    virtual void m66();
    virtual void m67();
    virtual void m68();
    virtual void m69();
    virtual void m70();
    virtual void m71();
    virtual void m72();
    virtual void m73();
    virtual void m74();
    virtual void m75();
    virtual void m76();
    virtual void m77();
    virtual void m78();
    virtual void m79();
    virtual void m80();
    virtual void m81();
    virtual void m82();
    virtual void m83();
    virtual void m84();
    virtual void m85();
    virtual void m86();
    virtual void m87();
    virtual void m88();
    virtual void m89();
    virtual void m90();
    virtual void m91();
    virtual void m92();
    virtual void m93();
    virtual void m94();
    virtual void m95();
    virtual void m96();
    virtual void m97();
    virtual void m98();
    virtual void m99();
    virtual void m100();
    virtual void m101();
    virtual void m102();
    virtual void m103();
    virtual void m104();
    virtual void m105();
    virtual void m106();
    virtual void m107();
    virtual void m108();
    virtual void m109();
    virtual void m110();
    virtual void m111();
    virtual void m112();
    virtual void m113();
    virtual void m114();
    virtual void m115();
    virtual void m116();
    virtual void m117();
    virtual void m118();
    virtual void m119();
    virtual void m120();
    virtual void m121();
    virtual void m122();
    virtual void m123();
    virtual void m124();
    virtual void m125();
    virtual void m126();
    virtual void m127();
    virtual void m128();
    virtual void m129();
    virtual void m130();
    virtual void m131();
    virtual void m132();
    virtual void m133();
    virtual void m134();
    virtual void m135();
    virtual void m136();
    virtual void m137();
    virtual void m138();
    virtual void m139();
    virtual void m140();
    virtual void m141();
    virtual void m142();
    virtual void m143();
    virtual void m144();
    virtual void m145();
    virtual void m146();
    virtual void m147();
    virtual void m148();
    virtual void m149();
    virtual void m150();
    virtual void m151();
    virtual void m152();
    virtual void m153();
    virtual void m154();
    virtual void m155();
    virtual void m156();
    virtual void m157();
    virtual void m158();
    virtual void m159();
    virtual void m160();
    virtual void m161();
    virtual void m162();
    virtual void m163();
    virtual void m164();
    virtual void m165();
    virtual void m166();
    virtual void m167();
    virtual void m168();
    virtual void m169();
    virtual void m170();
    virtual void m171();
    virtual void m172();
    virtual void m173();
    virtual void m174();
    virtual void m175();
    virtual void m176();
    virtual void m177();
    virtual void m178();
    virtual void m179();
    virtual void m180();
    virtual void m181();
    virtual void m182();
    virtual void m183();
    virtual void m184();
    virtual void m185();
    virtual void m186();
    virtual void m187();
    virtual void m188();
    virtual void m189();
    virtual void m190();
    virtual void m191();
    virtual void m192();
    virtual void m193();
    virtual void m194();
    virtual void m195();
    virtual void m196();
    virtual void m197();
    virtual void m198();
    virtual void m199();
    virtual void m200();
    virtual void m201();
    virtual void m202();
    virtual void m203();
    virtual void m204();
    virtual void m205();
    virtual void m206();
    virtual void m207();
    virtual void m208();
    virtual void m209();
    virtual void m210();
    virtual void m211();
    virtual void m212();
    virtual void m213();
    virtual void m214();
    virtual void m215();
    virtual void m216();
    virtual void m217();
    virtual void m218();
    virtual void m219();
    virtual void m220();
    virtual void m221();
    virtual void m222();
    virtual void m223();
    virtual void m224();
    virtual void m225();
    virtual void m226();
    virtual void m227();
    virtual void m228();
    virtual void m229();
    virtual void m230();
    virtual void m231();
    virtual void m232();
    virtual void m233();
    virtual void m234();
    virtual void m235();
    virtual void m236();
    virtual void m237();
    virtual void m238();
    virtual void m239();
    virtual void m240();
    virtual void m241();
    virtual void m242();
    virtual void m243();
    virtual void m244();
    virtual void m245();
    virtual void m246();
    virtual void m247();
    virtual void m248();
    virtual void m249();
    virtual void m250();
    virtual void m251();
    virtual void m252();
    virtual void m253();
    virtual void m254();
    virtual void m255();
    virtual void m256();
    virtual void m257();
    virtual void m258();
    virtual void m259();
    virtual void m260();
    virtual void m261();
    virtual void m262();
    virtual void m263();
    virtual void m264();
    virtual void m265();
    virtual void m266();
    virtual void m267();
    virtual void m268();
    virtual void m269();
    virtual void m270();
    virtual void m271();
    virtual void m272();
    virtual void m273();
    virtual void m274();
    virtual void m275();
    virtual void m276();
    virtual void m277();
    virtual void m278();
    virtual void m279();
    virtual void m280();
    virtual void m281();
    virtual void m282();
    virtual void m283();
    virtual void m284();
    virtual void m285();
    virtual void m286();
    virtual void m287();
    virtual void m288();
    virtual void m289();
    virtual void m290();
    virtual void m291();
    virtual void m292();
    virtual void m293();
    virtual void m294();
    virtual void m295();
    virtual void m296();
    virtual void m297();
    virtual void m298();
    virtual void m299();
    virtual void Call(void* arg);   // +0x960
};

// A refcounted engine object with a releasing virtual slot.  src: reasoned name
struct RefCounted {
    virtual void Release(int arg);
};

// The 16-byte smart pointer built on the stack.  src: reasoned name
struct Local {
    void* field0;         // +0x00
    RefCounted* field8;   // +0x08
};

// The INI preference collection singleton.  src: RTTI
struct INIPrefSettingCollection {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual bool Check(bool flag);   // +0x28
    virtual void Commit();           // +0x30
    virtual void s7();
    virtual void Prepare();          // +0x40

    char m_name[0x104];              // +0x08
};

extern "C" Manager* pPlayer_2;
extern "C" char TESTrackedEvents_strSurvivalDenied[];
extern "C" INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;

extern "C" void* SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void PlayerCharacter_SetDifficultyLevel(void* manager, int id, int unk, bool flag);
extern "C" void MiscStatManager_SetVal(void* data, int value);
extern "C" void* InterfaceStrings_QRefreshMenu();
extern "C" void* InterfaceStrings_QPauseMenu();
extern "C" void BSUIMessageData_SendUIStringMessage(void* first, int second, void* third);
extern "C" void BGSObjectInstance_ctor_TESForm(void* out, void* a, void* b);

// Leaves survival mode: refreshes the menus, applies the INI name and commits.
// src: reasoned name
void ExitSurvivalModeCallback_operator_call(void* self, bool flag)
{
    if (flag == true) {
        PlayerCharacter_SetDifficultyLevel(pPlayer_2, *((int*)((char*)self + 0x10)), 0, flag);
        MiscStatManager_SetVal(TESTrackedEvents_strSurvivalDenied, 1);

        void* first = InterfaceStrings_QRefreshMenu();
        void* second = InterfaceStrings_QPauseMenu();
        BSUIMessageData_SendUIStringMessage(second, 0, first);

        Local local;
        BGSObjectInstance_ctor_TESForm(&local, 0, 0);
        pPlayer_2->Call(&local);

        RefCounted* ref = local.field8;
        if (ref != NULL) {
            if (_InterlockedDecrement((long*)((char*)ref + 8)) == 0)
                ref->Release(1);
        }
    }

    SettingT_INIPrefSettingCollection_InitCollection();
    INIPrefSettingCollection* a = SettingT_INIPrefSettingCollection_pCollection;
    SettingT_INIPrefSettingCollection_InitCollection();
    char* src = a->m_name;
    INIPrefSettingCollection* ini = SettingT_INIPrefSettingCollection_pCollection;
    if (src != NULL) {
        if (src != ini->m_name)
            strcpy_s(ini->m_name, 0x104, src);
    } else {
        ini->m_name[0] = 0;
    }

    if (ini->Check(true)) {
        ini->Prepare();
        ini->Commit();
    }
}
}   // namespace ns_ExitSurvivalModeCallback_operator_call

// @f4 0x140b81550
namespace ns_NoExitSaveQuitConfirmCallBack_operator_call {
uint64_t InterfaceStrings_QMainMenu();
uint64_t InterfaceStrings_QPauseMenu();
uint64_t BSUIMessageData_SendUIStringMessage(uint64_t, uint32_t, uint64_t);

extern uint8_t bQuitConfirmed;

void NoExitSaveQuitConfirmCallBack_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) != 0)) {
        bQuitConfirmed = 1;
        const uint64_t callResult201 = InterfaceStrings_QMainMenu();
        const uint64_t callResult281 = InterfaceStrings_QPauseMenu();
        BSUIMessageData_SendUIStringMessage(callResult281, 6, callResult201);
    } else {
        const uint8_t value581 = bQuitConfirmed;
        bQuitConfirmed = static_cast<uint8_t>((static_cast<uint8_t>(arg2) == 1) ? 0 : static_cast<uint32_t>(value581));
    }
}
}   // namespace ns_NoExitSaveQuitConfirmCallBack_operator_call

// @f4 0x140b815b0
namespace ns_NoExitSaveQuitToDesktopConfirmCallBack_operator_call {
extern int QQuitToDesktop_local_static_guard;
extern unsigned char bQuitConfirmed;
extern unsigned char QQuitToDesktop_QuitToDesktopStr[];
void* BSFixedString_ctor_char(void*, const char*);
void* InterfaceStrings_QPauseMenu();
int BSUIMessageData_SendUIStringMessage(void*, int, void*);
void* atexit_atonexit(void (*)());
void atexit_QQuitToDesktop_QuitToDesktopStr();

void NoExitSaveQuitToDesktopConfirmCallBack_operator_call(void* apArg1, unsigned char apArg2)
{
    if (apArg2 == 0)
    {
        bQuitConfirmed = 1;
        if ((QQuitToDesktop_local_static_guard & 1) == 0)
        {
            QQuitToDesktop_local_static_guard = QQuitToDesktop_local_static_guard | 1;
            BSFixedString_ctor_char(QQuitToDesktop_QuitToDesktopStr, "QuitToDesktop");
            atexit_atonexit(atexit_QQuitToDesktop_QuitToDesktopStr);
        }
        void* result3 = InterfaceStrings_QPauseMenu();
        BSUIMessageData_SendUIStringMessage(result3, 6, QQuitToDesktop_QuitToDesktopStr); return;
    }
    bQuitConfirmed = (apArg2 == 1 ? 0 : bQuitConfirmed);
}
}   // namespace ns_NoExitSaveQuitToDesktopConfirmCallBack_operator_call

// @f4 0x140b81630
namespace ns_nsPauseMenu_PopulateHelpFunctor_operator_call {
namespace detail {
template <class Char, bool Flag>
class BSFixedString {
public:
    const Char* data;
};
}

struct MenuMovie;

struct MenuValue {
    void* objectInterface;
    uint32_t type;
    union {
        const char* stringValue;
        uint32_t uintValue;
        uint64_t data;
    };
    uint64_t field_18;

    bool IsManaged() const { return (type >> 6) & 1; }
    MenuValue() : objectInterface(0), type(0) {}
    explicit MenuValue(const char* text) : objectInterface(0), type(6) { stringValue = text; }
    explicit MenuValue(uint32_t number) : objectInterface(0), type(4) { uintValue = number; }
};
struct ValueArray {
    void* arrayInterface;
    uint64_t field_08;
    uint64_t arrayData;
};

struct ListEntry {
    uint8_t field_00[0x70];
    detail::BSFixedString<char, true> text;
};

struct ListBuilder {
    MenuMovie* movie;
    ValueArray* items;
    uint32_t nextIndex;
};

const char* GetTextAfterLocalizationId(const detail::BSFixedString<char, true>& text);
void Scaleform_GFx_Movie_CreateObject(MenuMovie* movie, MenuValue* result, const char* className, const MenuValue* args, uint32_t argCount);
void Scaleform_GFx_Value_ObjectInterface_SetMember(void* objectInterface, uint64_t data, const char* name, const MenuValue* value, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objectInterface, MenuValue* value, uint64_t data);
void Scaleform_GFx_Value_ObjectInterface_PushBack(void* arrayInterface, uint64_t arrayData, const MenuValue* value);

int nsPauseMenu_PopulateHelpFunctor_operator_call(ListBuilder* builder, ListEntry* entry)
{
    MenuValue root;
    Scaleform_GFx_Movie_CreateObject(builder->movie, &root, 0, 0, 0);

    {
        MenuValue value(GetTextAfterLocalizationId(entry->text));
        Scaleform_GFx_Value_ObjectInterface_SetMember(root.objectInterface, root.data, "text", &value, (root.type & 0x8f) == 0xa);
        if (value.IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.data);
        }
    }
    {
        MenuValue value(builder->nextIndex++);
        Scaleform_GFx_Value_ObjectInterface_SetMember(root.objectInterface, root.data, "index", &value, (root.type & 0x8f) == 0xa);
        if (value.IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.data);
        }
    }

    Scaleform_GFx_Value_ObjectInterface_PushBack(builder->items->arrayInterface, builder->items->arrayData, &root);
    if (root.IsManaged()) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(root.objectInterface, &root, root.data);
    }
    return 1;
}
}   // namespace ns_nsPauseMenu_PopulateHelpFunctor_operator_call

// @f4 0x140b81770
namespace ns_nsPauseMenu_UserDisengagedCallback_operator_call {
struct Result0;

struct Result0
{
	char pad00[0xe4];
	unsigned char ue4;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
Result0* BSSystemUtility_QInstance();
unsigned __int64 InterfaceStrings_QPauseMenu();
unsigned char UI_GetMenuOpen_BSFixedString(unsigned __int64, unsigned __int64);
void PauseMenu_TogglePauseMenu();
unsigned __int64 InterfaceStrings_QMainMenu();
void BSUIMessageData_SendUIStringMessage(unsigned __int64, unsigned int, unsigned __int64);

void nsPauseMenu_UserDisengagedCallback_operator_call()
{
	Result0* r0 = BSSystemUtility_QInstance();
	r0->ue4 = 0;
	Result0* v0 = r0;
	unsigned __int64 v1 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
	unsigned __int64 r1 = InterfaceStrings_QPauseMenu();
	unsigned __int64 v2 = r1;
	unsigned __int64 v3 = v2;
	unsigned char r2 = UI_GetMenuOpen_BSFixedString(v1, v3);
	if (!(unsigned char)r2)
	{
	PauseMenu_TogglePauseMenu();
	}
	unsigned __int64 r4 = InterfaceStrings_QMainMenu();
	unsigned __int64 v4 = r4;
	unsigned __int64 v5 = v4;
	unsigned __int64 r5 = InterfaceStrings_QPauseMenu();
	BSUIMessageData_SendUIStringMessage(r5, 6, v4);
}
}   // namespace ns_nsPauseMenu_UserDisengagedCallback_operator_call

// @f4 0x140b817d0
namespace ns_BSUIMessageData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSUIMessageData;

void BSUIMessageData_dtor(BSUIMessageData* object);  // BSUIMessageData's destructor

// src: RTTI (slot 0 of BSUIMessageData's vtable, .?AVBSUIMessageData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSUIMessageData* object, unsigned int flags)
{
    BSUIMessageData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSUIMessageData_scalar_deleting_dtor

// @f4 0x140b81830
namespace ns_ExitSurvivalModeCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVExitSurvivalModeCallback@?A0x938425d2@@; in an anonymous namespace in the original)
class ExitSurvivalModeCallback : public IMessageBoxCallback {
public:
    virtual ~ExitSurvivalModeCallback() {}
};

// src: RTTI (slot 0 of ExitSurvivalModeCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ExitSurvivalModeCallback* object, unsigned int flags)
{
    object->ExitSurvivalModeCallback::~ExitSurvivalModeCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ExitSurvivalModeCallback_scalar_deleting_dtor

// @f4 0x140b81880
namespace ns_NoExitSaveQuitConfirmCallBack_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVNoExitSaveQuitConfirmCallBack@?A0x938425d2@@; in an anonymous namespace in the original)
class NoExitSaveQuitConfirmCallBack : public IMessageBoxCallback {
public:
    virtual ~NoExitSaveQuitConfirmCallBack() {}
};

// src: RTTI (slot 0 of NoExitSaveQuitConfirmCallBack's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NoExitSaveQuitConfirmCallBack* object, unsigned int flags)
{
    object->NoExitSaveQuitConfirmCallBack::~NoExitSaveQuitConfirmCallBack();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NoExitSaveQuitConfirmCallBack_scalar_deleting_dtor

// @f4 0x140b818d0
namespace ns_NoExitSaveQuitToDesktopConfirmCallBack_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVNoExitSaveQuitToDesktopConfirmCallBack@?A0x938425d2@@; in an anonymous namespace in the original)
class NoExitSaveQuitToDesktopConfirmCallBack : public IMessageBoxCallback {
public:
    virtual ~NoExitSaveQuitToDesktopConfirmCallBack() {}
};

// src: RTTI (slot 0 of NoExitSaveQuitToDesktopConfirmCallBack's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NoExitSaveQuitToDesktopConfirmCallBack* object, unsigned int flags)
{
    object->NoExitSaveQuitToDesktopConfirmCallBack::~NoExitSaveQuitToDesktopConfirmCallBack();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NoExitSaveQuitToDesktopConfirmCallBack_scalar_deleting_dtor

// @f4 0x140b81920
namespace ns_PauseMenu_scalar_deleting_dtor {
extern "C" void PauseMenu_dtor(void *obj);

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
    void *PauseMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::PauseMenu_scalar_deleting_dtor(unsigned int flag)
{
    PauseMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_PauseMenu_scalar_deleting_dtor

// @f4 0x140b81960
namespace ns_nsPauseMenu_UserDisengagedCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVUserDisengagedCallback@nsPauseMenu@@)
namespace nsPauseMenu {
    class UserDisengagedCallback : public IMessageBoxCallback {
    public:
        virtual ~UserDisengagedCallback() {}
    };
}

// src: RTTI (slot 0 of nsPauseMenu::UserDisengagedCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsPauseMenu::UserDisengagedCallback* object, unsigned int flags)
{
    object->nsPauseMenu::UserDisengagedCallback::~UserDisengagedCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_nsPauseMenu_UserDisengagedCallback_scalar_deleting_dtor

// @f4 0x140b81b10
namespace ns_QQuitToDesktop {
extern char QQuitToDesktop_QuitToDesktopStr;
extern uint32_t QQuitToDesktop_local_static_guard;
extern char atexit_QQuitToDesktop_QuitToDesktopStr_address;
extern void BSFixedString_ctor_char(void*, const char*);
extern void atexit_atonexit(void*);

void* QQuitToDesktop()
{
    uint32_t fl = QQuitToDesktop_local_static_guard;
    if ((fl & 1) == 0) {
        fl |= 1;
        QQuitToDesktop_local_static_guard = fl;
        BSFixedString_ctor_char(&QQuitToDesktop_QuitToDesktopStr, "QuitToDesktop");
        atexit_atonexit(&atexit_QQuitToDesktop_QuitToDesktopStr_address);
    }
    return &QQuitToDesktop_QuitToDesktopStr;
}
}   // namespace ns_QQuitToDesktop

// @f4 0x140b81bc0
namespace ns_PlayerCharacter_TogglePlayingTimeFreezing {
void PlayerCharacter_TogglePlayingTimeFreezing(uint64_t arg1, uint8_t arg2)
{
    const uint8_t value101 = *reinterpret_cast<const uint8_t*>(arg1 + 0xe02);
    if (!((value101 & 0x20) != 0)) {
        const uint64_t callResult251 = GetTickCount64();
        const uint64_t value311 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc08);
        *reinterpret_cast<uint64_t*>(arg1 + 0xc10) = (*reinterpret_cast<const uint64_t*>(arg1 + 0xc10) + (callResult251 - value311));
    }
    const uint8_t value451 = *reinterpret_cast<const uint8_t*>(arg1 + 0xe02);
    if (!((value451 & 0x20) != 0)) {
        const uint64_t callResult541 = GetTickCount64();
        *reinterpret_cast<uint64_t*>(arg1 + 0xc08) = callResult541;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0xe02) = (*reinterpret_cast<const uint8_t*>(arg1 + 0xe02) & 0xdf);
    *reinterpret_cast<uint8_t*>(arg1 + 0xe02) = (*reinterpret_cast<const uint8_t*>(arg1 + 0xe02) | static_cast<uint8_t>(((((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) & 0xffffffffffffff00ULL) | (static_cast<uint8_t>(static_cast<uint32_t>(arg2)) & 1)) & 0xffffffffffffff00ULL) | (static_cast<uint8_t>(((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) & 0xffffffffffffff00ULL) | (static_cast<uint8_t>(static_cast<uint32_t>(arg2)) & 1))) << 5))));
    const uint8_t value891 = *reinterpret_cast<const uint8_t*>(arg1 + 0xe02);
    if (!((value891 & 0x20) != 0)) {
        const uint64_t callResult981 = GetTickCount64();
        *reinterpret_cast<uint64_t*>(arg1 + 0xc08) = callResult981;
    }
}
}   // namespace ns_PlayerCharacter_TogglePlayingTimeFreezing

// @f4 0x142a868c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PauseMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PauseMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PauseMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PauseMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PauseMenu

// @f4 0x142a868f0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PauseMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PauseMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PauseMenu

// @f4 0x142a86900
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_PauseMenu {
// A row-major 3x4 transform matrix: three rows of four floats, with the
// rotation in the first three columns and the translation in the fourth.
// src: reasoned name (48 bytes read and copied as twelve floats by its users)
struct Matrix34 {
    union {
        float m[3][4];
        uint64_t words[6];   // the same storage as two floats per 64-bit word
    };
};

// The shared transform that this engine path resets.
extern "C" Matrix34 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the matrix to the identity transform.
void init_Scaleform_Render_Matrix3x4_float_Identity_PauseMenu()
{
    Scaleform_Render_Matrix3x4_float_Identity.words[0] = 0;
    Scaleform_Render_Matrix3x4_float_Identity.words[1] = 0;
    Scaleform_Render_Matrix3x4_float_Identity.words[2] = 0;
    Scaleform_Render_Matrix3x4_float_Identity.words[3] = 0;
    Scaleform_Render_Matrix3x4_float_Identity.words[4] = 0;
    Scaleform_Render_Matrix3x4_float_Identity.words[5] = 0;
    Scaleform_Render_Matrix3x4_float_Identity.m[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.m[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.m[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_PauseMenu

// @f4 0x142a86950
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PauseMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PauseMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PauseMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PauseMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PauseMenu

// @f4 0x142a86960
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PauseMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PauseMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PauseMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PauseMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PauseMenu

// @f4 0x142a86970
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PauseMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PauseMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PauseMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PauseMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PauseMenu

// @f4 0x142a86980
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PauseMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PauseMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PauseMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PauseMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PauseMenu

// @f4 0x142a86990
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PauseMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PauseMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PauseMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PauseMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PauseMenu

// @f4 0x142a869a0
namespace ns_init_DEG_15_PauseMenu {
extern float DEG_1_PauseMenu;
extern float DEG_15_PauseMenu;

// Derives one global setting from another at startup.
void init_DEG_15_PauseMenu()
{
    DEG_15_PauseMenu = DEG_1_PauseMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_PauseMenu

// @f4 0x142a869c0
namespace ns_init_DEG_1_PauseMenu {
extern float DEG_TO_RAD_PauseMenu;
extern float DEG_1_PauseMenu;

void init_DEG_1_PauseMenu()
{
    DEG_1_PauseMenu = DEG_TO_RAD_PauseMenu;
}
}   // namespace ns_init_DEG_1_PauseMenu

// @f4 0x142a869e0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PauseMenu {
extern unsigned char EmptyIdentifierSC_PauseMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PauseMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PauseMenu, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PauseMenu

// @f4 0x142a869f0
namespace ns_init_nsPauseMenu_TogglePauseFS {
class BSFixedString;

extern BSFixedString TogglePauseFS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_nsPauseMenu_TogglePauseFS();

// src: The initializer's string literal supplies the name.
void InitializeTogglePauseFSFixedString()
{
    BSFixedString_ctor_char(&TogglePauseFS, "TogglePauseFS");
    atexit_atonexit(atexit_nsPauseMenu_TogglePauseFS);
}
}   // namespace ns_init_nsPauseMenu_TogglePauseFS

// @f4 0x142a86a80
namespace ns_init_bhkConvert_fBS2HkScaleSC_PauseMenu {
extern float fHk2BSScaleSC_PauseMenu;
extern float fBS2HkScaleSC_PauseMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PauseMenu()
{
    fBS2HkScaleSC_PauseMenu = 1.0f / fHk2BSScaleSC_PauseMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PauseMenu

// @f4 0x142a86b10
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PauseMenu {
extern float DEG_15_PauseMenu;
extern float fMaxAngleToConsiderForwardC_PauseMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PauseMenu()
{
    fMaxAngleToConsiderForwardC_PauseMenu = DEG_15_PauseMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PauseMenu

// @f4 0x142a86b30
namespace ns_init_Movement_Constants_fSmallAngleS_PauseMenu {
extern float DEG_1_PauseMenu;
extern float fSmallAngleS_PauseMenu;

void init_Movement_Constants_fSmallAngleS_PauseMenu()
{
    fSmallAngleS_PauseMenu = DEG_1_PauseMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PauseMenu

// @f4 0x142a86b50
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PauseMenu {
extern float DEG_1_PauseMenu;
extern float fSmallAngleSpeedS_PauseMenu;

void init_Movement_Constants_fSmallAngleSpeedS_PauseMenu()
{
    fSmallAngleSpeedS_PauseMenu = DEG_1_PauseMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PauseMenu

// @f4 0x142a86b70
namespace ns_init_g_PauseMenuFactory {
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_PauseMenu_g_pPauseMenuNameA_CreateMenu();

void init_g_PauseMenuFactory()
{
    void* p = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!p) {
        p = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = p;
    }
    UI_RegisterMenu(p, "PauseMenu", TMenuFactory_PauseMenu_g_pPauseMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_PauseMenuFactory

// @f4 0x142a86bb0
namespace ns_init_bhkConvert_vBS2HkScaleSC_PauseMenu {
extern float fBS2HkScaleSC_PauseMenu;
extern float vBS2HkScaleSC_PauseMenu;
extern float vBS2HkScaleSC_m128_f32_1_PauseMenu;
extern float vBS2HkScaleSC_m128_f32_2_PauseMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PauseMenu()
{
    vBS2HkScaleSC_PauseMenu = fBS2HkScaleSC_PauseMenu;
    vBS2HkScaleSC_m128_f32_1_PauseMenu = fBS2HkScaleSC_PauseMenu;
    vBS2HkScaleSC_m128_f32_2_PauseMenu = fBS2HkScaleSC_PauseMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PauseMenu

// @f4 0x142a86be0
namespace ns_init_bhkConvert_vHk2BSScaleSC_PauseMenu {
extern float fHk2BSScaleSC_PauseMenu;
extern float vHk2BSScaleSC_PauseMenu;
extern float vHk2BSScaleSC_m128_f32_1_PauseMenu;
extern float vHk2BSScaleSC_m128_f32_2_PauseMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PauseMenu()
{
    vHk2BSScaleSC_PauseMenu = fHk2BSScaleSC_PauseMenu;
    vHk2BSScaleSC_m128_f32_1_PauseMenu = fHk2BSScaleSC_PauseMenu;
    vHk2BSScaleSC_m128_f32_2_PauseMenu = fHk2BSScaleSC_PauseMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PauseMenu

// @f4 0x142bce3e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PauseMenu {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PauseMenu()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PauseMenu

// @f4 0x142bce440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PauseMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PauseMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PauseMenu

// @f4 0x142bce450
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PauseMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PauseMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PauseMenu

// @f4 0x142bce460
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PauseMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PauseMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PauseMenu

// @f4 0x142bce470
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PauseMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PauseMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PauseMenu

// @f4 0x142bce480
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PauseMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PauseMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PauseMenu

// @f4 0x142bce490
namespace ns_atexit_QQuitToDesktop_QuitToDesktopStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char QQuitToDesktop_QuitToDesktopStr;
void BSFixedString_dtor(void *object);

void atexit_QQuitToDesktop_QuitToDesktopStr() { BSFixedString_dtor(&QQuitToDesktop_QuitToDesktopStr); }
}   // namespace ns_atexit_QQuitToDesktop_QuitToDesktopStr

// @f4 0x142bce4a0
namespace ns_atexit_nsPauseMenu_TogglePauseFS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TogglePauseFS;
void BSFixedString_dtor(void *object);

void atexit_nsPauseMenu_TogglePauseFS() { BSFixedString_dtor(&TogglePauseFS); }
}   // namespace ns_atexit_nsPauseMenu_TogglePauseFS
