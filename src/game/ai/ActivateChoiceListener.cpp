// Functions of game/ai/ActivateChoiceListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <stdlib.h>
#include <math.h>
#include <new>
#include <string.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x1408327d0
namespace ns_ActivateChoiceListener_lambda_3917b636_operator_call {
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
bool ActivateChoiceListener_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ActivateChoiceListener_lambda_3917b636_operator_call

// @f4 0x140832820
namespace ns_ActivateChoiceListener_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActivateChoiceListener_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_ActivateChoiceListener_lambda_4b841932_operator_call

// @f4 0x140832d30
namespace ns_ActivateChoiceListener_lambda_e3ebcdff_operator_call {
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
bool ActivateChoiceListener_lambda_e3ebcdff_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ActivateChoiceListener_lambda_e3ebcdff_operator_call

// @f4 0x140832db0
namespace ns_ActivateChoiceListener_lambda_f48b7a1d_operator_call {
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
bool ActivateChoiceListener_lambda_f48b7a1d_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ActivateChoiceListener_lambda_f48b7a1d_operator_call

// @f4 0x140832e30
namespace ns_ActivateChoiceListener_lambda_049faf53_operator_call {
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
bool ActivateChoiceListener_lambda_049faf53_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_ActivateChoiceListener_lambda_049faf53_operator_call

// @f4 0x140832ec0
namespace ns_ActivateChoiceListener_lambda_c95b46e5_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActivateChoiceListener_lambda_c95b46e5_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_ActivateChoiceListener_lambda_c95b46e5_operator_call

// @f4 0x140832f10
namespace ns_ActivateChoiceListener_lambda_c95b46e5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActivateChoiceListener_lambda_c95b46e5_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_ActivateChoiceListener_lambda_c95b46e5_helper_func_cdecl

// @f4 0x140832f90
namespace ns_ActivateChoiceListener_lambda_6a70d508_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool ActivateChoiceListener_lambda_6a70d508_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_ActivateChoiceListener_lambda_6a70d508_operator_call

// @f4 0x140832fb0
namespace ns_ActivateChoiceListener_lambda_6a70d508_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool ActivateChoiceListener_lambda_6a70d508_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_ActivateChoiceListener_lambda_6a70d508_helper_func_cdecl

// @f4 0x140832fe0
namespace ns_ActivateChoiceListener_lambda_dda30439_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActivateChoiceListener_lambda_dda30439_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_ActivateChoiceListener_lambda_dda30439_operator_call

// @f4 0x140833030
namespace ns_ActivateChoiceListener_lambda_dda30439_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActivateChoiceListener_lambda_dda30439_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_ActivateChoiceListener_lambda_dda30439_helper_func_cdecl

// @f4 0x140833090
namespace ns_BSStrrchr_char_1_DynamicMemoryManagementPol {
// src: reasoned name (BSStringT<char, -1, DynamicMemoryManagementPol> layout). A string whose 16-bit length at
// +8 is 0xFFFF when it is too long to store and has to be counted.
struct CountedString16 {
    char* data;          // 00
    uint16_t length;     // 08
    uint16_t capacity;   // 0A
    uint32_t pad0C;      // 0C
};

// The string's length (counted when it does not fit the 16-bit field).
inline uint32_t LengthOf(const CountedString16* string)
{
    return string->length == 0xFFFF ? static_cast<uint32_t>(strlen(string->data)) : string->length;
}

// The text, or an empty string when nothing is allocated.
inline const char* TextOf(const CountedString16* string)
{
    return string->data ? string->data : "";
}

// src: reasoned name (BSStringT::rfind for one character). The index of the last occurrence of the character,
// or -1 when it does not occur.
size_t BSStrrchr_char_1_DynamicMemoryManagementPol(const CountedString16* string, char character)
{
    size_t found = static_cast<size_t>(-1);
    for (size_t i = static_cast<size_t>(LengthOf(string)) - 1; i < static_cast<size_t>(-1) && found == static_cast<size_t>(-1); --i) {
        if (TextOf(string)[i] == character) {
            found = i;
        }
    }
    return found;
}
}   // namespace ns_BSStrrchr_char_1_DynamicMemoryManagementPol

// @f4 0x140833100
namespace ns_BSTSmartPointer_operator_assign_ActivateChoiceListener {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_ActivateChoiceListener(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_ActivateChoiceListener(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_ActivateChoiceListener

// @f4 0x140833170
namespace ns_BSTArray_Clear_BGSEntryPointFunctionDataActivateChoice {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x18];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);

void BSTArray_Clear_BGSEntryPointFunctionDataActivateChoice(Object* object, bool notify)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        if (notify)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        }
        object->value = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSEntryPointFunctionDataActivateChoice

// @f4 0x142a6dee0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActivateChoiceListener {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActivateChoiceListener();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActivateChoiceListener() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActivateChoiceListener);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActivateChoiceListener

// @f4 0x142a6df10
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActivateChoiceListener {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActivateChoiceListener(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActivateChoiceListener

// @f4 0x142a6df20
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_ActivateChoiceListener {
struct Matrix34
{
    float entry[3][4];
};

extern Matrix34 Scaleform_Render_Matrix3x4_float_Identity;

// Sets Scaleform_Render_Matrix3x4_float_Identity to the identity rotation.
void init_Scaleform_Render_Matrix3x4_float_Identity_ActivateChoiceListener()
{
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 4; ++column)
            Scaleform_Render_Matrix3x4_float_Identity.entry[row][column] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_ActivateChoiceListener

// @f4 0x142a6df70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActivateChoiceListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActivateChoiceListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActivateChoiceListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActivateChoiceListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActivateChoiceListener

// @f4 0x142a6df80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActivateChoiceListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActivateChoiceListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActivateChoiceListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActivateChoiceListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActivateChoiceListener

// @f4 0x142a6df90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActivateChoiceListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActivateChoiceListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActivateChoiceListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActivateChoiceListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActivateChoiceListener

// @f4 0x142a6dfa0
namespace ns_init_DEG_15_ActivateChoiceListener {
extern float DEG_1_ActivateChoiceListener;
extern float DEG_15_ActivateChoiceListener;

// Derives one global setting from another at startup.
void init_DEG_15_ActivateChoiceListener()
{
    DEG_15_ActivateChoiceListener = DEG_1_ActivateChoiceListener * 15.0f;
}
}   // namespace ns_init_DEG_15_ActivateChoiceListener

// @f4 0x142a6dfc0
namespace ns_init_DEG_1_ActivateChoiceListener {
extern float DEG_TO_RAD_ActivateChoiceListener;
extern float DEG_1_ActivateChoiceListener;

void init_DEG_1_ActivateChoiceListener()
{
    DEG_1_ActivateChoiceListener = DEG_TO_RAD_ActivateChoiceListener;
}
}   // namespace ns_init_DEG_1_ActivateChoiceListener

// @f4 0x142a6dfe0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActivateChoiceListener {
extern unsigned char EmptyIdentifierSC_ActivateChoiceListener[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActivateChoiceListener()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ActivateChoiceListener, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActivateChoiceListener

// @f4 0x142a6dff0
namespace ns_init_bhkConvert_fBS2HkScaleSC_ActivateChoiceListener {
extern float fHk2BSScaleSC_ActivateChoiceListener;
extern float fBS2HkScaleSC_ActivateChoiceListener;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_ActivateChoiceListener()
{
    fBS2HkScaleSC_ActivateChoiceListener = 1.0f / fHk2BSScaleSC_ActivateChoiceListener;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ActivateChoiceListener

// @f4 0x142a6e010
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActivateChoiceListener {
extern float DEG_15_ActivateChoiceListener;
extern float fMaxAngleToConsiderForwardC_ActivateChoiceListener;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ActivateChoiceListener()
{
    fMaxAngleToConsiderForwardC_ActivateChoiceListener = DEG_15_ActivateChoiceListener;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActivateChoiceListener

// @f4 0x142a6e030
namespace ns_init_Movement_Constants_fSmallAngleS_ActivateChoiceListener {
extern float DEG_1_ActivateChoiceListener;
extern float fSmallAngleS_ActivateChoiceListener;

void init_Movement_Constants_fSmallAngleS_ActivateChoiceListener()
{
    fSmallAngleS_ActivateChoiceListener = DEG_1_ActivateChoiceListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ActivateChoiceListener

// @f4 0x142a6e050
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActivateChoiceListener {
extern float DEG_1_ActivateChoiceListener;
extern float fSmallAngleSpeedS_ActivateChoiceListener;

void init_Movement_Constants_fSmallAngleSpeedS_ActivateChoiceListener()
{
    fSmallAngleSpeedS_ActivateChoiceListener = DEG_1_ActivateChoiceListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActivateChoiceListener

// @f4 0x142a6e070
namespace ns_init_bhkConvert_vBS2HkScaleSC_ActivateChoiceListener {
extern float fBS2HkScaleSC_ActivateChoiceListener;
extern float vBS2HkScaleSC_ActivateChoiceListener;
extern float vBS2HkScaleSC_m128_f32_1_ActivateChoiceListener;
extern float vBS2HkScaleSC_m128_f32_2_ActivateChoiceListener;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_ActivateChoiceListener()
{
    vBS2HkScaleSC_ActivateChoiceListener = fBS2HkScaleSC_ActivateChoiceListener;
    vBS2HkScaleSC_m128_f32_1_ActivateChoiceListener = fBS2HkScaleSC_ActivateChoiceListener;
    vBS2HkScaleSC_m128_f32_2_ActivateChoiceListener = fBS2HkScaleSC_ActivateChoiceListener;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ActivateChoiceListener

// @f4 0x142a6e0a0
namespace ns_init_bhkConvert_vHk2BSScaleSC_ActivateChoiceListener {
extern float fHk2BSScaleSC_ActivateChoiceListener;
extern float vHk2BSScaleSC_ActivateChoiceListener;
extern float vHk2BSScaleSC_m128_f32_1_ActivateChoiceListener;
extern float vHk2BSScaleSC_m128_f32_2_ActivateChoiceListener;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_ActivateChoiceListener()
{
    vHk2BSScaleSC_ActivateChoiceListener = fHk2BSScaleSC_ActivateChoiceListener;
    vHk2BSScaleSC_m128_f32_1_ActivateChoiceListener = fHk2BSScaleSC_ActivateChoiceListener;
    vHk2BSScaleSC_m128_f32_2_ActivateChoiceListener = fHk2BSScaleSC_ActivateChoiceListener;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ActivateChoiceListener

// @f4 0x142bc34c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActivateChoiceListener {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActivateChoiceListener

// @f4 0x142bc3520
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActivateChoiceListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActivateChoiceListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActivateChoiceListener

// @f4 0x142bc3530
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActivateChoiceListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActivateChoiceListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActivateChoiceListener

// @f4 0x142bc3540
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActivateChoiceListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActivateChoiceListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActivateChoiceListener
