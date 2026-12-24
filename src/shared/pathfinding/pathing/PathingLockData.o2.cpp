// Functions of shared/pathfinding/pathing/PathingLockData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x14077b0e0
namespace ns_BSTFactoryManager_RegisterFactory_u_int_IBSTCreator_BSPathingLockData {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_u_int_IBSTCreator_BSPathingLockData(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingLockData(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_u_int_IBSTCreator_BSPathingLockData(Arg* first, Arg* second)
{
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingLockData(&member, first, &second);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_u_int_IBSTCreator_BSPathingLockData

// @f4 0x14077b100
namespace ns_BSTScatterTableBase_Rehash_PathingLockData {
struct Entry
{
    uint32_t key;       // 0x00
    uint32_t pad04;
    uint64_t value;     // 0x08
    void* next;         // 0x10
};

struct Table
{
    uint32_t pad00;
    uint32_t capacity;      // 0x04
    uint32_t freeCount;     // 0x08
    uint32_t lastFree;      // 0x0c
    uint64_t pad10;
    Entry inlineEntries[0x40];    // 0x18
    Entry* entries;               // 0x618

    void BSTScatterTableBase_Rehash_PathingLockData();
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed) throw();
void BSTScatterTableKernel_SetAt_PathingLockData_2(Table* table, Entry* entries, uint32_t hash, Entry* entry) throw();

// Doubles the capacity (0x40 initially), switches back to the inline storage and re-inserts the old entries.
void Table::BSTScatterTableBase_Rehash_PathingLockData()
{
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 0x40;
    entries = inlineEntries;
    capacity = newCapacity;
    freeCount = newCapacity;
    lastFree = newCapacity;
    if (entries && newCapacity)
    {
        Entry* entry = entries;
        for (uint32_t i = newCapacity; i > 0; --i, ++entry)
            entry->next = 0;
    }
    if (oldEntries && oldCapacity)
    {
        uint32_t remaining = oldCapacity;
        do
        {
            --remaining;
            if (oldEntries->next)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, oldEntries->key, 0);
                BSTScatterTableKernel_SetAt_PathingLockData_2(this, entries, hash, oldEntries);
            }
            ++oldEntries;
        } while (remaining);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PathingLockData

// @f4 0x14077b1c0
namespace ns_BSTScatterTableKernel_SetAt_PathingLockData_2 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PathingLockData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_PathingLockData_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PathingLockData(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PathingLockData_2

// @f4 0x14077b310
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingLockData {
struct BSTScatterTableEntry;
struct IBSTCreatorBase;

// Tag type telling the insert step that the replaced value is discarded.
struct NoOpPreviousValueFunctor
{
};

// BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingLockData> const*,
//   BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
//   BSTStaticHashMapBase<...>::Allocator, 64> >   // src: PDB 1.10.155
class BSTScatterTableBase
{
public:
    // src: PDB 1.10.155
    bool SetAtImpl(uint32_t* a_key, IBSTCreatorBase* const* a_value);

private:
    // the insert kernel (size, free count, last-free slot, terminator) and the inline 64-entry storage
    uint8_t m_kernelAndStorage[0x618];
    BSTScatterTableEntry* pTable;  // 0x618, the entry array the kernel inserts into
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_crc, uint32_t a_data, uint32_t a_seed);  // BSCRC32::GenerateCRC
extern bool BSTScatterTableKernel_SetAt_PathingLockData(BSTScatterTableBase* a_table, BSTScatterTableEntry* a_entries, uint32_t a_hash,
                          uint32_t* a_key, IBSTCreatorBase* const* a_value,
                          NoOpPreviousValueFunctor& a_prevValueFunctor);
extern void BSTScatterTableBase_Rehash_PathingLockData(BSTScatterTableBase* a_table);

bool BSTScatterTableBase::SetAtImpl(uint32_t* a_key, IBSTCreatorBase* const* a_value)
{
    // the CRC goes through an out-parameter; the hash kept for the retry survives the calls
    uint32_t hash;
    {
        uint32_t crc;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&crc, *a_key, 0);
        hash = crc;
    }

    NoOpPreviousValueFunctor prevValueFunctor;
    bool result = BSTScatterTableKernel_SetAt_PathingLockData(this, this->pTable, hash, a_key, a_value, prevValueFunctor);
    while (!result) {
        BSTScatterTableBase_Rehash_PathingLockData(this);
        result = BSTScatterTableKernel_SetAt_PathingLockData(this, this->pTable, hash, a_key, a_value, prevValueFunctor);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingLockData
