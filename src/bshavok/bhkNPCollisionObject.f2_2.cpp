// Functions of bshavok/bhkNPCollisionObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141d805c0
namespace ns_bhkNPCollisionObject_GetMassFromSystemData {
// The entry selected by the owner's current cursor carries the index of a record.
struct RecordEntry {
    uint32_t unused0;
    uint32_t unused1;
    uint32_t unused2;
    uint32_t recordIndex;
    uint8_t remainder[0x50];
};

// Records hold a value used as the divisor.
struct Record {
    float unused;
    float value;
    uint8_t remainder[0x68];
};

// Opaque table owner; only the table pointer and the cursor are read here.
struct RecordTable {
    uint8_t opaque[0x100];
};

struct RecordOwner {
    uint8_t padding[0x20];
    RecordTable* table;
    uint32_t cursor;
};

extern "C" {
RecordEntry* bhkPhysicsSystem_GetBodyCinfo(RecordTable* table, uint32_t index);
Record* bhkPhysicsSystem_GetMotionCinfo(RecordTable* table, uint32_t index);

// Returns the reciprocal of the selected record's value, or zero when the
// cursor, the record or the value is not usable.
float bhkNPCollisionObject_GetMassFromSystemData(RecordOwner* owner)
{
    float result = 0.0f;
    uint32_t cursor = owner->cursor;
    RecordEntry* entry = bhkPhysicsSystem_GetBodyCinfo(owner->table, cursor);
    uint32_t recordIndex = entry->recordIndex;
    if (recordIndex != 0x7fffffffu) {
        Record* record = bhkPhysicsSystem_GetMotionCinfo(owner->table, recordIndex);
        if (record->value > 0.0f) {
            record = bhkPhysicsSystem_GetMotionCinfo(owner->table, entry->recordIndex);
            result = 1.0f / record->value;
        }
    }
    return result;
}
}
}   // namespace ns_bhkNPCollisionObject_GetMassFromSystemData
