// Functions of game/misc/AppResourceLoaders in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140d111e0
namespace ns_AppResourceLoaders_InitSDM {
struct ResourceDatabase {
    unsigned char databaseState[0x108];
    unsigned group;
};

namespace BSTextureDB { struct DBTraits; }
namespace BSMaterialDB { struct DBTraits; }
namespace BSPrecomputedVisibility { namespace BSVisDB { struct DBTraits; }}
namespace BSStaticTriShapeDB { struct DBTraits; }
namespace BGSCombinedCellGeometryDB { namespace ModelDB { struct DBTraits; }}
namespace BSModelDB { struct DBTraits; }
namespace BGSBtrDB { struct DBTraits; }
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBttDB { struct DBTraits; }
namespace BGSTerrainVisibilityDataDB { struct DBTraits; }
namespace BSFaceGenDB { namespace TRI { struct DBTraits; }}
namespace BSFaceGenDB { namespace FG { struct DBTraits; }}
namespace BShkbHkxDB { struct DBTraits; }
namespace LipSynchAnimDB { struct DBTraits; }

namespace BSResource {
template<class Traits> struct EntryDB : ResourceDatabase {};
}

struct ResourceManager;
extern ResourceManager* pIOManager_2;
extern __declspec(thread) unsigned etMemContextS_2;
extern void IOManager_RegisterResourceDB(ResourceManager*, ResourceDatabase*, unsigned capacity, unsigned category);
extern BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_23;
extern BSResource::EntryDB<BSMaterialDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_16;
extern BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_64;
extern BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_2;
extern BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_28;
extern BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_4;
extern BSResource::EntryDB<BGSBtrDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_96;
extern BSResource::EntryDB<BGSBtoDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_94;
extern BSResource::EntryDB<BGSBttDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_95;
extern BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_97;
extern BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* BSTSingletonSDMBase_pinstanceS_27;
extern BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>* BSTSingletonSDMBase_pinstanceS_91;
extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS;
extern BSResource::EntryDB<LipSynchAnimDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_22;

template<class Traits>
inline void RegisterDatabase(BSResource::EntryDB<Traits>* database, unsigned capacity, unsigned category, unsigned group)
{
    IOManager_RegisterResourceDB(pIOManager_2, database, capacity, category);
    database->group = group;
}

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned current) : previous(etMemContextS_2) { etMemContextS_2 = current; }
    void restore() const { etMemContextS_2 = previous; }
};

void AppResourceLoaders_InitSDM()
{
    MemoryContext context(9);

    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_23, 1024, 1, 1);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_16, 8192, 1, 2);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_64, 64, 2, 3);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_2, 16384, 2, 3);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_28, 4096, 2, 3);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_4, 4096, 2, 4);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_96, 512, 2, 4);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_94, 512, 2, 4);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_95, 1024, 2, 4);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_97, 64, 4, 4);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_27, 512, 4, 5);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_91, 512, 4, 5);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS, 1024, 4, 5);
    RegisterDatabase(BSTSingletonSDMBase_pinstanceS_22, 2147483647, 3, 6);

    context.restore();
}
}   // namespace ns_AppResourceLoaders_InitSDM

// @f4 0x140d114b0
namespace ns_AppResourceLoaders_KillSDM {
// Does nothing (an empty override or callback).
void AppResourceLoaders_KillSDM()
{
}
}   // namespace ns_AppResourceLoaders_KillSDM

// @f4 0x140d114c0
namespace ns_lambda_bbf72c11_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_bbf72c11_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_bbf72c11_ctor

// @f4 0x140d114d0
namespace ns_lambda_bbf72c11_operator_call {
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
bool lambda_bbf72c11_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation((char*)BSTSingletonSDMBase_pinstanceS_2 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_bbf72c11_operator_call

// @f4 0x140d11550
namespace ns_lambda_74846edb_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_28;
void BSResource_Streamer_RescheduleEntry_ModelLoader(void* apList, void* apObject, unsigned int auiValue);

bool lambda_74846edb_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_ModelLoader(BSTSingletonSDMBase_pinstanceS_28 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_74846edb_operator_call

// @f4 0x140d115d0
namespace ns_lambda_fc443c5c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_27;
void BSResource_Streamer_RescheduleEntry_ModelLoader_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_fc443c5c_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_ModelLoader_2(BSTSingletonSDMBase_pinstanceS_27 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_fc443c5c_operator_call

// @f4 0x140d11650
namespace ns_lambda_09b1da62_operator_call {
struct Manager
{
    char pad000[0x200];
    char registry[0x8];         // 0x200
};

extern Manager* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* registry, void* object, uint32_t id);

// Registers the object under the id with the manager's registry; always returns false.
bool lambda_09b1da62_operator_call(const uint32_t* id, void** object)
{
    if (*object)
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS->registry, *object, *id);
    return false;
}
}   // namespace ns_lambda_09b1da62_operator_call

// @f4 0x140d11760
namespace ns_lambda_53500569_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_53500569_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_53500569_operator_call

// @f4 0x140d11780
namespace ns_lambda_53500569_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_53500569_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_53500569_helper_func_cdecl

// @f4 0x140d117d0
namespace ns_lambda_efbcd4c0_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_28;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_efbcd4c0_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_28);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_efbcd4c0_operator_call

// @f4 0x140d11820
namespace ns_lambda_efbcd4c0_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_28;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_efbcd4c0_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_28);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_efbcd4c0_helper_func_cdecl

// @f4 0x140d118c0
namespace ns_lambda_68a45d6a_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_27;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_3(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_68a45d6a_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_27;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_3(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_68a45d6a_operator_call

// @f4 0x140d11910
namespace ns_lambda_68a45d6a_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_27;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_68a45d6a_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_27);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_68a45d6a_helper_func_cdecl

// @f4 0x140d119d0
namespace ns_lambda_80639a3c_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_80639a3c_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_80639a3c_operator_call

// @f4 0x140d11a20
namespace ns_lambda_80639a3c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_80639a3c_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_80639a3c_helper_func_cdecl

// @f4 0x140d11aa0
namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BGSBtoDB_DBTraits {
struct Object
{
    uint8_t unknown000[0x108];
    uint32_t unknown108;
};

extern void* pIOManager_2;

void IOManager_RegisterResourceDB(void* context, Object* object);

void AppResourceLoaders_Register_BSResource_EntryDB_BGSBtoDB_DBTraits(Object* object, uint32_t value)
{
    IOManager_RegisterResourceDB(pIOManager_2, object);
    object->unknown108 = value;
}
}   // namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BGSBtoDB_DBTraits

// @f4 0x140d11ad0
namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BGSBtrDB_DBTraits {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSResource_EntryDB_BGSBtrDB_DBTraits(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager_2, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BGSBtrDB_DBTraits

// @f4 0x140d11b00
namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BGSBttDB_DBTraits {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSResource_EntryDB_BGSBttDB_DBTraits(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager_2, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BGSBttDB_DBTraits

// @f4 0x140d11b30
namespace ns_AppResourceLoaders_Register_AppResourceLoaders {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_AppResourceLoaders(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager_2, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace ns_AppResourceLoaders_Register_AppResourceLoaders

// @f4 0x140d11b60
namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BSMaterialDB_DBTraits {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSResource_EntryDB_BSMaterialDB_DBTraits(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager_2, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BSMaterialDB_DBTraits

// @f4 0x140d11b90
namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BSModelDB_DBTraits {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSResource_EntryDB_BSModelDB_DBTraits(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager_2, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BSModelDB_DBTraits

// @f4 0x140d11bc0
namespace ns_AppResourceLoaders_Register_AppResourceLoaders_2 {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_AppResourceLoaders_2(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager_2, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace ns_AppResourceLoaders_Register_AppResourceLoaders_2

// @f4 0x140d11bf0
namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BSTextureDB_DBTraits {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSResource_EntryDB_BSTextureDB_DBTraits(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager_2, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BSTextureDB_DBTraits

// @f4 0x140d11c20
namespace ns_AppResourceLoaders_Register_AppResourceLoaders_3 {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_AppResourceLoaders_3(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager_2, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace ns_AppResourceLoaders_Register_AppResourceLoaders_3

// @f4 0x140d11c50
namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BShkbHkxDB_DBTraits {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSResource_EntryDB_BShkbHkxDB_DBTraits(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager_2, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BShkbHkxDB_DBTraits

// @f4 0x140d11c80
namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager_2, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits

// @f4 0x140d11cb0
namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_LipSynchAnimDB_DBTraits {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSResource_EntryDB_LipSynchAnimDB_DBTraits(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager_2, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_LipSynchAnimDB_DBTraits

// @f4 0x140d11ce0
namespace ns_AppResourceLoaders_Register_AppResourceLoaders_4 {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_AppResourceLoaders_4(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager_2, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace ns_AppResourceLoaders_Register_AppResourceLoaders_4

// @f4 0x140d11d10
namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits {
extern void* pIOManager_2;
void IOManager_RegisterResourceDB(void*, void*);

void AppResourceLoaders_Register_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits(void* apArg1, int aInt)
{
    IOManager_RegisterResourceDB(pIOManager_2, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace ns_AppResourceLoaders_Register_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits

// @f4 0x142a9e120
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders

// @f4 0x142a9e130
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_2

// @f4 0x142a9e140
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_3

// @f4 0x142a9e150
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_4

// @f4 0x142a9e160
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_5

// @f4 0x142a9e170
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_6 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_6();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_6

// @f4 0x142a9e180
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_7 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_7();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_7()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_7);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_7

// @f4 0x142a9e190
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_8 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_8();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_8()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_8);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_8

// @f4 0x142a9e1a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_9 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_9();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_9()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_9);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_9

// @f4 0x142a9e1b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_10 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_10();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_10()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_10);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_10

// @f4 0x142a9e1c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_11 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_11();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_11()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_11);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_11

// @f4 0x142a9e1d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_12 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_12();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_12()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_12);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_12

// @f4 0x142a9e1e0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AppResourceLoaders {
extern unsigned char EmptyIdentifierSC_AppResourceLoaders[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AppResourceLoaders()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_AppResourceLoaders, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AppResourceLoaders

// @f4 0x142a9e1f0
namespace ns_init_bhkConvert_fBS2HkScaleSC_AppResourceLoaders {
extern float fHk2BSScaleSC_AppResourceLoaders;
extern float fBS2HkScaleSC_AppResourceLoaders;

float init_bhkConvert_fBS2HkScaleSC_AppResourceLoaders()
{
    fBS2HkScaleSC_AppResourceLoaders = 1.0f / fHk2BSScaleSC_AppResourceLoaders;
    return 1.0f / fHk2BSScaleSC_AppResourceLoaders;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AppResourceLoaders

// @f4 0x142a9e210
namespace ns_init_bhkConvert_vBS2HkScaleSC_AppResourceLoaders {
extern float fBS2HkScaleSC_AppResourceLoaders;
extern float vBS2HkScaleSC_AppResourceLoaders;
extern float vBS2HkScaleSC_m128_f32_1_AppResourceLoaders;
extern float vBS2HkScaleSC_m128_f32_2_AppResourceLoaders;

void init_bhkConvert_vBS2HkScaleSC_AppResourceLoaders()
{
	vBS2HkScaleSC_AppResourceLoaders = fBS2HkScaleSC_AppResourceLoaders;
	vBS2HkScaleSC_m128_f32_1_AppResourceLoaders = fBS2HkScaleSC_AppResourceLoaders;
	vBS2HkScaleSC_m128_f32_2_AppResourceLoaders = fBS2HkScaleSC_AppResourceLoaders;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_AppResourceLoaders

// @f4 0x142a9e240
namespace ns_init_bhkConvert_vHk2BSScaleSC_AppResourceLoaders {
extern float fHk2BSScaleSC_AppResourceLoaders;
extern float vHk2BSScaleSC_AppResourceLoaders;
extern float vHk2BSScaleSC_m128_f32_1_AppResourceLoaders;
extern float vHk2BSScaleSC_m128_f32_2_AppResourceLoaders;

void init_bhkConvert_vHk2BSScaleSC_AppResourceLoaders()
{
	vHk2BSScaleSC_AppResourceLoaders = fHk2BSScaleSC_AppResourceLoaders;
	vHk2BSScaleSC_m128_f32_1_AppResourceLoaders = fHk2BSScaleSC_AppResourceLoaders;
	vHk2BSScaleSC_m128_f32_2_AppResourceLoaders = fHk2BSScaleSC_AppResourceLoaders;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AppResourceLoaders

// @f4 0x142bd8c50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders

// @f4 0x142bd8c60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_2

// @f4 0x142bd8c70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_3

// @f4 0x142bd8c80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_4

// @f4 0x142bd8c90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_5

// @f4 0x142bd8ca0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_6

// @f4 0x142bd8cb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_7 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_7()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_7

// @f4 0x142bd8cc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_8 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_8()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_8

// @f4 0x142bd8cd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_9 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_9()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_9

// @f4 0x142bd8ce0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_10()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_10

// @f4 0x142bd8cf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_11 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_11()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_11

// @f4 0x142bd8d00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_12 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_12()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AppResourceLoaders_12
