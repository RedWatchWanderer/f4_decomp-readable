// Functions of game/interface/menus/PipboyRadioMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140b9b0b0
namespace ns_lambda_3917b636_operator_call_PipboyRadioMenu {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_PipboyRadioMenu(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_PipboyRadioMenu

// @f4 0x140b9b100
namespace ns_lambda_4b841932_operator_call_PipboyRadioMenu {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_PipboyRadioMenu(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_PipboyRadioMenu

// @f4 0x140b9b150
namespace ns_PipboyRadioMenu_ctor {
void PipboySubMenu_ctor(char*);
extern char PipboyRadioMenu_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PipboyRadioMenu_ctor(char* arg0)
{
    PipboySubMenu_ctor(arg0);
    *reinterpret_cast<char**>(arg0) = PipboyRadioMenu_vftable;
    *reinterpret_cast<uint8_t*>((arg0 + 0x18)) = 0x0;
    return arg0;
}
}   // namespace ns_PipboyRadioMenu_ctor

// @f4 0x140b9b660
namespace ns_lambda_035a00d6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_035a00d6_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_035a00d6_operator_call

// @f4 0x140b9b6e0
namespace ns_lambda_62a103a0_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_62a103a0_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_62a103a0_operator_call

// @f4 0x140b9b760
namespace ns_lambda_877fedcc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_877fedcc_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_877fedcc_operator_call

// @f4 0x140b9b7e0
namespace ns_lambda_da8f90c3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_da8f90c3_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_da8f90c3_operator_call

// @f4 0x140b9b860
namespace ns_lambda_b196c100_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_Streamer_RescheduleEntry_TES(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b196c100_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES(BSTSingletonSDMBase_pinstanceS_16 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_b196c100_operator_call

// @f4 0x140b9b8f0
namespace ns_lambda_53472681_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_53472681_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_53472681_operator_call

// @f4 0x140b9b910
namespace ns_lambda_53472681_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_53472681_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, sink);
    return true;
}
}   // namespace ns_lambda_53472681_helper_func_cdecl

// @f4 0x140b9b960
namespace ns_lambda_b9cfeb5f_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b9cfeb5f_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_b9cfeb5f_operator_call

// @f4 0x140b9b9b0
namespace ns_lambda_b9cfeb5f_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b9cfeb5f_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_b9cfeb5f_helper_func_cdecl

// @f4 0x140b9ba10
namespace ns_lambda_d70823ec_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_d70823ec_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_d70823ec_operator_call

// @f4 0x140b9ba60
namespace ns_lambda_d70823ec_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d70823ec_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_d70823ec_helper_func_cdecl

// @f4 0x140b9bac0
namespace ns_lambda_a8f9c4c7_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_a8f9c4c7_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_a8f9c4c7_operator_call

// @f4 0x140b9bae0
namespace ns_lambda_a8f9c4c7_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_a8f9c4c7_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, sink);
    return true;
}
}   // namespace ns_lambda_a8f9c4c7_helper_func_cdecl

// @f4 0x140b9bb10
namespace ns_lambda_73831e6f_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool lambda_73831e6f_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, handle);
    return true;
}
}   // namespace ns_lambda_73831e6f_operator_call

// @f4 0x140b9bb30
namespace ns_lambda_73831e6f_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_73831e6f_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, sink);
    return true;
}
}   // namespace ns_lambda_73831e6f_helper_func_cdecl

// @f4 0x140b9bf90
namespace ns_PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu

// @f4 0x140b9c020
namespace ns_PipboyRadioMenu_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct PipboyValueChangedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPipboyValueChangedEvent@@@@)
template <>
class BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPipboySubMenu@@)
class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~PipboySubMenu() {}
};

// src: RTTI (.?AVPipboyRadioMenu@@)
class PipboyRadioMenu : public PipboySubMenu {
public:
    virtual ~PipboyRadioMenu() {}
};

