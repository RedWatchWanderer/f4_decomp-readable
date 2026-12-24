// Functions of game/script/BGSGameVM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "BSTArray.h"
#include <type_traits>
#include <windows.h>

// @f4 0x1413730b0
namespace ns_GameVM_QueueRenderSafeCall {
extern __declspec(thread) uint32_t etMemContextS_2;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS_2) { etMemContextS_2 = a_context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

namespace GameScript { class DelayFunctor; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

class FunctorQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const ObjectPtr& a_object);
};

class GameVM {
public:
    bool QueueRenderSafeCall(const ObjectPtr& apFunctor);


    uint8_t unk0000[0x8720];
    BSSpinLock lock;              // +0x8720
    uint64_t unk8728;
    FunctorQueue* policy;     // +0x8730
};

// src: PC_PDB_2019 0x1413730b0
// Queues the functor on the render-safe queue (under the lock, memory context 0x12); true when it was queued.
bool GameVM::QueueRenderSafeCall(const ObjectPtr& apFunctor)
{
    MemoryContextScope context(0x12);
    BSAutoLock<BSSpinLock> guard(lock);
    return apFunctor.ptr && policy->Push(apFunctor);
}
}   // namespace ns_GameVM_QueueRenderSafeCall

// @f4 0x141373170
namespace ns_GameVM_QueuePostRenderCall {
extern __declspec(thread) uint32_t etMemContextS_2;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS_2) { etMemContextS_2 = a_context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

namespace GameScript { class DelayFunctor; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

class FunctorQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const ObjectPtr& a_object);
};

class GameVM {
public:
    bool QueuePostRenderCall(const ObjectPtr& apFunctor);


    uint8_t unk0000[0x8738];
    BSSpinLock lock;              // +0x8738
    uint64_t unk8740;
    FunctorQueue* queue;     // +0x8748
};

// src: PC_PDB_2019 0x141373170
// Queues the functor on the post-render queue (under the lock, memory context 0x12); true when it was queued.
bool GameVM::QueuePostRenderCall(const ObjectPtr& apFunctor)
{
    MemoryContextScope context(0x12);
    BSAutoLock<BSSpinLock> guard(lock);
    return apFunctor.ptr && queue->Push(apFunctor);
}
}   // namespace ns_GameVM_QueuePostRenderCall

// @f4 0x1413737f0
namespace ns_GameVM_ProcessEvent_TESUniqueIDChangeEvent_BSTEventSource_TESUniqueIDChangeEvent {
extern __declspec(thread) int etMemContextS_2;  // thread-local VM processing marker

unsigned __int64 GameScript_HandlePolicy_GetHandleForFormID(unsigned int auiFormID);
unsigned __int64 GameScript_HandlePolicy_GetHandleForInventoryID(unsigned __int16 ausUniqueID, unsigned int auiContainerFormID);
void GameScript_ObjectBindPolicy_InitInventoryItemScripts(void* apBindPolicy, unsigned __int64 auiHandle, unsigned __int64 auiObjectHandle);
void GameVM_ForceReleaseObject(void* apVM, unsigned __int64 auiHandle);
void GameVM_HandleChanged(void* apVM, unsigned __int64 auiOldHandle, unsigned __int64 auiNewHandle);

enum NotifyControl {
    kNotifyContinue = 0,
    kNotifyStop = 1
};

struct UniqueIDEvent {
    unsigned int uiOldBaseID;         // 0x00
    unsigned int uiNewBaseID;         // 0x04
    unsigned int uiObjectID;          // 0x08
    unsigned __int16 usOldUniqueID;   // 0x0C
    unsigned __int16 usNewUniqueID;   // 0x0E
};

template <class Event> struct EventSource;

template <class Event> struct EventSink {
    virtual NotifyControl ProcessEvent(const Event& arEvent, EventSource<Event>* apSource);
};

struct ScriptStatsEvent {};
struct InputLayerEvent {};
struct PositionPlayerEvent {};
struct FormDeleteEvent {};
struct FormRemapEvent {};
struct InitScriptEvent {};
struct ResolveNpcEvent {};

// The script object handle policy; slot 6 is the empty-handle value.
struct HandlePolicyBase {
    virtual void PolicySlot0();
    virtual void PolicySlot1();
    virtual void PolicySlot2();
    virtual void PolicySlot3();
    virtual void PolicySlot4();
    virtual void PolicySlot5();
    virtual unsigned __int64 EmptyHandle() const;
};

struct HandlePolicy : HandlePolicyBase {
    unsigned char ucUnused[160];  // persist and remap maps
};

struct BindPolicy {
    unsigned char ucUnused[216];
};

struct ClientVmBase {
    virtual void ClientSlot0();
    virtual void ClientSlot1();
    virtual void ClientSlot2();
};

struct SaveInterfaceBase {
    virtual void SaveSlot0();
    virtual void SaveSlot1();
    virtual void SaveSlot2();
};

template <class Event> struct EventSourceOf {
    unsigned char ucUnused[88];
};

// The singleton's static storage, an empty-base stand-in of 8 bytes.
struct SingletonStorage {
    unsigned char ucStorage[8];
};

// Saves a thread-local marker for the lifetime of the scope.
struct TlsMarkerScope {
    int iSaved;
    TlsMarkerScope(int iValue) : iSaved(etMemContextS_2) { etMemContextS_2 = iValue; }
    ~TlsMarkerScope() { etMemContextS_2 = iSaved; }
};

struct GameVMStub :
    ClientVmBase,                                  // 0x00
    SaveInterfaceBase,                // 0x08
    EventSink<ScriptStatsEvent>,                   // 0x10
    EventSink<InputLayerEvent>,       // 0x18
    EventSink<PositionPlayerEvent>,                  // 0x20
    EventSink<FormDeleteEvent>,                   // 0x28
    EventSink<FormRemapEvent>,                  // 0x30
    EventSink<InitScriptEvent>,                   // 0x38
    EventSink<ResolveNpcEvent>,          // 0x40
    EventSink<UniqueIDEvent>,               // 0x48
    SingletonStorage,                             // 0x50
    EventSourceOf<ScriptStatsEvent>                // 0x58
{
    unsigned char ucInterface[24];            // 0xB0
    unsigned char ucMemoryPagePolicy[48];     // 0xC8
    unsigned char ucScriptLoader[56];         // 0xF8
    unsigned char ucLogger[176];              // 0x130
    HandlePolicy kHandlePolicy;     // 0x1E0
    BindPolicy kObjectBindPolicy;  // 0x288

    NotifyControl ProcessEvent(const UniqueIDEvent& arEvt, EventSource<UniqueIDEvent>* apSource);
};

// Handles a change of a reference's unique ID: releases the stale handle and rebinds or rewires the scripts.
// GameVMStub::ProcessEvent  // src: PC_PDB_2019 0x1413737f0
NotifyControl GameVMStub::ProcessEvent(const UniqueIDEvent& arEvt, EventSource<UniqueIDEvent>* apSource)
{
    TlsMarkerScope scope(18);

    unsigned __int64 uiOldHandle = kHandlePolicy.EmptyHandle();
    unsigned __int64 uiNewHandle = kHandlePolicy.EmptyHandle();

    bool bOldIsNull = false;
    bool bNewIsNull = false;

    if (arEvt.usOldUniqueID == 0)
    {
        bOldIsNull = (arEvt.uiOldBaseID == 0);
        uiOldHandle = GameScript_HandlePolicy_GetHandleForFormID(arEvt.uiOldBaseID);
    }
    else
    {
        uiOldHandle = GameScript_HandlePolicy_GetHandleForInventoryID(arEvt.usOldUniqueID, arEvt.uiOldBaseID);
    }

    if (arEvt.usNewUniqueID == 0)
    {
        bNewIsNull = (arEvt.uiNewBaseID == 0);
        uiNewHandle = GameScript_HandlePolicy_GetHandleForFormID(arEvt.uiNewBaseID);
    }
    else
    {
        uiNewHandle = GameScript_HandlePolicy_GetHandleForInventoryID(arEvt.usNewUniqueID, arEvt.uiNewBaseID);
    }

    unsigned __int64 uiReleaseHandle = bNewIsNull ? uiOldHandle : uiNewHandle;
    if (uiReleaseHandle != kHandlePolicy.EmptyHandle())
    {
        GameVM_ForceReleaseObject(this, uiReleaseHandle);
    }

    if (bOldIsNull)
    {
        unsigned __int64 uiObjectHandle = GameScript_HandlePolicy_GetHandleForFormID(arEvt.uiObjectID);
        GameScript_ObjectBindPolicy_InitInventoryItemScripts(&kObjectBindPolicy, uiNewHandle, uiObjectHandle);
    }
    else if (!bNewIsNull)
    {
        GameVM_HandleChanged(this, uiOldHandle, uiNewHandle);
    }

    return kNotifyContinue;
}
}   // namespace ns_GameVM_ProcessEvent_TESUniqueIDChangeEvent_BSTEventSource_TESUniqueIDChangeEvent

// @f4 0x141373ab0
namespace ns_GameVM_SaveGame {
class BSStorage;
class GameVM;
namespace BSStorageDefs {
enum ErrorCode {};
}
void GameVM_SaveGame(uint8_t *self,uint8_t *a1);
class BSStorage {
    friend void GameVM_SaveGame(uint8_t *self,uint8_t *a1);
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64);
};
class GameVM {
    friend void GameVM_SaveGame(uint8_t *self,uint8_t *a1);
public:
    bool IsCompletelyFrozen() const;
private:
    bool SaveGameImpl(BSStorage &, bool);
};

extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern int64_t pSaveLoadManager_2;
extern __declspec(thread) uint32_t etMemContextS_2;

void BSScript_ErrorLogger_PostError_char_56_char_56_BSScript_ErrorLogger_Severity(uint8_t *, char *, uint32_t);
uint8_t BSFixedString_ctor_void(uint8_t *);
void BSFixedString_dtor(uint8_t *);
uint8_t BSScript_ICachedErrorMessage_ctor(uint8_t *);
void BSScript_ICachedErrorMessage_dtor(uint8_t *);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(uint8_t *, uint8_t *, uint32_t);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
void GameVM_SaveGame(uint8_t *self,uint8_t *a1)
{
    int64_t *v2;
    int64_t v3;
    bool v4;
    bool v5;
    uint32_t EVar6;
    uint16_t home_18;
    struct { uint8_t **f0; char *f1; } m_s38;
    uint8_t s28[16];

    MemoryContextScope ctx0(0x12);
    v4 = ((GameVM *)(self))->IsCompletelyFrozen();
    if (v4) {
        if (*(int64_t *)(self + 0xb8) != 0) {
            v4 = *(bool *)(pSaveLoadManager_2 + 0x3c);
            v5 = ((GameVM *)(self))->SaveGameImpl(*(BSStorage *)(a1), v4);
            if (!v5) {
                BSScript_ErrorLogger_PostError_char_56_char_56_BSScript_ErrorLogger_Severity ((uint8_t *)(self + 0x130), "Errors occurred while saving the Papyrus save game data",2);
            }
            if (v4 == false) {
                (*(void (**)(int64_t *))(**(int64_t **)(self + 0xb8) + 0x28))(*(int64_t **)(self + 0xb8));
                return;
            }
        }
    }
    else {
        BSScript_ICachedErrorMessage_ctor((uint8_t *)&m_s38.f0);
        m_s38.f0 = (uint8_t **)(&BSScript_Internal_CachedErrorMessageImpl_char_vftable);
        m_s38.f1 = "Someone tried to save without freezing the Papyrus VM first. Script save will be flagged as invalid!" ;
        BSFixedString_ctor_void(s28);
        BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity((uint8_t *)(self + 0x130),(uint8_t *)&m_s38.f0,2);
        BSFixedString_dtor(s28);
        BSScript_ICachedErrorMessage_dtor((uint8_t *)&m_s38.f0);
        v2 = *(int64_t **)(self + 0xb8);
        if (v2 != (int64_t *)0x0) {
            (*(void (**)(int64_t *, uint8_t *))(*v2 + 0x18))(v2,a1);
            home_18 = 0xffff;
            if (!((a1[0x18] == (uint8_t)0x0) || (*(int64_t *)(a1 + 0x10) == 0))) {
                EVar6 = ((uint32_t)(((BSStorage *)(a1))->PrepareStreamBuffer(2)));
                if (EVar6 == 0) {
                    v3 = *(int64_t *)(a1 + 0x10);
                    **(uint16_t **)(v3 + 0x10) = home_18;
                    v2 = (int64_t *)(v3 + 0x10);
                    *v2 = *v2 + 2;
                    return;
                }
            }
            else {
                (*(void (**)(uint8_t *, uint64_t, uint16_t *))(*(int64_t *)a1 + 0x28))(a1,2,&home_18);
            }
        }
    }
    return;
}
}   // namespace ns_GameVM_SaveGame

// @f4 0x141373c50
namespace ns_GameVM_LoadGame {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};

class BSStorage;

// The engine's main heap.
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMessage) : errorMessage(aMessage) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

private:
    T errorMessage;
    BSFixedString cachedMessage;
};
}

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };

    void PostError(const char* apMessage, Severity aeSeverity) {
        PostCachedError(Internal::CachedErrorMessageImpl<const char*>(apMessage), aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
};

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void CleanupSave();
    virtual void CleanupLoad();
};
}

class GameVM;

// Binds the scripts of every reference in a cell (the lambda of GameVM::LoadGame).
struct InitScriptsFunctor {
    GameVM* pVM;
};

class TESObjectCELL {
public:
    bool IsAttached() const { return cCellState == 8; }

    BSContainer::ForEachResult ForEachReference(InitScriptsFunctor& arFunctor);

    char aUnknown00[0x44];
    uint8_t cCellState;
};

struct GridCell {
    TESObjectCELL* pCell;
};

class GridCellArray {
public:
    GridCell* Get(uint32_t auiX, uint32_t auiY) const;

    char aUnknown00[0x10];
    uint32_t uiDimension;
};

class TES {
public:
    TESObjectCELL* GetSkyCell() const;

    char aUnknown00[0x18];
    GridCellArray* pGridCells;
    char aUnknown20[0x38];
    TESObjectCELL* pInteriorCell;
};

extern TES* tes_2;

// The game's message box callback: a vtable and a reference count. The vtable pointer is a plain member here because
// the one class built in this function, ExitToMainMenuCallback, is local to the game's GameVM.cpp and its vtable can
// only be referenced by address.
class IMessageBoxCallback {
public:
    IMessageBoxCallback() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }

    const void* pVTable;
    uint32_t uiRefCount;
};

// The vtable of the game's ExitToMainMenuCallback (a class local to GameVM.cpp).
extern const void* const ExitToMainMenuCallback_vftable[];

// Returns to the main menu when the message box is closed.
class ExitToMainMenuCallback : public IMessageBoxCallback {
public:
    ExitToMainMenuCallback() { pVTable = ExitToMainMenuCallback_vftable; }
};

enum WARNING_TYPES {
    WARNING_SAVE_LOAD = 6
};

class MessageMenuManager {
public:
    void CreateOKMessage(const char* apTitle, const char* apMessage, IMessageBoxCallback* apCallback, WARNING_TYPES aeWarning,
                         bool abShowAgain);
};

extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_39;
extern const char string_2[];
extern SettingT<GameSettingCollection> sSaveGameCorruptMenuMessage;

class GameVM {
public:
    void LoadGame(const BSStorage& aStorage);
    void UpdateGameTime();

private:
    bool LoadGameImpl(const BSStorage& aStorage, bool& abFatalLoad);

public:
    char aUnknown00[0xb8];
    BSScript::IVMSaveLoadInterface* pSaveLoadInterface;
    char aUnknownC0[0x70];
    BSScript::ErrorLogger kLogger;
};

// Loads the script state of a save game.
// src: PC_PDB_2019 0x141373c50
void GameVM::LoadGame(const BSStorage& aStorage) {
    if (pSaveLoadInterface) {
        UpdateGameTime();
        TES* pTES = tes_2;
        {
            InitScriptsFunctor kInitScripts = {this};
            if (pTES->pInteriorCell) {
                pTES->pInteriorCell->ForEachReference(kInitScripts);
            } else {
                GridCellArray* pGrid = pTES->pGridCells;
                BSContainer::ForEachResult eResult = BSContainer::kContinue;
                for (uint32_t uiX = 0; uiX < pGrid->uiDimension && eResult == BSContainer::kContinue; ++uiX) {
                    for (uint32_t uiY = 0; uiY < pGrid->uiDimension && eResult == BSContainer::kContinue; ++uiY) {
                        TESObjectCELL* pCell = pGrid->Get(uiX, uiY)->pCell;
                        if (pCell && pCell->IsAttached()) {
                            eResult = pCell->ForEachReference(kInitScripts);
                        }
                    }
                }
                if (eResult == BSContainer::kContinue) {
                    TESObjectCELL* pSkyCell = pTES->GetSkyCell();
                    if (pSkyCell && pSkyCell->IsAttached()) {
                        pSkyCell->ForEachReference(kInitScripts);
                    }
                }
            }
        }
        {
            bool bfatalLoad = false;
            if (!LoadGameImpl(aStorage, bfatalLoad)) {
                kLogger.PostError("Errors occurred while loading the Papyrus save game data", BSScript::ErrorLogger::kFatal);
            }
            if (bfatalLoad) {
                BSTSingletonSDMBase_pinstanceS_39->CreateOKMessage(string_2, sSaveGameCorruptMenuMessage.uValue.str, new ExitToMainMenuCallback,
                                               WARNING_SAVE_LOAD, false);
            }
        }
        pSaveLoadInterface->CleanupLoad();
    }
}
}   // namespace ns_GameVM_LoadGame

// @f4 0x141373e80
namespace ns_GameVM_Revert {
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

struct CachedString_BSFixedString_ctor_void {
    CachedString_BSFixedString_ctor_void();
    BSFixedString str;
};

class ErrorMessageCore_BSScript_ICachedErrorMessage_ctor {
public:
    ErrorMessageCore_BSScript_ICachedErrorMessage_ctor();
    virtual void Unk00();
};

class ErrorMessage_BSScript_ICachedErrorMessage_dtor : public ErrorMessageCore_BSScript_ICachedErrorMessage_ctor {
public:
    ~ErrorMessage_BSScript_ICachedErrorMessage_dtor();
};

namespace BSScript {
namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ErrorMessage_BSScript_ICachedErrorMessage_dtor {
public:
    CachedErrorMessageImpl(T m) : message(m) {}
    virtual void Unk00();
    T message;
    CachedString_BSFixedString_ctor_void cached;
};
}
}

typedef BSScript::Internal::CachedErrorMessageImpl<const char*> ErrorText;

class ErrorLog;
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(ErrorLog* log, ErrorText& error, int severity);
void GameScript_ObjectBindPolicy_ResetAllScripts(void* p);

class VMHost {
public:
    void GameVM_DropAllRunningData();
    void GameVM_Revert();
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* errorLog;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* subsystem;
};

void VMHost::GameVM_Revert()
{
    {
        ErrorText error("Reverting game...");
        BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity((ErrorLog*)&errorLog, error, 0);
    }
    GameVM_DropAllRunningData();
    GameScript_ObjectBindPolicy_ResetAllScripts(&subsystem);
}
}   // namespace ns_GameVM_Revert

// @f4 0x141373f00
namespace ns_GameVM_DumpRunningStacksToLog {
// src: reasoned timer factors and timeout diagnostic referenced by the stack dump.
extern const float BSPrecisionTimer_fFrequencyMS;
extern const float real_46ea6000;
extern const char string_1095[];

// src: PC_PDB_2019 0x141b158f0
class BSPrecisionTimer {
public:
    static int64_t GetTimer();
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

namespace BSScript {

// src: PC_PDB_2019 0x14270a120
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& message) const = 0;
};

namespace Internal {

// src: RTTI
template <class Message>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(Message message) : message(message) {}
    virtual void GetErrorMsg(BSFixedString& result) const;

private:
    Message message;
    mutable BSFixedString cachedMessage;
};

} // namespace Internal

// src: PC_PDB_2019 0x14270a8f0
class ErrorLogger {
public:
    virtual ~ErrorLogger();

    enum Severity { kInfo, kWarning, kError, kFatal };

    template <class Message>
    void PostError(Message message, Severity severity) {
        Internal::CachedErrorMessageImpl<Message> cachedError(message);
        PostCachedError(cachedError, severity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& message, Severity severity);
};

// src: RTTI and the VM update and freeze calls.
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void SetLinkedCallback();
    virtual void TraceStack();
    virtual void Update(float seconds);
    virtual void UpdateTasklets(float seconds);
    virtual void SetFrozen(bool frozen);
    virtual bool IsCompletelyFrozen() const;
};

