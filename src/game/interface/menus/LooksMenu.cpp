// Functions of game/interface/menus/LooksMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140b3bab0
namespace ns_LooksMenu_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* LooksMenu_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_LooksMenu_lambda_3763db3e_ctor

// @f4 0x140b3bad0
namespace ns_LooksMenu_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool LooksMenu_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::LooksMenu_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_LooksMenu_lambda_3763db3e_operator_call

// @f4 0x140b3bb10
namespace ns_LooksMenu_lambda_3917b636_ctor {
// mov eax, dword ptr [rdx]. // src: reasoned name

void* LooksMenu_lambda_3917b636_ctor(void* self, void* a2, void* a3, void* a4)
{
    *(int*)((char*)self + 0) = *(int*)((char*)a2 + 0);
    return self;
}
}   // namespace ns_LooksMenu_lambda_3917b636_ctor

// @f4 0x140b3bb20
namespace ns_LooksMenu_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool LooksMenu_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_LooksMenu_lambda_3917b636_operator_call

// @f4 0x140b3bb90
namespace ns_LooksMenu_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LooksMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_LooksMenu_lambda_4b841932_operator_call

// @f4 0x140b3bc00
namespace ns_LooksMenu_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int LooksMenu_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_LooksMenu_lambda_b4f61d57_operator_call

// @f4 0x140b3bc60
namespace ns_LooksMenu_lambda_8070c6ed_operator_call {
// LooksMenu_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t LooksMenu_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::LooksMenu_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace ns_LooksMenu_lambda_8070c6ed_operator_call

// @f4 0x140b3bca0
namespace ns_LooksMenuUtils_ResetLooksMenuUtilsOnModGameReset {
// LooksMenuUtils::ResetLooksMenuUtilsOnModGameReset // src: PDB 1.10.155
// Unloads both cached chargen preset-texture sets, drops the face-gen mesh
// cache and releases the two BGSChargenUtils singletons.

extern void *LooksMenuUtils_pChargenUtils[2];          // LooksMenuUtils::pChargenUtils[2]
extern void *BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;             // BSFaceGenManager pinstanceS
extern unsigned char MemoryManager_Instance_cbuffer[];   // MemoryManager instance buffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // MemoryManager uiinitFence

void BGSChargenUtils_UnloadAllPresetTextures(void *);                       // BGSChargenUtils::UnloadAllPresetTextures
void BSFaceGenManager_UnloadAllCachedModelMeshData(void *);                       // BSFaceGenManager::UnloadAllCachedModelMeshData
void BGSChargenUtils_dtor(void *);                       // BGSChargenUtils::~BGSChargenUtils
void MemoryManager_UpdateInitState(void *, void *);               // MemoryManager::UpdateInitState
void MemoryManager_Deallocate(void *, void *, bool);         // MemoryManager::Deallocate

void LooksMenuUtils_ResetLooksMenuUtilsOnModGameReset()
{
    if (LooksMenuUtils_pChargenUtils[0])
        BGSChargenUtils_UnloadAllPresetTextures(LooksMenuUtils_pChargenUtils[0]);
    if (LooksMenuUtils_pChargenUtils[1])
        BGSChargenUtils_UnloadAllPresetTextures(LooksMenuUtils_pChargenUtils[1]);

    BSFaceGenManager_UnloadAllCachedModelMeshData(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager);

    void *pChargen0 = LooksMenuUtils_pChargenUtils[0];
    if (pChargen0)
    {
        BGSChargenUtils_dtor(pChargen0);
        if (MemoryManager_Instance_uiinitFence != 2u)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pChargen0, false);
    }

    void *pChargen1 = LooksMenuUtils_pChargenUtils[1];
    if (pChargen1)
    {
        BGSChargenUtils_dtor(pChargen1);
        if (MemoryManager_Instance_uiinitFence != 2u)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pChargen1, false);
    }

    LooksMenuUtils_pChargenUtils[1] = LooksMenuUtils_pChargenUtils[0] = nullptr;
}
}   // namespace ns_LooksMenuUtils_ResetLooksMenuUtilsOnModGameReset

// @f4 0x140b3bd80
namespace ns_LooksInputRepeatHandler_ctor {
struct Object {
    void* data;
};

struct Handler {
    const void* dispatch;
    bool enabled;
    uint32_t unk0c;
    uint32_t counts[3];
    float slowThreshold;
    float fastThreshold;
    Object* names[3];
    bool active[3];
    bool unk43;
    bool unk44;
    bool finalFlag;
};

extern const void* const LooksInputRepeatHandler_vftable[];
extern float fLooksMenuDirectionRepeatRateLong_uValue_str;
extern float fLooksMenuDirectionRepeatRateShort_uValue_str;
extern Object BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];
extern uint8_t atexit_BSFixedString_QEmptyString_empty;

void BSFixedString_ctor_char(Object* string, const char* text);
void atexit_atonexit(void* target);

Handler* LooksInputRepeatHandler_ctor(Handler* handler)
{
    handler->enabled = true;
    handler->dispatch = LooksInputRepeatHandler_vftable;
    handler->slowThreshold = fLooksMenuDirectionRepeatRateLong_uValue_str;
    handler->fastThreshold = fLooksMenuDirectionRepeatRateShort_uValue_str;
    handler->unk43 = false;
    handler->unk44 = false;
    handler->finalFlag = true;

    for (uint32_t i = 0; i < 3; ++i) {
        handler->counts[i] = 0;
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
        }
        handler->names[i] = &BSFixedString_QEmptyString_empty;
        handler->active[i] = false;
    }

    return handler;
}
}   // namespace ns_LooksInputRepeatHandler_ctor

// @f4 0x140b3be60
namespace ns_LooksInputRepeatHandler_ShouldHandleEvent {
// src: PDB 1.10.155
class BSFixedString
{
public:
    const char *pData;

    unsigned int QLength() const; // 0x141b42170
};

// src: PDB 1.10.155
enum INPUT_EVENT_TYPE
{
    IET_BUTTON = 0,
    IET_MOUSE_MOVE = 1,
    IET_CURSOR_MOVE = 2,
    IET_CHAR = 3,
    IET_THUMBSTICK = 4,
    IET_DEVICE_CONNECT = 5,
    IET_KINECT = 6,
    IET_NONE = 7
};

// src: PDB 1.10.155
class InputEvent
{
public:
    enum HANDLED_RESULT
    {
        HR_UNHANDLED = 0,
        HR_HANDLED_CONTINUE = 1,
        HR_HANDLED_STOP = 2
    };

    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString *QUserEvent() const;

    int eDevice;
    int _DeviceID;
    INPUT_EVENT_TYPE eEventType;
    InputEvent *pNext;
    unsigned int uiTimeCode;
    HANDLED_RESULT eHandled;
};

// src: PDB 1.10.155
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);

    bool InputEventHandlingEnabled;
};

// src: PC_PDB_2019 0x140b3be60
class LooksInputRepeatHandler : public BSInputEventUser
{
public:
    float RepeatTimerA[3];
    const float fLongRepeatRate;
    const float fShortRepeatRate;
    const BSFixedString *pLastEventA[3];
    bool ProcessInputEventA[3];
    bool SculptMode;
    bool FeatureMode;
    bool BumpersRepeat;

    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
};

// src: PC_PDB_2019
namespace UserEvents
{
    const BSFixedString &QLShoulder();  // 0x1409f5ba0
    const BSFixedString &QRShoulder();  // 0x140b03f50
    const BSFixedString &QLTrigger();   // 0x1409f5c00
    const BSFixedString &QRTrigger();   // 0x1409f5c70
    const BSFixedString &QLeft();       // 0x140b454d0
    const BSFixedString &QRight();      // 0x140b45540
    const BSFixedString &QUp();         // 0x140b455d0
    const BSFixedString &QDown();       // 0x140b45210
    const BSFixedString &QKeyUp();      // 0x140b45450
    const BSFixedString &QKeyDown();    // 0x140b45330
    const BSFixedString &QKeyLeft();    // 0x140b45390
    const BSFixedString &QKeyRight();   // 0x140b453f0
}

// src: PC_PDB_2019 0x140b3be60
bool LooksInputRepeatHandler::ShouldHandleEvent(const InputEvent *apEvent)
{
    if (apEvent->eHandled == InputEvent::HR_HANDLED_STOP || apEvent->eEventType != IET_BUTTON)
        return false;

    const BSFixedString *pEvent = apEvent->QUserEvent();

    if (BumpersRepeat
        && (pEvent->pData == UserEvents::QLShoulder().pData
            || pEvent->pData == UserEvents::QRShoulder().pData))
    {
        return true;
    }

    if (SculptMode)
    {
        if (pEvent->pData == UserEvents::QLTrigger().pData
            || pEvent->pData == UserEvents::QRTrigger().pData)
        {
            return true;
        }

        bool bLeftRightFree = false;
        if (pEvent->pData == UserEvents::QLeft().pData
            || pEvent->pData == UserEvents::QRight().pData
            || pEvent->pData == UserEvents::QKeyLeft().pData
            || pEvent->pData == UserEvents::QKeyRight().pData)
        {
            bLeftRightFree = pLastEventA[2]->QLength() == 0;
        }

        if (pEvent->pData == UserEvents::QUp().pData
            || pEvent->pData == UserEvents::QDown().pData
            || pEvent->pData == UserEvents::QKeyUp().pData
            || pEvent->pData == UserEvents::QKeyDown().pData)
        {
            return pLastEventA[1]->QLength() == 0;
        }

        return bLeftRightFree;
    }

    if (FeatureMode)
    {
        if (pEvent->pData == UserEvents::QLTrigger().pData)
            return true;
        if (pEvent->pData == UserEvents::QRTrigger().pData)
            return true;
        if (pEvent->pData == UserEvents::QKeyLeft().pData)
            return true;
        if (pEvent->pData == UserEvents::QKeyRight().pData)
            return true;
    }

    return false;
}
}   // namespace ns_LooksInputRepeatHandler_ShouldHandleEvent

// @f4 0x140b3c1d0
namespace ns_LooksInputRepeatHandler_SetSculptMode {
extern "C" void* UserEvents_QLTrigger();
extern "C" void* UserEvents_QRTrigger();
extern "C" void* BSFixedString_QEmptyString();

struct Cls {
    uint8_t unk00[0x28];
    void* ptr28;
    void* ptr30;
    void* ptr38;
    uint8_t unk40;
    uint8_t flag41;
    uint8_t flag42;
    uint8_t flag43;
};

extern "C" void LooksInputRepeatHandler_SetSculptMode(Cls* self, uint8_t value)
{
    if (self->flag43 == value) {
        return;
    }
    self->flag43 = value;
    if (value != 0) {
        return;
    }
    if (self->ptr28 == UserEvents_QLTrigger() || self->ptr28 == UserEvents_QRTrigger()) {
        self->ptr28 = BSFixedString_QEmptyString();
    }
    void* p = BSFixedString_QEmptyString();
    self->flag41 = 0;
    self->flag42 = 0;
    self->ptr38 = p;
    self->ptr30 = p;
}
}   // namespace ns_LooksInputRepeatHandler_SetSculptMode

// @f4 0x140b3c230
namespace ns_LooksInputRepeatHandler_SetFeatureMode {
extern "C" uint64_t UserEvents_QLTrigger();
extern "C" uint64_t UserEvents_QRTrigger();
extern "C" uint64_t BSFixedString_QEmptyString();

extern "C" void LooksInputRepeatHandler_SetFeatureMode(uint8_t* self, uint8_t value)
{
    if (self[0x44] == value) {
        return;
    }
    self[0x44] = value;
    if (value != 0) {
        return;
    }
    uint64_t a = UserEvents_QLTrigger();
    if (*(uint64_t*)(self + 0x28) != a) {
        uint64_t b = UserEvents_QRTrigger();
        if (*(uint64_t*)(self + 0x28) != b) {
            goto skip;
        }
    }
    *(uint64_t*)(self + 0x28) = BSFixedString_QEmptyString();
skip:
    uint64_t c = BSFixedString_QEmptyString();
    self[0x41] = 0;
    *(uint64_t*)(self + 0x30) = c;
}
}   // namespace ns_LooksInputRepeatHandler_SetFeatureMode

