// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <windows.h>

// @f4 0x1408ce2e0
namespace ns_lambda_4977c004_operator_call {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_2;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_4977c004_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_4977c004_operator_call

// @f4 0x1408ce360
namespace ns_lambda_84724882_operator_call {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_84724882_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_84724882_operator_call

// @f4 0x1408ce3f0
namespace ns_lambda_52645c70_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_52645c70_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_52645c70_operator_call

// @f4 0x1408ce410
namespace ns_lambda_52645c70_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_52645c70_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, object);
    return true;
}
}   // namespace ns_lambda_52645c70_helper_func_cdecl

// @f4 0x1408ce460
namespace ns_lambda_026cca66_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_026cca66_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_026cca66_operator_call

// @f4 0x1408ce4b0
namespace ns_lambda_026cca66_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_026cca66_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_026cca66_helper_func_cdecl

// @f4 0x1408ce510
namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_2C {
    char bytes[0xa0];

    BlockA0_2C* CombatMathUtilities_GenericShape_ctor_CombatMathUtilities(const void* source);
};

// Copies 0x2c bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_2C* BlockA0_2C::CombatMathUtilities_GenericShape_ctor_CombatMathUtilities(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x2c);
    return this;
}
}   // namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities

// @f4 0x1408ce540
namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_2 {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_80 {
    char bytes[0xa0];

    BlockA0_80* CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_2(const void* source);
};

// Copies 0x80 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_80* BlockA0_80::CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_2(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x80);
    return this;
}
}   // namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_2

// @f4 0x1408ce570
namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_3 {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_34 {
    char bytes[0xa0];

    BlockA0_34* CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_3(const void* source);
};

// Copies 0x34 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_34* BlockA0_34::CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_3(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x34);
    return this;
}
}   // namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_3

// @f4 0x1408ce5a0
namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_4 {
// src: reasoned name. A 0xa0-byte record whose first 0x38 bytes are copied from a smaller source.
struct BlockA0 {
    char bytes[0xa0];

    BlockA0* CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_4(const void* source);
};

// Copies 0x38 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0* BlockA0::CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_4(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x38);
    return this;
}
}   // namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_4

// @f4 0x1408ce5d0
namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_5 {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_30 {
    char bytes[0xa0];

    BlockA0_30* CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_5(const void* source);
};

// Copies 0x30 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_30* BlockA0_30::CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_5(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x30);
    return this;
}
}   // namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_5

// @f4 0x1408ce600
namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_6 {
void* CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_6(void* destination, const void* source)
{
    memcpy_s(destination, 0xa0, source, 0x20);
    return destination;
}
}   // namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_6

// @f4 0x1408ce630
namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_7 {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_24 {
    char bytes[0xa0];

    BlockA0_24* CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_7(const void* source);
};

// Copies 0x24 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_24* BlockA0_24::CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_7(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x24);
    return this;
}
}   // namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_7

// @f4 0x1408ce660
namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_ShapeT_CombatMathUtilities_AABB {
// src: reasoned name. A 0xa0-byte record whose first 0x1c bytes are copied from a smaller source.
struct BlockA0_1C {
    char bytes[0xa0];

    BlockA0_1C* CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_ShapeT_CombatMathUtilities_AABB(const void* source);
};

// Copies 0x1c bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_1C* BlockA0_1C::CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_ShapeT_CombatMathUtilities_AABB(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x1c);
    return this;
}
}   // namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_ShapeT_CombatMathUtilities_AABB

// @f4 0x1408ce690
namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_24 {
    char bytes[0xa0];

    BlockA0_24* CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule(const void* source);
};

// Copies 0x24 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_24* BlockA0_24::CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x24);
    return this;
}
}   // namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule

// @f4 0x1408ce6c0
namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace {
// src: reasoned name. A 0xa0-byte record whose first 0x20 bytes are copied from a smaller source.
struct BlockA0_20 {
    char bytes[0xa0];

    BlockA0_20* CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace(const void* source);
};

// Copies 0x20 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_20* BlockA0_20::CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x20);
    return this;
}
}   // namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace

// @f4 0x1408ce6f0
namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_ShapeT_CombatMathUtilities_Point {
// src: reasoned name. A 0xa0-byte record whose first 0x10 bytes are copied from a smaller source.
struct BlockA0_10 {
    char bytes[0xa0];

    BlockA0_10* CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_ShapeT_CombatMathUtilities_Point(const void* source);
};

// Copies 0x10 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_10* BlockA0_10::CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_ShapeT_CombatMathUtilities_Point(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x10);
    return this;
}
}   // namespace ns_CombatMathUtilities_GenericShape_ctor_CombatMathUtilities_ShapeT_CombatMathUtilities_Point
