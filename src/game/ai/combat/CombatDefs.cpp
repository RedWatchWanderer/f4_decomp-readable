// Functions of game/ai/combat/CombatDefs in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"

// @f4 0x1408aa9b0
namespace ns_CombatDefs_lambda_3917b636_operator_call {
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
bool CombatDefs_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatDefs_lambda_3917b636_operator_call

// @f4 0x1408aaa00
namespace ns_CombatDefs_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatDefs_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CombatDefs_lambda_4b841932_operator_call

// @f4 0x1408aaa50
namespace ns_CombatRange_SaveGame {
struct ByteBuffer {
    void* vtable;
    char* data;
    uint32_t size;
    uint32_t position;
};

struct FloatPair {
    float x;
    float y;
};

void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* buffer, uint32_t newSize);

void CombatRange_SaveGame(FloatPair* pair, ByteBuffer* buffer)
{
    uint32_t newPosition = buffer->position + 4;
    float x = pair->x;
    if (newPosition > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
    *reinterpret_cast<float*>(buffer->data + buffer->position) = x;
    buffer->position = newPosition;

    newPosition += 4;
    float y = pair->y;
    if (newPosition > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
    *reinterpret_cast<float*>(buffer->data + buffer->position) = y;
    buffer->position = newPosition;
}
}   // namespace ns_CombatRange_SaveGame

// @f4 0x1408aaae0
namespace ns_CombatRange_LoadGame {
// src: reasoned name. Two 32-bit values written out together.
struct TwoWords {
    uint32_t first;   // 00
    uint32_t second;  // 04
};

void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* data, uint32_t size, uint32_t count);  // writes the data

// src: reasoned name (one instance of a save template). Writes both 4-byte values to the stream.
void CombatRange_LoadGame(TwoWords* values, void* stream)
{
    BGSLoadGameBuffer_LoadDataEndian(stream, &values->first, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, &values->second, 4, 4);
}
}   // namespace ns_CombatRange_LoadGame

// @f4 0x1408aacc0
namespace ns_CombatDefs_lambda_acce4c98_operator_call {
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
bool CombatDefs_lambda_acce4c98_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatDefs_lambda_acce4c98_operator_call

// @f4 0x1408aad40
namespace ns_CombatDefs_lambda_14119b38_operator_call {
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
bool CombatDefs_lambda_14119b38_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatDefs_lambda_14119b38_operator_call

// @f4 0x1408aadd0
namespace ns_CombatDefs_lambda_28eb6bba_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CombatDefs_lambda_28eb6bba_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_CombatDefs_lambda_28eb6bba_operator_call

// @f4 0x1408aadf0
namespace ns_CombatDefs_lambda_28eb6bba_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool CombatDefs_lambda_28eb6bba_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}
}   // namespace ns_CombatDefs_lambda_28eb6bba_helper_func_cdecl

// @f4 0x1408aae40
namespace ns_CombatDefs_lambda_1b5d0ce5_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatDefs_lambda_1b5d0ce5_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CombatDefs_lambda_1b5d0ce5_operator_call

// @f4 0x1408aae90
namespace ns_CombatDefs_lambda_1b5d0ce5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatDefs_lambda_1b5d0ce5_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CombatDefs_lambda_1b5d0ce5_helper_func_cdecl

// @f4 0x1408aafe0
namespace ns_CombatFlagsT_char_LoadGame {
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);

void CombatFlagsT_char_LoadGame(void* apArg1, void* apArg2)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg2, apArg1, 1, 1);
}
}   // namespace ns_CombatFlagsT_char_LoadGame

// @f4 0x1408ab000
namespace ns_CombatFlagsT_short_LoadGame {
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);

void CombatFlagsT_short_LoadGame(void* apArg1, void* apArg2)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg2, apArg1, 2, 2);
}
}   // namespace ns_CombatFlagsT_short_LoadGame

// @f4 0x1408ab020
namespace ns_CombatFlagsT_int_LoadGame {
class DataStream;

// Reads size bytes with the given alignment from the stream into the buffer.
void BGSLoadGameBuffer_LoadDataEndian(DataStream* stream, void* buffer, uint32_t size, uint32_t alignment);

// src: reasoned name (one instance of a typed read). Reads a 4-byte value from the stream.
void CombatFlagsT_int_LoadGame(uint32_t* value, DataStream* stream)
{
    BGSLoadGameBuffer_LoadDataEndian(stream, value, 4, 4);
}
}   // namespace ns_CombatFlagsT_int_LoadGame

// @f4 0x1408ab040
namespace ns_CombatFlagsT_short_QFlags {
// src: reasoned name. An object with a uint16_t field at +0x0.
struct FieldHolder_u16_0 {
    uint16_t field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint16_t CombatFlagsT_short_QFlags(const FieldHolder_u16_0* holder)
{
    return holder->field;
}
}   // namespace ns_CombatFlagsT_short_QFlags

// @f4 0x1408ab050
namespace ns_CombatFlagsT_int_QFlags {
// src: reasoned name. An object with a uint32_t field at +0x0.
struct FieldHolder_u32_0 {
    uint32_t field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t CombatFlagsT_int_QFlags(const FieldHolder_u32_0* holder)
{
    return holder->field;
}
}   // namespace ns_CombatFlagsT_int_QFlags

// @f4 0x1408ab060
namespace ns_CombatFlagsT_char_SaveGame {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Buffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t unk14;
};

extern "C" void CombatFlagsT_char_SaveGame(uint8_t* value, Buffer* self)
{
    uint32_t index = self->unk14;
    uint8_t byte = *value;
    ++index;
    if (index > self->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(self, index);
    }
    self->data[self->unk14] = byte;
    self->unk14 = index;
}
}   // namespace ns_CombatFlagsT_char_SaveGame

// @f4 0x1408ab0b0
namespace ns_CombatFlagsT_short_SaveGame {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct Buffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void CombatFlagsT_short_SaveGame(uint16_t* value, Buffer* self)
{
    uint32_t newSize = self->unk14 + 2;
    uint16_t v = *value;
    if (newSize > self->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(self, newSize);
    }
    uint32_t pos = self->unk14;
    uint8_t* data = self->data;
    *reinterpret_cast<uint16_t*>(data + pos) = v;
    self->unk14 = newSize;
}
}   // namespace ns_CombatFlagsT_short_SaveGame

// @f4 0x1408ab100
namespace ns_CombatFlagsT_int_SaveGame {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t newCapacity);

struct Buffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void CombatFlagsT_int_SaveGame(uint32_t* value, Buffer* buffer)
{
    uint32_t newSize = buffer->size + 4;
    uint32_t val = *value;
    if (newSize > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
    }
    uint32_t size = buffer->size;
    uint8_t* data = buffer->data;
    *reinterpret_cast<uint32_t*>(data + size) = val;
    buffer->size = newSize;
}
}   // namespace ns_CombatFlagsT_int_SaveGame

// @f4 0x142a72190
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDefs {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDefs();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDefs() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDefs);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDefs

// @f4 0x142a721c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatDefs {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatDefs()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatDefs

// @f4 0x142a721d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDefs {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDefs;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDefs()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDefs);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDefs

// @f4 0x142a721e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDefs {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDefs;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDefs()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDefs);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDefs

// @f4 0x142a721f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDefs {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDefs;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDefs()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDefs);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDefs

// @f4 0x142a72200
namespace ns_init_DEG_15_CombatDefs {
extern float DEG_1_CombatDefs;
extern float real_41700000;
extern float DEG_15_CombatDefs;

void init_DEG_15_CombatDefs()
{
	DEG_15_CombatDefs = real_41700000 * DEG_1_CombatDefs;
}
}   // namespace ns_init_DEG_15_CombatDefs

// @f4 0x142a72220
namespace ns_init_DEG_1_CombatDefs {
extern float DEG_TO_RAD_CombatDefs;
extern float DEG_1_CombatDefs;

void init_DEG_1_CombatDefs()
{
    DEG_1_CombatDefs = DEG_TO_RAD_CombatDefs;
}
}   // namespace ns_init_DEG_1_CombatDefs

// @f4 0x142a72240
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatDefs {
extern unsigned char EmptyIdentifierSC_CombatDefs[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatDefs()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatDefs, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatDefs

// @f4 0x142a72250
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatDefs {
extern float fHk2BSScaleSC_CombatDefs;
extern float fBS2HkScaleSC_CombatDefs;

float init_bhkConvert_fBS2HkScaleSC_CombatDefs()
{
    fBS2HkScaleSC_CombatDefs = 1.0f / fHk2BSScaleSC_CombatDefs;
    return 1.0f / fHk2BSScaleSC_CombatDefs;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatDefs

// @f4 0x142a72270
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatDefs {
extern float DEG_15_CombatDefs;
extern float fMaxAngleToConsiderForwardC_CombatDefs;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatDefs()
{
    fMaxAngleToConsiderForwardC_CombatDefs = DEG_15_CombatDefs;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatDefs

// @f4 0x142a72290
namespace ns_init_Movement_Constants_fSmallAngleS_CombatDefs {
extern float DEG_1_CombatDefs;
extern float fSmallAngleS_CombatDefs;

void init_Movement_Constants_fSmallAngleS_CombatDefs()
{
    fSmallAngleS_CombatDefs = DEG_1_CombatDefs;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatDefs

// @f4 0x142a722b0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatDefs {
extern float DEG_1_CombatDefs;
extern float fSmallAngleSpeedS_CombatDefs;

void init_Movement_Constants_fSmallAngleSpeedS_CombatDefs()
{
    fSmallAngleSpeedS_CombatDefs = DEG_1_CombatDefs;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatDefs

// @f4 0x142a722d0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatDefs {
extern float fBS2HkScaleSC_CombatDefs;
extern float vBS2HkScaleSC_CombatDefs;
extern float vBS2HkScaleSC_m128_f32_1_CombatDefs;
extern float vBS2HkScaleSC_m128_f32_2_CombatDefs;

void init_bhkConvert_vBS2HkScaleSC_CombatDefs()
{
	vBS2HkScaleSC_CombatDefs = fBS2HkScaleSC_CombatDefs;
	vBS2HkScaleSC_m128_f32_1_CombatDefs = fBS2HkScaleSC_CombatDefs;
	vBS2HkScaleSC_m128_f32_2_CombatDefs = fBS2HkScaleSC_CombatDefs;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatDefs

// @f4 0x142a72300
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatDefs {
extern float fHk2BSScaleSC_CombatDefs;
extern float vHk2BSScaleSC_CombatDefs;
extern float vHk2BSScaleSC_m128_f32_1_CombatDefs;
extern float vHk2BSScaleSC_m128_f32_2_CombatDefs;

void init_bhkConvert_vHk2BSScaleSC_CombatDefs()
{
	vHk2BSScaleSC_CombatDefs = fHk2BSScaleSC_CombatDefs;
	vHk2BSScaleSC_m128_f32_1_CombatDefs = fHk2BSScaleSC_CombatDefs;
	vHk2BSScaleSC_m128_f32_2_CombatDefs = fHk2BSScaleSC_CombatDefs;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatDefs

// @f4 0x142bc5940
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDefs {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDefs

// @f4 0x142bc59a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDefs {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDefs()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDefs

// @f4 0x142bc59b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDefs {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDefs()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDefs

// @f4 0x142bc59c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDefs {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDefs()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDefs
