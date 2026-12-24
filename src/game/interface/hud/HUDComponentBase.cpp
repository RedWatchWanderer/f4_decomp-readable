// Functions of game/interface/hud/HUDComponentBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSTEventSink.h"
#include "Scaleform_GFx_Value.h"
#include <memory>
#include "MemoryManager.h"
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140a229d0
namespace ns_HUDComponentBase_lambda_3917b636_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDComponentBase_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDComponentBase_lambda_3917b636_operator_call

// @f4 0x140a22a20
namespace ns_HUDComponentBase_lambda_4b841932_operator_call {
struct Item
{
    uint8_t  unk00[0x0C];
    volatile uint32_t flags; // 0x0C, bits 28-30: state
};

struct Manager
{
    uint8_t unk000[0x100];
    uint8_t queue[1]; // 0x100
};

extern Manager* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* queue, Item* item);

struct Visitor
{
    bool HUDComponentBase_lambda_4b841932_operator_call(Item* const& item);
};

// Queues items in state 1 or 2; always asks to continue.
bool Visitor::HUDComponentBase_lambda_4b841932_operator_call(Item* const& item)
{
    Item* current = item;
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t state = current->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->queue, current);
        current->flags; // read again and dropped in the original
    }
    return true;
}
}   // namespace ns_HUDComponentBase_lambda_4b841932_operator_call

// @f4 0x140a22c10
namespace ns_HUDComponentBase_UpdateHUDMode {
struct MeterControl {
    char unknown[0x24];
};

struct HUDActionPointMeter;

struct MeterUpdate_BSGFxDisplayObjectScopedUpdate_dtor {
    char unknown[0x1c8];

    ~MeterUpdate_BSGFxDisplayObjectScopedUpdate_dtor() throw();
    void BSGFxDisplayObjectScopedUpdate_SetAlpha(float percentage) throw();
};

void HUDModes_OnHUDModesChanged(MeterControl* control);
MeterUpdate_BSGFxDisplayObjectScopedUpdate_dtor* BSGFxDisplayObjectScopedUpdate_ctor(MeterUpdate_BSGFxDisplayObjectScopedUpdate_dtor* update,
                                       HUDActionPointMeter* meter) throw();

struct HUDActionPointMeter {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual uint8_t ReadMeterState();

    char unknown[0xc0];
    MeterControl control;
    uint32_t displayState;

    void HUDComponentBase_UpdateHUDMode();
};

void HUDActionPointMeter::HUDComponentBase_UpdateHUDMode()
{
    HUDModes_OnHUDModesChanged(&control);
    const uint8_t state = ReadMeterState();
    const float percentage = state ? 100.0f : 0.0f;
    {
        MeterUpdate_BSGFxDisplayObjectScopedUpdate_dtor update;
        BSGFxDisplayObjectScopedUpdate_ctor(&update, this)->BSGFxDisplayObjectScopedUpdate_SetAlpha(percentage);
    }
    displayState = state == 0;
}
}   // namespace ns_HUDComponentBase_UpdateHUDMode

// @f4 0x140a22ca0
namespace ns_HUDComponentBase_SetColor {
// src: reasoned name. An object with a byte at +0xf2.
struct ByteAtf2 {
    char unk00[0xf2];
    uint8_t value;  // f2
};

void BSGFxShaderFXTarget_SetToHUDColor(ByteAtf2* object, uint8_t value);  // takes the object and the byte

// src: reasoned name (one instance of a forwarding template). Calls 0x1420f1d40 with the object and its byte at +0xf2.
void HUDComponentBase_SetColor(ByteAtf2* object)
{
    BSGFxShaderFXTarget_SetToHUDColor(object, object->value);
}
}   // namespace ns_HUDComponentBase_SetColor

// @f4 0x140a22cc0
namespace ns_HUDComponentBase_EnableWidgetDisplay {
// src: reasoned name. An object with a flag at +0xf1 and one at +0xc0.
struct TwoFlags_f1_c0 {
    char unk00[0xc0];
    bool second;  // c0
    char unkc1[0x30];
    bool first;   // f1
};

// src: reasoned name (one instance of a template). Sets the flag at +0xf1 to 1 and clears the one at +0xc0.
void HUDComponentBase_EnableWidgetDisplay(TwoFlags_f1_c0* object)
{
    object->first = true;
    object->second = false;
}
}   // namespace ns_HUDComponentBase_EnableWidgetDisplay

// @f4 0x140a22ce0
namespace ns_HUDComponentBase_DisableWidgetDisplay {
// src: reasoned name. An object with a flag at +0xf1 and one at +0xc0.
struct TwoFlags_f1_c0 {
    char unk00[0xc0];
    bool second;  // c0
    char unkc1[0x30];
    bool first;   // f1
};

// src: reasoned name (one instance of a template). Sets the flag at +0xf1 to 0 and clears the one at +0xc0.
void HUDComponentBase_DisableWidgetDisplay(TwoFlags_f1_c0* object)
{
    object->first = false;
    object->second = false;
}
}   // namespace ns_HUDComponentBase_DisableWidgetDisplay

// @f4 0x140a22d00
namespace ns_HUDComponentBase_EnableWidgetDisplayMS {
extern uint64_t appTimer_uiLastTime;  // the current time stamp

// src: reasoned name. A timer: start and end stamps at +0xb0/+0xb8, a running flag at +0xc0, a done flag at +0xf1.
struct StampTimer {
    char unk00[0xb0];
    uint64_t start;   // B0
    uint64_t end;     // B8
    bool running;     // C0
    char unkC1[0x30];
    bool done;        // F1
};

// src: reasoned name. Starts the timer for the duration from now.
void HUDComponentBase_EnableWidgetDisplayMS(StampTimer* timer, uint32_t duration)
{
    timer->done = false;
    timer->start = appTimer_uiLastTime;
    timer->end = appTimer_uiLastTime + duration;
    timer->running = true;
}
}   // namespace ns_HUDComponentBase_EnableWidgetDisplayMS

// @f4 0x140a22d40
namespace ns_HUDComponentBase_SetWidgetDisplayEnabled {
void HUDComponentBase_SetWidgetDisplayEnabled(int64_t argument1,char argument2)
{
  if (argument2 != '\0') {
    *(uint8_t *)(argument1 + 0xc0) = 0;
    *(uint8_t *)(argument1 + 0xf1) = 1;
    return;
  }
  *(uint8_t *)(argument1 + 0xc0) = 0;
  *(uint8_t *)(argument1 + 0xf1) = 0;
  return;
}
}   // namespace ns_HUDComponentBase_SetWidgetDisplayEnabled

// @f4 0x140a22d70
namespace ns_HUDComponentBase_IsWidgetDisplayEnabled {
extern uint64_t appTimer_uiLastTime;  // the current time stamp

// src: reasoned name. An entry with a deadline at +0xb8, a deadline-enabled flag at +0xc0 and a forced flag at
// +0xf1.
class TimedEntry {
public:
    bool HUDComponentBase_IsWidgetDisplayEnabled() const;

    char unk00[0xb8];
    uint64_t deadline;  // b8
    bool timed;         // c0
    char unkc1[0xf1 - 0xc1];
    bool forced;  // f1
};

// Whether the entry is still active: forced, or timed with its deadline not yet reached.
bool TimedEntry::HUDComponentBase_IsWidgetDisplayEnabled() const
{
    return forced || (timed && appTimer_uiLastTime < deadline);
}
}   // namespace ns_HUDComponentBase_IsWidgetDisplayEnabled

// @f4 0x140a22da0
namespace ns_HUDComponentBase_OnRegisterFlashElements {
// Stand-in for the unidentified class this flag setter belongs to;
// only the byte field at 0xF0 is known so far.
struct UnkA22DA0 {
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
    unsigned char unkF0;