// @f4 0x140b3c280
namespace ns_LooksInputRepeatHandler_SetBumpersRepeat {
class BSFixedString;

extern "C" void BSFixedString_ctor_char(BSFixedString* str, const char* text);
extern "C" void atexit_atonexit(void (*function)());
extern "C" const BSFixedString& UserEvents_QRShoulder();

extern uint32_t UserEvents_QLShoulder_local_static_guard;
extern BSFixedString UserEvents_QLShoulder_LShoulderStr;
extern void atexit_UserEvents_QLShoulder_LShoulderStr();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char str_empty[];
extern void atexit_BSFixedString_QEmptyString_empty();

class BSInputEventUser
{
public:
    void* vtable;
};

class LooksInputRepeatHandler : public BSInputEventUser
{
public:
    void SetBumpersRepeat(bool abVal);

    float RepeatTimerA[3];
    const float fLongRepeatRate;
    const float fShortRepeatRate;
    const BSFixedString* pLastEventA[3];
    bool ProcessInputEventA[3];
    bool SculptMode;
    bool FeatureMode;
    bool BumpersRepeat;
};

// src: PC_PDB_2019 0x140b3c280
void LooksInputRepeatHandler::SetBumpersRepeat(bool abVal)
{
    *((uint8_t*)this + 0x45) = abVal;
    if (!abVal) {
        uint32_t guard = UserEvents_QLShoulder_local_static_guard;
        BSFixedString* name = &UserEvents_QLShoulder_LShoulderStr;
        if (!(guard & 1)) {
            UserEvents_QLShoulder_local_static_guard = guard | 1;
            BSFixedString_ctor_char(name, "LShoulder");
            atexit_atonexit(atexit_UserEvents_QLShoulder_LShoulderStr);
        }
        if (pLastEventA[1] != name && pLastEventA[1] != &UserEvents_QRShoulder())
            return;
        guard = BSFixedString_QEmptyString_local_static_guard;
        name = &BSFixedString_QEmptyString_empty;
        if (!(guard & 1)) {
            BSFixedString_QEmptyString_local_static_guard = guard | 1;
            BSFixedString_ctor_char(name, str_empty);
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        pLastEventA[1] = name;
        *((uint8_t*)this + 0x40) = 0;
    }
}
}   // namespace ns_LooksInputRepeatHandler_SetBumpersRepeat

// @f4 0x140b3e2c0
namespace ns_LooksMenu_ShouldHandleEvent {
struct StateRequest
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t mode;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;

bool BSInputDeviceManager_IsGamepadConnected(void* object);

bool LooksMenu_ShouldHandleEvent(void* unused, StateRequest* request)
{
    if ((request->mode & 0xfffffffb) != 0)
    {
        if (request->mode == 1)
        {
            if (BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager))
                return false;
        }
        else
        {
            return false;
        }
    }
    return true;
}
}   // namespace ns_LooksMenu_ShouldHandleEvent

// @f4 0x140b3ef50
namespace ns_LooksMenu_ProcessEvent {
extern void* TaskQueueInterface_pInstance;

void TaskQueueInterface_QueueLooksMenuPick(void*);

int LooksMenu_ProcessEvent()
{
    TaskQueueInterface_QueueLooksMenuPick(TaskQueueInterface_pInstance);
    return 0;
}
}   // namespace ns_LooksMenu_ProcessEvent

// @f4 0x140b3ef70
namespace ns_LooksMenu_MapCodeObjectFunctions {
// Registers the character editing menu's script callbacks by name, each with its own index.

struct CharacterMenu;

void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(CharacterMenu* menu, const char* name, uint32_t index);

void LooksMenu_MapCodeObjectFunctions(CharacterMenu* menu)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ConfirmAndCloseMenu", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangeSex", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangeCharacterPreset", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "HighlightBoneRegion", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ClearBoneRegionTint", 4);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangeBoneRegionAxis", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangeBoneRegionMorphSlider", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangePreset", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangePresetIntensity", 8);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetLastCharacterPreset", 9);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "StartBodyEdit", 10);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "EndBodyEdit", 11);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "SetSculptMode", 12);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "SetFeatureMode", 13);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "SetBumpersRepeat", 14);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangeBeard", 15);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangeHairStyle", 16);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangeHairColor", 17);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangeColor", 18);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetStepperMax", 19);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetStepperCurrent", 20);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "NotifyForWittyBanter", 21);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "SetHairHighlight", 22);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "CreateUndoPoint", 23);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "UndoLastAction", 24);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "CreateSavePoint", 25);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "LoadLastSave", 26);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetDetailIntensity", 27);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "SetDetailIntensity", 28);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetDetailColorCount", 29);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetDetailColor", 30);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "SetDetailColor", 31);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ClearDetails", 32);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ClearTemporaryDetail", 33);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetHasDetailsApplied", 34);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetFeatureData", 35);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetExtraGroupName", 36);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ClearPickData", 37);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "WeightPointChange", 38);
}
}   // namespace ns_LooksMenu_MapCodeObjectFunctions

// @f4 0x140b41160
namespace ns_LooksMenu_CommitCharacterPresetChange {
namespace Scaleform
{
namespace GFx
{
    class Movie;

    class Value
    {
    public:
        enum ValueTypeControl
        {
            VTC_ManagedBit = 0x40,
            VTC_TypeMask = 0x8f
        };
        enum ValueType
        {
            VT_Undefined = 0,
            VT_UInt = 4,
            VT_DisplayObject = 10
        };

        class ObjectInterface
        {
        public:
            virtual ~ObjectInterface();

            bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj) throw();
            void ObjectRelease(Value* val, void* pobj) throw();

            Movie* pMovieRoot;  // 0x08
        };

        Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}
        Value(unsigned int v) throw() : pObjectInterface(0), Type(VT_UInt) { mValue.UInt = v; }
        ~Value() throw()
        {
            if (IsManagedValue())
                ReleaseManagedValue();
        }

        bool IsManagedValue() const { return (Type >> 6) & 1; }
        bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
        void ReleaseManagedValue() throw() { pObjectInterface->ObjectRelease(this, mValue.pData); }
        bool Invoke(const char* name, Value* presult, const Value* pargs, unsigned __int64 nargs) throw()
        {
            return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
        }

        ObjectInterface* pObjectInterface;  // 0x00
        unsigned int Type;                  // 0x08
        union ValueUnion { unsigned int UInt; int Int; double Number; const char* pString; void* pData; } mValue;  // 0x10
        void* pAux;                         // 0x18
    };
}
}

class BGSChargenUtils
{
public:
    void CopyFromCharacterPreset(unsigned int auiPreset) throw();
};

extern BGSChargenUtils* LooksMenuUtils_pChargenUtils[];
extern unsigned int LooksMenu_uiSelectedCharacter;

class LooksMenu
{
public:
    void CommitCharacterPresetChange(unsigned int aNewPreset) throw();
protected:
    void InitializeBoneRegions() throw();

    char pad00[0x20];
    Scaleform::GFx::Value root;     // 0x20
};

// src: PC_PDB_2019 0x140b41160
void LooksMenu::CommitCharacterPresetChange(unsigned int aNewPreset) throw()
{
    LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->CopyFromCharacterPreset(aNewPreset);
    InitializeBoneRegions();
    Scaleform::GFx::Value arg(aNewPreset);
    root.Invoke("onCommitCharacterPresetChange", 0, &arg, 1);
}
}   // namespace ns_LooksMenu_CommitCharacterPresetChange

// @f4 0x140b41210
namespace ns_LooksMenu_ThrowPick {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
static_assert(sizeof(BSTArray<unsigned char>) == 0x18, "Indexed facial region array layout");

class NiCamera {
public:
    bool WindowPointToRay(long x, long y, NiPoint3& origin, NiPoint3& direction, float width, float height) const;
};

class PlayerCamera {
public:
    unsigned char cameraState[0x140];
    NiCamera* camera;
};

enum SEX : unsigned int { kMale = 0, kFemale = 1 };
class Actor;

class TESForm {
protected:
    enum { kActorReference = 0x41 };
    unsigned char formState[0x1A];
    unsigned char formType;
};

class TESObjectREFR : public TESForm {
public:
    Actor* AsActor();
};

class Actor : public TESObjectREFR {
public:
    SEX GetSex() const;
};

inline Actor* TESObjectREFR::AsActor()
{
    return formType == kActorReference ? static_cast<Actor*>(this) : nullptr;
}

namespace BSFaceGenUtils {
enum PickFaceGeomType { kNoFace, kFace, kBoneRegion };
PickFaceGeomType PickFaceRegion(TESObjectREFR* reference, const NiPoint3& origin, const NiPoint3& direction,
    unsigned int& regionIndex, const BSTArray<unsigned char>& mask, unsigned int maskWidth, bool pickSkin);
}

extern PlayerCamera* Main_spWorldRoot;
extern unsigned int BSGraphics_gState_uiBackBufferWidth;
extern unsigned int BSGraphics_gState_uiBackBufferHeight;
extern float LooksMenu_CursorLocation;
extern float LooksMenu_CursorLocation_y;
extern TESObjectREFR* LooksMenuUtils_pTarget1;
extern TESObjectREFR* LooksMenuUtils_pTarget2;
extern unsigned int LooksMenu_uiSelectedCharacter;
extern unsigned int LooksMenuUtils_EditMode;
extern unsigned int LooksMenu_uiPickedRegionMask;
extern BSFaceGenUtils::PickFaceGeomType LooksMenuUtils_eType;
extern unsigned int LooksMenuUtils_uiMaskWidth[2];
extern BSTArray<unsigned char> LooksMenuUtils_FaceRegionPickMask[2];

class LooksMenu {
public:
    static void ThrowPick();
};

namespace {
const unsigned int kLastFacePickMode = 2;
const unsigned int kEyeRegionMode = 3;
const unsigned int kNoRegion = UINT32_MAX;
}

// src: PC_PDB_2019 0x140b41210
void LooksMenu::ThrowPick()
{
    NiPoint3 origin;
    NiPoint3 direction;
    Main_spWorldRoot->camera->WindowPointToRay(static_cast<long>(LooksMenu_CursorLocation), static_cast<long>(LooksMenu_CursorLocation_y),
        origin, direction, static_cast<float>(BSGraphics_gState_uiBackBufferWidth), static_cast<float>(BSGraphics_gState_uiBackBufferHeight));

    TESObjectREFR* reference = LooksMenu_uiSelectedCharacter && LooksMenuUtils_pTarget2 ? LooksMenuUtils_pTarget2 : LooksMenuUtils_pTarget1;

    if (reference && reference->AsActor()) {
        const SEX sex = static_cast<Actor*>(reference)->GetSex();
        LooksMenu_uiPickedRegionMask = 0;
        LooksMenuUtils_eType = BSFaceGenUtils::PickFaceRegion(reference, origin, direction, LooksMenu_uiPickedRegionMask,
            LooksMenuUtils_FaceRegionPickMask[sex], LooksMenuUtils_uiMaskWidth[sex], LooksMenuUtils_EditMode != kEyeRegionMode);
    }

    if (LooksMenuUtils_eType == BSFaceGenUtils::kFace) {
        if (LooksMenuUtils_EditMode > kLastFacePickMode) {
            LooksMenuUtils_eType = BSFaceGenUtils::kNoFace;
            LooksMenu_uiPickedRegionMask = kNoRegion;
            return;
        }
    } else if (LooksMenuUtils_eType == BSFaceGenUtils::kBoneRegion) {
        return;
    }
    LooksMenu_uiPickedRegionMask = kNoRegion;
}
}   // namespace ns_LooksMenu_ThrowPick

// @f4 0x140b41360
namespace ns_LooksMenu_InitializeControls {
struct CountHolder { char pad[0x10]; uint32_t count; };
struct SlotOwner { char pad[0x70]; CountHolder* holder; };

struct ListArg {
    uint64_t data;
    uint32_t flags;
    union { uint32_t small; uint64_t wide; } size;
};

struct Reader {
    char pad20[0x20];
    void* ctx;
    uint32_t mode;
    char pad2c[4];
    void* stream;
};

extern uint32_t LooksMenu_uiSelectedCharacter;
extern SlotOwner* LooksMenuUtils_pChargenUtils[];

void LooksMenu_InitializeBoneRegions(Reader* self);
void Scaleform_GFx_Value_ObjectInterface_SetMember(void* ctx, void* stream, const char* name, ListArg* arg, bool flag);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(uint64_t data, ListArg* arg, uint64_t size);
void Scaleform_GFx_Value_ObjectInterface_Invoke(void* ctx, void* stream, void* a, const char* name, void* b, void* c, bool flag);

static inline bool IsWriteMode(uint32_t m) { return (m & 0x8f) == 0xa; }
static inline bool HasBit6(uint32_t f) { return ((f >> 6) & 1) != 0; }

void LooksMenu_InitializeControls(Reader* self)
{
    LooksMenu_InitializeBoneRegions(self);
    CountHolder* h = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->holder;
    ListArg arg;
    uint32_t n = h ? h->count : 0;
    arg.size.small = n;
    arg.data = 0;
    arg.flags = 4;
    Scaleform_GFx_Value_ObjectInterface_SetMember(self->ctx, self->stream, "characterPresetCount", &arg, IsWriteMode(self->mode));
    if (HasBit6(arg.flags))
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(arg.data, &arg, arg.size.wide);
    Scaleform_GFx_Value_ObjectInterface_Invoke(self->ctx, self->stream, 0, "InitList", 0, 0, IsWriteMode(self->mode));
}
}   // namespace ns_LooksMenu_InitializeControls

// @f4 0x140b420b0
namespace ns_LooksMenu_ChangeHeadPart {
class BGSHeadPart {
public:
    enum HeadPartType : int;
};

class AIProcess {
public:
    bool QFaceGenLoadPending() const;
};

class Actor {
public:
    char referenceData[0x300];
    AIProcess* currentProcess;
};

class BGSChargenUtils {
public:
    uint32_t GetHeadPartIndex(BGSHeadPart::HeadPartType type) const;
    void SetHeadPart(BGSHeadPart::HeadPartType type, uint32_t index);

    char characterData[0x58];
    Actor* editedActor;
};

extern "C" BGSChargenUtils* LooksMenuUtils_pChargenUtils[];
extern "C" uint32_t LooksMenu_uiSelectedCharacter;

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}

struct BSTScatterTableDefaultKVStorage;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry;
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, unsigned MinimumBits>
struct BSTScatterTableTraits;

template <class Traits>
class BSTScatterTableKernel;

template <class K, class V, class Storage, class Hash, class Allocator, unsigned MinimumBits>
class BSTScatterTableKernel<BSTScatterTableTraits<K, V, Storage, Hash, Allocator, MinimumBits>> {
public:
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, uint32_t hash, const K& key, const V& value, PreviousValueFunctor& previous);

protected:
    char tableState[0x20];
    Entry* entries;
    uint32_t allocationState;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    void Rehash();

public:
    template <class K>
    static uint32_t GetHash(K key)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, static_cast<uint32_t>(key), 0);
        return hash;
    }

    template <class K, class V>
    void SetAt(const K& key, const V& value, uint32_t hash)
    {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previous;
        if (!BSTScatterTableKernel<Traits>::SetAt(this->entries, hash, key, value, previous)) {
            do {
                Rehash();
            } while (!BSTScatterTableKernel<Traits>::SetAt(this->entries, hash, key, value, previous));
        }
    }
};

class LooksMenu {
protected:
    bool ChangeHeadPart(BGSHeadPart::HeadPartType type, uint32_t partIndex);

private:
    enum EditState { kApplyHeadPartsImmediately = 8 };
    typedef BGSHeadPart::HeadPartType HeadPartType;
    typedef BSTScatterTableDefaultKVStorage Storage;
    typedef BSTScatterTableEntry<HeadPartType, uint32_t, Storage> Entry;
    typedef BSTScatterTableTraits<HeadPartType, uint32_t, Storage,
        BSTScatterTableDefaultHashPolicy<HeadPartType>, BSTScatterTableHeapAllocator<Entry>, 8> HeadPartTraits;

    char menuState[0x170];
    BSTScatterTableBase<HeadPartTraits> pendingHeadParts[2];
    char previewState[0x10];
    EditState editState;
};

// src: PC_PDB_2019 0x140b420b0
bool LooksMenu::ChangeHeadPart(const BGSHeadPart::HeadPartType type, const uint32_t partIndex)
{
    const BGSHeadPart::HeadPartType requestedType = type;
    const uint32_t requestedIndex = partIndex;
    const uint32_t previousPart = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHeadPartIndex(requestedType);
    if (requestedIndex != previousPart) {
        const AIProcess* process = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->editedActor->currentProcess;
        const uint32_t pendingQueue = editState != kApplyHeadPartsImmediately;
        if (process->QFaceGenLoadPending() || pendingQueue) {
            typedef BSTScatterTableBase<HeadPartTraits> Queue;
            Queue& queue = pendingHeadParts[pendingQueue];
            const uint32_t hash = Queue::GetHash(requestedType);
            queue.SetAt(type, partIndex, hash);
        } else {
            LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->SetHeadPart(requestedType, requestedIndex);
        }
    }
    return requestedIndex != previousPart;
}
}   // namespace ns_LooksMenu_ChangeHeadPart

// @f4 0x140b42200
namespace ns_LooksMenu_ChangePresetIntensity {
struct AIProcess
{
    bool QFaceGenLoadPending() const;
};

struct ChargenActor
{
    uint64_t unk00[0x60];
    AIProcess* currentProcess;
};

struct BGSChargenUtils
{
    uint64_t unk00[0x0B];
    ChargenActor* actor;

    float GetFacialMorphPresetValue(unsigned int auiRegionID, unsigned int& auiActivePreset) const;
    void SetFacialMorphPresetValue(unsigned int auiRegionID, unsigned int auiActivePreset, float afIntensity);
};

extern unsigned int LooksMenu_uiSelectedCharacter;
extern BGSChargenUtils* LooksMenuUtils_pChargenUtils[];

class GameMenuBase
{
public:
    uint64_t unk00[28];
};

class LooksMenu : public GameMenuBase
{
public:
    struct QueuedPresetIntensityChangeData
    {
        unsigned int uiRegionID;
        float fIntensity;
    };

    struct QueuedSaveData
    {
        unsigned int uiType;
        unsigned int uiValue;
    };

    uint64_t unkE0;
    void* spInputLayer;
    uint64_t InputRepeatHandler[9];
    void* pBracketExtents;
    uint64_t hFacePickMask[2];
    unsigned int uiCurrentRegionID;
    unsigned int uiLastRegionID;
    QueuedPresetIntensityChangeData QueuedPresetIntensityChange[2];
    uint64_t QueuedHeadPartChange[12];
    unsigned int QueuedEyeColorChange[2];
    unsigned int QueuedHairColorChange[2];
    unsigned int QueuedSkinColorChange[2];
    QueuedSaveData QueuedSave;

protected:
    void ChangePresetIntensity(unsigned int auiRegionID, float afNewIntensity);
};

// src: PC_PDB_2019 0x140b42200
void LooksMenu::ChangePresetIntensity(unsigned int auiRegionID, float afNewIntensity)
{
    AIProcess* process = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->actor->currentProcess;
    unsigned int bQueued = (QueuedSave.uiType != 8);
    if (process->QFaceGenLoadPending() || bQueued)
    {
        QueuedPresetIntensityChange[bQueued].fIntensity = afNewIntensity;
        QueuedPresetIntensityChange[bQueued].uiRegionID = auiRegionID;
    }
    else
    {
        unsigned int uiactivePreset = 0;
        LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFacialMorphPresetValue(auiRegionID, uiactivePreset);
        LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->SetFacialMorphPresetValue(auiRegionID, uiactivePreset, afNewIntensity);
    }
}
}   // namespace ns_LooksMenu_ChangePresetIntensity

// @f4 0x140b42aa0
namespace ns_LooksMenu_lambda_195b744c_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int LooksMenu_lambda_195b744c_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_LooksMenu_lambda_195b744c_operator_call

// @f4 0x140b42ad0
namespace ns_LooksMenu_lambda_b27f3e1f_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int LooksMenu_lambda_b27f3e1f_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_LooksMenu_lambda_b27f3e1f_operator_call

// @f4 0x140b42c00
namespace ns_LooksMenuUtils_ClearCachedCharGenData {
extern void* LooksMenuUtils_pChargenUtils;
extern void* LooksMenuUtils_pChargenUtils_1;

void BGSChargenUtils_UnloadAllPresetTextures(void*);

void LooksMenuUtils_ClearCachedCharGenData()
{
    if (LooksMenuUtils_pChargenUtils != 0) {
        BGSChargenUtils_UnloadAllPresetTextures(LooksMenuUtils_pChargenUtils);
    }
    if (LooksMenuUtils_pChargenUtils_1 != 0) {
        BGSChargenUtils_UnloadAllPresetTextures(LooksMenuUtils_pChargenUtils_1);
    }
}
}   // namespace ns_LooksMenuUtils_ClearCachedCharGenData

// @f4 0x140b42d90
namespace ns_LooksMenu_lambda_f0b5b0e1_operator_call {
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, void* out);

extern "C" int LooksMenu_lambda_f0b5b0e1_operator_call(void* self, void* obj)
{
    uint32_t flags;
    bhkNPCollisionObject_GetCollisionFilterInfo(obj, &flags);
    uint32_t value = static_cast<uint16_t>(flags);
    void** vtable = *reinterpret_cast<void***>(obj);
    value |= 0x80000U;
    flags = value;
    typedef void (__fastcall *Fn)(void*, uint32_t);
    Fn fn = reinterpret_cast<Fn>(vtable[0x30]);
    fn(obj, flags);
    return 0;
}
}   // namespace ns_LooksMenu_lambda_f0b5b0e1_operator_call

// @f4 0x140b42dd0
namespace ns_LooksMenu_lambda_f0b5b0e1_helper_func_cdecl {
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, void* out);

extern "C" int LooksMenu_lambda_f0b5b0e1_helper_func_cdecl(void* self)
{
    uint32_t flags;
    bhkNPCollisionObject_GetCollisionFilterInfo(self, &flags);
    uint32_t value = static_cast<uint16_t>(flags);
    void** vtable = *reinterpret_cast<void***>(self);
    value |= 0x80000U;
    flags = value;
    typedef void (__fastcall *Fn)(void*, uint32_t);
    Fn fn = reinterpret_cast<Fn>(vtable[0x30]);
    fn(self, flags);
    return 0;
}
}   // namespace ns_LooksMenu_lambda_f0b5b0e1_helper_func_cdecl

// @f4 0x140b42e30
namespace ns_LooksMenu_lambda_a1c8c968_operator_call {
struct Target;
void LooksMenu_ChangeHeadPart(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int LooksMenu_lambda_a1c8c968_operator_call(Target** slot)
{
    LooksMenu_ChangeHeadPart(*slot);
    return 1;
}
}   // namespace ns_LooksMenu_lambda_a1c8c968_operator_call

// @f4 0x140b42e70
namespace ns_LooksMenu_lambda_67582782_operator_call {
// src: PC_PDB_2019 0x140b42e70

namespace Scaleform { namespace GFx {

class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
        bool SetMember(void* obj, char const* name, Value const& val, bool isDisplayObj);
        bool PushBack(void* obj, Value const& val);
    };

    ObjectInterface* pObj;    // +0x00
    unsigned int     flags;   // +0x08
    unsigned int     pad0;    // +0x0c
    union {
        void*          ptr;   // +0x10
        unsigned char  uc;
        char           c;
    } u;
};

}} // namespace Scaleform::GFx

struct LambdaCtx
{
    void*              f0;      // +0x00
    Scaleform::GFx::Value* f8;  // +0x08
    Scaleform::GFx::Value* f10; // +0x10
    Scaleform::GFx::Value* f18; // +0x18
};

extern "C" void Scaleform_GFx_Movie_CreateObject(void*, void*, unsigned int, unsigned int, unsigned int);

namespace {

struct lambda_67582782da85b69052941a80ca4e0643
{
    bool operator()(char const* apText, unsigned char aApplied);
};

} // namespace

// src: PC_PDB_2019 0x140b42e70
bool lambda_67582782da85b69052941a80ca4e0643::operator()(char const* apText, unsigned char aApplied)
{
    LambdaCtx* const ctx = (LambdaCtx*)this;

    Scaleform_GFx_Movie_CreateObject(*(void**)((char*)ctx->f0 + 0x40), ctx->f8, 0, 0, 0);

    Scaleform::GFx::Value* textVal = ctx->f10;
    unsigned int tf = textVal->flags;
    if (((tf >> 6) & 1) ? true : false)
    {
        textVal->pObj->ObjectRelease(textVal, textVal->u.ptr);
        textVal->pObj = 0;
    }
    textVal->flags = 6;
    textVal->u.ptr = (void*)apText;

    {
        Scaleform::GFx::Value* target = ctx->f8;
        unsigned int af = target->flags;
        bool isDisplayObj = ((af & 0x8f) == 0xa);
        target->pObj->SetMember(target->u.ptr, "text", *ctx->f10, isDisplayObj);
    }

    {
        Scaleform::GFx::Value boolVal;
        boolVal.pObj = 0;
        boolVal.flags = 2;
        boolVal.u.uc = aApplied;

        Scaleform::GFx::Value* target = ctx->f8;
        unsigned int af = target->flags;
        bool isDisplayObj = ((af & 0x8f) == 0xa);
        target->pObj->SetMember(target->u.ptr, "applied", boolVal, isDisplayObj);

        unsigned int bf = boolVal.flags;
        if (((bf >> 6) & 1) ? true : false)
        {
            boolVal.pObj->ObjectRelease(&boolVal, boolVal.u.ptr);
        }
    }

    Scaleform::GFx::Value* arr = ctx->f18;
    return arr->pObj->PushBack(arr->u.ptr, *ctx->f8);
}
}   // namespace ns_LooksMenu_lambda_67582782_operator_call

// @f4 0x140b42fb0
namespace ns_LooksMenu_lambda_0f156e64_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool LooksMenu_lambda_0f156e64_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_LooksMenu_lambda_0f156e64_operator_call

// @f4 0x140b43030
namespace ns_LooksMenu_lambda_d276795f_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool LooksMenu_lambda_d276795f_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_LooksMenu_lambda_d276795f_operator_call

// @f4 0x140b430e0
namespace ns_LooksMenu_lambda_6932865c_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool LooksMenu_lambda_6932865c_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_LooksMenu_lambda_6932865c_operator_call

// @f4 0x140b43130
namespace ns_LooksMenu_lambda_6932865c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LooksMenu_lambda_6932865c_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_LooksMenu_lambda_6932865c_helper_func_cdecl

// @f4 0x140b431b0
namespace ns_LooksMenu_lambda_3e5461be_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool LooksMenu_lambda_3e5461be_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_LooksMenu_lambda_3e5461be_operator_call

// @f4 0x140b431d0
namespace ns_LooksMenu_lambda_3e5461be_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool LooksMenu_lambda_3e5461be_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_LooksMenu_lambda_3e5461be_helper_func_cdecl

// @f4 0x140b43260
namespace ns_LooksMenu_lambda_8f9db9e7_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int LooksMenu_lambda_8f9db9e7_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_LooksMenu_lambda_8f9db9e7_operator_call

// @f4 0x140b432a0
namespace ns_LooksMenu_lambda_4df45cb5_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int LooksMenu_lambda_4df45cb5_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_LooksMenu_lambda_4df45cb5_operator_call

// @f4 0x140b432e0
namespace ns_LooksMenu_lambda_54cd5d97_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int LooksMenu_lambda_54cd5d97_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_LooksMenu_lambda_54cd5d97_operator_call

// @f4 0x140b43310
namespace ns_BSCRC32_CRC_BGSHeadPart_HeadPartType_LooksMenu {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t BSCRC32_CRC_BGSHeadPart_HeadPartType_LooksMenu(const uint32_t* id, int flags)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *id, flags);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_BGSHeadPart_HeadPartType_LooksMenu

// @f4 0x140b43330
namespace ns_BSCRC32_CRC_BGSHeadPart_HeadPartType_BSIntToType {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_BGSHeadPart_HeadPartType_BSIntToType(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	BSCRC32_GenerateCRC_2(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace ns_BSCRC32_CRC_BGSHeadPart_HeadPartType_BSIntToType

// @f4 0x140b433b0
namespace ns_BSTHashMapBase_CopyTo_BGSHeadPart {
// The 16-byte element walked by the clear loop.
struct Entry {
    uint32_t field00;
    uint32_t field04;
    void*    field08;
};

// The array that the loop clears: size at +4, two range fields after it and
// the element block at +0x20.
struct Inner {
    uint32_t unk00;
    uint32_t count;      // +0x04
    uint32_t count10;    // +0x08
    uint32_t count14;    // +0x0c
    uint8_t  unk18[0x10];
    Entry*   data;       // +0x20
};

struct Container {
    uint8_t vtablePad[8];
    Inner   inner;       // +0x08
};

extern void BSTScatterTableKernel_NoOpFunctor_HeadPartType(void* object, void* field);
extern void BSTScatterTableBase_ForEachImpl_BGSHeadPart_HeadPartType(Inner* inner, Container** source);

void BSTHashMapBase_CopyTo_BGSHeadPart(Container* self, Container* source)
{
    if (self == source)
        return;

    Entry* entry = source->inner.data;
    if (entry != 0) {
        uint32_t count = source->inner.count;
        while (count != 0) {
            --count;
            if (entry->field08 != 0) {
                BSTScatterTableKernel_NoOpFunctor_HeadPartType(entry, &entry->field04);
                entry->field08 = 0;
            }
            ++entry;
        }
    } else {
        source->inner.count = 0;
    }

    uint32_t count = source->inner.count;
    source->inner.count10 = count;
    source->inner.count14 = count;
    Container* temp = source;
    BSTScatterTableBase_ForEachImpl_BGSHeadPart_HeadPartType(&self->inner, &temp);
}
}   // namespace ns_BSTHashMapBase_CopyTo_BGSHeadPart

// @f4 0x140b43450
namespace ns_Find_ChargenCharacterUpdateEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ChargenCharacterUpdateEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ChargenCharacterUpdateEvent_ArrayEqualFunctor

// @f4 0x140b434a0
namespace ns_Find_BSTEventSink_ChargenCharacterUpdateEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ChargenCharacterUpdateEvent(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ChargenCharacterUpdateEvent

// @f4 0x140b434f0
namespace ns_Find_LooksMenuEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_LooksMenuEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_LooksMenuEvent_ArrayEqualFunctor

// @f4 0x140b43540
namespace ns_Find_BSTEventSink_LooksMenuEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_LooksMenuEvent(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_LooksMenuEvent

// @f4 0x140b435b0
namespace ns_BSTScatterTableBase_ForEachImpl_BGSHeadPart_HeadPartType {
// One pending record: a key, a value and the link that marks it as live.  src: reasoned name
struct PendingEntry {
    uint32_t key;    // 0x00
    uint32_t value;  // 0x04
    void* link;      // 0x08
};

// The list of pending records.  src: reasoned name
struct PendingList {
    uint32_t unknown00;              // 0x00
    uint32_t count;                  // 0x04
    unsigned char unknown08[0x18];   // 0x08
    PendingEntry* entries;           // 0x20
};

// The bucket array of the table the records are inserted into.  src: reasoned name
struct EntryTable {
    unsigned char unknown00[0x20];  // 0x00
    void* buckets;                  // 0x20
};

// The result slot of the hash routine and the padding that follows it.  src: reasoned name
struct HashSlot {
    volatile uint32_t value;  // 0x00, written by the hash routine
    uint32_t padding;         // 0x04
};

extern "C" void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern "C" char BSTScatterTableKernel_SetAt_BGSHeadPart_HeadPartType_NoOpPreviousValueFunctor(EntryTable* table, void* buckets, uint32_t hash, const PendingEntry* entry,
                             const uint32_t* value, const uint32_t* extra);
extern "C" void BSTScatterTableBase_Rehash_HeadPartType(EntryTable* table);

// True while p is inside the range and its record has no link yet.  src: reasoned name
inline bool Skip(PendingEntry* p, const PendingEntry* end)
{
    return p < end && p->link == 0;
}

// Inserts every live record of the pending list into the entry table, growing the
// table and retrying when the insert cannot complete.
// src: reasoned name
void InsertPendingEntries(PendingList* list, void** holder)
{
    PendingEntry* it = 0;
    PendingEntry* end1 = 0;
    if (list->entries) {
        it = list->entries;
        end1 = it + list->count;
        while (Skip(it, end1))
            ++it;
    }

    PendingEntry* end2 = 0;
    if (list->entries)
        end2 = list->entries + list->count;

    for (; it != end2; ) {
        EntryTable* table = (EntryTable*)((char*)*holder + 8);
        uint32_t* value = &it->value;
        HashSlot hash;
        uint32_t extra;
        BSCRC32_GenerateCRC_2((uint32_t*)&hash.value, it->key, 0);
        uint32_t h = hash.value;
        while (!BSTScatterTableKernel_SetAt_BGSHeadPart_HeadPartType_NoOpPreviousValueFunctor(table, table->buckets, h, it, value, &extra))
            BSTScatterTableBase_Rehash_HeadPartType(table);
        do {
            ++it;
        } while (it < end1 && it->link == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSHeadPart_HeadPartType

// @f4 0x140b436d0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a1c8c968 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A head part.  src: RTTI
class BGSHeadPart {
public:
    // The kind of a head part.  src: modding community (Buffout 4 PDB, name)
    enum HeadPartType {
        kMisc = 0
    };
};

// The character creation menu.  src: RTTI
class LooksMenu {
public:
    // LooksMenu::ChangeHeadPart  // src: modding community (Buffout 4 PDB)
    void ChangeHeadPart(BGSHeadPart::HeadPartType type, uint32_t index);
};

// A hash table: head part types to head parts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class HeadPartTable {
public:
    struct Entry {
        BGSHeadPart::HeadPartType key;
        uint32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_a1c8c96848843568cbf775cadd3cfdf7_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_a1c8c968(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_a1c8c96848843568cbf775cadd3cfdf7_: puts each head part on (its type has no name in C++).
struct ChangeHeadPartsa1c8c968 {
    BSContainer::ForEachResult operator()(BGSHeadPart::HeadPartType& type, uint32_t& index)
    {
        menu->ChangeHeadPart(type, index);
        return BSContainer::kContinue;
    }

    LooksMenu* menu;
};

// Calls the functor on each used entry until it says to stop.
template <>
void HeadPartTable::BSTScatterTableBase_ForEachImpl_lambda_a1c8c968<ChangeHeadPartsa1c8c968>(ChangeHeadPartsa1c8c968& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a1c8c968

// @f4 0x140b43770
namespace ns_IsInArray_ChargenCharacterUpdateEvent_ArrayEqualFunctor {
// Private type for IsInArray_ChargenCharacterUpdateEvent (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_ChargenCharacterUpdateEvent(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_ChargenCharacterUpdateEvent_ArrayEqualFunctor

// @f4 0x140b437d0
namespace ns_IsInArray_BSTEventSink_ChargenCharacterUpdateEvent {
struct BSTEventSinkChargenCharacterUpdateEvent;  // BSTEventSink<ChargenCharacterUpdateEvent>

// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkChargenCharacterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkChargenCharacterUpdateEventPtrArray& array, BSTEventSinkChargenCharacterUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkChargenCharacterUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ChargenCharacterUpdateEvent

// @f4 0x140b43830
namespace ns_IsInArray_LooksMenuEvent_ArrayEqualFunctor {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LooksMenuEvent>*, BSTEventSink<LooksMenuEvent>*>: tells whether two items are the same.
struct BSTEventSinkLooksMenuEventEqualFunctor {
    bool operator()(const BSTEventSinkLooksMenuEvent* a, const BSTEventSinkLooksMenuEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkLooksMenuEventPtrArray& array, BSTEventSinkLooksMenuEvent*& key, BSTEventSinkLooksMenuEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLooksMenuEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_LooksMenuEvent_ArrayEqualFunctor

// @f4 0x140b43890
namespace ns_IsInArray_BSTEventSink_LooksMenuEvent {
// A container whose element storage is a flat array of pointers.  The layout is stand-in:
// data at offset 0, count at offset 0x10.
struct PointerArray {
    void** data;      // 0x00
    uint64_t unk08;   // 0x08
    uint32_t count;   // 0x10
};

// Returns whether the array contains the pointer value pointed to by key.
bool IsInArray_LooksMenuEvent(PointerArray* self, void** key) {
    uint32_t found = (uint32_t)-1;
    for (uint32_t i = 0; i < self->count && found == (uint32_t)-1; ++i) {
        if (self->data[i] == *key) {
            found = i;
        }
    }
    return found != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_LooksMenuEvent

// @f4 0x140b438f0
namespace ns_BSTScatterTableBase_KillTable_HeadPartType {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void BSTScatterTableBase_KillTable_HeadPartType(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::BSTScatterTableBase_KillTable_HeadPartType(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_HeadPartType

// @f4 0x140b439e0
namespace ns_BSTScatterTableKernel_SetAt_BGSHeadPart_HeadPartType_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_HeadPartType(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSHeadPart_HeadPartType_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_HeadPartType(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSHeadPart_HeadPartType_NoOpPreviousValueFunctor

// @f4 0x140b43b50
namespace ns_BSTScatterTableBase_SetAtImpl_BGSHeadPart_HeadPartType_uint_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSHeadPart_HeadPartType_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_HeadPartType(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSHeadPart_HeadPartType_uint_BSTScatterTableKernel(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSHeadPart_HeadPartType_NoOpPreviousValueFunctor(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_HeadPartType(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSHeadPart_HeadPartType_uint_BSTScatterTableKernel

// @f4 0x140b43be0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f0b5b0e1 {
class NiAVObject;
class NiNode;
class CollisionObject;
class CollisionTraversalState;

struct CollisionNodeChildren {
    NiAVObject** entries;
    uint16_t capacity;
    uint16_t extent;
};

void bhkNPCollisionObject_GetCollisionFilterInfo(CollisionObject* object, uint32_t* filterInfo);

// src: reasoned name from setting collision filter bit 19 on the scene object and its descendants.
uint32_t SetSceneCollisionFilterBit19(NiAVObject* object, CollisionTraversalState* traversal)
{
    uint32_t index = 0;
    uint32_t result = 0;
    if (object) {
        CollisionObject* collision = *reinterpret_cast<CollisionObject**>(
            reinterpret_cast<unsigned char*>(object) + 0x100);
        if (collision) {
            typedef void* (*GetBody)(CollisionObject*);
            GetBody* getBody = *reinterpret_cast<GetBody**>(collision);
            if (getBody[25](collision)) {
                uint32_t filterInfo;
                bhkNPCollisionObject_GetCollisionFilterInfo(collision, &filterInfo);
                filterInfo = (filterInfo & 0xffff) | (1u << 19);
                typedef void (*SetFilterInfo)(CollisionObject*, uint32_t);
                SetFilterInfo* setFilter = *reinterpret_cast<SetFilterInfo**>(collision);
                setFilter[48](collision, filterInfo);
            }
        }

        typedef NiNode* (*AsNode)(NiAVObject*);
        AsNode* asNode = *reinterpret_cast<AsNode**>(object);
        NiNode* node = asNode[4](object);
        if (node) {
            const CollisionNodeChildren* children = reinterpret_cast<const CollisionNodeChildren*>(
                reinterpret_cast<unsigned char*>(node) + 0x128);
            const uint32_t count = children->extent;
            if (count != 0) {
                do {
                    if (result == 1) {
                        break;
                    }
                    NiAVObject* child = children->entries[index];
                    result = SetSceneCollisionFilterBit19(child, traversal);
                    ++index;
                } while (index < count);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f0b5b0e1

// @f4 0x140b43cc0
namespace ns_BSGFxObject_make_unique_ptr_Value_46 {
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
void BSGFxObject_make_unique_ptr_Value_46(Holder* target, void* first, void* second)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, first, second) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_46

// @f4 0x140b43d80
namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_ctor_LooksMenu {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_unsigned_char_BSTArrayHeapAllocator_ctor_LooksMenu(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_ctor_LooksMenu

// @f4 0x140b43ef0
namespace ns_TMenuFactory_LooksMenu_g_pLooksMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_LooksMenu_g_pLooksMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the LooksMenu creator with the UI, creating the UI on first use.  src: STRING "LooksMenu"
Registration* TMenuFactory_LooksMenu_g_pLooksMenuNameA_ctor(Registration* registration, Argument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "LooksMenu", TMenuFactory_LooksMenu_g_pLooksMenuNameA_CreateMenu, argument);
    return registration;
}
}   // namespace ns_TMenuFactory_LooksMenu_g_pLooksMenuNameA_ctor

// @f4 0x140b43f50
namespace ns_ButtonEvent_ctor_LooksMenu {
void IDEvent_ctor(char*);
extern char ButtonEvent_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* ButtonEvent_ctor_LooksMenu(char* p0)
{
    IDEvent_ctor(p0);
    *reinterpret_cast<char**>(p0) = ButtonEvent_vftable;
    *reinterpret_cast<char**>((p0 + 0x38)) = 0;
    *reinterpret_cast<uint32_t*>((p0 + 0x10)) = 0;
    return p0;
}
}   // namespace ns_ButtonEvent_ctor_LooksMenu

// @f4 0x140b43fd0
namespace ns_IDEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned int m20; // +0x20
    int m24; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    unsigned int m30; // +0x30
    unsigned char m34; // +0x34
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char IDEvent_vftable[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_ctor_2(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

Object* IDEvent_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffffffff;
    apArg1->m10 = 7;
    apArg1->mc = 0;
    apArg1->m18 = 0;
    apArg1->m24 = 0;
    apArg1->m20 = 0xffffffff;
    apArg1->m0 = IDEvent_vftable;
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_ctor_2(&apArg1->m28, BSFixedString_QEmptyString_empty);
    apArg1->m30 = 0xffffffff;
    apArg1->m34 = 0;
    return apArg1;
}
}   // namespace ns_IDEvent_ctor

// @f4 0x140b440e0
namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_dtor {
struct Uchar;  // uchar
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<uchar, BSTArrayHeapAllocator>
struct UcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_unsigned_char_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void UcharArray::BSTArray_unsigned_char_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_dtor

// @f4 0x140b44190
namespace ns_BSTScatterTableBase_dtor_HeadPartType {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* status);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct StringEntry
{
    uint32_t hash;
    uint32_t handle;
    const char* text;
};

void BSTScatterTableKernel_NoOpFunctor_HeadPartType(StringEntry* entry, uint32_t* handle);

inline void FreeStringEntries(StringEntry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

struct StringTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t size;
    uint32_t freeCount;
    void* allocatorContext;
    void* endOfChain;
    StringEntry* entries;

    void BSTScatterTableBase_dtor_HeadPartType();
};

void StringTable::BSTScatterTableBase_dtor_HeadPartType()
{
    StringEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->text)
            {
                BSTScatterTableKernel_NoOpFunctor_HeadPartType(entry, &entry->handle);
                entry->text = 0;
            }
            ++entry;
        }
        FreeStringEntries(entries);
        capacity = 0;
        size = 0;
        entries = 0;
        freeCount = 0;
    }
    else
    {
        capacity = 0;
        size = 0;
        freeCount = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_HeadPartType

// @f4 0x140b44290
namespace ns_ButtonEvent_dtor {
void BSFixedString_dtor(char*);
extern char InputEvent_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ButtonEvent_dtor(char* arg0)
{
    BSFixedString_dtor((arg0 + 0x28));
    *reinterpret_cast<char**>(arg0) = InputEvent_vftable;
}
}   // namespace ns_ButtonEvent_dtor

// @f4 0x140b442f0
namespace ns_IDEvent_dtor {
void BSFixedString_dtor(char*);
extern char InputEvent_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void IDEvent_dtor(char* arg0)
{
    BSFixedString_dtor((arg0 + 0x28));
    *reinterpret_cast<char**>(arg0) = InputEvent_vftable;
}
}   // namespace ns_IDEvent_dtor

// @f4 0x140b44420
namespace ns_BSTHashMapBase_CopyKV_operator_call_BGSHeadPart {
void BSTScatterTableBase_SetAtImpl_BGSHeadPart_HeadPartType_uint_BSTScatterTableHeapAllocator(void*);

int BSTHashMapBase_CopyKV_operator_call_BGSHeadPart(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_BGSHeadPart_HeadPartType_uint_BSTScatterTableHeapAllocator(v1);
    return 1;
}
}   // namespace ns_BSTHashMapBase_CopyKV_operator_call_BGSHeadPart

// @f4 0x140b44440
namespace ns_LooksMenuUtils_ChangePresetConfirmCallback_operator_call {
void LooksMenu_CommitCharacterPresetChange(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void LooksMenuUtils_ChangePresetConfirmCallback_operator_call(char* arg0, uint8_t arg1)
{
    if (arg1 == 0) {
        uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x18));
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
        LooksMenu_CommitCharacterPresetChange(value2, value1);
    }
}
}   // namespace ns_LooksMenuUtils_ChangePresetConfirmCallback_operator_call

// @f4 0x140b44540
namespace ns_BSTEventSink_ChargenCharacterUpdateEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct ChargenCharacterUpdateEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UChargenCharacterUpdateEvent@@@@)
template <>
class BSTEventSink<ChargenCharacterUpdateEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ChargenCharacterUpdateEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ChargenCharacterUpdateEvent>* object, unsigned int flags)
{
    object->BSTEventSink<ChargenCharacterUpdateEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_ChargenCharacterUpdateEvent_scalar_deleting_dtor

// @f4 0x140b44590
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_HeadPartType {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_HeadPartType(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_HeadPartType

// @f4 0x140b445e0
namespace ns_BGSChargenUtils_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSChargenUtils_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSChargenUtils_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSChargenUtils_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSChargenUtils_scalar_deleting_dtor

// @f4 0x140b44640
namespace ns_ButtonEvent_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// src: RTTI (vtable ??_7InputEvent@@6B@)
class InputEvent
{
public:
    virtual ~InputEvent() {}

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    char pad08[0x28 - 0x8];
};

// Stand-in for the event's name member; its destructor is BSFixedString_dtor.
class EventName_BSFixedString_dtor
{
public:
    ~EventName_BSFixedString_dtor() throw();

    const char* data;
};

// src: RTTI (ButtonEvent, virtual slot 0: deleting destructor)
class ButtonEvent : public InputEvent
{
public:

    void* ButtonEvent_scalar_deleting_dtor(uint32_t flags);

    EventName_BSFixedString_dtor name;   // 0x28
};

// Destroys the event and frees it when bit 0 of the flags is set.
void* ButtonEvent::ButtonEvent_scalar_deleting_dtor(uint32_t flags)
{
    this->ButtonEvent::~ButtonEvent();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_ButtonEvent_scalar_deleting_dtor

// @f4 0x140b446b0
namespace ns_LooksMenuUtils_ChangePresetConfirmCallback_scalar_deleting_dtor {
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

// src: RTTI (.?AVChangePresetConfirmCallback@LooksMenuUtils@@)
namespace LooksMenuUtils {
    class ChangePresetConfirmCallback : public IMessageBoxCallback {
    public:
        virtual ~ChangePresetConfirmCallback() {}
    };
}

// src: RTTI (slot 0 of LooksMenuUtils::ChangePresetConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LooksMenuUtils::ChangePresetConfirmCallback* object, unsigned int flags)
{
    object->LooksMenuUtils::ChangePresetConfirmCallback::~ChangePresetConfirmCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_LooksMenuUtils_ChangePresetConfirmCallback_scalar_deleting_dtor

// @f4 0x140b44700
namespace ns_LooksMenuUtils_ExitConfirmCallback_scalar_deleting_dtor {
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

// src: RTTI (.?AVExitConfirmCallback@LooksMenuUtils@@)
namespace LooksMenuUtils {
    class ExitConfirmCallback : public IMessageBoxCallback {
    public:
        virtual ~ExitConfirmCallback() {}
    };
}

// src: RTTI (slot 0 of LooksMenuUtils::ExitConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LooksMenuUtils::ExitConfirmCallback* object, unsigned int flags)
{
    object->LooksMenuUtils::ExitConfirmCallback::~ExitConfirmCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_LooksMenuUtils_ExitConfirmCallback_scalar_deleting_dtor

// @f4 0x140b44750
namespace ns_IDEvent_scalar_deleting_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* InputEvent_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct InputEvent {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" InputEvent* IDEvent_scalar_deleting_dtor(InputEvent* self, uint32_t flags)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x28);
    self->vtable = &InputEvent_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_IDEvent_scalar_deleting_dtor

// @f4 0x140b447c0
namespace ns_InputEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVInputEvent@@)
class InputEvent {
public:
    virtual ~InputEvent() {}
};

// src: RTTI (slot 0 of InputEvent's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InputEvent* object, unsigned int flags)
{
    object->InputEvent::~InputEvent();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_InputEvent_scalar_deleting_dtor

// @f4 0x140b44810
namespace ns_LooksInputRepeatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AULooksInputRepeatHandler@@)
struct LooksInputRepeatHandler : public BSInputEventUser {
public:
    virtual ~LooksInputRepeatHandler() {}
};

// src: RTTI (slot 0 of LooksInputRepeatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LooksInputRepeatHandler* object, unsigned int flags)
{
    object->LooksInputRepeatHandler::~LooksInputRepeatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_LooksInputRepeatHandler_scalar_deleting_dtor

// @f4 0x140b44860
namespace ns_LooksMenu_scalar_deleting_dtor {
extern "C" void LooksMenu_dtor(void *obj);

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
    void *LooksMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::LooksMenu_scalar_deleting_dtor(unsigned int flag)
{
    LooksMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_LooksMenu_scalar_deleting_dtor

// @f4 0x140b448a0
namespace ns_BSTArray_Add_ChargenCharacterUpdateEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_ChargenCharacterUpdateEvent(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ChargenCharacterUpdateEvent

// @f4 0x140b44900
namespace ns_BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_Add

// @f4 0x140b44960
namespace ns_BSTArray_AddUninitialized_ChargenCharacterUpdateEvent {
struct BSTEventSinkChargenCharacterUpdateEvent;  // BSTEventSink<ChargenCharacterUpdateEvent>

// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkChargenCharacterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkChargenCharacterUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkChargenCharacterUpdateEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_ChargenCharacterUpdateEvent

// @f4 0x140b449a0
namespace ns_BSTArray_AddUninitialized_LooksMenuEvent {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLooksMenuEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLooksMenuEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_LooksMenuEvent

// @f4 0x140b449e0
namespace ns_BSTScatterTableHeapAllocator_Allocate_HeadPartType {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_HeadPartType(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_HeadPartType

// @f4 0x140b44af0
namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_Clear {
struct Uchar;  // uchar

// BSTArray<uchar, BSTArrayHeapAllocator>
struct UcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UcharArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_Clear

// @f4 0x140b44b20
namespace ns_BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLooksMenuEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140b44c50
namespace ns_BSTScatterTableHeapAllocator_Deallocate_HeadPartType {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_HeadPartType(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_HeadPartType

// @f4 0x140b44ca0
namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_unsigned_char_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_DestructItems

// @f4 0x140b44cb0
namespace ns_BSTArray_DestructItems_ChargenCharacterUpdateEvent {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_ChargenCharacterUpdateEvent()
{
}
}   // namespace ns_BSTArray_DestructItems_ChargenCharacterUpdateEvent

// @f4 0x140b44cc0
namespace ns_BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_DestructItems

// @f4 0x140b44cd0
namespace ns_BSTScatterTableBase_EndImpl_BGSHeadPart {
struct SourceContainer
{
    uint8_t unk00[0x20];
    uint64_t data_ptr;
};

struct ResultStruct
{
    uint64_t field_0x00;
    uint64_t field_0x08;
};

extern "C" ResultStruct* BSTScatterTableBase_EndImpl_BGSHeadPart(SourceContainer* self, ResultStruct* out_result)
{
    uint64_t base_ptr = self->data_ptr;

    if (base_ptr != 0)
    {
        uint32_t count = *(uint32_t*)&self->unk00[0x04];
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        uint64_t element_ptr = base_ptr + offset;

        out_result->field_0x00 = element_ptr;
        out_result->field_0x08 = element_ptr;
        return out_result;
    }

    out_result->field_0x00 = 0;
    out_result->field_0x08 = 0;
    return out_result;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_BGSHeadPart

// @f4 0x140b44d00
namespace ns_BGSChargenUtils_GetHairColor {
// BGSChargenUtils_GetHairColor: entry a_index of the pointer array at +0x78, or null when a_index is not below the count at +0x88.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    void**   data;  // 78
    uint32_t capacity;  // 80
    uint32_t unk84;  // 84
    uint32_t count;  // 88

    void* BGSChargenUtils_GetHairColor(uint32_t a_index);
};

void* Object::BGSChargenUtils_GetHairColor(uint32_t a_index)
{
    return a_index < count ? data[a_index] : 0;
}
}   // namespace ns_BGSChargenUtils_GetHairColor

// @f4 0x140b44d20
namespace ns_BGSChargenUtils_GetHeadPart {
struct Entry;

// src: reasoned name
struct Bucket {
    Entry** data;
    void* unknown008;
    uint32_t count;
};

struct Table {
    char unknown000[0x98];
    Bucket buckets[1];

    Entry* BGSChargenUtils_GetHeadPart(int bucket, uint32_t index);
};

// The entry at the index in the bucket, or null when out of range.
Entry* Table::BGSChargenUtils_GetHeadPart(int bucket, uint32_t index)
{
    if (index < buckets[bucket].count)
        return buckets[bucket].data[index];
    return 0;
}
}   // namespace ns_BGSChargenUtils_GetHeadPart

// @f4 0x140b44d50
namespace ns_BSTScatterTableKernel_GetNewEntry_HeadPartType {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_HeadPartType(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_HeadPartType

// @f4 0x140b44da0
namespace ns_BSTScatterTableKernel_GetOccupied_BGSHeadPart {
// BSTScatterTableKernel_GetOccupied_BGSHeadPart: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BGSHeadPart(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BGSHeadPart

// @f4 0x140b44dc0
namespace ns_IDEvent_HasIDCode {
class IDEvent;

bool IDEvent_HasIDCode(const IDEvent*)
{
    return true;
}
}   // namespace ns_IDEvent_HasIDCode

// @f4 0x140b44dd0
namespace ns_InputEvent_HasIDCode {
class InputEvent;

bool InputEvent_HasIDCode(const InputEvent*)
{
    return false;
}
}   // namespace ns_InputEvent_HasIDCode

// @f4 0x140b44de0
namespace ns_BSTScatterTableDefaultHashPolicy_BGSHeadPart_HeadPartType_Hash {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_BGSHeadPart_HeadPartType_Hash(void* apThis, int* apValue)
{
	int iResult;
	BSCRC32_GenerateCRC_2(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSHeadPart_HeadPartType_Hash

// @f4 0x140b44e50
namespace ns_BSTArray_MoveItems_ChargenCharacterUpdateEvent {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems_ChargenCharacterUpdateEvent(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace ns_BSTArray_MoveItems_ChargenCharacterUpdateEvent

// @f4 0x140b44e80
namespace ns_BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLooksMenuEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkLooksMenuEvent*));
}
}   // namespace ns_BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x140b44eb0
namespace ns_BSTScatterTableKernel_NoOpFunctor_HeadPartType {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_HeadPartType()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_HeadPartType

// @f4 0x140b44ec0
namespace ns_BSTEventSource_LooksMenuEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_LooksMenuEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_LooksMenuEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_LooksMenuEvent_Notify

// @f4 0x140b45210
namespace ns_UserEvents_QDown {
extern int UserEvents_QDown_local_static_guard;
extern unsigned char UserEvents_QDown_DownStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QDown_DownStr();

void* UserEvents_QDown()
{
    if ((UserEvents_QDown_local_static_guard & 1) == 0)
    {
        UserEvents_QDown_local_static_guard = UserEvents_QDown_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QDown_DownStr, "Down");
        atexit_atonexit(atexit_UserEvents_QDown_DownStr);
    }
    return UserEvents_QDown_DownStr;
}
}   // namespace ns_UserEvents_QDown

// @f4 0x140b45330
namespace ns_UserEvents_QKeyDown {
extern int UserEvents_QKeyDown_local_static_guard;
extern unsigned char UserEvents_QKeyDown_KeyDownStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QKeyDown_KeyDownStr();

void* UserEvents_QKeyDown()
{
    if ((UserEvents_QKeyDown_local_static_guard & 1) == 0)
    {
        UserEvents_QKeyDown_local_static_guard = UserEvents_QKeyDown_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QKeyDown_KeyDownStr, "KeyDown");
        atexit_atonexit(atexit_UserEvents_QKeyDown_KeyDownStr);
    }
    return UserEvents_QKeyDown_KeyDownStr;
}
}   // namespace ns_UserEvents_QKeyDown

// @f4 0x140b45390
namespace ns_UserEvents_QKeyLeft {
extern int UserEvents_QKeyLeft_local_static_guard;
extern unsigned char UserEvents_QKeyLeft_KeyLeftStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QKeyLeft_KeyLeftStr();

void* UserEvents_QKeyLeft()
{
    if ((UserEvents_QKeyLeft_local_static_guard & 1) == 0)
    {
        UserEvents_QKeyLeft_local_static_guard = UserEvents_QKeyLeft_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QKeyLeft_KeyLeftStr, "KeyLeft");
        atexit_atonexit(atexit_UserEvents_QKeyLeft_KeyLeftStr);
    }
    return UserEvents_QKeyLeft_KeyLeftStr;
}
}   // namespace ns_UserEvents_QKeyLeft

// @f4 0x140b453f0
namespace ns_UserEvents_QKeyRight {
extern int UserEvents_QKeyRight_local_static_guard;
extern unsigned char UserEvents_QKeyRight_KeyRightStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QKeyRight_KeyRightStr();

void* UserEvents_QKeyRight()
{
    if ((UserEvents_QKeyRight_local_static_guard & 1) == 0)
    {
        UserEvents_QKeyRight_local_static_guard = UserEvents_QKeyRight_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QKeyRight_KeyRightStr, "KeyRight");
        atexit_atonexit(atexit_UserEvents_QKeyRight_KeyRightStr);
    }
    return UserEvents_QKeyRight_KeyRightStr;
}
}   // namespace ns_UserEvents_QKeyRight

// @f4 0x140b45450
namespace ns_UserEvents_QKeyUp {
extern int  UserEvents_QKeyUp_local_static_guard;
extern char UserEvents_QKeyUp_KeyUpStr[];
extern char atexit_UserEvents_QKeyUp_KeyUpStr[];

void* BSFixedString_ctor_char(void* obj, const char* name);
int   atexit_atonexit(void* arg);

char* UserEvents_QKeyUp() {
    if (!(UserEvents_QKeyUp_local_static_guard & 1)) {
        UserEvents_QKeyUp_local_static_guard |= 1;
        BSFixedString_ctor_char(UserEvents_QKeyUp_KeyUpStr, "KeyUp");
        atexit_atonexit(atexit_UserEvents_QKeyUp_KeyUpStr);
    }
    return UserEvents_QKeyUp_KeyUpStr;
}
}   // namespace ns_UserEvents_QKeyUp

// @f4 0x140b454d0
namespace ns_UserEvents_QLeft {
extern int UserEvents_QLeft_local_static_guard;
extern unsigned char UserEvents_QLeft_LeftStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QLeft_LeftStr();

void* UserEvents_QLeft()
{
    if ((UserEvents_QLeft_local_static_guard & 1) == 0)
    {
        UserEvents_QLeft_local_static_guard = UserEvents_QLeft_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QLeft_LeftStr, "Left");
        atexit_atonexit(atexit_UserEvents_QLeft_LeftStr);
    }
    return UserEvents_QLeft_LeftStr;
}
}   // namespace ns_UserEvents_QLeft

// @f4 0x140b45540
namespace ns_UserEvents_QRight {
extern int UserEvents_QRight_local_static_guard;
extern unsigned char UserEvents_QRight_RightStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QRight_RightStr();

void* UserEvents_QRight()
{
    if ((UserEvents_QRight_local_static_guard & 1) == 0)
    {
        UserEvents_QRight_local_static_guard = UserEvents_QRight_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QRight_RightStr, "Right");
        atexit_atonexit(atexit_UserEvents_QRight_RightStr);
    }
    return UserEvents_QRight_RightStr;
}
}   // namespace ns_UserEvents_QRight

// @f4 0x140b455d0
namespace ns_UserEvents_QUp {
extern int UserEvents_QUp_local_static_guard;
extern unsigned char UserEvents_QUp_UpStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QUp_UpStr();

void* UserEvents_QUp()
{
    if ((UserEvents_QUp_local_static_guard & 1) == 0)
    {
        UserEvents_QUp_local_static_guard = UserEvents_QUp_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QUp_UpStr, "Up");
        atexit_atonexit(atexit_UserEvents_QUp_UpStr);
    }
    return UserEvents_QUp_UpStr;
}
}   // namespace ns_UserEvents_QUp

// @f4 0x140b45630
namespace ns_IDEvent_QUserEvent {
struct TargetStruct {
    uint8_t unk00[0x34];
    uint8_t flag_34;
    uint8_t unk_field_1[0x7];
};

extern "C" {
    extern void* IDEvent_DisabledEventSC;
}

extern "C" void* IDEvent_QUserEvent(TargetStruct* self) {
    if (self->flag_34 != 0) {
        return &IDEvent_DisabledEventSC;
    }
    return (void*)((uintptr_t)self + 0x28);
}
}   // namespace ns_IDEvent_QUserEvent

// @f4 0x140b45650
namespace ns_InputEvent_QUserEvent {
extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void* InputEvent_QUserEvent()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}
}   // namespace ns_InputEvent_QUserEvent

// @f4 0x140b456d0
namespace ns_BSTEventSource_ChargenCharacterUpdateEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ChargenCharacterUpdateEvent_RegisterSink

// @f4 0x140b45880
namespace ns_BSTScatterTableBase_Rehash_HeadPartType {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_HeadPartType
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_HeadPartType* next;
};

struct Table_BSTScatterTableBase_Rehash_HeadPartType
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_HeadPartType* entries;
};

void BSTScatterTableKernel_SetAt_BGSHeadPart_HeadPartType_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_HeadPartType* table, Entry_BSTScatterTableBase_Rehash_HeadPartType* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_HeadPartType* source);

void BSTScatterTableBase_Rehash_HeadPartType(Table_BSTScatterTableBase_Rehash_HeadPartType* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_HeadPartType* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_HeadPartType* entries = (Entry_BSTScatterTableBase_Rehash_HeadPartType*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_HeadPartType), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_HeadPartType* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BGSHeadPart_HeadPartType_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_HeadPartType

// @f4 0x140b45990
namespace ns_BSTArray_RemoveFast_ChargenCharacterUpdateEvent {
void BSTArray_RemoveFast_ChargenCharacterUpdateEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_ChargenCharacterUpdateEvent

// @f4 0x140b459f0
namespace ns_BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140b45a50
namespace ns_LooksMenuEventHelper_SendEvent {
void BSTEventSource_LooksMenuEvent_Notify(char*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void LooksMenuEventHelper_SendEvent(char* arg0, uint32_t arg1)
{
    uint32_t out1;
    out1 = arg1;
    BSTEventSource_LooksMenuEvent_Notify((arg0 + 0x8), &out1);
}
}   // namespace ns_LooksMenuEventHelper_SendEvent

// @f4 0x140b45a80
namespace ns_BSTScatterTableKernel_SetAt_BGSHeadPart_HeadPartType_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BGSHeadPart_HeadPartType_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSHeadPart_HeadPartType_BSTScatterTableHeapAllocator

// @f4 0x140b45c10
namespace ns_BSTScatterTableBase_SetAtImpl_BGSHeadPart_HeadPartType_uint_BSTScatterTableHeapAllocator {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSHeadPart_HeadPartType_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_HeadPartType(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BGSHeadPart_HeadPartType_uint_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSHeadPart_HeadPartType_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_HeadPartType(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSHeadPart_HeadPartType_uint_BSTScatterTableHeapAllocator

// @f4 0x140b45d00
namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_SetSize {
struct Uchar;  // uchar
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<uchar, BSTArrayHeapAllocator>
struct UcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UcharArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 1  /* sizeof(uchar) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 1  /* sizeof(uchar) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_SetSize

// @f4 0x140b45dd0
namespace ns_BSTEventSource_ChargenCharacterUpdateEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_ChargenCharacterUpdateEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_ChargenCharacterUpdateEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ChargenCharacterUpdateEvent_UnregisterSink

// @f4 0x142a84b50
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LooksMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LooksMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LooksMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LooksMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LooksMenu

// @f4 0x142a84b80
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_LooksMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_LooksMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_LooksMenu

// @f4 0x142a84b90
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_LooksMenu {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_LooksMenu

// @f4 0x142a84be0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LooksMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LooksMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LooksMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LooksMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LooksMenu

// @f4 0x142a84bf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LooksMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LooksMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LooksMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LooksMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LooksMenu

// @f4 0x142a84c00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LooksMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LooksMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LooksMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LooksMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LooksMenu

// @f4 0x142a84c10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LooksMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LooksMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LooksMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LooksMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LooksMenu

// @f4 0x142a84c20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LooksMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LooksMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LooksMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LooksMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LooksMenu

// @f4 0x142a84c30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LooksMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LooksMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LooksMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LooksMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LooksMenu

// @f4 0x142a84c40
namespace ns_init_BodyCameraRotationSC {
class BSFixedString;

extern BSFixedString BodyCameraRotationSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BodyCameraRotationSC();

// src: The initializer's string literal supplies the name.
void InitializeFBodyCameraRotationFixedString()
{
    BSFixedString_ctor_char(&BodyCameraRotationSC, "fBodyCameraRotation");
    atexit_atonexit(atexit_BodyCameraRotationSC);
}
}   // namespace ns_init_BodyCameraRotationSC

// @f4 0x142a84c70
namespace ns_init_DEG_15_LooksMenu {
extern float DEG_1_LooksMenu;
extern float DEG_15_LooksMenu;

// Derives one global setting from another at startup.
void init_DEG_15_LooksMenu()
{
    DEG_15_LooksMenu = DEG_1_LooksMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_LooksMenu

// @f4 0x142a84c90
namespace ns_init_DEG_1_LooksMenu {
extern float DEG_TO_RAD_LooksMenu;
extern float DEG_1_LooksMenu;

void init_DEG_1_LooksMenu()
{
    DEG_1_LooksMenu = DEG_TO_RAD_LooksMenu;
}
}   // namespace ns_init_DEG_1_LooksMenu

// @f4 0x142a84cb0
namespace ns_init_DEG_60_LooksMenu {
extern float DEG_1_LooksMenu;
extern float DEG_60_LooksMenu;

// Derives one global setting from another at startup.
void init_DEG_60_LooksMenu()
{
    DEG_60_LooksMenu = DEG_1_LooksMenu * 60.0f;
}
}   // namespace ns_init_DEG_60_LooksMenu

// @f4 0x142a84cd0
namespace ns_init_DoNotInterruptSC {
class BSFixedString;

extern BSFixedString DoNotInterruptSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_DoNotInterruptSC();

// src: The initializer's string literal supplies the name.
void InitializeBDoNotInterruptFixedString()
{
    BSFixedString_ctor_char(&DoNotInterruptSC, "bDoNotInterrupt");
    atexit_atonexit(atexit_DoNotInterruptSC);
}
}   // namespace ns_init_DoNotInterruptSC

// @f4 0x142a84d00
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_LooksMenu {
extern unsigned char EmptyIdentifierSC_LooksMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_LooksMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_LooksMenu, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_LooksMenu

// @f4 0x142a84d10
namespace ns_init_LooksMenuUtils_FaceRegionPickMask {
// One array: its heap block and its count.
struct HeapArray
{
    BSTArrayHeapAllocator block;  // 0x00
    BSTArrayBase count;           // 0x10
};

extern HeapArray LooksMenuUtils_FaceRegionPickMask[2];

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* array);
int atexit_atonexit(void (*function)());
void atexit_LooksMenuUtils_FaceRegionPickMask();

// Builds the pair of static arrays and registers their destruction at exit.
void init_LooksMenuUtils_FaceRegionPickMask()
{
    HeapArray* array = LooksMenuUtils_FaceRegionPickMask;
    for (int i = 1; i >= 0; --i)
    {
        BSTArrayHeapAllocator_ctor(&array->block);
        BSTArrayBase_ctor(&array->count);
        ++array;
    }
    atexit_atonexit(atexit_LooksMenuUtils_FaceRegionPickMask);
}
}   // namespace ns_init_LooksMenuUtils_FaceRegionPickMask

// @f4 0x142a84d60
namespace ns_init_bhkConvert_fBS2HkScaleSC_LooksMenu {
extern float fHk2BSScaleSC_LooksMenu;
extern float fBS2HkScaleSC_LooksMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_LooksMenu()
{
    fBS2HkScaleSC_LooksMenu = 1.0f / fHk2BSScaleSC_LooksMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_LooksMenu

// @f4 0x142a85560
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_LooksMenu {
extern float DEG_15_LooksMenu;
extern float fMaxAngleToConsiderForwardC_LooksMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_LooksMenu()
{
    fMaxAngleToConsiderForwardC_LooksMenu = DEG_15_LooksMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_LooksMenu

// @f4 0x142a85580
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_LooksMenu {
extern float DEG_15_LooksMenu;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_LooksMenu;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_LooksMenu()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_LooksMenu = DEG_15_LooksMenu;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_LooksMenu

// @f4 0x142a855a0
namespace ns_init_Movement_Constants_fSmallAngleS_LooksMenu {
extern float DEG_1_LooksMenu;
extern float fSmallAngleS_LooksMenu;

void init_Movement_Constants_fSmallAngleS_LooksMenu()
{
    fSmallAngleS_LooksMenu = DEG_1_LooksMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_LooksMenu

// @f4 0x142a855c0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LooksMenu {
extern float DEG_1_LooksMenu;
extern float fSmallAngleSpeedS_LooksMenu;

void init_Movement_Constants_fSmallAngleSpeedS_LooksMenu()
{
    fSmallAngleSpeedS_LooksMenu = DEG_1_LooksMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LooksMenu

// @f4 0x142a855e0
namespace ns_init_g_LooksMenuFactory {
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_LooksMenu_g_pLooksMenuNameA_CreateMenu();

void init_g_LooksMenuFactory()
{
    void* p = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!p) {
        p = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = p;
    }
    UI_RegisterMenu(p, "LooksMenu", TMenuFactory_LooksMenu_g_pLooksMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_LooksMenuFactory

// @f4 0x142a85620
namespace ns_init_BSScript_Constants_sBaseObjectNameC_LooksMenu {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_LooksMenu;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sBaseObjectNameC_LooksMenu();
int atexit_atonexit(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int init_BSScript_Constants_sBaseObjectNameC_LooksMenu()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_LooksMenu, "ScriptObject");
    return atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_LooksMenu);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_LooksMenu

// @f4 0x142a85650
namespace ns_init_BSScript_Constants_sEmptyStateNameC_LooksMenu {
// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();

    const char* data;
};

extern BSFixedString sEmptyStateNameC_LooksMenu;

void atexit_BSScript_Constants_sEmptyStateNameC_LooksMenu();
int atexit_atonexit(void (*function)());

// Constructs the empty fixed string sEmptyStateNameC_LooksMenu and schedules its destructor atexit_BSScript_Constants_sEmptyStateNameC_LooksMenu for exit.
void init_BSScript_Constants_sEmptyStateNameC_LooksMenu()
{
    new (&sEmptyStateNameC_LooksMenu) BSFixedString("");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_LooksMenu);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_LooksMenu

// @f4 0x142a85740
namespace ns_init_BSScript_Constants_sSelfVarNameC_LooksMenu {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_LooksMenu;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sSelfVarNameC_LooksMenu();
int atexit_atonexit(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int init_BSScript_Constants_sSelfVarNameC_LooksMenu()
{
    BSFixedString_ctor_char(&sSelfVarNameC_LooksMenu, "self");
    return atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_LooksMenu);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_LooksMenu

// @f4 0x142a85770
namespace ns_init_BSScript_Constants_sStateVarNameC_LooksMenu {
struct BSFixedString;
extern BSFixedString sStateVarNameC_LooksMenu;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sStateVarNameC_LooksMenu();
int atexit_atonexit(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int init_BSScript_Constants_sStateVarNameC_LooksMenu()
{
    BSFixedString_ctor_char(&sStateVarNameC_LooksMenu, "::State");
    return atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_LooksMenu);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_LooksMenu

// @f4 0x142a857a0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_LooksMenu {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_LooksMenu[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_LooksMenu();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_LooksMenu()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_LooksMenu, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_LooksMenu);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_LooksMenu

// @f4 0x142a857d0
namespace ns_init_strLookAtGainC {
class BSFixedString;

extern BSFixedString strLookAtGainC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strLookAtGainC();

// src: The initializer's string literal supplies the name.
void InitializeLookAtHeadOnGainFixedString()
{
    BSFixedString_ctor_char(&strLookAtGainC, "LookAtHead_OnGain");
    atexit_atonexit(atexit_strLookAtGainC);
}
}   // namespace ns_init_strLookAtGainC

// @f4 0x142a85860
namespace ns_init_bhkConvert_vBS2HkScaleSC_LooksMenu {
extern float fBS2HkScaleSC_LooksMenu;
extern float vBS2HkScaleSC_LooksMenu;
extern float vBS2HkScaleSC_m128_f32_1_LooksMenu;
extern float vBS2HkScaleSC_m128_f32_2_LooksMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_LooksMenu()
{
    vBS2HkScaleSC_LooksMenu = fBS2HkScaleSC_LooksMenu;
    vBS2HkScaleSC_m128_f32_1_LooksMenu = fBS2HkScaleSC_LooksMenu;
    vBS2HkScaleSC_m128_f32_2_LooksMenu = fBS2HkScaleSC_LooksMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_LooksMenu

// @f4 0x142a85890
namespace ns_init_bhkConvert_vHk2BSScaleSC_LooksMenu {
extern float fHk2BSScaleSC_LooksMenu;
extern float vHk2BSScaleSC_LooksMenu;
extern float vHk2BSScaleSC_m128_f32_1_LooksMenu;
extern float vHk2BSScaleSC_m128_f32_2_LooksMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_LooksMenu()
{
    vHk2BSScaleSC_LooksMenu = fHk2BSScaleSC_LooksMenu;
    vHk2BSScaleSC_m128_f32_1_LooksMenu = fHk2BSScaleSC_LooksMenu;
    vHk2BSScaleSC_m128_f32_2_LooksMenu = fHk2BSScaleSC_LooksMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_LooksMenu

// @f4 0x142bcc960
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LooksMenu {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LooksMenu

// @f4 0x142bcc9c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LooksMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LooksMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LooksMenu

// @f4 0x142bcc9d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LooksMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LooksMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LooksMenu

// @f4 0x142bcc9e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LooksMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LooksMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LooksMenu

// @f4 0x142bcc9f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LooksMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LooksMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LooksMenu

// @f4 0x142bcca00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LooksMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LooksMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LooksMenu

// @f4 0x142bcca10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LooksMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LooksMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LooksMenu

// @f4 0x142bcca20
namespace ns_atexit_BodyCameraRotationSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BodyCameraRotationSC;
void BSFixedString_dtor(void *object);

void atexit_BodyCameraRotationSC() { BSFixedString_dtor(&BodyCameraRotationSC); }
}   // namespace ns_atexit_BodyCameraRotationSC

// @f4 0x142bcca30
namespace ns_atexit_DoNotInterruptSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DoNotInterruptSC;
void BSFixedString_dtor(void *object);

void atexit_DoNotInterruptSC() { BSFixedString_dtor(&DoNotInterruptSC); }
}   // namespace ns_atexit_DoNotInterruptSC

// @f4 0x142bcca40
namespace ns_atexit_UserEvents_QDown_DownStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QDown_DownStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QDown_DownStr() { BSFixedString_dtor(&UserEvents_QDown_DownStr); }
}   // namespace ns_atexit_UserEvents_QDown_DownStr

// @f4 0x142bcca50
namespace ns_atexit_LooksMenuUtils_FaceRegionPickMask {
struct ArrayObject
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t unk14;
};

extern ArrayObject DoNotInterruptSC;

void BSTArray_unsigned_char_BSTArrayHeapAllocator_DestructItems(ArrayObject* object, uint32_t flags, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

void atexit_LooksMenuUtils_FaceRegionPickMask()
{
    ArrayObject* object = &DoNotInterruptSC;
    int i = 1;
    do
    {
        --object;
        if (object->allocator.data != 0)
        {
            BSTArray_unsigned_char_BSTArrayHeapAllocator_DestructItems(object, 0, object->base.size);
            object->allocator.Deallocate();
            object->base.size = 0;
        }
        BSTArrayBase_dtor(&object->base);
        BSTArrayHeapAllocator_dtor(&object->allocator);
        --i;
    } while (i >= 0);
}
}   // namespace ns_atexit_LooksMenuUtils_FaceRegionPickMask

// @f4 0x142bccac0
namespace ns_atexit_UserEvents_QKeyDown_KeyDownStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QKeyDown_KeyDownStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QKeyDown_KeyDownStr() { BSFixedString_dtor(&UserEvents_QKeyDown_KeyDownStr); }
}   // namespace ns_atexit_UserEvents_QKeyDown_KeyDownStr

// @f4 0x142bccad0
namespace ns_atexit_UserEvents_QKeyLeft_KeyLeftStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QKeyLeft_KeyLeftStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QKeyLeft_KeyLeftStr() { BSFixedString_dtor(&UserEvents_QKeyLeft_KeyLeftStr); }
}   // namespace ns_atexit_UserEvents_QKeyLeft_KeyLeftStr

// @f4 0x142bccae0
namespace ns_atexit_UserEvents_QKeyRight_KeyRightStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QKeyRight_KeyRightStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QKeyRight_KeyRightStr() { BSFixedString_dtor(&UserEvents_QKeyRight_KeyRightStr); }
}   // namespace ns_atexit_UserEvents_QKeyRight_KeyRightStr

// @f4 0x142bccaf0
namespace ns_atexit_UserEvents_QKeyUp_KeyUpStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QKeyUp_KeyUpStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QKeyUp_KeyUpStr() { BSFixedString_dtor(&UserEvents_QKeyUp_KeyUpStr); }
}   // namespace ns_atexit_UserEvents_QKeyUp_KeyUpStr

// @f4 0x142bccb00
namespace ns_atexit_UserEvents_QLeft_LeftStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QLeft_LeftStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QLeft_LeftStr() { BSFixedString_dtor(&UserEvents_QLeft_LeftStr); }
}   // namespace ns_atexit_UserEvents_QLeft_LeftStr

// @f4 0x142bccb10
namespace ns_atexit_UserEvents_QRight_RightStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QRight_RightStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QRight_RightStr() { BSFixedString_dtor(&UserEvents_QRight_RightStr); }
}   // namespace ns_atexit_UserEvents_QRight_RightStr

// @f4 0x142bccb20
namespace ns_atexit_UserEvents_QUp_UpStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QUp_UpStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QUp_UpStr() { BSFixedString_dtor(&UserEvents_QUp_UpStr); }
}   // namespace ns_atexit_UserEvents_QUp_UpStr

// @f4 0x142bccfb0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_LooksMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_LooksMenu;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_LooksMenu() { BSFixedString_dtor(&sBaseObjectNameC_LooksMenu); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_LooksMenu

// @f4 0x142bccfc0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_LooksMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_LooksMenu;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_LooksMenu() { BSFixedString_dtor(&sEmptyStateNameC_LooksMenu); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_LooksMenu

// @f4 0x142bcd050
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_LooksMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_LooksMenu;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_LooksMenu() { BSFixedString_dtor(&sSelfVarNameC_LooksMenu); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_LooksMenu

// @f4 0x142bcd060
namespace ns_atexit_BSScript_Constants_sStateVarNameC_LooksMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_LooksMenu;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_LooksMenu() { BSFixedString_dtor(&sStateVarNameC_LooksMenu); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_LooksMenu

// @f4 0x142bcd070
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_LooksMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_LooksMenu;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_LooksMenu() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_LooksMenu); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_LooksMenu

// @f4 0x142bcd080
namespace ns_atexit_strLookAtGainC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strLookAtGainC;
void BSFixedString_dtor(void *object);

void atexit_strLookAtGainC() { BSFixedString_dtor(&strLookAtGainC); }
}   // namespace ns_atexit_strLookAtGainC