// src: RTTI and the stack dump call.
class IVMDebugInterface {
public:
    virtual ~IVMDebugInterface();
    virtual void DumpRunningStacksToLog();
};

class IVMSaveLoadInterface;

} // namespace BSScript

namespace GameScript {

// src: RTTI and the GameVM member layout.
class Logger : public BSScript::ErrorLogger {
private:
    std::aligned_storage<168, 8>::type loggerState;
};

} // namespace GameScript

// src: PC_PDB_2019 GameVM base layout and the event source's sink lists.
struct GameVMEventSource {
    struct SinkArray {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegistrations;
    SinkArray pendingUnregistrations;
    bool notifying;
};

// src: PC_PDB_2019 GameVM layout through bFrozen.
class GameVM {
public:
    void DumpRunningStacksToLog();
    void Update(float seconds);

private:
    const void* clientVMVtable;
    const void* stackCallbackSaveVtable;
    const void* scriptStatsSinkVtable;
    const void* inputLayerDestroyedSinkVtable;
    const void* positionPlayerSinkVtable;
    const void* formDeleteSinkVtable;
    const void* formIDRemapSinkVtable;
    const void* initScriptSinkVtable;
    const void* resolveNPCTemplatesSinkVtable;
    const void* uniqueIDChangeSinkVtable;
    bool singletonInitialized;
    GameVMEventSource statsEventSource;
    BSScript::IVirtualMachine* pImpl;
    BSScript::IVMSaveLoadInterface* pSaveLoadInterface;
    BSScript::IVMDebugInterface* pDebugInterface;
    std::aligned_storage<48, 8>::type kMemoryPagePolicy;
    std::aligned_storage<56, 8>::type kScriptLoader;
    GameScript::Logger kLogger;
    std::aligned_storage<168, 8>::type kHandlePolicy;
    std::aligned_storage<216, 8>::type kObjectBindPolicy;
    const void* pScriptStore;
    std::aligned_storage<392, 8>::type kFragmentSystem;
    std::aligned_storage<256, 8>::type kProfiler;
    std::aligned_storage<8, 8>::type kSavePatcher;
    BSSpinLock kFreezeLock;
    bool bFrozen;
};

// src: reasoned alias for the atomic lock operations' count type.
typedef volatile long InterlockedCount;

// src: PC_PDB_2019 0x141373f00
void GameVM::DumpRunningStacksToLog() {
    if (pDebugInterface == nullptr) {
        return;
    }

    {
        BSAutoLock<BSSpinLock> guard(kFreezeLock);
        bFrozen = true;
    }

    const int64_t startTime = BSPrecisionTimer::GetTimer();
    bool timedOut = false;
    const int64_t timeout = static_cast<int64_t>(real_46ea6000 * BSPrecisionTimer_fFrequencyMS);
    BSSpinLock* freezeLock = &kFreezeLock;
    for (;;) {
        bool frozen = false;
        const uint32_t threadID = GetCurrentThreadId();
        InterlockedCount* count = reinterpret_cast<InterlockedCount*>(&freezeLock->lockCount);
        if (freezeLock->owningThread == threadID) {
            _InterlockedIncrement(count);
        } else {
            unsigned int spins = 0;
            while (_InterlockedCompareExchange(count, 1, 0) != 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            }
            freezeLock->owningThread = threadID;
            _mm_mfence();
        }

        if (bFrozen) {
            frozen = pImpl->IsCompletelyFrozen();
        }
        freezeLock->Unlock();

        if (frozen || timedOut) {
            break;
        }

        Update(0.0f);
        pImpl->UpdateTasklets(0.0f);
        if (BSPrecisionTimer::GetTimer() - startTime > timeout) {
            kLogger.PostError(string_1095, BSScript::ErrorLogger::kError);
            timedOut = true;
        }
    }

    if (!timedOut) {
        pDebugInterface->DumpRunningStacksToLog();
    }

    {
        BSAutoLock<BSSpinLock> guard(kFreezeLock);
        bFrozen = false;
    }
}
}   // namespace ns_GameVM_DumpRunningStacksToLog