    void HUDComponentBase_OnRegisterFlashElements();
};

// Sets the one-byte flag at 0xF0.
void UnkA22DA0::HUDComponentBase_OnRegisterFlashElements()
{
    unkF0 = 1;
}
}   // namespace ns_HUDComponentBase_OnRegisterFlashElements

// @f4 0x140a22db0
namespace ns_HUDComponentBase_CanBeVisible {
class HUDComponentBase;

struct HUDComponentBase_vtbl {
    void* unk00[8];
    bool (*CanShow)(HUDComponentBase* self);
};

// The player as the HUD asks it: slot 192 answers whether the HUD is hidden for the given reason.
class PlayerHUDState;
struct PlayerHUDState_vtbl {
    void* unk000[192];
    bool (*IsHUDHidden)(PlayerHUDState* self, int reason);
};
class PlayerHUDState {
public:
    PlayerHUDState_vtbl* vtbl;
};

extern PlayerHUDState* pPlayer_2;
extern uint64_t appTimer_uiLastTime;       // the frame counter the components' fade-in time is compared against

// A HUD element: always shown when forced, else only while its fade-in is pending.  src: F4SE 0.6.23 (GameMenus.h)
class HUDComponentBase {
public:
    HUDComponentBase_vtbl* vtbl;
    char unk08[0xb8 - 0x08];
    uint64_t showUntil;
    bool fading;
    char unkC1[0xf1 - 0xc1];
    bool forceVisible;

    bool Impl_IsVisible();
};

bool HUDComponentBase::Impl_IsVisible()
{
    if (forceVisible || (fading && appTimer_uiLastTime < showUntil)) {
        if (vtbl->CanShow(this) && !pPlayer_2->vtbl->IsHUDHidden(pPlayer_2, 0))
            return true;
    }
    return false;
}
}   // namespace ns_HUDComponentBase_CanBeVisible

// @f4 0x140a22e10
namespace ns_HUDComponentBase_IsValidHUDMode {
// src: reasoned name. An object with a uint8_t field at +0xe4.
struct FieldHolder_u8_e4 {
    char unk00[0xe4];
    uint8_t field;  // e4
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t HUDComponentBase_IsValidHUDMode(const FieldHolder_u8_e4* holder)
{
    return holder->field;
}
}   // namespace ns_HUDComponentBase_IsValidHUDMode

// @f4 0x140a22e20
namespace ns_HUDComponentBase_SetDisplayWarningColor {
struct Object
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void Update(); // slot 6

    void HUDComponentBase_SetDisplayWarningColor(bool value);

    uint8_t unk08[0xEA];
    bool    flag; // 0xF2
};

// Sets the flag and updates the object when it changes.
void Object::HUDComponentBase_SetDisplayWarningColor(bool value)
{
    if (flag != value)
    {
        flag = value;
        Update();
    }
}
}   // namespace ns_HUDComponentBase_SetDisplayWarningColor

// @f4 0x140a22e40
namespace ns_HUDComponentBase_lambda_0c82993f_ctor {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& HUDComponentBase_lambda_0c82993f_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::HUDComponentBase_lambda_0c82993f_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_HUDComponentBase_lambda_0c82993f_ctor

// @f4 0x140a22e50
namespace ns_HUDComponentBase_lambda_0c82993f_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDComponentBase_lambda_0c82993f_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDComponentBase_lambda_0c82993f_operator_call

// @f4 0x140a22ed0
namespace ns_HUDComponentBase_lambda_3961cbb6_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDComponentBase_lambda_3961cbb6_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDComponentBase_lambda_3961cbb6_operator_call

// @f4 0x140a22f60
namespace ns_HUDComponentBase_lambda_59c1e923_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDComponentBase_lambda_59c1e923_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_HUDComponentBase_lambda_59c1e923_operator_call

// @f4 0x140a22f80
namespace ns_HUDComponentBase_lambda_59c1e923_helper_func_cdecl {
struct ResourceRegistry;
struct ResourceHandle;

extern ResourceRegistry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
bool BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(ResourceRegistry* registry, const ResourceHandle& handle);

bool HUDComponentBase_lambda_59c1e923_helper_func_cdecl(const ResourceHandle& handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_HUDComponentBase_lambda_59c1e923_helper_func_cdecl

// @f4 0x140a22fd0
namespace ns_HUDComponentBase_lambda_6622243a_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDComponentBase_lambda_6622243a_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_HUDComponentBase_lambda_6622243a_operator_call

// @f4 0x140a23020
namespace ns_HUDComponentBase_lambda_6622243a_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDComponentBase_lambda_6622243a_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_HUDComponentBase_lambda_6622243a_helper_func_cdecl

// @f4 0x140a23090
namespace ns_HUDComponentBase_vector_deleting_dtor {
// src: RTTI, primary display object and color update sink
struct ApplyColorUpdateEvent;

class BSGFxDisplayObject
{
public:
    virtual ~BSGFxDisplayObject();

private:
    // src: reasoned from display object creation and child removal
    Scaleform::GFx::Value displayObject;
    Scaleform::GFx::Value parentObject;
    BSGFxDisplayObject* parent;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    virtual ~BSGFxShaderFXTarget();
};

// src: PC_PDB_2019 0x140a23090
class HUDComponentBase : public BSGFxShaderFXTarget
{
public:
    virtual ~HUDComponentBase();
};

// The virtual destructor also supplies the secondary color update sink entry.
HUDComponentBase::~HUDComponentBase()
{
}
}   // namespace ns_HUDComponentBase_vector_deleting_dtor

// @f4 0x140a230a0
namespace ns_HUDComponentBase_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDComponentBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDComponentBase_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDComponentBase_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDComponentBase_scalar_deleting_dtor

// @f4 0x142a78e20
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDComponentBase {
struct ReferenceObject;

struct ReferenceSlot {
    ReferenceObject* object;
    uint32_t handle;
    uint32_t nextFree;
};

extern ReferenceSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDComponentBase();
int atexit_atonexit(void (*cleanup)());

int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDComponentBase()
{
    int32_t remaining = 0x1fffff;
    ReferenceSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do {
        --remaining;
        slot->object = 0;
        ++slot;
    } while (remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDComponentBase);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDComponentBase

// @f4 0x142a78e50
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDComponentBase {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDComponentBase()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDComponentBase

// @f4 0x142a78e60
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_HUDComponentBase {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_HUDComponentBase

// @f4 0x142a78eb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDComponentBase {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDComponentBase;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDComponentBase()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDComponentBase);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDComponentBase

// @f4 0x142a78ec0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDComponentBase {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDComponentBase;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDComponentBase()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDComponentBase);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDComponentBase

// @f4 0x142a78ed0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDComponentBase {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDComponentBase;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDComponentBase()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDComponentBase);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDComponentBase

// @f4 0x142a78ee0
namespace ns_init_DEG_15_HUDComponentBase {
extern float DEG_1_HUDComponentBase;
extern float real_41700000;
extern float DEG_15_HUDComponentBase;

void init_DEG_15_HUDComponentBase()
{
	DEG_15_HUDComponentBase = real_41700000 * DEG_1_HUDComponentBase;
}
}   // namespace ns_init_DEG_15_HUDComponentBase

// @f4 0x142a78f00
namespace ns_init_DEG_1_HUDComponentBase {
extern float DEG_TO_RAD_HUDComponentBase;
extern float DEG_1_HUDComponentBase;

void init_DEG_1_HUDComponentBase()
{
    DEG_1_HUDComponentBase = DEG_TO_RAD_HUDComponentBase;
}
}   // namespace ns_init_DEG_1_HUDComponentBase

// @f4 0x142a78f20
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HUDComponentBase {
extern unsigned char EmptyIdentifierSC_HUDComponentBase[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDComponentBase()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDComponentBase, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HUDComponentBase

// @f4 0x142a78f30
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDComponentBase {
extern float fHk2BSScaleSC_HUDComponentBase;
extern float fBS2HkScaleSC_HUDComponentBase;

float init_bhkConvert_fBS2HkScaleSC_HUDComponentBase()
{
    fBS2HkScaleSC_HUDComponentBase = 1.0f / fHk2BSScaleSC_HUDComponentBase;
    return 1.0f / fHk2BSScaleSC_HUDComponentBase;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDComponentBase

// @f4 0x142a78fc0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDComponentBase {
extern float DEG_15_HUDComponentBase;
extern float fMaxAngleToConsiderForwardC_HUDComponentBase;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDComponentBase()
{
    fMaxAngleToConsiderForwardC_HUDComponentBase = DEG_15_HUDComponentBase;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDComponentBase

// @f4 0x142a78fe0
namespace ns_init_Movement_Constants_fSmallAngleS_HUDComponentBase {
extern float DEG_1_HUDComponentBase;
extern float fSmallAngleS_HUDComponentBase;

void init_Movement_Constants_fSmallAngleS_HUDComponentBase()
{
    fSmallAngleS_HUDComponentBase = DEG_1_HUDComponentBase;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDComponentBase

// @f4 0x142a79000
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDComponentBase {
extern float DEG_1_HUDComponentBase;
extern float fSmallAngleSpeedS_HUDComponentBase;

void init_Movement_Constants_fSmallAngleSpeedS_HUDComponentBase()
{
    fSmallAngleSpeedS_HUDComponentBase = DEG_1_HUDComponentBase;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDComponentBase

// @f4 0x142a79020
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDComponentBase {
extern float fBS2HkScaleSC_HUDComponentBase;
extern float vBS2HkScaleSC_HUDComponentBase;
extern float vBS2HkScaleSC_m128_f32_1_HUDComponentBase;
extern float vBS2HkScaleSC_m128_f32_2_HUDComponentBase;

void init_bhkConvert_vBS2HkScaleSC_HUDComponentBase()
{
	vBS2HkScaleSC_HUDComponentBase = fBS2HkScaleSC_HUDComponentBase;
	vBS2HkScaleSC_m128_f32_1_HUDComponentBase = fBS2HkScaleSC_HUDComponentBase;
	vBS2HkScaleSC_m128_f32_2_HUDComponentBase = fBS2HkScaleSC_HUDComponentBase;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDComponentBase

// @f4 0x142a79050
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDComponentBase {
extern float fHk2BSScaleSC_HUDComponentBase;
extern float vHk2BSScaleSC_HUDComponentBase;
extern float vHk2BSScaleSC_m128_f32_1_HUDComponentBase;
extern float vHk2BSScaleSC_m128_f32_2_HUDComponentBase;

void init_bhkConvert_vHk2BSScaleSC_HUDComponentBase()
{
	vHk2BSScaleSC_HUDComponentBase = fHk2BSScaleSC_HUDComponentBase;
	vHk2BSScaleSC_m128_f32_1_HUDComponentBase = fHk2BSScaleSC_HUDComponentBase;
	vHk2BSScaleSC_m128_f32_2_HUDComponentBase = fHk2BSScaleSC_HUDComponentBase;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDComponentBase

// @f4 0x142bc83d0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDComponentBase {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDComponentBase

// @f4 0x142bc8430
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDComponentBase {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDComponentBase()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDComponentBase

// @f4 0x142bc8440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDComponentBase {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDComponentBase()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDComponentBase

// @f4 0x142bc8450
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDComponentBase {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDComponentBase()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDComponentBase
