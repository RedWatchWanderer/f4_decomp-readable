// Functions of shared/tesforms/character/BGSSceneActionNPCResponseDialogue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include <intrin.h>

// @f4 0x1402c29d0
namespace ns_BGSSceneActionNPCResponseDialogue_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionNPCResponseDialogue_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_lambda_3917b636_operator_call

// @f4 0x1402c2a20
namespace ns_BGSSceneActionNPCResponseDialogue_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionNPCResponseDialogue_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSSceneActionNPCResponseDialogue_lambda_4b841932_operator_call

// @f4 0x1402c2a70
namespace ns_BGSSceneActionNPCResponseDialogue_Load {
enum ChunkID
{
    CHUNK_ANAM = 0x4D414E41,
};

class TESFile
{
public:
    bool NextChunk();
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);                             // slot 1

    bool BGSSceneAction_Load(TESFile* file);                            // BGSSceneAction::Load (slot 1), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionConversationBase)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    bool BGSSceneActionConversationBase_LoadChunk(TESFile* file);                            // loads the chunks shared by the conversation actions

    uint8_t pad20[0x90 - 0x20];
};

// src: RTTI (BGSSceneActionNPCResponseDialogue)
class BGSSceneActionNPCResponseDialogue : public BGSSceneActionConversationBase
{
public:
    virtual bool Load(TESFile* file);                             // slot 1
};