// src: RTTI (slot 0 of PipboyRadioMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyRadioMenu* object, unsigned int flags)
{
    object->PipboyRadioMenu::~PipboyRadioMenu();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyRadioMenu_scalar_deleting_dtor

// @f4 0x142a88b80
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyRadioMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyRadioMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyRadioMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyRadioMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyRadioMenu

// @f4 0x142a88bb0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyRadioMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyRadioMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyRadioMenu

// @f4 0x142a88bc0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_PipboyRadioMenu {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_PipboyRadioMenu

// @f4 0x142a88c10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu

// @f4 0x142a88c20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_2();

void init_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_2

// @f4 0x142a88c30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_3();

void init_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_3

// @f4 0x142a88c40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_4 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_4();

void init_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_4

// @f4 0x142a88c50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_5 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_5();

void init_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_5

// @f4 0x142a88c60
namespace ns_init_DEG_15_PipboyRadioMenu {
extern float DEG_1_PipboyRadioMenu;
extern float DEG_15_PipboyRadioMenu;

// Derives one global setting from another at startup.
void init_DEG_15_PipboyRadioMenu()
{
    DEG_15_PipboyRadioMenu = DEG_1_PipboyRadioMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_PipboyRadioMenu

// @f4 0x142a88c80
namespace ns_init_DEG_1_PipboyRadioMenu {
extern float DEG_TO_RAD_PipboyRadioMenu;
extern float DEG_1_PipboyRadioMenu;

void init_DEG_1_PipboyRadioMenu()
{
    DEG_1_PipboyRadioMenu = DEG_TO_RAD_PipboyRadioMenu;
}
}   // namespace ns_init_DEG_1_PipboyRadioMenu

// @f4 0x142a88ca0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyRadioMenu {
extern unsigned char EmptyIdentifierSC_PipboyRadioMenu[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyRadioMenu()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_PipboyRadioMenu, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PipboyRadioMenu

// @f4 0x142a88cb0
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyRadioMenu {
extern float fHk2BSScaleSC_PipboyRadioMenu;
extern float fBS2HkScaleSC_PipboyRadioMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PipboyRadioMenu()
{
    fBS2HkScaleSC_PipboyRadioMenu = 1.0f / fHk2BSScaleSC_PipboyRadioMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyRadioMenu

// @f4 0x142a88cd0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyRadioMenu {
extern float DEG_15_PipboyRadioMenu;
extern float fMaxAngleToConsiderForwardC_PipboyRadioMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyRadioMenu()
{
    fMaxAngleToConsiderForwardC_PipboyRadioMenu = DEG_15_PipboyRadioMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyRadioMenu

// @f4 0x142a88cf0
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyRadioMenu {
extern float DEG_1_PipboyRadioMenu;
extern float fSmallAngleS_PipboyRadioMenu;

void init_Movement_Constants_fSmallAngleS_PipboyRadioMenu()
{
    fSmallAngleS_PipboyRadioMenu = DEG_1_PipboyRadioMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyRadioMenu

// @f4 0x142a88d10
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyRadioMenu {
extern float DEG_1_PipboyRadioMenu;
extern float fSmallAngleSpeedS_PipboyRadioMenu;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyRadioMenu()
{
    fSmallAngleSpeedS_PipboyRadioMenu = DEG_1_PipboyRadioMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyRadioMenu

// @f4 0x142a88d30
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyRadioMenu {
extern float fBS2HkScaleSC_PipboyRadioMenu;
extern float vBS2HkScaleSC_PipboyRadioMenu;
extern float vBS2HkScaleSC_m128_f32_1_PipboyRadioMenu;
extern float vBS2HkScaleSC_m128_f32_2_PipboyRadioMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PipboyRadioMenu()
{
    vBS2HkScaleSC_PipboyRadioMenu = fBS2HkScaleSC_PipboyRadioMenu;
    vBS2HkScaleSC_m128_f32_1_PipboyRadioMenu = fBS2HkScaleSC_PipboyRadioMenu;
    vBS2HkScaleSC_m128_f32_2_PipboyRadioMenu = fBS2HkScaleSC_PipboyRadioMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyRadioMenu

// @f4 0x142a88d60
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyRadioMenu {
extern float fHk2BSScaleSC_PipboyRadioMenu;
extern float vHk2BSScaleSC_PipboyRadioMenu;
extern float vHk2BSScaleSC_m128_f32_1_PipboyRadioMenu;
extern float vHk2BSScaleSC_m128_f32_2_PipboyRadioMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PipboyRadioMenu()
{
    vHk2BSScaleSC_PipboyRadioMenu = fHk2BSScaleSC_PipboyRadioMenu;
    vHk2BSScaleSC_m128_f32_1_PipboyRadioMenu = fHk2BSScaleSC_PipboyRadioMenu;
    vHk2BSScaleSC_m128_f32_2_PipboyRadioMenu = fHk2BSScaleSC_PipboyRadioMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyRadioMenu

// @f4 0x142bcf4e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyRadioMenu {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyRadioMenu()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyRadioMenu

// @f4 0x142bcf540
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu

// @f4 0x142bcf550
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_2

// @f4 0x142bcf560
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_3

// @f4 0x142bcf570
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_4

// @f4 0x142bcf580
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PipboyRadioMenu_5
