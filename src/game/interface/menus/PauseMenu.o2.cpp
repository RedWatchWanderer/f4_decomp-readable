// Functions of game/interface/menus/PauseMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140b7e5c0
namespace ns_lambda_3763db3e_ctor_PauseMenu {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_PauseMenu(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_PauseMenu

// @f4 0x140b7e5e0
namespace ns_lambda_3763db3e_operator_call_PauseMenu {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_PauseMenu(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_PauseMenu(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_PauseMenu

// @f4 0x140b7e620
namespace ns_lambda_3917b636_ctor_PauseMenu {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor_PauseMenu(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_3917b636_ctor_PauseMenu

// @f4 0x140b7e630
namespace ns_lambda_3917b636_operator_call_PauseMenu {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_PauseMenu(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_PauseMenu

// @f4 0x140b7e680
namespace ns_lambda_4b841932_operator_call_PauseMenu {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_PauseMenu(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_PauseMenu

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
extern unsigned char PauseMenu_vftable[];
extern unsigned char PauseMenu_vftable_2[];
extern void* BSTSingletonSDMBase_pinstanceS_6;
extern void* BSTSingletonSDMBase_pinstanceS_83;
extern void* BSTSingletonSDMBase_pinstanceS_84;
extern void* BSTSingletonSDMBase_pinstanceS_119;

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
    apThis->m0 = (void*)PauseMenu_vftable;
    apThis->m10 = (void*)PauseMenu_vftable_2;
    Inventory3DManager_SetAllRenderingDisabled(0);
    BackgroundScreenModel_Hide(BSTSingletonSDMBase_pinstanceS_119);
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
    PlayerCamera_SetAllowAutoVanityMode(BSTSingletonSDMBase_pinstanceS_6, 1);
    if (BSTSingletonSDMBase_pinstanceS_83 != 0)
    {
        UISaveLoadManager_Shutdown(BSTSingletonSDMBase_pinstanceS_83);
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
    ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_84, 0x15);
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
extern void* pSaveLoadManager_2;
extern uint32_t QQuitToDesktop_local_static_guard;   // init guard for the string below
extern void* QQuitToDesktop_QuitToDesktopStr;      // "QuitToDesktop" fixed string

void PauseMenu_AdvanceMovie(PauseMenu* menu)
{
    StartMenuBase_AdvanceMovie(menu);
    if (nsPauseMenu_QueueSurvivalForceSave) {
        BGSSaveLoadManager_QueueSaveLoadTask(pSaveLoadManager_2, 2);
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
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_35;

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
extern BGSSaveLoadManager* pSaveLoadManager_2;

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
            UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_35;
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
        if (pSaveLoadManager_2 && pSaveLoadManager_2->IsSavingAllowed()) {
            pSaveLoadManager_2->QueueSaveLoadTask(BGSSaveLoadManager::kQuickSave);
        }
        {
            UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_35;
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
extern void* pSaveLoadManager_2;
extern void* pPlayer_2;
extern uint8_t bStroud_uValue_str;
extern uint32_t StartMenuBase_DLC_DataVersion;
extern uint8_t TESTrackedEvents_strSurvivalDenied;
extern __declspec(thread) uint32_t etMemContextS_2;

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
    TlsGuard(uint32_t val) throw() : prev(etMemContextS_2) { etMemContextS_2 = val; }
    ~TlsGuard() throw() { etMemContextS_2 = prev; }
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
    args[0].SetBoolean(!BGSSaveLoadManager_IsSavingAllowed(pSaveLoadManager_2) || PlayerCharacter_GetDifficultyLevel(pPlayer_2) == 6);
    args[1].SetBoolean(!BGSSaveLoadManager_IsLoadingAllowed(pSaveLoadManager_2) || !BGSSaveLoadManager_HasSaveGames(pSaveLoadManager_2));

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
extern char* BSTSingletonSDMBase_pinstanceS_83;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PauseMenu_DoLoadGame(char* arg0, uint32_t arg1)
{
    *reinterpret_cast<uint8_t*>((arg0 + 0x261)) = 0x0;
    IMenu_SetMenuCanBeVisible(arg0, 0);
    char* value2 = BSTSingletonSDMBase_pinstanceS_83;
    UISaveLoadManager_LoadSavedGame(value2, arg1);
}
}   // namespace ns_PauseMenu_DoLoadGame

// @f4 0x140b7ff20
namespace ns_PauseMenu_DoSaveGame {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_83;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_35;
void UISaveLoadManager_SaveNewGame(unsigned __int64);
void UISaveLoadManager_OverwriteSave(unsigned __int64, unsigned int);
unsigned __int64 InterfaceStrings_QPauseMenu();
void UIMessageQueue_AddMessage(unsigned __int64, unsigned __int64, unsigned int);

void PauseMenu_DoSaveGame(void*, unsigned int auiArg1)
{
	unsigned __int64 v0 = BSTSingletonSDMBase_pinstanceS_83;
	if (!(unsigned int)auiArg1)
	{
	UISaveLoadManager_SaveNewGame(v0);
	}
	else
	{
	UISaveLoadManager_OverwriteSave(v0, (unsigned int)auiArg1 - 1);
	}
	unsigned __int64 v1 = BSTSingletonSDMBase_pinstanceS_35;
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
extern "C" uint8_t* pSaveLoadManager_2;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_35;
extern "C" uint8_t* appMain_2;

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

    if (bSaveGameOnQuitToMainMenu_uValue_str[0] != 0 && pSaveLoadManager_2 != NULL && BGSSaveLoadManager_IsSavingAllowed(pSaveLoadManager_2))
    {
        BGSSaveLoadManager_QueueSaveLoadTask(pSaveLoadManager_2, 0x4000);
        void* task = BSTSingletonSDMBase_pinstanceS_35;
        void* token = InterfaceStrings_QPauseMenu();
        UIMessageQueue_AddMessage(task, token, 3);
        StartMenuBase_QuittingToMainMenu[0] = 1;
        return;
    }

    appMain_2[0x25] = 1;
    StartMenuBase_QuittingToMainMenu[0] = 1;
}
}   // namespace ns_PauseMenu_QuitToMainMenu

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
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PauseMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_PauseMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PauseMenu

// @f4 0x142a86960
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_2();

void init_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_2

// @f4 0x142a86970
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_3();

void init_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_3

// @f4 0x142a86980
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_4 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_4();

void init_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_4

// @f4 0x142a86990
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_5 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_5();

void init_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_5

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
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PauseMenu()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_PauseMenu, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PauseMenu

// @f4 0x142a869f0
namespace ns_init_nsPauseMenu_TogglePauseFS {
class BSFixedString;

extern BSFixedString TogglePauseFS_PauseMenu;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_nsPauseMenu_TogglePauseFS();

// src: The initializer's string literal supplies the name.
void InitializeTogglePauseFSFixedString()
{
    BSFixedString_ctor_char(&TogglePauseFS_PauseMenu, "TogglePauseFS");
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
extern "C" void* BSTSingletonSDMBase_pinstanceS_26;
extern "C" char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_PauseMenu_g_pPauseMenuNameA_CreateMenu();

void init_g_PauseMenuFactory()
{
    void* p = BSTSingletonSDMBase_pinstanceS_26;
    if (!p) {
        p = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_26 = p;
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
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu

// @f4 0x142bce450
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_2

// @f4 0x142bce460
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_3

// @f4 0x142bce470
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_4

// @f4 0x142bce480
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PauseMenu_5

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

extern char TogglePauseFS_PauseMenu;
void BSFixedString_dtor(void *object);

void atexit_nsPauseMenu_TogglePauseFS() { BSFixedString_dtor(&TogglePauseFS_PauseMenu); }
}   // namespace ns_atexit_nsPauseMenu_TogglePauseFS
