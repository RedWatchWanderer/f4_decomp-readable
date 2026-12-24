// Functions of game/interface/hud/HUDMeterBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x140a4e2c0
namespace ns_HUDMeterBase_ctor {
class GFxObjectInterface;

class GFxValue {
public:
    GFxValue() throw() {}
    ~GFxValue() throw();
    GFxValue& Storage() throw() { return *this; }

private:
    GFxObjectInterface* interface;
    uint32_t type;
    bool IsManaged() const { return (type >> 6) & 1; }
    void* object;
};

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(GFxObjectInterface*, GFxValue*, void*) throw();

inline GFxValue::~GFxValue() throw() {
    if (IsManaged())
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(interface, this, object);
}

GFxValue* BSGFxObject_GetMember(GFxValue*, GFxValue&, const char*) throw();

class __declspec(novtable) BSGFxDisplayObject {
public:
    virtual void UpdateDisplay() = 0;
protected:
    GFxValue value;
    unsigned char displayState[0x30];
};

struct ApplyColorUpdateEvent;

template <class Event>
class __declspec(novtable) BSTEventSink {
public:
    virtual void ProcessEvent() = 0;
};

class BSGFxShaderFXTarget_ctor_Scaleform_Value_;

struct DisplayChildren {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(BSGFxShaderFXTarget_ctor_Scaleform_Value_* display) throw() {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(display));
        BSGFxShaderFXTarget_ctor_Scaleform_Value_** data =
            static_cast<BSGFxShaderFXTarget_ctor_Scaleform_Value_**>(allocator.data);
        BSGFxShaderFXTarget_ctor_Scaleform_Value_** slot = data + index;
        if (slot)
            *slot = display;
    }
};

class __declspec(novtable) BSGFxShaderFXTarget_ctor_Scaleform_Value_
    : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    BSGFxShaderFXTarget_ctor_Scaleform_Value_(const GFxValue&) throw();

    virtual void UpdateDisplay();
    virtual void ProcessEvent();

protected:
    unsigned char effects[0x38];
    DisplayChildren children;
    void* effectOwner;
};

// src: RTTI at the base-class construction helper.
class __declspec(novtable) HUDComponentBase_ctor_
    : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    HUDComponentBase_ctor_(const GFxValue& parent, void* context, void* options) throw();
    virtual void UpdateDisplay();
    virtual void ProcessEvent();

protected:
    unsigned char effects[0x38];
    DisplayChildren children;
    unsigned char componentState[0x50];
};

typedef BSGFxShaderFXTarget_ctor_Scaleform_Value_ DisplayTarget;

void BSGFxObject_AcquireOptionalMember_BSGFxShaderFXTarget(GFxValue*, DisplayTarget**, const char*) throw();

// src: named primary and ApplyColorUpdateEvent vtables, and the meter child names.
class HUDMeterBase : public HUDComponentBase_ctor_ {
public:
    HUDMeterBase(const GFxValue& parent, void* context, void* options) throw();
    virtual void UpdateDisplay();
    virtual void ProcessEvent();

private:
    DisplayTarget label;
    DisplayTarget meterBar;
    DisplayTarget bracket;
    DisplayTarget* optionalClip;
    void* optionalState;
    bool initialized;
};

HUDMeterBase::HUDMeterBase(const GFxValue& parent, void* context, void* options) throw()
    : HUDComponentBase_ctor_(parent, context, options),
      label(*BSGFxObject_GetMember(&value, GFxValue().Storage(), "DisplayText_tf")),
      meterBar(*BSGFxObject_GetMember(&value, GFxValue().Storage(), "MeterBar_mc")),
      bracket(*BSGFxObject_GetMember(&value, GFxValue().Storage(), "Bracket_mc"))
{
    BSGFxObject_AcquireOptionalMember_BSGFxShaderFXTarget(&value, &optionalClip, "Optional_mc");
    initialized = false;
    children.Add(&label);
    children.Add(&meterBar);
    children.Add(&bracket);
    DisplayTarget* clip = optionalClip;
    if (clip)
        children.Add(clip);
}
}   // namespace ns_HUDMeterBase_ctor

// @f4 0x140a4e4f0
namespace ns_HUDMeterBase_SetMeterPercent {
struct Object;

struct Member1b0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x1b0];
	Member1b0_Object k1b0;
};

extern char str_Percent[];
void BSGFxObject_SetMemberFloat(void*, void*, float);

void HUDMeterBase_SetMeterPercent(Object* apThis, float afArg1)
{
	BSGFxObject_SetMemberFloat(&apThis->k1b0, str_Percent, afArg1 * 0.01f);
}
}   // namespace ns_HUDMeterBase_SetMeterPercent

// @f4 0x140a4e520
namespace ns_HUDMeterBase_SetBackgroundPercent {
void BSGFxObject_SetMemberFloat(void* target, const char* name, float value);  // sets a named number on the target

// src: reasoned name. An object with an optional display holder at +0x308 (its target at +8).
struct PercentDisplayOwner {
    char unk000[0x308];
    char* display;  // 308
};

// src: reasoned name. Shows the percentage as a fraction on the display's "Percent" member, if there is a display.
void HUDMeterBase_SetBackgroundPercent(PercentDisplayOwner* owner, float percent)
{
    char* display = owner->display;
    if (display) {
        BSGFxObject_SetMemberFloat(display + 8, "Percent", percent * 0.01f);
    }
}
}   // namespace ns_HUDMeterBase_SetBackgroundPercent

// @f4 0x140a4e600
namespace ns_HUDMeterBase_SetMeterFlashing {
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x1a8];
    void* part;  // 1a8
};

extern char str_Flashing[];  // the setting used when enabling

void BSGFxDisplayObject_GotoAndPlay(void* part, void* setting);  // enables
void BSGFxDisplayObject_GotoAndStopI(void* part, uint32_t value);  // disables

// src: reasoned name. Enables the part at +0x1a8 with str_Flashing, or disables it.
void HUDMeterBase_SetMeterFlashing(Record* record, bool enable)
{
    if (enable) {
        BSGFxDisplayObject_GotoAndPlay(&record->part, str_Flashing);
    } else {
        BSGFxDisplayObject_GotoAndStopI(&record->part, 1);
    }
}
}   // namespace ns_HUDMeterBase_SetMeterFlashing

// @f4 0x140a4e630
namespace ns_HUDMeter_ctor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0x2c8];
	unsigned int u320;
	unsigned int u324;
	char pad328[0x4];
	unsigned char u32c;
};

extern unsigned int iHUDElementDisplayTime_uValue_str;
extern void* HUDMeter_vftable_BSGFxDisplayObject[];
extern void* HUDMeter_vftable_BSTEventSink[];
void HUDMeterBase_ctor();

Object* HUDMeter_ctor(Object* apThis)
{
	HUDMeterBase_ctor();
	apThis->pVtable = HUDMeter_vftable_BSGFxDisplayObject;
	apThis->u320 = 0x42c80000;
	apThis->pVtable50 = HUDMeter_vftable_BSTEventSink;
	unsigned int v0 = iHUDElementDisplayTime_uValue_str;
	apThis->u32c = 0;
	apThis->u324 = v0;
	return apThis;
}
}   // namespace ns_HUDMeter_ctor

// @f4 0x140a4e6f0
namespace ns_HUDMeter_CalculatePercent {
extern float real_42c80000;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float HUDMeter_CalculatePercent()
{
    return real_42c80000;
}
}   // namespace ns_HUDMeter_CalculatePercent

// @f4 0x140a4e700
namespace ns_HUDMeter_UpdateDisplayObject {
// src: reasoned name. An object whose virtual at slot 9 (+0x48) takes its mode byte at +0x32c.
class ModedObject {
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
    virtual void ApplyMode(uint8_t mode);  // slot 9

    void HUDComponentBase_UpdateDisplayObject();  // finishes the update
    void HUDMeter_UpdateDisplayObject();

