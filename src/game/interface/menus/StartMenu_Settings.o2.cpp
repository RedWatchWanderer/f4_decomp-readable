// Functions of game/interface/menus/StartMenu_Settings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x140bc10d0
namespace ns_lambda_3917b636_operator_call_StartMenu_Settings {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_StartMenu_Settings(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_StartMenu_Settings

// @f4 0x140bc1120
namespace ns_lambda_4b841932_operator_call_StartMenu_Settings {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_StartMenu_Settings(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_StartMenu_Settings

// @f4 0x140bc41e0
namespace ns_lambda_88faa18a_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_88faa18a_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation((char*)BSTSingletonSDMBase_pinstanceS_2 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_88faa18a_operator_call

// @f4 0x140bc4260
namespace ns_lambda_75af4ba4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_75af4ba4_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_75af4ba4_operator_call

// @f4 0x140bc42f0
namespace ns_lambda_b1befb81_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_b1befb81_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_b1befb81_operator_call

// @f4 0x140bc4310
namespace ns_lambda_b1befb81_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_b1befb81_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, sink);
    return true;
}
}   // namespace ns_lambda_b1befb81_helper_func_cdecl

// @f4 0x140bc4360
namespace ns_lambda_2ded6589_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2ded6589_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_2ded6589_operator_call

// @f4 0x140bc43b0
namespace ns_lambda_2ded6589_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2ded6589_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_2ded6589_helper_func_cdecl

// @f4 0x140bc4430
namespace ns_TESDataHandler_ForEachFormOfType_nsStartMenu_Settings_MarkAsShownFunctor {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int nsStartMenu_Settings_MarkAsShownFunctor_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_nsStartMenu_Settings_MarkAsShownFunctor(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && nsStartMenu_Settings_MarkAsShownFunctor_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_nsStartMenu_Settings_MarkAsShownFunctor

// @f4 0x142a8afa0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_Settings {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_Settings();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_Settings() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_Settings);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_Settings

// @f4 0x142a8afd0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_StartMenu_Settings {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_StartMenu_Settings()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_StartMenu_Settings

// @f4 0x142a8afe0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_StartMenu_Settings {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_StartMenu_Settings

// @f4 0x142a8b030
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings();

void init_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings

// @f4 0x142a8b040
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings_2();

void init_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings_2

// @f4 0x142a8b050
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings_3();

void init_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings_3

// @f4 0x142a8b060
namespace ns_init_DEG_15_StartMenu_Settings {
extern float DEG_1_StartMenu_Settings;
extern float DEG_15_StartMenu_Settings;

// Derives one global setting from another at startup.
void init_DEG_15_StartMenu_Settings()
{
    DEG_15_StartMenu_Settings = DEG_1_StartMenu_Settings * 15.0f;
}
}   // namespace ns_init_DEG_15_StartMenu_Settings

// @f4 0x142a8b080
namespace ns_init_DEG_1_StartMenu_Settings {
extern float DEG_TO_RAD_StartMenu_Settings;
extern float DEG_1_StartMenu_Settings;

void init_DEG_1_StartMenu_Settings()
{
    DEG_1_StartMenu_Settings = DEG_TO_RAD_StartMenu_Settings;
}
}   // namespace ns_init_DEG_1_StartMenu_Settings

// @f4 0x142a8b0a0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_StartMenu_Settings {
extern unsigned char EmptyIdentifierSC_StartMenu_Settings[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_StartMenu_Settings()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_StartMenu_Settings, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_StartMenu_Settings

// @f4 0x142a8b0b0
namespace ns_init_bCrosshairEnabled {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting bCrosshairEnabled_2;   // INIPrefSetting "bCrosshairEnabled"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_bCrosshairEnabled();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bCrosshairEnabled": registers it with the INIPrefSettingCollection.
// src: STRING "bCrosshairEnabled" (the key of the setting at bCrosshairEnabled_2)
void InitINIPrefSetting_bCrosshairEnabled()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&bCrosshairEnabled_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bCrosshairEnabled);
}
}   // namespace ns_init_bCrosshairEnabled

// @f4 0x142a8b490
namespace ns_init_bhkConvert_fBS2HkScaleSC_StartMenu_Settings {
extern float fHk2BSScaleSC_StartMenu_Settings;
extern float fBS2HkScaleSC_StartMenu_Settings;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_StartMenu_Settings()
{
    fBS2HkScaleSC_StartMenu_Settings = 1.0f / fHk2BSScaleSC_StartMenu_Settings;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_StartMenu_Settings

// @f4 0x142a8b7c0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_StartMenu_Settings {
extern float DEG_15_StartMenu_Settings;
extern float fMaxAngleToConsiderForwardC_StartMenu_Settings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_StartMenu_Settings()
{
    fMaxAngleToConsiderForwardC_StartMenu_Settings = DEG_15_StartMenu_Settings;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_StartMenu_Settings

// @f4 0x142a8ba80
namespace ns_init_Movement_Constants_fSmallAngleS_StartMenu_Settings {
extern float DEG_1_StartMenu_Settings;
extern float fSmallAngleS_StartMenu_Settings;

void init_Movement_Constants_fSmallAngleS_StartMenu_Settings()
{
    fSmallAngleS_StartMenu_Settings = DEG_1_StartMenu_Settings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_StartMenu_Settings

// @f4 0x142a8baa0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_StartMenu_Settings {
extern float DEG_1_StartMenu_Settings;
extern float fSmallAngleSpeedS_StartMenu_Settings;

void init_Movement_Constants_fSmallAngleSpeedS_StartMenu_Settings()
{
    fSmallAngleSpeedS_StartMenu_Settings = DEG_1_StartMenu_Settings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_StartMenu_Settings

// @f4 0x142a8bba0
namespace ns_init_bhkConvert_vBS2HkScaleSC_StartMenu_Settings {
extern float fBS2HkScaleSC_StartMenu_Settings;
extern float vBS2HkScaleSC_StartMenu_Settings;
extern float vBS2HkScaleSC_m128_f32_1_StartMenu_Settings;
extern float vBS2HkScaleSC_m128_f32_2_StartMenu_Settings;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_StartMenu_Settings()
{
    vBS2HkScaleSC_StartMenu_Settings = fBS2HkScaleSC_StartMenu_Settings;
    vBS2HkScaleSC_m128_f32_1_StartMenu_Settings = fBS2HkScaleSC_StartMenu_Settings;
    vBS2HkScaleSC_m128_f32_2_StartMenu_Settings = fBS2HkScaleSC_StartMenu_Settings;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_StartMenu_Settings

// @f4 0x142a8bbd0
namespace ns_init_bhkConvert_vHk2BSScaleSC_StartMenu_Settings {
extern float fHk2BSScaleSC_StartMenu_Settings;
extern float vHk2BSScaleSC_StartMenu_Settings;
extern float vHk2BSScaleSC_m128_f32_1_StartMenu_Settings;
extern float vHk2BSScaleSC_m128_f32_2_StartMenu_Settings;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_StartMenu_Settings()
{
    vHk2BSScaleSC_StartMenu_Settings = fHk2BSScaleSC_StartMenu_Settings;
    vHk2BSScaleSC_m128_f32_1_StartMenu_Settings = fHk2BSScaleSC_StartMenu_Settings;
    vHk2BSScaleSC_m128_f32_2_StartMenu_Settings = fHk2BSScaleSC_StartMenu_Settings;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_StartMenu_Settings

// @f4 0x142bd03e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_Settings {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_Settings()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_Settings

// @f4 0x142bd0440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings

// @f4 0x142bd0450
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings_2

// @f4 0x142bd0460
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_StartMenu_Settings_3

// @f4 0x142bd0470
namespace ns_atexit_bCrosshairEnabled {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "bCrosshairEnabled" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *bCrosshairEnabled_2;

void SettingDestructor_bCrosshairEnabled()
{
    bCrosshairEnabled_2 = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&bCrosshairEnabled_2);

    Setting_dtor(&bCrosshairEnabled_2);
}
}   // namespace ns_atexit_bCrosshairEnabled

// @f4 0x142bd0770
namespace ns_atexit_fHUDOpacity {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "fHUDOpacity" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fHUDOpacity_2;

void SettingDestructor_fHUDOpacity()
{
    fHUDOpacity_2 = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&fHUDOpacity_2);

    Setting_dtor(&fHUDOpacity_2);
}
}   // namespace ns_atexit_fHUDOpacity
