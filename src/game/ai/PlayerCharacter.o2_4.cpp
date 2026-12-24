// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140ef43f0
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerCharacter_5 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x1f];
    Item* item;

    void BSTAnimationGraphDataChannel_ResetImpl_PlayerCharacter_5();
};

void ActorMovementDeltaSmoothedChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_ResetImpl_PlayerCharacter_5()
{
    ActorMovementDeltaSmoothedChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerCharacter_5

// @f4 0x140ef4400
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerCharacter_6 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void BSTAnimationGraphDataChannel_ResetImpl_PlayerCharacter_6();
};

void PlayerControllerYSumChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_ResetImpl_PlayerCharacter_6()
{
    PlayerControllerYSumChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerCharacter_6

// @f4 0x140ef4410
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerCharacter_7 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void BSTAnimationGraphDataChannel_ResetImpl_PlayerCharacter_7();
};

void PlayerDirectionSmoothedChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_ResetImpl_PlayerCharacter_7()
{
    PlayerDirectionSmoothedChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerCharacter_7

// @f4 0x140ef4420
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerCharacter_8 {
void PlayerFirstSpeedSmoothedChannel_Actor_float_Reset(void *adjusted, void *value);

void BSTAnimationGraphDataChannel_ResetImpl_PlayerCharacter_8(void *object) {
  char *bytes = static_cast<char *>(object);
  void *value = *reinterpret_cast<void **>(bytes + 0x48);
  PlayerFirstSpeedSmoothedChannel_Actor_float_Reset(bytes + 0x20, value);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerCharacter_8

// @f4 0x140ef4430
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerCharacter_9 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x1f];
    Item* item;

    void BSTAnimationGraphDataChannel_ResetImpl_PlayerCharacter_9();
};

void ActorMovementDeltaSmoothedChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_ResetImpl_PlayerCharacter_9()
{
    ActorMovementDeltaSmoothedChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerCharacter_9

// @f4 0x140ef4440
namespace ns_BSTScatterTableKernel_RoundUp_PlayerCharacter {
uint32_t BSTScatterTableKernel_RoundUp_PlayerCharacter(uint32_t count)
{
    uint32_t result = 1;
    uint32_t attempts = result + 30;
    if (count > result)
    {
        while (attempts-- != 0 && (result += result) < count)
        {
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_RoundUp_PlayerCharacter

// @f4 0x140ef4470
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_SayOnceTimeStampStruct_Set_u_int_SayOnceTimeStampStruct {
struct Arg1;
struct Object;
struct Arg2;

struct Arg1
{
	unsigned int u0;
};

#pragma pack(push, 1)
struct Object
{
	unsigned int u0;
	unsigned __int64 u4;
};
#pragma pack(pop)

struct Arg2
{
	unsigned __int64 u0;
};

void BSTScatterTableDefaultKVStorage_unsigned_int_SayOnceTimeStampStruct_Set_u_int_SayOnceTimeStampStruct(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apThis->u0 = apArg1->u0;
	unsigned __int64 v0 = apArg2->u0;
	apThis->u4 = v0;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_SayOnceTimeStampStruct_Set_u_int_SayOnceTimeStampStruct

// @f4 0x140ef4480
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_SayOnceTimeStampStruct_Set_BSTScatterTableDefaultKVStorage_u_int_SayOnceTimeStampStruct {
struct Arg1;
struct Object;

#pragma pack(push, 1)
struct Arg1
{
	unsigned int u0;
	unsigned __int64 u4;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct Object
{
	unsigned int u0;
	unsigned __int64 u4;
};
#pragma pack(pop)

void BSTScatterTableDefaultKVStorage_unsigned_int_SayOnceTimeStampStruct_Set_BSTScatterTableDefaultKVStorage_u_int_SayOnceTimeStampStruct(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	unsigned __int64 v0 = apArg1->u4;
	apThis->u4 = v0;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_SayOnceTimeStampStruct_Set_BSTScatterTableDefaultKVStorage_u_int_SayOnceTimeStampStruct

// @f4 0x140ef4490
namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_SetAllocSize {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_NiAVObject_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_NiAVObject_BSScrapArrayAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_SetAllocSize

// @f4 0x140ef44d0
namespace ns_BSTArray_SetAllocSize_PlayerCharacter {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_PlayerCharacter(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_PlayerCharacter(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 4);
}
}   // namespace ns_BSTArray_SetAllocSize_PlayerCharacter

// @f4 0x140ef4510
namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_SetAllocSize {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 280);
}
}   // namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_SetAllocSize

// @f4 0x140ef45c0
namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_8 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PlayerCharacter(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_PlayerCharacter_8(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PlayerCharacter(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_8

// @f4 0x140ef4710
namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_9 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PlayerCharacter_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_PlayerCharacter_9(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PlayerCharacter_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_9

// @f4 0x140ef4860
namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_10 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_PlayerCharacter_10(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_10

// @f4 0x140ef4a00
namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_11 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PlayerCharacter_4(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_PlayerCharacter_11(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PlayerCharacter_4(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_11

// @f4 0x140ef4b50
namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_12 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PlayerCharacter_5(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_PlayerCharacter_12(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PlayerCharacter_5(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_12

// @f4 0x140ef4ca0
namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_13 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PlayerCharacter_6(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_PlayerCharacter_13(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PlayerCharacter_6(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_13

// @f4 0x140ef4df0
namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_14 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PlayerCharacter_7(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_PlayerCharacter_14(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PlayerCharacter_7(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_14

// @f4 0x140ef4f40
namespace ns_NiTMapBase_SetAt_u_int_u_char {
// Local family reference: task-0820, adapted after independent review to this target's 32-bit key and value byte at node+0xc.
// Reference: FNV nitmapbase.cpp insertion; target key is 32-bit and value is one byte.
struct Node {Node* next;unsigned int key;unsigned char value;};
struct Map {virtual void slot0();virtual unsigned int Hash(unsigned int);virtual bool Equals(unsigned int,unsigned int);virtual void Initialize(Node*,unsigned int,unsigned char);virtual void slot4();virtual Node* Allocate();unsigned int buckets;Node** table;unsigned int count;void NiTMapBase_SetAt_u_int_u_char(unsigned int,unsigned char);};
void Map::NiTMapBase_SetAt_u_int_u_char(unsigned int key,unsigned char value){unsigned int index=Hash(key);Node* item=table[index];while(item){if(Equals(key,item->key)){item->value=value;return;}item=item->next;}item=Allocate();Initialize(item,key,value);item->next=table[index];table[index]=item;++count;}
}   // namespace ns_NiTMapBase_SetAt_u_int_u_char

// @f4 0x140ef5000
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_SayOnceTimeStampStruct {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_PlayerCharacter(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_PlayerCharacter(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_SayOnceTimeStampStruct(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_PlayerCharacter(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_PlayerCharacter(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_SayOnceTimeStampStruct

// @f4 0x140ef5090
namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_QuestTargetArray {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_PlayerCharacter_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_PlayerCharacter_2(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESQuest_QuestTargetArray(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_PlayerCharacter_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_PlayerCharacter_2(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_QuestTargetArray

// @f4 0x140ef5120
namespace ns_BSTScatterTableBase_SetAtImpl_TESFaction_CrimeGoldStruct {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_PlayerCharacter_3(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_PlayerCharacter_3(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESFaction_CrimeGoldStruct(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_PlayerCharacter_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_PlayerCharacter_3(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESFaction_CrimeGoldStruct

// @f4 0x140ef51b0
namespace ns_BSTScatterTableBase_SetAtImpl_TESFaction_FriendshipFactionsStruct {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_PlayerCharacter_4(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_PlayerCharacter_4(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESFaction_FriendshipFactionsStruct(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_PlayerCharacter_4(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_PlayerCharacter_4(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESFaction_FriendshipFactionsStruct

// @f4 0x140ef5240
namespace ns_BSTScatterTableBase_SetAtImpl_TESFaction_StolenItemValueStruct {
struct TableKey;

struct TableValue
{
    uint32_t first;
    uint32_t second;
};

struct TableEntry
{
    TableKey* key;
    TableValue value;
    TableEntry* next;
};

struct PointerTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_PlayerCharacter_5(PointerTable* table, TableEntry* entries, uint32_t hash,
                   TableKey* const* key, const TableValue* value, bool* inserted);
void BSTScatterTableBase_Rehash_PlayerCharacter_5(PointerTable* table);

void BSTScatterTableBase_SetAtImpl_TESFaction_StolenItemValueStruct(PointerTable* table, TableKey* const* key, const TableValue* value)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&computedHash, *key, 0);
    const uint32_t hash = computedHash;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_PlayerCharacter_5(table, table->entries, hash, key, value, &inserted))
        BSTScatterTableBase_Rehash_PlayerCharacter_5(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESFaction_StolenItemValueStruct

// @f4 0x140ef52d0
namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_8 {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_PlayerCharacter_6(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_PlayerCharacter_6(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_PlayerCharacter_8(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_PlayerCharacter_6(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_PlayerCharacter_6(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_8

// @f4 0x140ef5360
namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_9 {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_PlayerCharacter_7(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_PlayerCharacter_7(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_PlayerCharacter_9(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_PlayerCharacter_7(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_PlayerCharacter_7(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_9

// @f4 0x140ef5480
namespace ns_PlayerCharacter_SetCannibal {
class PlayerCharacter;

// src: RTTI (slot 224 of PlayerCharacter's vtable); the function's name is not known. It does nothing (an empty virtual function).
void PlayerCharacter_SetCannibal(PlayerCharacter* object)
{
}
}   // namespace ns_PlayerCharacter_SetCannibal

// @f4 0x140ef5490
namespace ns_TESObjectLIGH_SetColor {
// The object this function writes. Only the one field it touches is declared; everything
// before it is unnamed space. Modelling: nothing in the executable names this type, the pack
// carries no class, and nothing anywhere in the image refers to the function that writes it.
struct PackedTriple
{
    unsigned char space[0x150];
    unsigned int triple;
};

// Packs three bytes into one word and stores it: the first byte lands in bits 0-7, the second
// in bits 8-15 and the third in bits 16-23, each placed by its byte weight. Bits 24-31 are
// left zero, so only three of the four bytes of the word are ever set.
//
// src: TESObjectLIGH_SetColor - nothing in the executable names it: no symbol at this address, no string
// or fourcc loaded here, no cross-reference of any kind to the address (so neither a caller nor
// a vtable), no unwind record for it either, and no named symbol anywhere in its page block.
void TESObjectLIGH_SetColor(PackedTriple* triple, unsigned char low, unsigned char middle, unsigned char high)
{
    triple->triple = (middle * 0x100) | (high * 0x10000) | low;
}
}   // namespace ns_TESObjectLIGH_SetColor

// @f4 0x140ef54b0
namespace ns_PlayerCharacter_SetCombatGroup {
// src: reasoned - set qword at 0xc78
void PlayerCharacter_SetCombatGroup(void* self, long long value)
{
    *(long long*)((char*)self + 0xc78) = value;
}
}   // namespace ns_PlayerCharacter_SetCombatGroup

// @f4 0x140ef54c0
namespace ns_PlayerCharacter_SetDialogueCameraConsiderResume {
extern "C" void PlayerCharacter_SetDialogueCameraConsiderResume(void* rcx, uint32_t edx)
{
    uint8_t* target = (uint8_t*)rcx + 0xe01;

    uint8_t mask = static_cast<uint8_t>(edx & 1);
    uint8_t shifted = static_cast<uint8_t>(mask << 6);

    *target = (*target & 0xBF) | shifted;
}
}   // namespace ns_PlayerCharacter_SetDialogueCameraConsiderResume

// @f4 0x140ef54e0
namespace ns_BSFadeNode_SetDrawFadingEnabled {
// mov byte ptr [rip -> BSFadeNode_bDrawFadingEnabled], cl. // src: reasoned name

extern "C" { extern unsigned char BSFadeNode_bDrawFadingEnabled; }

void BSFadeNode_SetDrawFadingEnabled(char v)
{
    BSFadeNode_bDrawFadingEnabled = v;
}
}   // namespace ns_BSFadeNode_SetDrawFadingEnabled

// @f4 0x140ef54f0
namespace ns_TESPackage_SetFlyProceduralFastTravelLand {
// TESPackage_SetFlyProceduralFastTravelLand: sets or clears flag 0x4000 of the 16-bit flags at +0x2A.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t unk28;  // 28
    uint16_t flags;  // 2A

    void TESPackage_SetFlyProceduralFastTravelLand(bool a_set);
};

void Object::TESPackage_SetFlyProceduralFastTravelLand(bool a_set)
{
    if (a_set) {
        flags |= 0x4000;
    } else {
        flags &= ~0x4000;
    }
}
}   // namespace ns_TESPackage_SetFlyProceduralFastTravelLand

// @f4 0x140ef5510
namespace ns_PlayerCamera_SetFreeCameraRotation {
struct Obj {
    char m_pad[0x1a6];
    unsigned char m_value;
};

void PlayerCamera_SetFreeCameraRotation(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_PlayerCamera_SetFreeCameraRotation

// @f4 0x140ef5520
namespace ns_PlayerCharacter_SetIdleChatter {
void PlayerCharacter_SetIdleChatter(void *object, uint8_t value) {
  uint8_t *flag =
      reinterpret_cast<uint8_t *>(static_cast<char *>(object) + 0xe02);
  *flag &= 0xfe;
  *flag |= value & 1;
}
}   // namespace ns_PlayerCharacter_SetIdleChatter

// @f4 0x140ef5540
namespace ns_BGSInstancedQuestObjective_SetInstanceID {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
void BGSInstancedQuestObjective_SetInstanceID(UnknownRecord* record, int value)
{
    record->unk08 = value;
}
}   // namespace ns_BGSInstancedQuestObjective_SetInstanceID

// @f4 0x140ef5550
namespace ns_PlayerCharacter_SetLastRiddenMount {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* f0f8; void* f100; void* f108; void* f110; void* f118; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160; void* f168; void* f170; void* f178; void* f180; void* f188; void* f190; void* f198; void* f1a0; void* f1a8; void* f1b0; void* f1b8; void* f1c0; void* f1c8; void* f1d0; void* f1d8; void* f1e0; void* f1e8; void* f1f0; void* f1f8; void* f200; void* f208; void* f210; void* f218; void* f220; void* f228; void* f230; void* f238; void* f240; void* f248; void* f250; void* f258; void* f260; void* f268; void* f270; void* f278; void* f280; void* f288; void* f290; void* f298; void* f2a0; void* f2a8; void* f2b0; void* f2b8; void* f2c0; void* f2c8; void* f2d0; void* f2d8; void* f2e0; void* f2e8; void* f2f0; void* f2f8; void* f300; void* f308; void* f310; void* f318; void* f320; void* f328; void* f330; void* f338; void* f340; void* f348; void* f350; void* f358; void* f360; void* f368; void* f370; void* f378; void* f380; void* f388; void* f390; void* f398; void* f3a0; void* f3a8; void* f3b0; void* f3b8; void* f3c0; void* f3c8; void* f3d0; void* f3d8; void* f3e0; void* f3e8; void* f3f0; void* f3f8; void* f400; void* f408; void* f410; void* f418; void* f420; void* f428; void* f430; void* f438; void* f440; void* f448; void* f450; void* f458; void* f460; void* f468; void* f470; void* f478; void* f480; void* f488; void* f490; void* f498; void* f4a0; void* f4a8; void* f4b0; void* f4b8; void* f4c0; void* f4c8; void* f4d0; void* f4d8; void* f4e0; void* f4e8; void* f4f0; void* f4f8; void* f500; void* f508; void* f510; void* f518; void* f520; void* f528; void* f530; void* f538; void* f540; void* f548; void* f550; void* f558; void* f560; void* f568; void* f570; void* f578; void* f580; void* f588; void* f590; void* f598; void* f5a0; void* f5a8; void* f5b0; void* f5b8; void* f5c0; void* f5c8; void* f5d0; void* f5d8; void* f5e0; void* f5e8; void* f5f0; void* f5f8; void* f600; void* f608; void* f610; void* f618; void* f620; void* f628; void* f630; void* f638; void* f640; void* f648; void* f650; void* f658; void* f660; void* f668; void* f670; void* f678; void* f680; void* f688; void* f690; void* f698; void* f6a0; void* f6a8; void* f6b0; void* f6b8; void* f6c0; void* f6c8; void* f6d0; void* f6d8; void* f6e0; void* f6e8; void* f6f0; void* f6f8; void* f700; void* f708; void* f710; void* f718; void* f720; void* f728; void* f730; void* f738; void* f740; void* f748; void* f750; void* f758; void* f760; void* f768; void* f770; void* f778; void* f780; void* f788; void* f790; void* f798; void* f7a0; void* f7a8; void* f7b0; void* f7b8; void* f7c0; void* f7c8; void* f7d0; void* f7d8; void* f7e0; void* f7e8; void* f7f0; void* f7f8; void* f800; void* f808; void* f810; void* f818; void* f820; void* f828; void* f830; void* f838; void* f840; void* f848; void* f850; void* f858; void* f860; void* f868; void* f870; void* f878; void* f880; void* f888; void* f890; void* f898; void* f8a0; void* f8a8; void* f8b0; void* f8b8; void* f8c0; void* f8c8; void* f8d0; void* f8d8; void* f8e0; void* f8e8; void* f8f0; void* f8f8; void* f900; void* f908; void* f910; void* f918; void* f920; void* f928; void* f930; void* f938; void* f940; void* f948; void* f950; void* f958; void* f960; void* f968; void* f970; void* f978; void* f980; void* f988; void* f990; void* f998; void* f9a0; void* f9a8; void* f9b0; void* f9b8; void* f9c0; void* f9c8; void* f9d0; void* f9d8; void* f9e0; void* f9e8; void* f9f0; void* f9f8; void* fa00; void* fa08; void* fa10; void* fa18; void* fa20; void* fa28; void* fa30; void* fa38; void* fa40; void* fa48; void* fa50; void* fa58; void* fa60; void* fa68; void* fa70; void* fa78; void* fa80; void* fa88; void* fa90; void* fa98; void* faa0; void* faa8; void* fab0; void* fab8; void* fac0; void* fac8; void* fad0; void* fad8; void* fae0; void* fae8; void* faf0; void* faf8; void* fb00; void* fb08; void* fb10; void* fb18; void* fb20; void* fb28; void* fb30; void* fb38; void* fb40; void* fb48; void* fb50; void* fb58; void* fb60; void* fb68; void* fb70; void* fb78; void* fb80; void* fb88; void* fb90; void* fb98; void* fba0; void* fba8; int fbb0;
    int value;
};

// src: reasoned - field accessor at offset 0xbb4
void PlayerCharacter_SetLastRiddenMount(Self* self, const int* src)
{
    self->value = *src;
}
}   // namespace ns_PlayerCharacter_SetLastRiddenMount

// @f4 0x140ef5560
namespace ns_PlayerCharacter_SetLastUsedThrownWeapon {
// src: reasoned - set qword at 0xda0
void PlayerCharacter_SetLastUsedThrownWeapon(void* self, long long value)
{
    *(long long*)((char*)self + 0xda0) = value;
}
}   // namespace ns_PlayerCharacter_SetLastUsedThrownWeapon

// @f4 0x140ef5570
namespace ns_TESObjectREFR_SetParentCellSimple {
// src: reasoned - set qword at 0xb8
void TESObjectREFR_SetParentCellSimple(void* self, long long value)
{
    *(long long*)((char*)self + 0xb8) = value;
}
}   // namespace ns_TESObjectREFR_SetParentCellSimple

// @f4 0x140ef5580
namespace ns_ProcessLists_SetPlayerActionsCommentTimer {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* f0f8; void* f100; void* f108; void* f110; void* f118; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160; void* f168; void* f170; void* f178; void* f180; void* f188; void* f190; void* f198; void* f1a0; void* f1a8; void* f1b0; void* f1b8; void* f1c0; void* f1c8; void* f1d0; void* f1d8; void* f1e0; void* f1e8; void* f1f0; void* f1f8;
    float value;
};

// src: reasoned - field accessor at offset 0x200
void ProcessLists_SetPlayerActionsCommentTimer(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_ProcessLists_SetPlayerActionsCommentTimer

// @f4 0x140ef5590
namespace ns_TESObjectREFR_SetPlayerRefr {
// TESObjectREFR_SetPlayerRefr: stores self into a global pointer slot.
// src: reasoned â€” RIP-relative qword store to a DAT_-bound global.
extern "C" void* TESObjectREFR_pPlayerRefr;

void TESObjectREFR_SetPlayerRefr(void* self) {
    TESObjectREFR_pPlayerRefr = self;
}
}   // namespace ns_TESObjectREFR_SetPlayerRefr

// @f4 0x140ef55a0
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_SetSize {
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<uint, BSScrapArrayAllocator>
struct UintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UintArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, newSize, 4  /* sizeof(uint) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, 4  /* sizeof(uint) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_SetSize

// @f4 0x140ef5630
namespace ns_BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_SetSize

// @f4 0x140ef56c0
namespace ns_BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_SetSize

// @f4 0x140ef5750
namespace ns_BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_SetSize {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem {
    uint32_t pad[3];
    uint32_t t;
    Elem() : t(0xFF7FFFFFu) {}
};

struct Arr : public BSTArrayHeapAllocator {
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem* p = reinterpret_cast<Elem*>(data) + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem();
            ++p;
        }
    }

    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x140ef5750
bool Arr::SetSize(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (reinterpret_cast<Elem*>(data)) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > capacity) {
            if (capacity == 0) {
                bResult = BSTArrayHeapAllocator_Allocate(this, auiNewSize, sizeof(Elem));
            } else {
                bResult = BSTArrayHeapAllocator_Reallocate(this, auiNewSize, uiSize, 0, 0, sizeof(Elem));
            }
            if (bResult) {
                ConstructRange(uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            ConstructRange(uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_SetSize

// @f4 0x140ef5860
namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* pAllocator, unsigned int auiCount, unsigned int auiItemSize);  // BSTArrayHeapAllocator::Allocate
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* pAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);  // BSTArrayHeapAllocator::Reallocate


// src: PC_PDB_2019 (BGSInstancedQuestObjective, 16 bytes)
class BGSInstancedQuestObjective
{
public:
    BGSInstancedQuestObjective() : pObjective(0), uiInstanceID(0) {}

    void* pObjective;            // +0x00
    unsigned __int64 uiInstanceID; // +0x08
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItems = (T*)this->data + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i)
            new (&pItems[i]) T();
    }

    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItems = (T*)this->data + auiStart;
        while (auiCount--)
        {
            pItems->~T();
            ++pItems;
        }
    }
};

// src: PC_PDB_2019 0x140ef5860
template <>
bool BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    typedef BGSInstancedQuestObjective T;
    bool bResult = true;
    if (!aiNewSize)
    {
        if (this->data)
        {
            DestructItems(0, size);
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else if (aiNewSize > this->capacity)
    {
        if (!this->capacity)
            bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        else
            bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        if (bResult)
            ConstructItems(size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        DestructItems(aiNewSize, size - aiNewSize);
    }
    else
    {
        ConstructItems(size, aiNewSize - size);
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_SetSize

// @f4 0x140ef5b40
namespace ns_NiTMapBase_SetValue_NiTMapItem_u_int_u_char_u_int_u_char {
// A node of a hash-map bucket chain: the link to the next item, the key, and
// the value stored under it.
struct MapItem
{
    MapItem* next;      // 0x00
    unsigned int key;   // 0x08
    unsigned char val;  // 0x0C
};

// Stores a key and its value into an item the map has already allocated.
void NiTMapBase_SetValue_NiTMapItem_u_int_u_char_u_int_u_char(MapItem* unusedThis, MapItem* item, unsigned int key, unsigned char val)
{
    item->key = key;
    item->val = val;
}
}   // namespace ns_NiTMapBase_SetValue_NiTMapItem_u_int_u_char_u_int_u_char

// @f4 0x140ef5b50
namespace ns_BSTOptional_SetValueIfDifferent {
class Actor;

template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
    bool operator==(const BSUntypedPointerHandle& rhs) const {
        return handle == rhs.handle;
    }
};

template <class T, class Base>
class BSPointerHandle : public Base {
};

template <class T>
class BSTOptional {
public:
    union {
        int align;
        char buffer[sizeof(T)];
    } AlignedBuffer;
    bool hasValue;

    bool operator==(const T& arValue) const {
        return hasValue && (*reinterpret_cast<const T*>(AlignedBuffer.buffer) == arValue);
    }

    bool SetValueIfDifferent(const T& arValue);
};

template <>
bool BSTOptional<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >::SetValueIfDifferent(
    const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arValue) {
    bool changed = !(*this == arValue);
    if (changed) {
        if (hasValue) {
            *reinterpret_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(AlignedBuffer.buffer) = arValue;
        } else {
            new (AlignedBuffer.buffer) BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >(arValue);
            hasValue = true;
        }
    }
    return changed;
}
}   // namespace ns_BSTOptional_SetValueIfDifferent

// @f4 0x140ef5c50
namespace ns_PlayerCharacter_SetVampireFeed {
class PlayerCharacter;

// src: RTTI (slot 226 of PlayerCharacter's vtable); the function's name is not known. It does nothing (an empty virtual function).
void PlayerCharacter_SetVampireFeed(PlayerCharacter* object)
{
}
}   // namespace ns_PlayerCharacter_SetVampireFeed

// @f4 0x140ef5c60
namespace ns_PlayerCharacter_ShouldDoCharacterUpdate {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
};


void PlayerCharacter_ShouldDoCharacterUpdate(Object* apArg1)
{
    apArg1->vf142();
}
}   // namespace ns_PlayerCharacter_ShouldDoCharacterUpdate

// @f4 0x140ef5c70
namespace ns_PlayerCharacter_ShouldRespondToActorCollision {
class PlayerCharacter;

bool PlayerCharacter_ShouldRespondToActorCollision(const PlayerCharacter*)
{
    return false;
}
}   // namespace ns_PlayerCharacter_ShouldRespondToActorCollision

// @f4 0x140ef5c80
namespace ns_Sky_SkipWeatherTransition {
struct Object
{
    void Sky_SkipWeatherTransition();

    uint8_t unk00[0x394];
    uint32_t flags; // 0x394
};

// Sets flag 0x1000000.
void Object::Sky_SkipWeatherTransition()
{
    flags |= 0x1000000;
}
}   // namespace ns_Sky_SkipWeatherTransition

// @f4 0x140ef5c90
namespace ns_BSTInterpolator_StartInterpolation_PlayerCharacter {
// Current time in milliseconds.
extern uint64_t appTimer_uiLastTime;

struct NiPoint2
{
    float x;
    float y;
};

struct EaseOutInterpolator
{
};

struct GetCurrentPositionFunctor
{
};

struct PointInterpolator
{
    EaseOutInterpolator interpolate;    // 00
    GetCurrentPositionFunctor current;  // 01
    NiPoint2 start;                     // 04
    NiPoint2 finish;                    // 0C
    float duration;                     // 14
    float startTime;                    // 18
    bool finished;                      // 1C

    void BSTInterpolator_StartInterpolation(EaseOutInterpolator& interpolator, GetCurrentPositionFunctor& positionFunctor, NiPoint2 from, NiPoint2 to, float milliseconds, float startPercent);
};

void PointInterpolator::BSTInterpolator_StartInterpolation(EaseOutInterpolator&, GetCurrentPositionFunctor&, NiPoint2 from, NiPoint2 to, float milliseconds, float startPercent)
{
    start = from;
    finish = to;
    float now = static_cast<float>(appTimer_uiLastTime);
    finished = false;
    startTime = now - milliseconds * startPercent;
    duration = milliseconds;
}
}   // namespace ns_BSTInterpolator_StartInterpolation_PlayerCharacter

// @f4 0x140ef5ce0
namespace ns_BSTInterpolator_StartInterpolation_NiPoint2_NiPoint2_float_float {
class NiPoint2 {
public:
    float x;
    float y;
};

class EaseOutInterpolator;
class GetCurrentPositionFunctor;
extern uint64_t appTimer_uiLastTime;

template <class T, class Interpolator, class PositionFunctor>
class BSTInterpolator {
public:
    void StartInterpolation(T startValue, T endValue, float duration, float startFraction);

private:
    char precedingFields[4];
    T start;
    T end;
    float interpolationDuration;
    float interpolationStartTime;
    bool finished;
};

// src: PC_PDB_2019 0x140ef5ce0
template <>
void BSTInterpolator<NiPoint2, EaseOutInterpolator, GetCurrentPositionFunctor>::StartInterpolation(
    NiPoint2 startValue, NiPoint2 endValue, float duration, float startFraction) {
    start = startValue;
    end = endValue;
    const float currentTime = static_cast<float>(appTimer_uiLastTime);
    interpolationStartTime = currentTime - duration * startFraction;
    interpolationDuration = duration;
    finished = false;
}
}   // namespace ns_BSTInterpolator_StartInterpolation_NiPoint2_NiPoint2_float_float

// @f4 0x140ef5d20
namespace ns_PlayerCharacter_StopCombat {
void PlayerCharacter_StopPlayerCombat();

void PlayerCharacter_StopCombat(void)
{
    PlayerCharacter_StopPlayerCombat();
    return;
}
}   // namespace ns_PlayerCharacter_StopCombat

// @f4 0x140ef5d30
namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_StrCmp_BSStringT_char_260_FixedLengthMemoryManagementPol_bool {
struct Obj0ef5 {
    char unk0[0x108];
    const char* str;
};

int __fastcall fn_140ef5d30(Obj0ef5* a, Obj0ef5* b, bool caseInsensitive) {
    const char* sb = b->str ? b->str : "";
    const char* sa = a->str ? a->str : "";
    if (sb) {
        if (caseInsensitive) {
            return _stricmp(sa, sb);
        }
        return strcmp(sa, sb);
    }
    return a->str != 0;
}
}   // namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_StrCmp_BSStringT_char_260_FixedLengthMemoryManagementPol_bool

// @f4 0x140ef5da0
namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_StrCmp_char_bool {
class NamedObject
{
public:
    int BSStringT_char_260_FixedLengthMemoryManagementPol_StrCmp(const char* other, bool ignoreCase);

    char pad00[0x108];
    const char* name;       // 0x108
};

int NamedObject::BSStringT_char_260_FixedLengthMemoryManagementPol_StrCmp(const char* other, bool ignoreCase)
{
    const char* mine = name ? name : "";
    if (other)
    {
        if (ignoreCase)
            return _stricmp(mine, other);
        return strcmp(mine, other);
    }
    return name != 0;
}
}   // namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_StrCmp_char_bool

// @f4 0x140ef5e00
namespace ns_BSTEventSource_BobbleheadCollected_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BobbleheadCollected_Event_UnregisterSink

// @f4 0x140ef5fa0
namespace ns_BSTEventSource_Bounty_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_Bounty_Event_UnregisterSink

// @f4 0x140ef6140
namespace ns_BSTEventSource_ChestLooted_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ChestLooted_Event_UnregisterSink

// @f4 0x140ef62e0
namespace ns_BSTEventSource_CorpseEaten_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_CorpseEaten_Event_UnregisterSink

// @f4 0x140ef6480
namespace ns_BSTEventSource_CriticalHitEvent_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_CriticalHitEvent_Event_UnregisterSink

// @f4 0x140ef6620
namespace ns_BSTEventSource_CustomMarkerUpdate_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_3(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_3(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_CustomMarkerUpdate_Event_UnregisterSink

// @f4 0x140ef67c0
namespace ns_BSTEventSource_DaysJailed_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_DaysJailed_Event_UnregisterSink

// @f4 0x140ef6960
namespace ns_BSTEventSource_FatmanDeaths_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_4(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_4(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_FatmanDeaths_Event_UnregisterSink

// @f4 0x140ef6b00
namespace ns_BSTEventSource_FinePaid_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_FinePaid_Event_UnregisterSink

// @f4 0x140ef6ca0
namespace ns_BSTEventSource_FirstThirdPersonSwitch_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_5(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_5(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_FirstThirdPersonSwitch_Event_UnregisterSink

// @f4 0x140ef6e40
namespace ns_BSTEventSource_FusionCoreConsumed_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_6(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_6(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_FusionCoreConsumed_Event_UnregisterSink

// @f4 0x140ef6fe0
namespace ns_BSTEventSource_FusionCoreEjected_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_7(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_7(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_FusionCoreEjected_Event_UnregisterSink

// @f4 0x140ef7180
namespace ns_BSTEventSource_HolotapeStateChanged_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_8(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_8(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_HolotapeStateChanged_Event_UnregisterSink

// @f4 0x140ef7320
namespace ns_BSTEventSource_InvestmentMade_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_9(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_9(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_InvestmentMade_Event_UnregisterSink

// @f4 0x140ef74c0
namespace ns_BSTEventSource_ItemCrafted_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_ItemCrafted_Event_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_ItemCrafted_Event_UnregisterSink

// @f4 0x140ef7660
namespace ns_BSTEventSource_ItemPickpocketed_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_10(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_ItemPickpocketed_Event_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_PlayerCharacter_10(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_ItemPickpocketed_Event_UnregisterSink

// @f4 0x140ef7800
namespace ns_BSTEventSource_ItemSteal_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_ItemSteal_Event_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_ItemSteal_Event_UnregisterSink

// @f4 0x140ef79a0
namespace ns_BSTEventSource_JailEscape_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_JailEscape_Event_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_JailEscape_Event_UnregisterSink

// @f4 0x140ef7b40
namespace ns_BSTEventSource_Jailing_Event_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_Jailing_Event_UnregisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_Jailing_Event_UnregisterSink

// @f4 0x140ef7ce0
namespace ns_BSTEventSource_JunkItemFound_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_11(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_JunkItemFound_Event_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_PlayerCharacter_11(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_JunkItemFound_Event_UnregisterSink

// @f4 0x140ef7e80
namespace ns_BSTEventSource_LevelIncrease_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_12(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_LevelIncrease_Event_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_PlayerCharacter_12(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_LevelIncrease_Event_UnregisterSink

// @f4 0x140ef8020
namespace ns_BSTEventSource_LocationMarkerArrayUpdate_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_13(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_LocationMarkerArrayUpdate_Event_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_PlayerCharacter_13(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_LocationMarkerArrayUpdate_Event_UnregisterSink

// @f4 0x140ef81c0
namespace ns_BSTEventSource_MineDisarmed_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_14(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_14(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_MineDisarmed_Event_UnregisterSink

// @f4 0x140ef8360
namespace ns_BSTEventSource_MysteriousStrangerVisits_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_15(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_15(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_MysteriousStrangerVisits_Event_UnregisterSink

// @f4 0x140ef8500
namespace ns_BSTEventSource_PlayerActiveEffectChanged_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_16(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_16(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_PlayerActiveEffectChanged_Event_UnregisterSink

// @f4 0x140ef86a0
namespace ns_BSTEventSource_PlayerAddicted_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_17(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_17(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_PlayerAddicted_Event_UnregisterSink

// @f4 0x140ef8840
namespace ns_BSTEventSource_PlayerCharacterQuestEvent_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_18(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_18(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_PlayerCharacterQuestEvent_Event_UnregisterSink

// @f4 0x140ef89e0
namespace ns_BSTEventSource_PlayerDifficultySettingChanged_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_19(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_19(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_PlayerDifficultySettingChanged_Event_UnregisterSink

// @f4 0x140ef8b80
namespace ns_BSTEventSource_PlayerInDialogueChanged_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_20(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_20(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_PlayerInDialogueChanged_Event_UnregisterSink

// @f4 0x140ef8d20
namespace ns_BSTEventSource_PlayerLifeStateChanged_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_21(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_21(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_PlayerLifeStateChanged_Event_UnregisterSink

// @f4 0x140ef8ec0
namespace ns_BSTEventSource_PoisonedWeapon_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_22(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_22(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_PoisonedWeapon_Event_UnregisterSink

// @f4 0x140ef9060
namespace ns_BSTEventSource_RelationshipChange_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_23(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_23(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_RelationshipChange_Event_UnregisterSink

// @f4 0x140ef9200
namespace ns_BSTEventSource_RicochetHit_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_RicochetHit_Event_UnregisterSink

// @f4 0x140ef93a0
namespace ns_BSTEventSource_SandmanKill_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_SandmanKill_Event_UnregisterSink

// @f4 0x140ef9540
namespace ns_BSTEventSource_SpeechChallengeSucceeded_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_24(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_24(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_SpeechChallengeSucceeded_Event_UnregisterSink

// @f4 0x140ef96e0
namespace ns_BSTEventSource_TerminalHacked_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_25(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_25(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_TerminalHacked_Event_UnregisterSink

// @f4 0x140ef9880
namespace ns_BSTEventSource_TravelMarkerStateChange_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_26(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_26(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_TravelMarkerStateChange_Event_UnregisterSink

// @f4 0x140ef9a20
namespace ns_BSTEventSource_WeaponAttack_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacter_27(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacter_27(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_WeaponAttack_Event_UnregisterSink

// @f4 0x140ef9bc0
namespace ns_BSTEventSource_UnregisterSink_BSTEventSink_BSTValueRequestEvent_PlayerAutoAimActorEvent {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_HUDDataModel_7(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink_BSTEventSink_BSTValueRequestEvent_PlayerAutoAimActorEvent(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_HUDDataModel_7(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_UnregisterSink_BSTEventSink_BSTValueRequestEvent_PlayerAutoAimActorEvent

// @f4 0x140ef9d60
namespace ns_BSTEventSource_UnregisterSink_BSTEventSink_BSTValueRequestEvent_PlayerCommandTypeEvent {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_HUDRolloverModel_9(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink_BSTEventSink_BSTValueRequestEvent_PlayerCommandTypeEvent(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_HUDRolloverModel_9(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_UnregisterSink_BSTEventSink_BSTValueRequestEvent_PlayerCommandTypeEvent

// @f4 0x140ef9f00
namespace ns_PlayerCharacter_UpdateCharacterControllerSimulationSettings {
class PlayerCharacter;

// src: RTTI (slot 210 of PlayerCharacter's vtable); the function's name is not known. It does nothing (an empty virtual function).
void PlayerCharacter_UpdateCharacterControllerSimulationSettings(PlayerCharacter* object)
{
}
}   // namespace ns_PlayerCharacter_UpdateCharacterControllerSimulationSettings

// @f4 0x140ef9f10
namespace ns_PlayerCharacter_UpdateCombat {
class PlayerCharacter;

// src: RTTI (slot 255 of PlayerCharacter's vtable); the function's name is not known. It does nothing (an empty virtual function).
void PlayerCharacter_UpdateCombat(PlayerCharacter* object)
{
}
}   // namespace ns_PlayerCharacter_UpdateCombat

// @f4 0x140ef9f20
namespace ns_PlayerCharacter_UpdateCombatControllerSettings {
// Does nothing (an empty override or callback).
void PlayerCharacter_UpdateCombatControllerSettings()
{
}
}   // namespace ns_PlayerCharacter_UpdateCombatControllerSettings

// @f4 0x140ef9f30
namespace ns_PlayerCharacter_UpdateFadeSettings {
// Does nothing (an empty override or callback).
void PlayerCharacter_UpdateFadeSettings()
{
}
}   // namespace ns_PlayerCharacter_UpdateFadeSettings

// @f4 0x140ef9f40
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_begin {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint8_t unknown010[0x8];
    uint32_t unknown018;
};

uint64_t* BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_begin(Object* object, uint64_t* result)
{
    if (object->unknown018 == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_begin

// @f4 0x140ef9f70
namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_begin

// @f4 0x140ef9f90
namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_begin

// @f4 0x140ef9fb0
namespace ns_BSTArray_begin_PlayerCharacter {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_PlayerCharacter(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerCharacter

// @f4 0x140ef9fd0
namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_begin

// @f4 0x140ef9ff0
namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_begin

// @f4 0x142aa9b40
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter

// @f4 0x142aa9b70
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayerCharacter {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayerCharacter()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayerCharacter

// @f4 0x142aa9b80
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_PlayerCharacter {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_PlayerCharacter

// @f4 0x142aa9bd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter {
void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter

// @f4 0x142aa9be0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_2

// @f4 0x142aa9bf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_3

// @f4 0x142aa9c00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_4

// @f4 0x142aa9c10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_5

// @f4 0x142aa9c20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_6 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_6();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_6

// @f4 0x142aa9c30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_7 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_7();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_7()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_7);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_7

// @f4 0x142aa9c40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_8 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_8();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_8()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_8);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_8

// @f4 0x142aa9c50
namespace ns_init_PlayerCharacter_hPrisonContainer {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int PlayerCharacter_hPrisonContainer;

void init_PlayerCharacter_hPrisonContainer()
{
	PlayerCharacter_hPrisonContainer = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_PlayerCharacter_hPrisonContainer

// @f4 0x142aa9c60
namespace ns_init_BSAttachTechniques_AttachTechniqueM_PlayerCharacter {
void atexit_BSAttachTechniques_AttachTechniqueM_PlayerCharacter();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSAttachTechniques_AttachTechniqueM_PlayerCharacter()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_PlayerCharacter);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_PlayerCharacter

// @f4 0x142aa9c70
namespace ns_init_CrimeGoldMapLock {
extern unsigned char CrimeGoldMapLock[];
void BSReadWriteLock_ctor(void*);

void init_CrimeGoldMapLock()
{
    BSReadWriteLock_ctor(CrimeGoldMapLock);
}
}   // namespace ns_init_CrimeGoldMapLock

// @f4 0x142aa9c80
namespace ns_init_CurrentSayOnceInfosMapLock {
extern int CurrentSayOnceInfosMapLock_uiLockCount;

void init_CurrentSayOnceInfosMapLock()
{
    CurrentSayOnceInfosMapLock_uiLockCount = 0;
}
}   // namespace ns_init_CurrentSayOnceInfosMapLock

// @f4 0x142aa9c90
namespace ns_init_DEG_15_PlayerCharacter {
extern float DEG_1_PlayerCharacter;
extern float real_41700000;
extern float DEG_15_PlayerCharacter;

void init_DEG_15_PlayerCharacter()
{
	DEG_15_PlayerCharacter = real_41700000 * DEG_1_PlayerCharacter;
}
}   // namespace ns_init_DEG_15_PlayerCharacter

// @f4 0x142aa9cb0
namespace ns_init_DEG_180_PlayerCharacter {
extern float DEG_1_PlayerCharacter;
extern float real_43340000;
extern float DEG_180_PlayerCharacter;

void init_DEG_180_PlayerCharacter()
{
	DEG_180_PlayerCharacter = real_43340000 * DEG_1_PlayerCharacter;
}
}   // namespace ns_init_DEG_180_PlayerCharacter

// @f4 0x142aa9cd0
namespace ns_init_DEG_1_PlayerCharacter {
extern float DEG_TO_RAD_PlayerCharacter;
extern float DEG_1_PlayerCharacter;

void init_DEG_1_PlayerCharacter()
{
    DEG_1_PlayerCharacter = DEG_TO_RAD_PlayerCharacter;
}
}   // namespace ns_init_DEG_1_PlayerCharacter

// @f4 0x142aa9cf0
namespace ns_init_DEG_360_PlayerCharacter {
extern float DEG_1_PlayerCharacter;
extern float real_43b40000;
extern float DEG_360_PlayerCharacter;

void init_DEG_360_PlayerCharacter()
{
	DEG_360_PlayerCharacter = real_43b40000 * DEG_1_PlayerCharacter;
}
}   // namespace ns_init_DEG_360_PlayerCharacter

// @f4 0x142aa9d10
namespace ns_init_DEG_45_PlayerCharacter {
extern float DEG_1_PlayerCharacter;
extern float real_42340000;
extern float DEG_45_PlayerCharacter;

void init_DEG_45_PlayerCharacter()
{
	DEG_45_PlayerCharacter = real_42340000 * DEG_1_PlayerCharacter;
}
}   // namespace ns_init_DEG_45_PlayerCharacter

// @f4 0x142aa9d30
namespace ns_init_DEG_90_PlayerCharacter {
extern float DEG_1_PlayerCharacter;
extern float real_42b40000;
extern float DEG_90_PlayerCharacter;

void init_DEG_90_PlayerCharacter()
{
	DEG_90_PlayerCharacter = real_42b40000 * DEG_1_PlayerCharacter;
}
}   // namespace ns_init_DEG_90_PlayerCharacter

// @f4 0x142aa9d50
namespace ns_init_SpellExpiredFeedback_DataA {
extern unsigned char SpellExpiredFeedback_DataA_iSize[];
void BSTArrayBase_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_SpellExpiredFeedback_DataA();

void init_SpellExpiredFeedback_DataA()
{
    BSTArrayBase_ctor(SpellExpiredFeedback_DataA_iSize);
    atexit_atonexit(atexit_SpellExpiredFeedback_DataA);
}
}   // namespace ns_init_SpellExpiredFeedback_DataA

// @f4 0x142aa9d70
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PlayerCharacter {
extern unsigned char EmptyIdentifierSC_PlayerCharacter[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PlayerCharacter()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_PlayerCharacter, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PlayerCharacter

// @f4 0x142aa9d80
namespace ns_init_PerkUtilities_GrenadeEquipIndex {
extern int BGSEquipIndex_INVALID;
extern int PerkUtilities_GrenadeEquipIndex;

void init_PerkUtilities_GrenadeEquipIndex()
{
	PerkUtilities_GrenadeEquipIndex = BGSEquipIndex_INVALID;
}
}   // namespace ns_init_PerkUtilities_GrenadeEquipIndex

// @f4 0x142aa9d90
namespace ns_init_PerkUtilities_GrenadeTrajectoryNameC {
class BSFixedString;

extern BSFixedString GrenadeTrajectoryNameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PerkUtilities_GrenadeTrajectoryNameC();

// src: The initializer's string literal supplies the name.
void InitializeGrenadeTrajectoryFixedString()
{
    BSFixedString_ctor_char(&GrenadeTrajectoryNameC, "GrenadeTrajectory");
    atexit_atonexit(atexit_PerkUtilities_GrenadeTrajectoryNameC);
}
}   // namespace ns_init_PerkUtilities_GrenadeTrajectoryNameC

// @f4 0x142aa9dc0
namespace ns_init_PerkUtilities_HighlightedObjectMap {
void atexit_atonexit(void (*)());
void atexit_PerkUtilities_HighlightedObjectMap();

void init_PerkUtilities_HighlightedObjectMap()
{
    atexit_atonexit(atexit_PerkUtilities_HighlightedObjectMap);
}
}   // namespace ns_init_PerkUtilities_HighlightedObjectMap

// @f4 0x142aa9dd0
namespace ns_init_MapMarkerLock {
extern int MapMarkerLock_uiLockCount;

void init_MapMarkerLock()
{
    MapMarkerLock_uiLockCount = 0;
}
}   // namespace ns_init_MapMarkerLock

// @f4 0x142aa9de0
namespace ns_init_NeckBoneNameG {
class BSFixedString;

extern BSFixedString NeckBoneNameG;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_NeckBoneNameG();
extern int atexit_atonexit(void (*cleanup)());

void init_NeckBoneNameG()
{
    BSFixedString_ctor_char(&NeckBoneNameG, "Neck");
    atexit_atonexit(atexit_NeckBoneNameG);
}
}   // namespace ns_init_NeckBoneNameG

// @f4 0x142aa9e10
namespace ns_init_SpellExpiredFeedback_RWLock {
extern unsigned char SpellExpiredFeedback_RWLock[];
void BSReadWriteLock_ctor(void*);

void init_SpellExpiredFeedback_RWLock()
{
    BSReadWriteLock_ctor(SpellExpiredFeedback_RWLock);
}
}   // namespace ns_init_SpellExpiredFeedback_RWLock

// @f4 0x142aa9fa0
namespace ns_init_bDialogueCameraDrawDebug {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDialogueCameraDrawDebug_2;   // INISetting "bDialogueCameraDrawDebug:Interface"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDialogueCameraDrawDebug();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDialogueCameraDrawDebug:Interface": registers it with the INISettingCollection.
// src: STRING "bDialogueCameraDrawDebug:Interface" (the key of the setting at bDialogueCameraDrawDebug_2)
void InitINISetting_bDialogueCameraDrawDebug_Interface()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDialogueCameraDrawDebug_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bDialogueCameraDrawDebug);
}
}   // namespace ns_init_bDialogueCameraDrawDebug

// @f4 0x142aaa2a0
namespace ns_init_bLowHealthIModEnabled {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bLowHealthIModEnabled_2;   // INISetting "bLowHealthIModEnabled:Display"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bLowHealthIModEnabled();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bLowHealthIModEnabled:Display": registers it with the INISettingCollection.
// src: STRING "bLowHealthIModEnabled:Display" (the key of the setting at bLowHealthIModEnabled_2)
void InitINISetting_bLowHealthIModEnabled_Display()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bLowHealthIModEnabled_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bLowHealthIModEnabled);
}
}   // namespace ns_init_bLowHealthIModEnabled

// @f4 0x142aaa360
namespace ns_init_bPlayDialogueRotationsS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bPlayDialogueRotationsS;   // INISetting "bPlayDialogueRotations:Dialogue"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bPlayDialogueRotationsS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPlayDialogueRotations:Dialogue": registers it with the INISettingCollection.
// src: STRING "bPlayDialogueRotations:Dialogue" (the key of the setting at bPlayDialogueRotationsS)
void InitINISetting_bPlayDialogueRotations_Dialogue()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bPlayDialogueRotationsS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bPlayDialogueRotationsS);
}
}   // namespace ns_init_bPlayDialogueRotationsS

// @f4 0x142aaa3c0
namespace ns_init_bPlayerGrabThrowEnable {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bPlayerGrabThrowEnable_2;   // INISetting "bPlayerGrabThrowEnable:Gameplay"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bPlayerGrabThrowEnable();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPlayerGrabThrowEnable:Gameplay": registers it with the INISettingCollection.
// src: STRING "bPlayerGrabThrowEnable:Gameplay" (the key of the setting at bPlayerGrabThrowEnable_2)
void InitINISetting_bPlayerGrabThrowEnable_Gameplay()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bPlayerGrabThrowEnable_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bPlayerGrabThrowEnable);
}
}   // namespace ns_init_bPlayerGrabThrowEnable

// @f4 0x142aaa660
namespace ns_init_bhkConvert_fBS2HkScaleSC_PlayerCharacter {
extern float fHk2BSScaleSC_PlayerCharacter;
extern float fBS2HkScaleSC_PlayerCharacter;

float init_bhkConvert_fBS2HkScaleSC_PlayerCharacter()
{
    fBS2HkScaleSC_PlayerCharacter = 1.0f / fHk2BSScaleSC_PlayerCharacter;
    return 1.0f / fHk2BSScaleSC_PlayerCharacter;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PlayerCharacter

// @f4 0x142aaaae0
namespace ns_init_fLowHealthIModInterval {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fLowHealthIModInterval_2;
void DestroyINISetting_fLowHealthIModInterval_Display();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fLowHealthIModInterval:Display"
void InitINISetting_fLowHealthIModInterval_Display()
{
    INISettingCollection::Register(&fLowHealthIModInterval_2, 2.0f);
    atexit_atonexit(DestroyINISetting_fLowHealthIModInterval_Display);
}
}   // namespace ns_init_fLowHealthIModInterval

// @f4 0x142aaaca0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerCharacter {
extern float DEG_15_PlayerCharacter;
extern float fMaxAngleToConsiderForwardC_PlayerCharacter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerCharacter()
{
    fMaxAngleToConsiderForwardC_PlayerCharacter = DEG_15_PlayerCharacter;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerCharacter

// @f4 0x142aaad30
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter {
extern float DEG_15_PlayerCharacter;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter = DEG_15_PlayerCharacter;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter

// @f4 0x142aab220
namespace ns_init_fPlayerFirstPowerArmorDecelerationDampenTimeS {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fPlayerFirstPowerArmorDecelerationDampenTimeS;
void DestroyINISetting_fPlayerFirstPowerArmorDecelerationDampenTime_Controls();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPlayerFirstPowerArmorDecelerationDampenTime:Controls"
void InitINISetting_fPlayerFirstPowerArmorDecelerationDampenTime_Controls()
{
    INISettingCollection::Register(&fPlayerFirstPowerArmorDecelerationDampenTimeS, 0.1f);
    atexit_atonexit(DestroyINISetting_fPlayerFirstPowerArmorDecelerationDampenTime_Controls);
}
}   // namespace ns_init_fPlayerFirstPowerArmorDecelerationDampenTimeS

// @f4 0x142aab290
namespace ns_init_fPlayerGrabThrowImpulseBase {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fPlayerGrabThrowImpulseBase_2;
void DestroyINISetting_fPlayerGrabThrowImpulseBase_Gameplay();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPlayerGrabThrowImpulseBase:Gameplay"
void InitINISetting_fPlayerGrabThrowImpulseBase_Gameplay()
{
    INISettingCollection::Register(&fPlayerGrabThrowImpulseBase_2, 250.0f);
    atexit_atonexit(DestroyINISetting_fPlayerGrabThrowImpulseBase_Gameplay);
}
}   // namespace ns_init_fPlayerGrabThrowImpulseBase

// @f4 0x142aab300
namespace ns_init_fPlayerGrabThrowImpulseMax {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fPlayerGrabThrowImpulseMax_2;
void DestroyINISetting_fPlayerGrabThrowImpulseMax_Gameplay();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPlayerGrabThrowImpulseMax:Gameplay"
void InitINISetting_fPlayerGrabThrowImpulseMax_Gameplay()
{
    INISettingCollection::Register(&fPlayerGrabThrowImpulseMax_2, 1000.0f);
    atexit_atonexit(DestroyINISetting_fPlayerGrabThrowImpulseMax_Gameplay);
}
}   // namespace ns_init_fPlayerGrabThrowImpulseMax

// @f4 0x142aab3e0
namespace ns_init_fPlayerHealthSaveOnPauseLimit {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fPlayerHealthSaveOnPauseLimit_2;
void DestroyINISetting_fPlayerHealthSaveOnPauseLimit_GamePlay();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPlayerHealthSaveOnPauseLimit:GamePlay"
void InitINISetting_fPlayerHealthSaveOnPauseLimit_GamePlay()
{
    INISettingCollection::Register(&fPlayerHealthSaveOnPauseLimit_2, 0.25f);
    atexit_atonexit(DestroyINISetting_fPlayerHealthSaveOnPauseLimit_GamePlay);
}
}   // namespace ns_init_fPlayerHealthSaveOnPauseLimit

// @f4 0x142aab450
namespace ns_init_fPlayerThirdAccelerationDampenTimeS {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fPlayerThirdAccelerationDampenTimeS;
void DestroyINISetting_fPlayerThirdAccelerationDampenTime_Controls();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPlayerThirdAccelerationDampenTime:Controls"
void InitINISetting_fPlayerThirdAccelerationDampenTime_Controls()
{
    INISettingCollection::Register(&fPlayerThirdAccelerationDampenTimeS, 0.25f);
    atexit_atonexit(DestroyINISetting_fPlayerThirdAccelerationDampenTime_Controls);
}
}   // namespace ns_init_fPlayerThirdAccelerationDampenTimeS

// @f4 0x142aab7d0
namespace ns_init_Movement_Constants_fSmallAngleS_PlayerCharacter {
extern float DEG_1_PlayerCharacter;
extern float fSmallAngleS_PlayerCharacter;

void init_Movement_Constants_fSmallAngleS_PlayerCharacter()
{
    fSmallAngleS_PlayerCharacter = DEG_1_PlayerCharacter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PlayerCharacter

// @f4 0x142aab7f0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PlayerCharacter {
extern float DEG_1_PlayerCharacter;
extern float fSmallAngleSpeedS_PlayerCharacter;

void init_Movement_Constants_fSmallAngleSpeedS_PlayerCharacter()
{
    fSmallAngleSpeedS_PlayerCharacter = DEG_1_PlayerCharacter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PlayerCharacter

// @f4 0x142aab9d0
namespace ns_init_PerkUtilities_hGrenadeTrajectory {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int PerkUtilities_hGrenadeTrajectory;

void init_PerkUtilities_hGrenadeTrajectory()
{
	PerkUtilities_hGrenadeTrajectory = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_PerkUtilities_hGrenadeTrajectory

// @f4 0x142aab9e0
namespace ns_init_hPipBoyLightGoboTexture {
void atexit_atonexit(void (*)());
void atexit_hPipBoyLightGoboTexture();

void init_hPipBoyLightGoboTexture()
{
    atexit_atonexit(atexit_hPipBoyLightGoboTexture);
}
}   // namespace ns_init_hPipBoyLightGoboTexture

// @f4 0x142aab9f0
namespace ns_init_iActorsDismemberedPerFrame {
class Setting;

// INISettingCollection (src: RTTI): the registry the game's INI settings add themselves to.
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the collection singleton
extern Setting iActorsDismemberedPerFrame_2;                 // a statically initialised INI setting
extern __declspec(thread) int etMemContextS_2;  // the thread's current memory context

void SettingT_INISettingCollection_InitCollection();                 // creates the collection singleton on first use
void atexit_iActorsDismemberedPerFrame();                 // removes the setting again at exit
int atexit_atonexit(void (*func)());    // registers an exit callback

// Registers the setting with the INI collection under memory context 99 and schedules its removal at exit.
void init_iActorsDismemberedPerFrame()
{
    int savedContext = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->AddSetting(&iActorsDismemberedPerFrame_2);
    etMemContextS_2 = savedContext;
    atexit_atonexit(atexit_iActorsDismemberedPerFrame);
}
}   // namespace ns_init_iActorsDismemberedPerFrame

// @f4 0x142aabc30
namespace ns_init_spContainerOwner {
extern int BSUntypedPointerHandle_21_5_hNull;
extern unsigned char spContainerOwner_PlayerCharacter[];
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);
void atexit_atonexit(void (*)());
void atexit_spContainerOwner();

void init_spContainerOwner()
{
    {
        int tmp;
        tmp = BSUntypedPointerHandle_21_5_hNull;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&tmp, spContainerOwner_PlayerCharacter);
    }
    atexit_atonexit(atexit_spContainerOwner);
}
}   // namespace ns_init_spContainerOwner

// @f4 0x142aabc60
namespace ns_init_PerkUtilities_spGrenadeTrajectoryEffect {
void atexit_atonexit(void (*)());
void atexit_PerkUtilities_spGrenadeTrajectoryEffect();

void init_PerkUtilities_spGrenadeTrajectoryEffect()
{
    atexit_atonexit(atexit_PerkUtilities_spGrenadeTrajectoryEffect);
}
}   // namespace ns_init_PerkUtilities_spGrenadeTrajectoryEffect

// @f4 0x142aabc70
namespace ns_init_PerkUtilities_spGrenadeTrajectoryPreload {
void atexit_atonexit(void (*)());
void atexit_PerkUtilities_spGrenadeTrajectoryPreload();

void init_PerkUtilities_spGrenadeTrajectoryPreload()
{
    atexit_atonexit(atexit_PerkUtilities_spGrenadeTrajectoryPreload);
}
}   // namespace ns_init_PerkUtilities_spGrenadeTrajectoryPreload

// @f4 0x142aabce0
namespace ns_init_bhkConvert_vBS2HkScaleSC_PlayerCharacter {
extern float fBS2HkScaleSC_PlayerCharacter;
extern float vBS2HkScaleSC_PlayerCharacter;
extern float vBS2HkScaleSC_m128_f32_1_PlayerCharacter;
extern float vBS2HkScaleSC_m128_f32_2_PlayerCharacter;

void init_bhkConvert_vBS2HkScaleSC_PlayerCharacter()
{
	vBS2HkScaleSC_PlayerCharacter = fBS2HkScaleSC_PlayerCharacter;
	vBS2HkScaleSC_m128_f32_1_PlayerCharacter = fBS2HkScaleSC_PlayerCharacter;
	vBS2HkScaleSC_m128_f32_2_PlayerCharacter = fBS2HkScaleSC_PlayerCharacter;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PlayerCharacter

// @f4 0x142aabd10
namespace ns_init_bhkConvert_vHk2BSScaleSC_PlayerCharacter {
extern float fHk2BSScaleSC_PlayerCharacter;
extern float vHk2BSScaleSC_PlayerCharacter;
extern float vHk2BSScaleSC_m128_f32_1_PlayerCharacter;
extern float vHk2BSScaleSC_m128_f32_2_PlayerCharacter;

void init_bhkConvert_vHk2BSScaleSC_PlayerCharacter()
{
	vHk2BSScaleSC_PlayerCharacter = fHk2BSScaleSC_PlayerCharacter;
	vHk2BSScaleSC_m128_f32_1_PlayerCharacter = fHk2BSScaleSC_PlayerCharacter;
	vHk2BSScaleSC_m128_f32_2_PlayerCharacter = fHk2BSScaleSC_PlayerCharacter;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PlayerCharacter

// @f4 0x142be0210
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter

// @f4 0x142be0270
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter

// @f4 0x142be0280
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_2

// @f4 0x142be0290
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_3

// @f4 0x142be02a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_4

// @f4 0x142be02b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_5

// @f4 0x142be02c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_6

// @f4 0x142be02d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_7 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_7()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_7

// @f4 0x142be02e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_8 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_8()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_PlayerCharacter_8

// @f4 0x142be02f0
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_PlayerCharacter {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_PlayerCharacter;
void BSTScatterTableBase_dtor_BGSAttachTechniques_2(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_PlayerCharacter() { BSTScatterTableBase_dtor_BGSAttachTechniques_2(&AttachTechniqueM_at_8_PlayerCharacter); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_PlayerCharacter

// @f4 0x142be0300
namespace ns_atexit_SpellExpiredFeedback_DataA {
extern uint32_t SpellExpiredFeedback_DataA;
extern void* SpellExpiredFeedback_DataA_ExtendedBuffer_Core_Buffer_InternalA_0;
extern uint32_t SpellExpiredFeedback_DataA_iSize;

void BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_DestructItems(void* array, int first, uint32_t count);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* array);
void BSTArrayBase_dtor(void* object);

void atexit_SpellExpiredFeedback_DataA()
{
    if ((SpellExpiredFeedback_DataA & 0x80000000) || SpellExpiredFeedback_DataA_ExtendedBuffer_Core_Buffer_InternalA_0)
    {
        BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_DestructItems(&SpellExpiredFeedback_DataA, 0, SpellExpiredFeedback_DataA_iSize);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&SpellExpiredFeedback_DataA);
        SpellExpiredFeedback_DataA_iSize = 0;
    }
    BSTArrayBase_dtor(&SpellExpiredFeedback_DataA_iSize);
}
}   // namespace ns_atexit_SpellExpiredFeedback_DataA

// @f4 0x142be0360
namespace ns_atexit_PerkUtilities_GrenadeTrajectoryNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GrenadeTrajectoryNameC;
void BSFixedString_dtor(void *object);

void atexit_PerkUtilities_GrenadeTrajectoryNameC() { BSFixedString_dtor(&GrenadeTrajectoryNameC); }
}   // namespace ns_atexit_PerkUtilities_GrenadeTrajectoryNameC

// @f4 0x142be0370
namespace ns_atexit_PerkUtilities_HighlightedObjectMap {
extern unsigned char PerkUtilities_HighlightedObjectMap_at_8[];
void BSTScatterTableBase_KillTable_PlayerCharacter(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_PlayerCharacter(void*);
void BSTScatterTableKernel_NoOpFunctor_PlayerCharacter();

void atexit_PerkUtilities_HighlightedObjectMap()
{
    BSTScatterTableBase_KillTable_PlayerCharacter(PerkUtilities_HighlightedObjectMap_at_8, BSTScatterTableKernel_NoOpFunctor_PlayerCharacter, 1);
    BSTScatterTableKernel_dtor_PlayerCharacter(PerkUtilities_HighlightedObjectMap_at_8);
}
}   // namespace ns_atexit_PerkUtilities_HighlightedObjectMap

// @f4 0x142be03a0
namespace ns_atexit_NeckBoneNameG {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NeckBoneNameG;
void BSFixedString_dtor(void *object);

void atexit_NeckBoneNameG() { BSFixedString_dtor(&NeckBoneNameG); }
}   // namespace ns_atexit_NeckBoneNameG

// @f4 0x142be03b0
namespace ns_atexit_PlayerCharacter_SwitchBehaviorGraph_SnapHeadTrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SnapHeadTrack;
void BSFixedString_dtor(void *object);

void atexit_PlayerCharacter_SwitchBehaviorGraph_SnapHeadTrack() { BSFixedString_dtor(&SnapHeadTrack); }
}   // namespace ns_atexit_PlayerCharacter_SwitchBehaviorGraph_SnapHeadTrack

// @f4 0x142be04c0
namespace ns_atexit_bDialogueCameraDrawDebug {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDialogueCameraDrawDebug:Interface".
extern SettingT<INISettingCollection> bDialogueCameraDrawDebug_2;

// Exit-time destructor of the INI setting "bDialogueCameraDrawDebug:Interface".  src: STRING "bDialogueCameraDrawDebug:Interface" (the setting's key)
void DestroyINISetting_bDialogueCameraDrawDebug_Interface()
{
    bDialogueCameraDrawDebug_2.~SettingT();
}
}   // namespace ns_atexit_bDialogueCameraDrawDebug

// @f4 0x142be06c0
namespace ns_atexit_bLowHealthIModEnabled {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bLowHealthIModEnabled:Display".
extern SettingT<INISettingCollection> bLowHealthIModEnabled_2;

// Exit-time destructor of the INI setting "bLowHealthIModEnabled:Display".  src: STRING "bLowHealthIModEnabled:Display" (the setting's key)
void DestroyINISetting_bLowHealthIModEnabled_Display()
{
    bLowHealthIModEnabled_2.~SettingT();
}
}   // namespace ns_atexit_bLowHealthIModEnabled

// @f4 0x142be0740
namespace ns_atexit_bPlayDialogueRotationsS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bPlayDialogueRotations:Dialogue".
extern SettingT<INISettingCollection> bPlayDialogueRotationsS;

// Exit-time destructor of the INI setting "bPlayDialogueRotations:Dialogue".  src: STRING "bPlayDialogueRotations:Dialogue" (the setting's key)
void DestroyINISetting_bPlayDialogueRotations_Dialogue()
{
    bPlayDialogueRotationsS.~SettingT();
}
}   // namespace ns_atexit_bPlayDialogueRotationsS

// @f4 0x142be0780
namespace ns_atexit_bPlayerGrabThrowEnable {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bPlayerGrabThrowEnable:Gameplay".
extern SettingT<INISettingCollection> bPlayerGrabThrowEnable_2;

// Exit-time destructor of the INI setting "bPlayerGrabThrowEnable:Gameplay".  src: STRING "bPlayerGrabThrowEnable:Gameplay" (the setting's key)
void DestroyINISetting_bPlayerGrabThrowEnable_Gameplay()
{
    bPlayerGrabThrowEnable_2.~SettingT();
}
}   // namespace ns_atexit_bPlayerGrabThrowEnable

// @f4 0x142be0940
namespace ns_atexit_BobbleheadCollected_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_2;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_2;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_2;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_BobbleheadCollected_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_2);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_2);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_2);
}
}   // namespace ns_atexit_BobbleheadCollected_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be0a30
namespace ns_atexit_Bounty_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_3;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_3;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_3;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_Bounty_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_3);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_3);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_3);
}
}   // namespace ns_atexit_Bounty_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be0b20
namespace ns_atexit_ChestLooted_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_2(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_4;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_4;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_4;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_2(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_ChestLooted_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_4);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_4);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_4);
}
}   // namespace ns_atexit_ChestLooted_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be0c10
namespace ns_atexit_CorpseEaten_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_3(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_5;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_5;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_5;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_3(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_CorpseEaten_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_5);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_5);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_5);
}
}   // namespace ns_atexit_CorpseEaten_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be0d00
namespace ns_atexit_CriticalHitEvent_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_4(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_4(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_CriticalHitEvent_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter);
}
}   // namespace ns_atexit_CriticalHitEvent_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be0df0
namespace ns_atexit_CustomMarkerUpdate_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_5(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_6;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_6;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_6;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_5(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_CustomMarkerUpdate_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_6);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_6);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_6);
}
}   // namespace ns_atexit_CustomMarkerUpdate_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be0ee0
namespace ns_atexit_DaysJailed_anonymous_namespace_QEventSource_evtSource {
// atexit_DaysJailed_anonymous_namespace_QEventSource_evtSource: exit-time destruction of a static array of three arrays, last to first. Each
// array destroys its elements, frees its storage and tears down its count and allocator.

void BSTArray_DestructItems_PlayerCharacter_6(BSTArrayHeapAllocator* a_allocator, uint32_t a_first, uint32_t a_count);
void BSTArrayBase_dtor(BSTArrayBase* a_base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a_allocator);

struct ElementArray
{
    ~ElementArray()
    {
        if (allocator.data) {
            BSTArray_DestructItems_PlayerCharacter_6(&allocator, 0, base.size);
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_7[3];

void atexit_DaysJailed_anonymous_namespace_QEventSource_evtSource()
{
    evtSource_pSinksA_pBuffer_PlayerCharacter_7[2].~ElementArray();
    evtSource_pSinksA_pBuffer_PlayerCharacter_7[1].~ElementArray();
    evtSource_pSinksA_pBuffer_PlayerCharacter_7[0].~ElementArray();
}
}   // namespace ns_atexit_DaysJailed_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be0fd0
namespace ns_atexit_FatmanDeaths_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_7(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_7;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_7;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_7(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_FatmanDeaths_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_7);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_7);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_8);
}
}   // namespace ns_atexit_FatmanDeaths_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be10c0
namespace ns_atexit_FinePaid_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_8;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_8;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_9;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_FinePaid_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_8);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_8);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_9);
}
}   // namespace ns_atexit_FinePaid_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be11b0
namespace ns_atexit_FirstThirdPersonSwitch_anonymous_namespace_QEventSource_evtSource {
extern BSTArrayHeapAllocator evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_36;
extern uint32_t evtSource_pPendingUnregistersA_iSize_PlayerCharacter_2;
extern BSTArrayHeapAllocator evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_36;
extern uint32_t evtSource_pPendingRegistersA_iSize_PlayerCharacter_2;
extern BSTArrayHeapAllocator evtSource_pSinksA_pBuffer_PlayerCharacter_37;
extern uint32_t evtSource_pSinksA_iSize_PlayerCharacter_2;

extern void BSTArray_DestructItems_PlayerCharacter_8(BSTArrayHeapAllocator*, int, uint32_t);
extern void BSTArrayBase_dtor(uint32_t*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

void atexit_FirstThirdPersonSwitch_anonymous_namespace_QEventSource_evtSource()
{
    if (evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_36.data != 0) {
        BSTArray_DestructItems_PlayerCharacter_8(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_36, 0, evtSource_pPendingUnregistersA_iSize_PlayerCharacter_2);
        evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_36.Deallocate();
        evtSource_pPendingUnregistersA_iSize_PlayerCharacter_2 = 0;
    }
    BSTArrayBase_dtor(&evtSource_pPendingUnregistersA_iSize_PlayerCharacter_2);
    BSTArrayHeapAllocator_dtor(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_36);
    if (evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_36.data != 0) {
        BSTArray_DestructItems_PlayerCharacter_8(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_36, 0, evtSource_pPendingRegistersA_iSize_PlayerCharacter_2);
        evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_36.Deallocate();
        evtSource_pPendingRegistersA_iSize_PlayerCharacter_2 = 0;
    }
    BSTArrayBase_dtor(&evtSource_pPendingRegistersA_iSize_PlayerCharacter_2);
    BSTArrayHeapAllocator_dtor(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_36);
    if (evtSource_pSinksA_pBuffer_PlayerCharacter_37.data != 0) {
        BSTArray_DestructItems_PlayerCharacter_8(&evtSource_pSinksA_pBuffer_PlayerCharacter_37, 0, evtSource_pSinksA_iSize_PlayerCharacter_2);
        evtSource_pSinksA_pBuffer_PlayerCharacter_37.Deallocate();
        evtSource_pSinksA_iSize_PlayerCharacter_2 = 0;
    }
    BSTArrayBase_dtor(&evtSource_pSinksA_iSize_PlayerCharacter_2);
    BSTArrayHeapAllocator_dtor(&evtSource_pSinksA_pBuffer_PlayerCharacter_37);
}
}   // namespace ns_atexit_FirstThirdPersonSwitch_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be12a0
namespace ns_atexit_FusionCoreConsumed_anonymous_namespace_QEventSource_evtSource {
struct ArrayStorage
{
    void* entries;
};

struct ArrayCount
{
    uint32_t size;
};

extern ArrayStorage evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_9;
extern ArrayStorage evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_9;
extern ArrayStorage evtSource_pSinksA_pBuffer_PlayerCharacter_10;
extern ArrayCount evtSource_pPendingUnregistersA_iSize_PlayerCharacter;
extern ArrayCount evtSource_pPendingRegistersA_iSize_PlayerCharacter;
extern ArrayCount evtSource_pSinksA_iSize_PlayerCharacter;

void BSTArray_DestructItems_PlayerCharacter_9(ArrayStorage* storage, uint32_t start, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(ArrayCount* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

inline void DestroyArray(ArrayStorage& storage, ArrayCount& count)
{
    if (storage.entries)
    {
        BSTArray_DestructItems_PlayerCharacter_9(&storage, 0, count.size);
        BSTArrayHeapAllocator_Deallocate(&storage);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
    BSTArrayHeapAllocator_dtor(&storage);
}

void atexit_FusionCoreConsumed_anonymous_namespace_QEventSource_evtSource()
{
    DestroyArray(evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_9, evtSource_pPendingUnregistersA_iSize_PlayerCharacter);
    DestroyArray(evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_9, evtSource_pPendingRegistersA_iSize_PlayerCharacter);
    DestroyArray(evtSource_pSinksA_pBuffer_PlayerCharacter_10, evtSource_pSinksA_iSize_PlayerCharacter);
}
}   // namespace ns_atexit_FusionCoreConsumed_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1390
namespace ns_atexit_FusionCoreEjected_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_10(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_10;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_10;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_11;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_10(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_FusionCoreEjected_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_10);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_10);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_11);
}


}   // namespace ns_atexit_FusionCoreEjected_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1480
namespace ns_atexit_HolotapeStateChanged_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_11(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_11;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_11;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_12;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_11(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_HolotapeStateChanged_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_11);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_11);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_12);
}


}   // namespace ns_atexit_HolotapeStateChanged_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1570
namespace ns_atexit_InvestmentMade_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_12(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_12;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_12;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_13;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_12(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_InvestmentMade_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_12);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_12);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_13);
}


}   // namespace ns_atexit_InvestmentMade_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1660
namespace ns_atexit_ItemCrafted_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_13(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_13;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_13;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_14;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_13(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_ItemCrafted_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_13);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_13);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_14);
}


}   // namespace ns_atexit_ItemCrafted_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1750
namespace ns_atexit_ItemPickpocketed_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_14(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_14;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_14;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_15;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_14(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_ItemPickpocketed_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_14);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_14);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_15);
}


}   // namespace ns_atexit_ItemPickpocketed_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1840
namespace ns_atexit_ItemSteal_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_15(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_15;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_15;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_16;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_15(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_ItemSteal_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_15);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_15);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_16);
}


}   // namespace ns_atexit_ItemSteal_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1930
namespace ns_atexit_JailEscape_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_16(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_16;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_16;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_17;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_16(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_JailEscape_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_16);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_16);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_17);
}


}   // namespace ns_atexit_JailEscape_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1a20
namespace ns_atexit_Jailing_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_17;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_17;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_18;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_Jailing_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_17);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_17);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_18);
}


}   // namespace ns_atexit_Jailing_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1b10
namespace ns_atexit_JunkItemFound_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_17(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_18;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_18;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_19;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_17(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_JunkItemFound_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_18);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_18);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_19);
}


}   // namespace ns_atexit_JunkItemFound_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1c00
namespace ns_atexit_LevelIncrease_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_18(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_19;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_19;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_20;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_18(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_LevelIncrease_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_19);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_19);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_20);
}


}   // namespace ns_atexit_LevelIncrease_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1cf0
namespace ns_atexit_LocationMarkerArrayUpdate_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_19(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_20;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_20;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_21;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_19(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_LocationMarkerArrayUpdate_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_20);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_20);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_21);
}


}   // namespace ns_atexit_LocationMarkerArrayUpdate_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1de0
namespace ns_atexit_MineDisarmed_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_20(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_21;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_21;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_22;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_20(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_MineDisarmed_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_21);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_21);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_22);
}


}   // namespace ns_atexit_MineDisarmed_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1ed0
namespace ns_atexit_MysteriousStrangerVisits_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_21(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_22;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_22;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_23;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_21(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_MysteriousStrangerVisits_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_22);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_22);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_23);
}


}   // namespace ns_atexit_MysteriousStrangerVisits_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be1fc0
namespace ns_atexit_PlayerActiveEffectChanged_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_22(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_37;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_37;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_38;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_22(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_PlayerActiveEffectChanged_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_37);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_37);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_38);
}


}   // namespace ns_atexit_PlayerActiveEffectChanged_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be20b0
namespace ns_atexit_PlayerAddicted_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_23(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_23;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_23;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_24;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_23(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_PlayerAddicted_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_23);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_23);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_24);
}
}   // namespace ns_atexit_PlayerAddicted_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be21a0
namespace ns_atexit_PlayerCharacterQuestEvent_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_24(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_35;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_35;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_36;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_24(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_PlayerCharacterQuestEvent_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_35);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_35);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_36);
}
}   // namespace ns_atexit_PlayerCharacterQuestEvent_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2290
namespace ns_atexit_PlayerDifficultySettingChanged_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_25(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_24;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_24;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_25;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_25(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_PlayerDifficultySettingChanged_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_24);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_24);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_25);
}
}   // namespace ns_atexit_PlayerDifficultySettingChanged_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2380
namespace ns_atexit_PlayerInDialogueChanged_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_26(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_25;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_25;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_26;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_26(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_PlayerInDialogueChanged_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_25);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_25);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_26);
}
}   // namespace ns_atexit_PlayerInDialogueChanged_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2470
namespace ns_atexit_PlayerLifeStateChanged_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_27(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_26;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_26;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_27;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_27(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_PlayerLifeStateChanged_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_26);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_26);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_27);
}
}   // namespace ns_atexit_PlayerLifeStateChanged_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2560
namespace ns_atexit_PoisonedWeapon_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_28(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_27;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_27;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_28;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_28(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_PoisonedWeapon_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_27);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_27);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_28);
}
}   // namespace ns_atexit_PoisonedWeapon_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2650
namespace ns_atexit_RelationshipChange_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_29(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_28;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_28;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_29;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_29(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_RelationshipChange_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_28);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_28);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_29);
}
}   // namespace ns_atexit_RelationshipChange_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2740
namespace ns_atexit_RicochetHit_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_30(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_29;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_29;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_30;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_30(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_RicochetHit_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_29);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_29);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_30);
}
}   // namespace ns_atexit_RicochetHit_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2830
namespace ns_atexit_SandmanKill_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_31(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_30;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_30;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_31;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_31(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_SandmanKill_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_30);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_30);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_31);
}
}   // namespace ns_atexit_SandmanKill_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2920
namespace ns_atexit_SpeechChallengeSucceeded_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_32(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_31;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_31;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_32;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_32(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_SpeechChallengeSucceeded_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_31);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_31);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_32);
}
}   // namespace ns_atexit_SpeechChallengeSucceeded_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2a10
namespace ns_atexit_TerminalHacked_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_33(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_32;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_32;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_33;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_33(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_TerminalHacked_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_32);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_32);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_33);
}
}   // namespace ns_atexit_TerminalHacked_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2b00
namespace ns_atexit_TravelMarkerStateChange_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_34(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_34;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_34;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_35;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_34(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_TravelMarkerStateChange_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_34);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_34);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_35);
}
}   // namespace ns_atexit_TravelMarkerStateChange_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2bf0
namespace ns_atexit_WeaponAttack_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PlayerCharacter_35(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_33;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_33;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_34;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PlayerCharacter_35(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_WeaponAttack_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_33);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_33);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_34);
}
}   // namespace ns_atexit_WeaponAttack_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be2e60
namespace ns_atexit_fFirstPersonLookAtVertOffset {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fFirstPersonLookAtVertOffset".
extern SettingT<GameSettingCollection> fFirstPersonLookAtVertOffset_2;

// Exit-time destructor of the game setting "fFirstPersonLookAtVertOffset".  src: STRING "fFirstPersonLookAtVertOffset" (the setting's key)
void DestroyGameSetting_fFirstPersonLookAtVertOffset()
{
    fFirstPersonLookAtVertOffset_2.~SettingT();
}
}   // namespace ns_atexit_fFirstPersonLookAtVertOffset

// @f4 0x142be2f60
namespace ns_atexit_fLowHealthIModInterval {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fLowHealthIModInterval:Display".
extern SettingT<INISettingCollection> fLowHealthIModInterval_2;

// Exit-time destructor of the INI setting "fLowHealthIModInterval:Display".  src: STRING "fLowHealthIModInterval:Display" (the setting's key)
void DestroyINISetting_fLowHealthIModInterval_Display()
{
    fLowHealthIModInterval_2.~SettingT();
}
}   // namespace ns_atexit_fLowHealthIModInterval

// @f4 0x142be2fa0
namespace ns_atexit_fLowHealthIModStrengthMax {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fLowHealthIModStrengthMax:Display".
extern SettingT<INISettingCollection> fLowHealthIModStrengthMax_2;

// Exit-time destructor of the INI setting "fLowHealthIModStrengthMax:Display".  src: STRING "fLowHealthIModStrengthMax:Display" (the setting's key)
void DestroyINISetting_fLowHealthIModStrengthMax_Display()
{
    fLowHealthIModStrengthMax_2.~SettingT();
}
}   // namespace ns_atexit_fLowHealthIModStrengthMax

// @f4 0x142be2fe0
namespace ns_atexit_fLowHealthIModStrengthMin {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fLowHealthIModStrengthMin:Display".
extern SettingT<INISettingCollection> fLowHealthIModStrengthMin_2;

// Exit-time destructor of the INI setting "fLowHealthIModStrengthMin:Display".  src: STRING "fLowHealthIModStrengthMin:Display" (the setting's key)
void DestroyINISetting_fLowHealthIModStrengthMin_Display()
{
    fLowHealthIModStrengthMin_2.~SettingT();
}
}   // namespace ns_atexit_fLowHealthIModStrengthMin

// @f4 0x142be3060
namespace ns_atexit_fMaxCommandTravelShiftMult {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMaxCommandTravelShiftMult:Pathing".
extern SettingT<INISettingCollection> fMaxCommandTravelShiftMult_2;

// Exit-time destructor of the INI setting "fMaxCommandTravelShiftMult:Pathing".  src: STRING "fMaxCommandTravelShiftMult:Pathing" (the setting's key)
void DestroyINISetting_fMaxCommandTravelShiftMult_Pathing()
{
    fMaxCommandTravelShiftMult_2.~SettingT();
}
}   // namespace ns_atexit_fMaxCommandTravelShiftMult

// @f4 0x142be30a0
namespace ns_atexit_fMaxDistanceToPathToFurnitureS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMaxDistanceToPathToFurniture:Pathing".
extern SettingT<INISettingCollection> fMaxDistanceToPathToFurnitureS;

// Exit-time destructor of the INI setting "fMaxDistanceToPathToFurniture:Pathing".  src: STRING "fMaxDistanceToPathToFurniture:Pathing" (the setting's key)
void DestroyINISetting_fMaxDistanceToPathToFurniture_Pathing()
{
    fMaxDistanceToPathToFurnitureS.~SettingT();
}
}   // namespace ns_atexit_fMaxDistanceToPathToFurnitureS

// @f4 0x142be3260
namespace ns_atexit_fPlayerDisableSprintingLoadingCellDistance {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerDisableSprintingLoadingCellDistance:GamePlay".
extern SettingT<INISettingCollection> fPlayerDisableSprintingLoadingCellDistance_2;

// Exit-time destructor of the INI setting "fPlayerDisableSprintingLoadingCellDistance:GamePlay".  src: STRING "fPlayerDisableSprintingLoadingCellDistance:GamePlay" (the setting's key)
void DestroyINISetting_fPlayerDisableSprintingLoadingCellDistance_GamePlay()
{
    fPlayerDisableSprintingLoadingCellDistance_2.~SettingT();
}
}   // namespace ns_atexit_fPlayerDisableSprintingLoadingCellDistance

// @f4 0x142be32a0
namespace ns_atexit_fPlayerFirstAccelerationDampenTimeS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerFirstAccelerationDampenTime:Controls".
extern SettingT<INISettingCollection> fPlayerFirstAccelerationDampenTimeS;

// Exit-time destructor of the INI setting "fPlayerFirstAccelerationDampenTime:Controls".  src: STRING "fPlayerFirstAccelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerFirstAccelerationDampenTime_Controls()
{
    fPlayerFirstAccelerationDampenTimeS.~SettingT();
}
}   // namespace ns_atexit_fPlayerFirstAccelerationDampenTimeS

// @f4 0x142be32e0
namespace ns_atexit_fPlayerFirstDecelerationDampenTimeS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerFirstDecelerationDampenTime:Controls".
extern SettingT<INISettingCollection> fPlayerFirstDecelerationDampenTimeS;

// Exit-time destructor of the INI setting "fPlayerFirstDecelerationDampenTime:Controls".  src: STRING "fPlayerFirstDecelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerFirstDecelerationDampenTime_Controls()
{
    fPlayerFirstDecelerationDampenTimeS.~SettingT();
}
}   // namespace ns_atexit_fPlayerFirstDecelerationDampenTimeS

// @f4 0x142be3320
namespace ns_atexit_fPlayerFirstPowerArmorAccelerationDampenTimeS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerFirstPowerArmorAccelerationDampenTime:Controls".
extern SettingT<INISettingCollection> fPlayerFirstPowerArmorAccelerationDampenTimeS;

// Exit-time destructor of the INI setting "fPlayerFirstPowerArmorAccelerationDampenTime:Controls".  src: STRING "fPlayerFirstPowerArmorAccelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerFirstPowerArmorAccelerationDampenTime_Controls()
{
    fPlayerFirstPowerArmorAccelerationDampenTimeS.~SettingT();
}
}   // namespace ns_atexit_fPlayerFirstPowerArmorAccelerationDampenTimeS

// @f4 0x142be3360
namespace ns_atexit_fPlayerFirstPowerArmorDecelerationDampenTimeS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerFirstPowerArmorDecelerationDampenTime:Controls".
extern SettingT<INISettingCollection> fPlayerFirstPowerArmorDecelerationDampenTimeS;

// Exit-time destructor of the INI setting "fPlayerFirstPowerArmorDecelerationDampenTime:Controls".  src: STRING "fPlayerFirstPowerArmorDecelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerFirstPowerArmorDecelerationDampenTime_Controls()
{
    fPlayerFirstPowerArmorDecelerationDampenTimeS.~SettingT();
}
}   // namespace ns_atexit_fPlayerFirstPowerArmorDecelerationDampenTimeS

// @f4 0x142be33a0
namespace ns_atexit_fPlayerGrabThrowImpulseBase {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerGrabThrowImpulseBase:Gameplay".
extern SettingT<INISettingCollection> fPlayerGrabThrowImpulseBase_2;

// Exit-time destructor of the INI setting "fPlayerGrabThrowImpulseBase:Gameplay".  src: STRING "fPlayerGrabThrowImpulseBase:Gameplay" (the setting's key)
void DestroyINISetting_fPlayerGrabThrowImpulseBase_Gameplay()
{
    fPlayerGrabThrowImpulseBase_2.~SettingT();
}
}   // namespace ns_atexit_fPlayerGrabThrowImpulseBase

// @f4 0x142be33e0
namespace ns_atexit_fPlayerGrabThrowImpulseMax {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerGrabThrowImpulseMax:Gameplay".
extern SettingT<INISettingCollection> fPlayerGrabThrowImpulseMax_2;

// Exit-time destructor of the INI setting "fPlayerGrabThrowImpulseMax:Gameplay".  src: STRING "fPlayerGrabThrowImpulseMax:Gameplay" (the setting's key)
void DestroyINISetting_fPlayerGrabThrowImpulseMax_Gameplay()
{
    fPlayerGrabThrowImpulseMax_2.~SettingT();
}
}   // namespace ns_atexit_fPlayerGrabThrowImpulseMax

// @f4 0x142be3420
namespace ns_atexit_fPlayerGrabThrowStrengthMult {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerGrabThrowStrengthMult:Gameplay".
extern SettingT<INISettingCollection> fPlayerGrabThrowStrengthMult_2;

// Exit-time destructor of the INI setting "fPlayerGrabThrowStrengthMult:Gameplay".  src: STRING "fPlayerGrabThrowStrengthMult:Gameplay" (the setting's key)
void DestroyINISetting_fPlayerGrabThrowStrengthMult_Gameplay()
{
    fPlayerGrabThrowStrengthMult_2.~SettingT();
}
}   // namespace ns_atexit_fPlayerGrabThrowStrengthMult

// @f4 0x142be3460
namespace ns_atexit_fPlayerHealthSaveOnPauseLimit {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerHealthSaveOnPauseLimit:GamePlay".
extern SettingT<INISettingCollection> fPlayerHealthSaveOnPauseLimit_2;

// Exit-time destructor of the INI setting "fPlayerHealthSaveOnPauseLimit:GamePlay".  src: STRING "fPlayerHealthSaveOnPauseLimit:GamePlay" (the setting's key)
void DestroyINISetting_fPlayerHealthSaveOnPauseLimit_GamePlay()
{
    fPlayerHealthSaveOnPauseLimit_2.~SettingT();
}
}   // namespace ns_atexit_fPlayerHealthSaveOnPauseLimit

// @f4 0x142be34a0
namespace ns_atexit_fPlayerThirdAccelerationDampenTimeS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerThirdAccelerationDampenTime:Controls".
extern SettingT<INISettingCollection> fPlayerThirdAccelerationDampenTimeS;

// Exit-time destructor of the INI setting "fPlayerThirdAccelerationDampenTime:Controls".  src: STRING "fPlayerThirdAccelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerThirdAccelerationDampenTime_Controls()
{
    fPlayerThirdAccelerationDampenTimeS.~SettingT();
}
}   // namespace ns_atexit_fPlayerThirdAccelerationDampenTimeS

// @f4 0x142be34e0
namespace ns_atexit_fPlayerThirdDecelerationDampenTimeS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerThirdDecelerationDampenTime:Controls".
extern SettingT<INISettingCollection> fPlayerThirdDecelerationDampenTimeS;

// Exit-time destructor of the INI setting "fPlayerThirdDecelerationDampenTime:Controls".  src: STRING "fPlayerThirdDecelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerThirdDecelerationDampenTime_Controls()
{
    fPlayerThirdDecelerationDampenTimeS.~SettingT();
}
}   // namespace ns_atexit_fPlayerThirdDecelerationDampenTimeS

// @f4 0x142be3520
namespace ns_atexit_fPlayerThirdPowerArmorAccelerationDampenTimeS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerThirdPowerArmorAccelerationDampenTime:Controls".
extern SettingT<INISettingCollection> fPlayerThirdPowerArmorAccelerationDampenTimeS;

// Exit-time destructor of the INI setting "fPlayerThirdPowerArmorAccelerationDampenTime:Controls".  src: STRING "fPlayerThirdPowerArmorAccelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerThirdPowerArmorAccelerationDampenTime_Controls()
{
    fPlayerThirdPowerArmorAccelerationDampenTimeS.~SettingT();
}
}   // namespace ns_atexit_fPlayerThirdPowerArmorAccelerationDampenTimeS

// @f4 0x142be3560
namespace ns_atexit_fPlayerThirdPowerArmorDecelerationDampenTimeS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPlayerThirdPowerArmorDecelerationDampenTime:Controls".
extern SettingT<INISettingCollection> fPlayerThirdPowerArmorDecelerationDampenTimeS;

// Exit-time destructor of the INI setting "fPlayerThirdPowerArmorDecelerationDampenTime:Controls".  src: STRING "fPlayerThirdPowerArmorDecelerationDampenTime:Controls" (the setting's key)
void DestroyINISetting_fPlayerThirdPowerArmorDecelerationDampenTime_Controls()
{
    fPlayerThirdPowerArmorDecelerationDampenTimeS.~SettingT();
}
}   // namespace ns_atexit_fPlayerThirdPowerArmorDecelerationDampenTimeS

// @f4 0x142be37a0
namespace ns_atexit_hPipBoyLightGoboTexture {
struct EntryQueue {
    void BSResource_EntryQueue_Push_ModelLoader_5(void* apEntry);
};

struct EntryDB {
    uint8_t pad0[0x22d00];
    uint32_t uiQueueIndex;
};

extern EntryDB* BSTSingletonSDMBase_pinstanceS_23;
extern void* hPipBoyLightGoboTexture;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apEntry);

void atexit_hPipBoyLightGoboTexture()
{
    void* pEntry = hPipBoyLightGoboTexture;
    if (pEntry) {
        EntryDB* pDB = BSTSingletonSDMBase_pinstanceS_23;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
            uint32_t uiPrev = pDB->uiQueueIndex + 63;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~63u);
            ((EntryQueue*)&((void**)pDB)[uiSlot + uiSlot * 2 + 17632])[0].BSResource_EntryQueue_Push_ModelLoader_5(pEntry);
        }
    }
}
}   // namespace ns_atexit_hPipBoyLightGoboTexture

// @f4 0x142be3800
namespace ns_atexit_iActorsDismemberedPerFrame {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iActorsDismemberedPerFrame:GamePlay".
extern SettingT<INISettingCollection> iActorsDismemberedPerFrame_2;

// Exit-time destructor of the INI setting "iActorsDismemberedPerFrame:GamePlay".  src: STRING "iActorsDismemberedPerFrame:GamePlay" (the setting's key)
void DestroyINISetting_iActorsDismemberedPerFrame_GamePlay()
{
    iActorsDismemberedPerFrame_2.~SettingT();
}
}   // namespace ns_atexit_iActorsDismemberedPerFrame

// @f4 0x142be3980
namespace ns_atexit_spContainerOwner {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> spContainerOwner_PlayerCharacter;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void atexit_spContainerOwner()
{
    spContainerOwner_PlayerCharacter.~NiPointer<ReferenceObject>();
}
}   // namespace ns_atexit_spContainerOwner

// @f4 0x142be39b0
namespace ns_atexit_PerkUtilities_spGrenadeTrajectoryEffect {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* PerkUtilities_spGrenadeTrajectoryEffect;

void atexit_PerkUtilities_spGrenadeTrajectoryEffect()
{
    RefObject* object = PerkUtilities_spGrenadeTrajectoryEffect;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_PerkUtilities_spGrenadeTrajectoryEffect

// @f4 0x142be39d0
namespace ns_atexit_PerkUtilities_spGrenadeTrajectoryPreload {
struct Object
{
    virtual ~Object();
    unsigned char unknown[0x28];
    volatile long refs;
};
extern Object* PerkUtilities_spGrenadeTrajectoryPreload;

void atexit_PerkUtilities_spGrenadeTrajectoryPreload()
{
    Object* object = PerkUtilities_spGrenadeTrajectoryPreload;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        delete object;
}
}   // namespace ns_atexit_PerkUtilities_spGrenadeTrajectoryPreload

// @f4 0x142be3a30
namespace ns_atexit_PlayerCharacter_UpdatePipboyRadNeedle_strRadLevelVar {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strRadLevelVar;
void BSFixedString_dtor(void *object);

void atexit_PlayerCharacter_UpdatePipboyRadNeedle_strRadLevelVar() { BSFixedString_dtor(&strRadLevelVar); }
}   // namespace ns_atexit_PlayerCharacter_UpdatePipboyRadNeedle_strRadLevelVar