    char unk008[0x32c - 8];
    uint8_t mode;  // 32c
};

// Applies the current mode, then finishes the update.
void ModedObject::HUDMeter_UpdateDisplayObject()
{
    ApplyMode(mode);
    HUDComponentBase_UpdateDisplayObject();
}
}   // namespace ns_HUDMeter_UpdateDisplayObject

// @f4 0x140a4e730
namespace ns_HUDMeter_ProcessHUDMessage {
struct CriticalMeterEvent {
    char unknown0[0x18];
    const void* source;
    char unknown1[0x1c];
    unsigned char state;
    char unknown2[3];
    unsigned meterId;
};

extern const void* HUDCRC32_HDT_SET_FORCE_SHOW_METER;

struct HUDCriticalMeter {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void SetState(unsigned char state);

    char unknown[0x320];
    unsigned meterId;

    bool HUDMeter_ProcessHUDMessage(const CriticalMeterEvent& event);
};

bool HUDCriticalMeter::HUDMeter_ProcessHUDMessage(const CriticalMeterEvent& event)
{
    if (event.source != HUDCRC32_HDT_SET_FORCE_SHOW_METER || event.meterId != meterId) {
        return false;
    }
    SetState(event.state);
    return true;
}
}   // namespace ns_HUDMeter_ProcessHUDMessage

// @f4 0x140a4e780
namespace ns_HUDMeterBase_lambda_c2edd99e_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDMeterBase_lambda_c2edd99e_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_HUDMeterBase_lambda_c2edd99e_operator_call

// @f4 0x140a4e800
namespace ns_HUDMeterBase_lambda_53bcbba0_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDMeterBase_lambda_53bcbba0_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_HUDMeterBase_lambda_53bcbba0_operator_call

// @f4 0x140a4e890
namespace ns_HUDMeterBase_lambda_8cb48fd3_operator_call {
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
bool HUDMeterBase_lambda_8cb48fd3_operator_call(void* context, Entry** item)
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
}   // namespace ns_HUDMeterBase_lambda_8cb48fd3_operator_call

// @f4 0x140a4e8e0
namespace ns_HUDMeterBase_lambda_8cb48fd3_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDMeterBase_lambda_8cb48fd3_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_HUDMeterBase_lambda_8cb48fd3_helper_func_cdecl

// @f4 0x140a4e960
namespace ns_HUDMeterBase_lambda_9a8e58ae_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDMeterBase_lambda_9a8e58ae_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_HUDMeterBase_lambda_9a8e58ae_operator_call

// @f4 0x140a4e980
namespace ns_HUDMeterBase_lambda_9a8e58ae_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDMeterBase_lambda_9a8e58ae_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}
}   // namespace ns_HUDMeterBase_lambda_9a8e58ae_helper_func_cdecl

// @f4 0x140a4eb30
namespace ns_std_unique_ptr_operator_assign_BSGFxShaderFXTarget_unique_ptr {
struct Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct Ptr {
    Base* p;

    // src: reasoned name
    Ptr* __fastcall MoveAssign(Ptr* rhs);
};

Ptr* __fastcall Ptr::MoveAssign(Ptr* rhs) {
    if (this != rhs) {
        Base* np = rhs->p;
        rhs->p = 0;
        Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}
}   // namespace ns_std_unique_ptr_operator_assign_BSGFxShaderFXTarget_unique_ptr

// @f4 0x140a4ebb0
namespace ns_HUDMeter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDMeterBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDMeter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDMeterBase_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDMeter_scalar_deleting_dtor

// @f4 0x140a4ec10
namespace ns_HUDMeterBase_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDMeterBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDMeterBase_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDMeterBase_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDMeterBase_scalar_deleting_dtor

// @f4 0x140a4ec70
namespace ns_BSTOptional_BSFixedStringCS_Create_HUDMeterBase {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalPlacedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedStringCS_ctor_2(OptionalPlacedF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void BSTOptional_BSFixedStringCS_Create_HUDMeterBase(OptionalPlacedF8* optional)
{
    if (optional) {
        BSFixedStringCS_ctor_2(optional);
    }
    optional->present = true;
}
}   // namespace ns_BSTOptional_BSFixedStringCS_Create_HUDMeterBase

// @f4 0x140a4ecf0
namespace ns_BSTOptional_BSFixedStringCS_SetValue_HUDMeterBase {
// src: reasoned name. An optional value with its flag at +0x8.
struct OptionalAssignedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedStringCS_operator_assign(OptionalAssignedF8* optional, const void* value);  // assigns over the held value
void BSFixedStringCS_ctor_2(OptionalAssignedF8* optional, const void* value);  // constructs the value in place

// src: reasoned name (one instance of an optional assignment template). Assigns over the held value, or
// constructs it and marks it held when the optional is empty.
void BSTOptional_BSFixedStringCS_SetValue_HUDMeterBase(OptionalAssignedF8* optional, const void* value)
{
    if (optional->present) {
        BSFixedStringCS_operator_assign(optional, value);
    } else {
        BSFixedStringCS_ctor_2(optional, value);
        optional->present = true;
    }
}
}   // namespace ns_BSTOptional_BSFixedStringCS_SetValue_HUDMeterBase

// @f4 0x140a4ed20
namespace ns_BSTOptional_BSFixedStringCS_SetValueIfDifferent {
struct Object
{
    void* value;
    uint8_t flag;
};

void BSFixedStringCS_operator_assign(Object* object);
void BSFixedStringCS_ctor_2(Object* object);

bool BSTOptional_BSFixedStringCS_SetValueIfDifferent(Object* object, Object* source)
{
    uint8_t flag = object->flag;
    int matches = flag != 0 && object->value == source->value;
    bool changed = !static_cast<uint8_t>(matches);
    if (changed)
    {
        if (flag != 0)
            BSFixedStringCS_operator_assign(object);
        else
        {
            BSFixedStringCS_ctor_2(object);
            object->flag = 1;
        }
    }
    return changed;
}
}   // namespace ns_BSTOptional_BSFixedStringCS_SetValueIfDifferent

// @f4 0x140a4eda0
namespace ns_std_unique_ptr_reset_BSGFxShaderFXTarget {
// src: reasoned name. An object owned through the holder (virtual destructor in slot 0).
class ResetOwnedObject {
public:
    virtual ~ResetOwnedObject();
};

// src: reasoned name. A holder owning one object.
struct ResetOwningHolder {
    ResetOwnedObject* object;  // 00
};

// src: reasoned name (an owning pointer's reset, one instance of the template, written out as a free function).
// Deletes the old object and takes the new one unless they are the same.
void std_unique_ptr_reset_BSGFxShaderFXTarget(ResetOwningHolder* holder, ResetOwnedObject* object)
{
    ResetOwnedObject* old = holder->object;
    if (object != old) {
        delete old;
        holder->object = object;
    }
}
}   // namespace ns_std_unique_ptr_reset_BSGFxShaderFXTarget

// @f4 0x142a7adf0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMeterBase {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMeterBase();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMeterBase() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMeterBase);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMeterBase

// @f4 0x142a7ae20
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDMeterBase {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDMeterBase()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDMeterBase

// @f4 0x142a7ae30
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_HUDMeterBase {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_HUDMeterBase

// @f4 0x142a7ae80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMeterBase {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMeterBase;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMeterBase()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMeterBase);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMeterBase

// @f4 0x142a7ae90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMeterBase {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMeterBase;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMeterBase()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMeterBase);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMeterBase

// @f4 0x142a7aea0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HUDMeterBase {
extern unsigned char EmptyIdentifierSC_HUDMeterBase[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDMeterBase()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDMeterBase, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HUDMeterBase

// @f4 0x142bc96e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMeterBase {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMeterBase

// @f4 0x142bc9740
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMeterBase {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMeterBase()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMeterBase

// @f4 0x142bc9750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMeterBase {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMeterBase()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMeterBase
