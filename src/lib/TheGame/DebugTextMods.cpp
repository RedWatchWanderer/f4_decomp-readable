// Functions of lib/TheGame/DebugTextMods in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1409e53f0
namespace ns_DebugTextMods_lambda_3917b636_operator_call {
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
bool DebugTextMods_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_DebugTextMods_lambda_3917b636_operator_call

// @f4 0x1409e5440
namespace ns_DebugTextMods_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DebugTextMods_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_DebugTextMods_lambda_4b841932_operator_call

// @f4 0x1409e54a0
namespace ns_DebugTextMods_lambda_41013dad_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t DebugTextMods_lambda_41013dad_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return 1;
}
}   // namespace ns_DebugTextMods_lambda_41013dad_operator_call

// @f4 0x1409e54d0
namespace ns_DebugTextMods_lambda_bd8106b1_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t DebugTextMods_lambda_bd8106b1_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return 1;
}
}   // namespace ns_DebugTextMods_lambda_bd8106b1_operator_call

// @f4 0x1409e5500
namespace ns_DebugTextMods_lambda_39d3af80_operator_call {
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
bool DebugTextMods_lambda_39d3af80_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_DebugTextMods_lambda_39d3af80_operator_call

// @f4 0x1409e5580
namespace ns_DebugTextMods_lambda_73cd7f61_operator_call {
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
bool DebugTextMods_lambda_73cd7f61_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_DebugTextMods_lambda_73cd7f61_operator_call

// @f4 0x1409e5600
namespace ns_DebugTextMods_lambda_c6d309c4_operator_call {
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
bool DebugTextMods_lambda_c6d309c4_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_DebugTextMods_lambda_c6d309c4_operator_call

// @f4 0x1409e56b0
namespace ns_DebugTextMods_lambda_32344c8a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DebugTextMods_lambda_32344c8a_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_DebugTextMods_lambda_32344c8a_operator_call

// @f4 0x1409e56d0
namespace ns_DebugTextMods_lambda_32344c8a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool DebugTextMods_lambda_32344c8a_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}
}   // namespace ns_DebugTextMods_lambda_32344c8a_helper_func_cdecl

// @f4 0x1409e5720
namespace ns_DebugTextMods_lambda_27227d83_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DebugTextMods_lambda_27227d83_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_DebugTextMods_lambda_27227d83_operator_call

// @f4 0x1409e5770
namespace ns_DebugTextMods_lambda_27227d83_helper_func_cdecl {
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
bool DebugTextMods_lambda_27227d83_helper_func_cdecl(ResourceEntry** entryPointer)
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
}   // namespace ns_DebugTextMods_lambda_27227d83_helper_func_cdecl

// @f4 0x1409e57d0
namespace ns_DebugTextMods_lambda_30ffdf90_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DebugTextMods_lambda_30ffdf90_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_DebugTextMods_lambda_30ffdf90_operator_call

// @f4 0x1409e5820
namespace ns_DebugTextMods_lambda_30ffdf90_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DebugTextMods_lambda_30ffdf90_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_DebugTextMods_lambda_30ffdf90_helper_func_cdecl

// @f4 0x1409e58a0
namespace ns_DebugTextMods_lambda_73eab10f_operator_call {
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
int DebugTextMods_lambda_73eab10f_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_DebugTextMods_lambda_73eab10f_operator_call

// @f4 0x1409e58e0
namespace ns_DebugTextMods_lambda_0f683ed2_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t DebugTextMods_lambda_0f683ed2_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return 1;
}
}   // namespace ns_DebugTextMods_lambda_0f683ed2_operator_call

// @f4 0x1409e5920
namespace ns_DebugTextMods_lambda_7feac058_operator_call {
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
int DebugTextMods_lambda_7feac058_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_DebugTextMods_lambda_7feac058_operator_call

// @f4 0x142a752e0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DebugTextMods {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DebugTextMods();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DebugTextMods() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DebugTextMods);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DebugTextMods

// @f4 0x142a75310
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DebugTextMods {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DebugTextMods()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DebugTextMods

// @f4 0x142a75320
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DebugTextMods {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DebugTextMods;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DebugTextMods()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DebugTextMods);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DebugTextMods

// @f4 0x142a75330
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DebugTextMods {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DebugTextMods;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DebugTextMods()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DebugTextMods);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DebugTextMods

// @f4 0x142a75340
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DebugTextMods {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DebugTextMods;

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DebugTextMods()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DebugTextMods);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DebugTextMods

// @f4 0x142a75350
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DebugTextMods {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DebugTextMods;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DebugTextMods()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DebugTextMods);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DebugTextMods

// @f4 0x142a75360
namespace ns_init_DEG_15_DebugTextMods {
extern float DEG_1_DebugTextMods;
extern float real_41700000;
extern float DEG_15_DebugTextMods;

void init_DEG_15_DebugTextMods()
{
	DEG_15_DebugTextMods = real_41700000 * DEG_1_DebugTextMods;
}
}   // namespace ns_init_DEG_15_DebugTextMods

// @f4 0x142a75380
namespace ns_init_DEG_1_DebugTextMods {
extern float DEG_TO_RAD_DebugTextMods;
extern float DEG_1_DebugTextMods;

void init_DEG_1_DebugTextMods()
{
    DEG_1_DebugTextMods = DEG_TO_RAD_DebugTextMods;
}
}   // namespace ns_init_DEG_1_DebugTextMods

// @f4 0x142a753a0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_DebugTextMods {
extern unsigned char EmptyIdentifierSC_DebugTextMods[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DebugTextMods()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DebugTextMods, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_DebugTextMods

// @f4 0x142a753b0
namespace ns_init_bhkConvert_fBS2HkScaleSC_DebugTextMods {
extern float fHk2BSScaleSC_DebugTextMods;
extern float fBS2HkScaleSC_DebugTextMods;

float init_bhkConvert_fBS2HkScaleSC_DebugTextMods()
{
    fBS2HkScaleSC_DebugTextMods = 1.0f / fHk2BSScaleSC_DebugTextMods;
    return 1.0f / fHk2BSScaleSC_DebugTextMods;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DebugTextMods

// @f4 0x142a753d0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DebugTextMods {
extern float DEG_15_DebugTextMods;
extern float fMaxAngleToConsiderForwardC_DebugTextMods;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DebugTextMods()
{
    fMaxAngleToConsiderForwardC_DebugTextMods = DEG_15_DebugTextMods;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DebugTextMods

// @f4 0x142a753f0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_DebugTextMods {
extern float DEG_15_DebugTextMods;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_DebugTextMods;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_DebugTextMods()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_DebugTextMods = DEG_15_DebugTextMods;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_DebugTextMods

// @f4 0x142a75410
namespace ns_init_Movement_Constants_fSmallAngleS_DebugTextMods {
extern float DEG_1_DebugTextMods;
extern float fSmallAngleS_DebugTextMods;

void init_Movement_Constants_fSmallAngleS_DebugTextMods()
{
    fSmallAngleS_DebugTextMods = DEG_1_DebugTextMods;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DebugTextMods

// @f4 0x142a75430
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DebugTextMods {
extern float DEG_1_DebugTextMods;
extern float fSmallAngleSpeedS_DebugTextMods;

void init_Movement_Constants_fSmallAngleSpeedS_DebugTextMods()
{
    fSmallAngleSpeedS_DebugTextMods = DEG_1_DebugTextMods;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DebugTextMods

// @f4 0x142a75450
namespace ns_init_bhkConvert_vBS2HkScaleSC_DebugTextMods {
extern float fBS2HkScaleSC_DebugTextMods;
extern float vBS2HkScaleSC_DebugTextMods;
extern float vBS2HkScaleSC_m128_f32_1_DebugTextMods;
extern float vBS2HkScaleSC_m128_f32_2_DebugTextMods;

void init_bhkConvert_vBS2HkScaleSC_DebugTextMods()
{
	vBS2HkScaleSC_DebugTextMods = fBS2HkScaleSC_DebugTextMods;
	vBS2HkScaleSC_m128_f32_1_DebugTextMods = fBS2HkScaleSC_DebugTextMods;
	vBS2HkScaleSC_m128_f32_2_DebugTextMods = fBS2HkScaleSC_DebugTextMods;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DebugTextMods

// @f4 0x142a75480
namespace ns_init_bhkConvert_vHk2BSScaleSC_DebugTextMods {
extern float fHk2BSScaleSC_DebugTextMods;
extern float vHk2BSScaleSC_DebugTextMods;
extern float vHk2BSScaleSC_m128_f32_1_DebugTextMods;
extern float vHk2BSScaleSC_m128_f32_2_DebugTextMods;

void init_bhkConvert_vHk2BSScaleSC_DebugTextMods()
{
	vHk2BSScaleSC_DebugTextMods = fHk2BSScaleSC_DebugTextMods;
	vHk2BSScaleSC_m128_f32_1_DebugTextMods = fHk2BSScaleSC_DebugTextMods;
	vHk2BSScaleSC_m128_f32_2_DebugTextMods = fHk2BSScaleSC_DebugTextMods;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_DebugTextMods

// @f4 0x142bc6c30
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DebugTextMods {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DebugTextMods

// @f4 0x142bc6c90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DebugTextMods {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DebugTextMods()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DebugTextMods

// @f4 0x142bc6ca0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DebugTextMods {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DebugTextMods()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DebugTextMods

// @f4 0x142bc6cb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DebugTextMods {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DebugTextMods()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DebugTextMods

// @f4 0x142bc6cc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DebugTextMods {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DebugTextMods()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DebugTextMods