// src: RTTI (vtable slot 1 of BGSSceneActionNPCResponseDialogue)
bool BGSSceneActionNPCResponseDialogue::Load(TESFile* file)
{
    bool result = BGSSceneAction_Load(file);
    bool done = false;
    while (!done && result) {
        file->NextChunk();
        if (!BGSSceneActionConversationBase_LoadChunk(file) && file->TESFile_GetTESChunk() == CHUNK_ANAM)
            done = true;
    }
    return result;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_Load

// @f4 0x1402c2ae0
namespace ns_BGSSceneActionNPCResponseDialogue_GetActionType {
class BGSSceneActionNPCResponseDialogue;

unsigned int BGSSceneActionNPCResponseDialogue_GetActionType(const BGSSceneActionNPCResponseDialogue*)
{
    return 0x5u;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_GetActionType

// @f4 0x1402c36c0
namespace ns_BGSSceneActionNPCResponseDialogue_LoadGame {
void BGSSceneAction_LoadGame();

void BGSSceneActionNPCResponseDialogue_LoadGame(void)
{
    BGSSceneAction_LoadGame();
    return;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_LoadGame

// @f4 0x1402c36d0
namespace ns_BGSSceneActionNPCResponseDialogue_SaveGame {
void BGSSceneAction_SaveGame();

void BGSSceneActionNPCResponseDialogue_SaveGame(void)
{
    BGSSceneAction_SaveGame();
    return;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_SaveGame

// @f4 0x1402c36e0
namespace ns_BGSSceneActionNPCResponseDialogue_Revert {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x74];
	unsigned __int64 u88;
};

void BGSSceneAction_Revert();

void BGSSceneActionNPCResponseDialogue_Revert(Object* apThis)
{
	apThis->u10 = apThis->u10 & 0xffffbfff;
	apThis->u88 = 0;
	BGSSceneAction_Revert();
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_Revert

// @f4 0x1402c3ac0
namespace ns_BGSSceneActionNPCResponseDialogue_lambda_51c5ba66_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSSceneActionNPCResponseDialogue_lambda_51c5ba66_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_lambda_51c5ba66_operator_call

// @f4 0x1402c3af0
namespace ns_BGSSceneActionNPCResponseDialogue_lambda_51c5ba66_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSSceneActionNPCResponseDialogue_lambda_51c5ba66_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_lambda_51c5ba66_helper_func_cdecl

// @f4 0x1402c3b30
namespace ns_BGSSceneActionNPCResponseDialogue_lambda_e137708e_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSSceneActionNPCResponseDialogue_lambda_e137708e_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_lambda_e137708e_operator_call

// @f4 0x1402c3b60
namespace ns_BGSSceneActionNPCResponseDialogue_lambda_7fd265d6_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSSceneActionNPCResponseDialogue_lambda_7fd265d6_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_lambda_7fd265d6_operator_call

// @f4 0x1402c3b90
namespace ns_BGSSceneActionNPCResponseDialogue_lambda_8a791920_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionNPCResponseDialogue_lambda_8a791920_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_lambda_8a791920_operator_call

// @f4 0x1402c3c10
namespace ns_BGSSceneActionNPCResponseDialogue_lambda_076f8508_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionNPCResponseDialogue_lambda_076f8508_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_lambda_076f8508_operator_call

// @f4 0x1402c3ca0
namespace ns_BGSSceneActionNPCResponseDialogue_lambda_e1db0bbd_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionNPCResponseDialogue_lambda_e1db0bbd_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSSceneActionNPCResponseDialogue_lambda_e1db0bbd_operator_call

// @f4 0x1402c3cf0
namespace ns_BGSSceneActionNPCResponseDialogue_lambda_e1db0bbd_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionNPCResponseDialogue_lambda_e1db0bbd_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSSceneActionNPCResponseDialogue_lambda_e1db0bbd_helper_func_cdecl

// @f4 0x1402c3d70
namespace ns_BGSSceneActionNPCResponseDialogue_lambda_4d6b13ef_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSSceneActionNPCResponseDialogue_lambda_4d6b13ef_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_lambda_4d6b13ef_operator_call

// @f4 0x1402c3d90
namespace ns_BGSSceneActionNPCResponseDialogue_lambda_4d6b13ef_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSSceneActionNPCResponseDialogue_lambda_4d6b13ef_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_lambda_4d6b13ef_helper_func_cdecl

// @f4 0x1402c3e00
namespace ns_BGSSceneActionNPCResponseDialogue_lambda_256cad91_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_lambda_256cad91_operator_call

// @f4 0x1402c3e40
namespace ns_BGSSceneActionNPCResponseDialogue_lambda_b8f8a195_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSSceneActionNPCResponseDialogue_lambda_b8f8a195_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_lambda_b8f8a195_operator_call

// @f4 0x1402c3e80
namespace ns_BGSSceneActionNPCResponseDialogue_lambda_b99056d7_operator_call {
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
int BGSSceneActionNPCResponseDialogue_lambda_b99056d7_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSSceneActionNPCResponseDialogue_lambda_b99056d7_operator_call

// @f4 0x1402c3fc0
namespace ns_BGSSceneAction_SetActionComplete {
class FlaggedObject
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual bool unk30();

    uint8_t field08[0x0C];
    uint8_t flags;
};

void BGSSceneAction_SetActionComplete(FlaggedObject* object, bool enable)
{
    if (enable && object->unk30())
        return;

    object->flags &= 0xFD;
    object->flags |= (uint8_t)((enable & 1) * 2);
}
}   // namespace ns_BGSSceneAction_SetActionComplete

// @f4 0x1429c0070
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionNPCResponseDialogue {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionNPCResponseDialogue();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionNPCResponseDialogue() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionNPCResponseDialogue);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionNPCResponseDialogue

// @f4 0x1429c00a0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSceneActionNPCResponseDialogue {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSceneActionNPCResponseDialogue(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSceneActionNPCResponseDialogue

// @f4 0x1429c00b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionNPCResponseDialogue {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionNPCResponseDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionNPCResponseDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionNPCResponseDialogue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionNPCResponseDialogue

// @f4 0x1429c00c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionNPCResponseDialogue {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionNPCResponseDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionNPCResponseDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionNPCResponseDialogue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionNPCResponseDialogue

// @f4 0x1429c00d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionNPCResponseDialogue {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionNPCResponseDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionNPCResponseDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionNPCResponseDialogue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionNPCResponseDialogue

// @f4 0x1429c00e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionNPCResponseDialogue {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionNPCResponseDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionNPCResponseDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionNPCResponseDialogue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionNPCResponseDialogue

// @f4 0x1429c00f0
namespace ns_init_DEG_15_BGSSceneActionNPCResponseDialogue {
extern float DEG_1_BGSSceneActionNPCResponseDialogue;
extern float real_41700000;
extern float DEG_15_BGSSceneActionNPCResponseDialogue;

void init_DEG_15_BGSSceneActionNPCResponseDialogue()
{
	DEG_15_BGSSceneActionNPCResponseDialogue = real_41700000 * DEG_1_BGSSceneActionNPCResponseDialogue;
}
}   // namespace ns_init_DEG_15_BGSSceneActionNPCResponseDialogue

// @f4 0x1429c0110
namespace ns_init_DEG_1_BGSSceneActionNPCResponseDialogue {
extern float DEG_TO_RAD_BGSSceneActionNPCResponseDialogue;
extern float DEG_1_BGSSceneActionNPCResponseDialogue;

void init_DEG_1_BGSSceneActionNPCResponseDialogue()
{
    DEG_1_BGSSceneActionNPCResponseDialogue = DEG_TO_RAD_BGSSceneActionNPCResponseDialogue;
}
}   // namespace ns_init_DEG_1_BGSSceneActionNPCResponseDialogue

// @f4 0x1429c0130
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneActionNPCResponseDialogue {
extern unsigned char EmptyIdentifierSC_BGSSceneActionNPCResponseDialogue[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneActionNPCResponseDialogue()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSceneActionNPCResponseDialogue, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneActionNPCResponseDialogue

// @f4 0x1429c0140
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSceneActionNPCResponseDialogue {
extern float fHk2BSScaleSC_BGSSceneActionNPCResponseDialogue;
extern float fBS2HkScaleSC_BGSSceneActionNPCResponseDialogue;

float init_bhkConvert_fBS2HkScaleSC_BGSSceneActionNPCResponseDialogue()
{
    fBS2HkScaleSC_BGSSceneActionNPCResponseDialogue = 1.0f / fHk2BSScaleSC_BGSSceneActionNPCResponseDialogue;
    return 1.0f / fHk2BSScaleSC_BGSSceneActionNPCResponseDialogue;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSceneActionNPCResponseDialogue

// @f4 0x1429c0160
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionNPCResponseDialogue {
extern float DEG_15_BGSSceneActionNPCResponseDialogue;
extern float fMaxAngleToConsiderForwardC_BGSSceneActionNPCResponseDialogue;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionNPCResponseDialogue()
{
    fMaxAngleToConsiderForwardC_BGSSceneActionNPCResponseDialogue = DEG_15_BGSSceneActionNPCResponseDialogue;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionNPCResponseDialogue

// @f4 0x1429c0180
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionNPCResp {
extern float DEG_15_BGSSceneActionNPCResponseDialogue;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionNPCResponseDialogue;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionNPCResp()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionNPCResponseDialogue = DEG_15_BGSSceneActionNPCResponseDialogue;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionNPCResp

// @f4 0x1429c01a0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSSceneActionNPCResponseDialogue {
extern float DEG_1_BGSSceneActionNPCResponseDialogue;
extern float fSmallAngleS_BGSSceneActionNPCResponseDialogue;

void init_Movement_Constants_fSmallAngleS_BGSSceneActionNPCResponseDialogue()
{
    fSmallAngleS_BGSSceneActionNPCResponseDialogue = DEG_1_BGSSceneActionNPCResponseDialogue;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSSceneActionNPCResponseDialogue

// @f4 0x1429c01c0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionNPCResponseDialogue {
extern float DEG_1_BGSSceneActionNPCResponseDialogue;
extern float fSmallAngleSpeedS_BGSSceneActionNPCResponseDialogue;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionNPCResponseDialogue()
{
    fSmallAngleSpeedS_BGSSceneActionNPCResponseDialogue = DEG_1_BGSSceneActionNPCResponseDialogue;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionNPCResponseDialogue

// @f4 0x1429c01e0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSceneActionNPCResponseDialogue {
extern "C" float fBS2HkScaleSC_BGSSceneActionNPCResponseDialogue;
extern "C" float vBS2HkScaleSC_BGSSceneActionNPCResponseDialogue;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSSceneActionNPCResponseDialogue;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSSceneActionNPCResponseDialogue;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSSceneActionNPCResponseDialogue()
{
    float v = fBS2HkScaleSC_BGSSceneActionNPCResponseDialogue;
    vBS2HkScaleSC_BGSSceneActionNPCResponseDialogue = v;
    vBS2HkScaleSC_m128_f32_1_BGSSceneActionNPCResponseDialogue = v;
    vBS2HkScaleSC_m128_f32_2_BGSSceneActionNPCResponseDialogue = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSceneActionNPCResponseDialogue

// @f4 0x1429c0210
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSceneActionNPCResponseDialogue {
extern "C" float fHk2BSScaleSC_BGSSceneActionNPCResponseDialogue;
extern "C" float vHk2BSScaleSC_BGSSceneActionNPCResponseDialogue;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSSceneActionNPCResponseDialogue;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSSceneActionNPCResponseDialogue;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSSceneActionNPCResponseDialogue()
{
    float v = fHk2BSScaleSC_BGSSceneActionNPCResponseDialogue;
    vHk2BSScaleSC_BGSSceneActionNPCResponseDialogue = v;
    vHk2BSScaleSC_m128_f32_1_BGSSceneActionNPCResponseDialogue = v;
    vHk2BSScaleSC_m128_f32_2_BGSSceneActionNPCResponseDialogue = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSceneActionNPCResponseDialogue

// @f4 0x142b62180
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionNPCResponseDialogue {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionNPCResponseDialogue()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionNPCResponseDialogue

// @f4 0x142b621e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionNPCResponseDialogue {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionNPCResponseDialogue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionNPCResponseDialogue

// @f4 0x142b621f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionNPCResponseDialogue {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionNPCResponseDialogue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionNPCResponseDialogue

// @f4 0x142b62200
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionNPCResponseDialogue {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionNPCResponseDialogue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionNPCResponseDialogue

// @f4 0x142b62210
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionNPCResponseDialogue {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionNPCResponseDialogue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionNPCResponseDialogue
