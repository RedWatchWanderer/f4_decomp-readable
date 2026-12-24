// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1400b5a30
namespace ns_BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint32_t key;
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

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1400b5bd0
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_ExtraDataList_2 {
struct BTreeNode
{
    uint32_t key;
    uint8_t unk04[0x1c];
    BTreeNode* child;
    void* value;
    uint8_t unk30[0x38];
    uint32_t count;
    uint8_t unk6C[0x14];
};

struct BTreeSplit
{
    uint32_t key;
    void* value;
};

struct BTreeInsertResult
{
    bool* found;
    int32_t added;
};

class BTree
{
public:
    void* unk00;
    int32_t size;
    int32_t allocated;
    BTreeNode* root;
    BTreeNode* freeList;

    BTreeNode* AllocateNode();
    bool BSTBTreePolicy_SetAtIfNotPresentImpl_ExtraDataList_2(void* key, void* value);
};

extern BTreeNode* BSTObjectArenaScrapAlloc_Allocate(BTree* tree, uint32_t size);
extern bool BSTBTreePolicy_InsertEntry_ExtraDataList(BTree* tree, BTreeNode* node, int32_t* split, BTreeSplit* promoted, void* key, void* value,
                          BTreeInsertResult* result, bool replace);

inline BTreeNode* BTree::AllocateNode()
{
    BTreeNode* node = freeList;
    if (node)
    {
        freeList = node->child;
    }
    else
    {
        node = BSTObjectArenaScrapAlloc_Allocate(this, sizeof(BTreeNode));
        allocated += 8;
    }
    return node;
}

bool BTree::BSTBTreePolicy_SetAtIfNotPresentImpl_ExtraDataList_2(void* key, void* value)
{
    if (!root)
    {
        BTreeNode* node = AllocateNode();
        node->count = 0;
        root = node;
        node->child = nullptr;
    }
    BTreeNode* oldRoot = root;
    BTreeSplit promoted;
    promoted.key = 0;
    promoted.value = nullptr;
    int32_t split = 0;
    bool found;
    BTreeInsertResult result;
    result.found = &found;
    result.added = 1;
    bool inserted = BSTBTreePolicy_InsertEntry_ExtraDataList(this, oldRoot, &split, &promoted, key, value, &result, true);
    if (split)
    {
        BTreeNode* node = AllocateNode();
        node->count = 1;
        node->child = oldRoot;
        node->key = promoted.key;
        node->value = promoted.value;
        root = node;
    }
    size += result.added;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_ExtraDataList_2

// @f4 0x1400b5d00
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct FormIdEntry
{
    uint32_t id;
    FormIdEntry* next;
};

struct FormIdSet;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t id, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(FormIdSet* set, FormIdEntry* buckets, uint32_t hash,
                   const uint32_t& id, void* insertionContext, bool* inserted);
void BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(FormIdSet* set);

struct FormIdSet
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    FormIdEntry* chainEnd;
    void* allocator;
    FormIdEntry* buckets;

    void BSTScatterTableBase_SetAtImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(const uint32_t& id, void* insertionContext);
};

void FormIdSet::BSTScatterTableBase_SetAtImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(const uint32_t& id, void* insertionContext)
{
    uint32_t hashOutput;
    BSCRC32_GenerateCRC_2(&hashOutput, id, 0);
    uint32_t hash = hashOutput;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(this, buckets, hash, id, insertionContext, &inserted))
        BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(this);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1400b5df0
namespace ns_MagicCaster_SetDualCasting {
class MagicCaster;

// src: RTTI and CommonLibF4, MagicCaster::SetDualCasting, slot 0x18.
extern "C" void MagicCaster_SetDualCasting(MagicCaster*, bool)
{
}
}   // namespace ns_MagicCaster_SetDualCasting

// @f4 0x1400b5e00
namespace ns_ExtraMissingRefIDs_SetEnableParentID {
// A record whose status word sits at 0x30.
struct StatusRecord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t status;                 // 0x30
};

// Sets the record's status word.
void ExtraMissingRefIDs_SetEnableParentID(StatusRecord* record, uint32_t status)
{
    record->status = status;
}
}   // namespace ns_ExtraMissingRefIDs_SetEnableParentID

// @f4 0x1400b5e10
namespace ns_ExtraEssentialProtected_SetEssential {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[24];
    bool value;
};

// Stores the incoming value into the object's field.
void ExtraEssentialProtected_SetEssential(Owner* self, bool value) { self->value = value; }
}   // namespace ns_ExtraEssentialProtected_SetEssential

// @f4 0x1400b5e20
namespace ns_BSExtraData_SetExtraType {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[18];
    bool value;
};

// Stores the incoming value into the object's field.
void BSExtraData_SetExtraType(Owner* self, bool value) { self->value = value; }
}   // namespace ns_BSExtraData_SetExtraType

// @f4 0x1400b5e30
namespace ns_ExtraFlags_SetFlag {
struct Flags18 { char pad[0x18]; uint32_t flags; };
void SetFlagMask(Flags18* s, uint32_t mask, bool set) { if (set) s->flags |= mask; else s->flags &= ~mask; }
}   // namespace ns_ExtraFlags_SetFlag

// @f4 0x1400b5e40
namespace ns_BSExtraData_SetFlags {
void BSExtraData_SetFlags(int64_t argument1,uint16_t argument2,char argument3)
{
  *(uint16_t *)(argument1 + 0x10) = argument3 != '\0'
    ? (*(uint16_t *)(argument1 + 0x10) | argument2)
    : (*(uint16_t *)(argument1 + 0x10) & ~argument2);
  return;
}
}   // namespace ns_BSExtraData_SetFlags

// @f4 0x1400b5e60
namespace ns_MapMarkerData_SetFlags {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[16];
    bool value;
};

// Stores the incoming value into the object's field.
void MapMarkerData_SetFlags(Owner* self, bool value) { self->value = value; }
}   // namespace ns_MapMarkerData_SetFlags

// @f4 0x1400b5e70
namespace ns_BGSSaveFormBuffer_SetForm {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void BGSSaveFormBuffer_SetForm(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_BGSSaveFormBuffer_SetForm

// @f4 0x1400b5e80
namespace ns_BSTBTreePolicy_Node_SetFromAccum_BSPointerHandle {
struct Src {
    unsigned int a;          // 0
    unsigned int unk04;      // 4
    unsigned long long b;    // 8
};

struct Self {
    unsigned int arrA[8];            // 0x0
    unsigned long long arrB[8];      // 0x20
};

void BSTBTreePolicy_Node_SetFromAccum_BSPointerHandle(Self* self, unsigned int index, Src* src)
{
    unsigned int* p = &self->arrA[index];
    if (p)
        *p = src->a;
    self->arrB[index + 1] = src->b;
}
}   // namespace ns_BSTBTreePolicy_Node_SetFromAccum_BSPointerHandle

// @f4 0x1400b5ea0
namespace ns_TESObjectREFR_SetHasAttachData {
void TESForm_SetInGameFormFlags(unsigned __int64, unsigned int, unsigned int);

void TESObjectREFR_SetHasAttachData(unsigned __int64 auiArg0, unsigned char auiArg1)
{
	TESForm_SetInGameFormFlags(auiArg0, 4, (unsigned char)auiArg1);
}
}   // namespace ns_TESObjectREFR_SetHasAttachData

// @f4 0x1400b5eb0
namespace ns_ExtraEnableStateParent_SetInverse {
struct Record
{
    unsigned __int64 field00, field08, field10;
    unsigned char flags;
};

// src: reasoned - sets or clears flag bit zero according to the supplied Boolean.
void SetFirstFlag(Record* record, bool enabled)
{
    if (enabled)
        record->flags |= 1;
    else
        record->flags &= 0xfe;
}
}   // namespace ns_ExtraEnableStateParent_SetInverse

// @f4 0x1400b5ec0
namespace ns_BSSimpleList_SetItem {
// src: reasoned - copies the source integer only when it is nonzero.
void CopyNonzeroInteger(unsigned int* destination, const unsigned int* source)
{
    if (*source != 0)
        *destination = *source;
}
}   // namespace ns_BSSimpleList_SetItem

// @f4 0x1400b5ed0
namespace ns_CollisionData_SetLayer {
// Stores a 32-bit value through the destination pointer.
void CollisionData_SetLayer(int* dst, int value)
{
    *dst = value;
}
}   // namespace ns_CollisionData_SetLayer

// @f4 0x1400b5ee0
namespace ns_BSTBTreePolicy_Node_SetLeftEntryNode_BSPointerHandle {
void BSTBTreePolicy_Node_SetLeftEntryNode_BSPointerHandle(unsigned __int64* values, unsigned int index, unsigned __int64 value)
{
    values[static_cast<unsigned __int64>(index) + 4] = value;
}
}   // namespace ns_BSTBTreePolicy_Node_SetLeftEntryNode_BSPointerHandle

// @f4 0x1400b5ef0
namespace ns_BSCurrent_Velocities_SetLinear3 {
// src: reasoned name

void* BSCurrent_Velocities_SetVel(void*, void*);

void* BSCurrent_Velocities_SetLinear3(char* rcx, char* rdx)
{
    return BSCurrent_Velocities_SetVel(rdx, rcx);
}
}   // namespace ns_BSCurrent_Velocities_SetLinear3

// @f4 0x1400b5f00
namespace ns_BSOcclusionPlane_SetLinkedPlane {
// src: reasoned - assigns a 64-bit slot after thirty-four leading slots.
void SetIndexedSlot34(unsigned __int64* values, int index, unsigned __int64 value)
{
    values[static_cast<__int64>(index) + 34] = value;
}
}   // namespace ns_BSOcclusionPlane_SetLinkedPlane

// @f4 0x1400b5f10
namespace ns_BGSLoadFormData_SetLoadingPackageFromExtraData {
struct LocalS {
    unsigned char unk00[0x20];
    unsigned short flags;   // 0x20
};

void BGSLoadFormData_SetLoadingPackageFromExtraData(LocalS* self, bool set)
{
    if (set)
        self->flags |= 0x20;
    else
        self->flags &= (unsigned short)0xffdf;
}
}   // namespace ns_BGSLoadFormData_SetLoadingPackageFromExtraData

// @f4 0x1400b5f30
namespace ns_BSPortal_SetMultiBoundRoomLeft {
struct Obj {
    char m_pad_0x0[0x130];
    void* m_value;
};

void BSPortal_SetMultiBoundRoomLeft(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_BSPortal_SetMultiBoundRoomLeft

// @f4 0x1400b5f40
namespace ns_BSPortal_SetMultiBoundRoomRight {
struct Obj {
    char m_pad_0x0[0x138];
    void* m_value;
};

void BSPortal_SetMultiBoundRoomRight(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_BSPortal_SetMultiBoundRoomRight

// @f4 0x1400b5f50
namespace ns_ExtraOcclusionPlaneRefData_SetOcclusionPlaneLinkedRefData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void ExtraOcclusionPlaneRefData_SetOcclusionPlaneLinkedRefData(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace ns_ExtraOcclusionPlaneRefData_SetOcclusionPlaneLinkedRefData

// @f4 0x1400b5f60
namespace ns_BGSLoadFormData_SetOldChangeFlags {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[28];
    int value;
};

// Stores the incoming value into the object's field.
void BGSLoadFormData_SetOldChangeFlags(Owner* self, int value) { self->value = value; }
}   // namespace ns_BGSLoadFormData_SetOldChangeFlags

// @f4 0x1400b5f70
namespace ns_ExtraReferenceHandles_SetOrigReference {
// ExtraReferenceHandles_SetOrigReference: copy int from source pointer into field at 0x18.
// src: reasoned â€” load-then-store shape.
struct Self {
    void* f00; void* f08; void* f10;
    int value;
};
void ExtraReferenceHandles_SetOrigReference(Self* self, int* src) { self->value = *src; }
}   // namespace ns_ExtraReferenceHandles_SetOrigReference

// @f4 0x1400b5f80
namespace ns_ExtraPatrolRefData_SetPatrolRefData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void ExtraPatrolRefData_SetPatrolRefData(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace ns_ExtraPatrolRefData_SetPatrolRefData

// @f4 0x1400b5f90
namespace ns_ExtraEnableStateParent_SetPopIn {
struct Record
{
    unsigned __int64 field00, field08, field10;
    unsigned char flags;
};

// src: reasoned - sets or clears flag bit one according to the supplied Boolean.
void SetSecondFlag(Record* record, bool enabled)
{
    if (enabled)
        record->flags |= 2;
    else
        record->flags &= 0xfd;
}
}   // namespace ns_ExtraEnableStateParent_SetPopIn

// @f4 0x1400b5fa0
namespace ns_ExtraEnableStateParent_SetPopOut {
struct Record
{
    unsigned __int64 field00, field08, field10;
    unsigned char flags;
};

// src: reasoned - sets or clears flag bit two according to the supplied Boolean.
void SetThirdFlag(Record* record, bool enabled)
{
    if (enabled)
        record->flags |= 4;
    else
        record->flags &= 0xfb;
}
}   // namespace ns_ExtraEnableStateParent_SetPopOut

// @f4 0x1400b5fb0
namespace ns_ExtraPortalRefData_SetPortalLinkedRefData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void ExtraPortalRefData_SetPortalLinkedRefData(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace ns_ExtraPortalRefData_SetPortalLinkedRefData

// @f4 0x1400b5fc0
namespace ns_ExtraEssentialProtected_SetProtected {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[25];
    bool value;
};

// Stores the incoming value into the object's field.
void ExtraEssentialProtected_SetProtected(Owner* self, bool value) { self->value = value; }
}   // namespace ns_ExtraEssentialProtected_SetProtected

// @f4 0x1400b5fd0
namespace ns_BGSLoadFormData_SetReconstructedForm {
struct LocalS {
    unsigned char unk00[0x20];
    unsigned short flags;   // 0x20
};

void BGSLoadFormData_SetReconstructedForm(LocalS* self, bool set)
{
    if (set)
        self->flags |= 8;
    else
        self->flags &= (unsigned short)0xfff7;
}
}   // namespace ns_BGSLoadFormData_SetReconstructedForm

// @f4 0x1400b5ff0
namespace ns_ExtraOriginalReference_SetReference {
// ExtraOriginalReference_SetReference: copy int from source pointer into field at 0x18.
// src: reasoned â€” load-then-store shape.
struct Self {
    void* f00; void* f08; void* f10;
    int value;
};
void ExtraOriginalReference_SetReference(Self* self, int* src) { self->value = *src; }
}   // namespace ns_ExtraOriginalReference_SetReference

// @f4 0x1400b6000
namespace ns_BSTBTreePolicy_Node_SetRightEntryNode_BSPointerHandle {
void BSTBTreePolicy_Node_SetRightEntryNode_BSPointerHandle(unsigned __int64* values, unsigned int index, unsigned __int64 value)
{
    values[static_cast<unsigned __int64>(index + 1u) + 4] = value;
}
}   // namespace ns_BSTBTreePolicy_Node_SetRightEntryNode_BSPointerHandle

// @f4 0x1400b6010
namespace ns_ExtraRoomRefData_SetRoomLinkedRefData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void ExtraRoomRefData_SetRoomLinkedRefData(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace ns_ExtraRoomRefData_SetRoomLinkedRefData

// @f4 0x1400b6020
namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_DismemberedLimb_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t count)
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
}   // namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_SetSize

// @f4 0x1400b60b0
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_SetSize_ExtraDataList {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_NiAVObject_BSTArrayHeapAllocator_SetSize_ExtraDataList(PointerArray* array, uint32_t count)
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
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_SetSize_ExtraDataList

// @f4 0x1400b6140
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount,
                   uint32_t backCount, uint32_t itemSize);

// BSTArray of 8-byte elements.
struct PointerSizedArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool BSTArray_TESForm_BSTArrayHeapAllocator_SetSize(uint32_t newSize);
};

// Sets the element count, growing the block first when needed; returns false when the allocation fails.
bool PointerSizedArray::BSTArray_TESForm_BSTArrayHeapAllocator_SetSize(uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0)
    {
        if (data)
            size = 0;
    }
    else if (newSize == size)
    {
        ok = true;  // already the right size
    }
    else if (newSize > capacity)
    {
        if (capacity == 0)
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, 8);
        else
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 8);
    }
    if (ok)
        size = newSize;
    return ok;
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_SetSize

// @f4 0x1400b61d0
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_SetSize {
struct FACTION_RANK
{
    FACTION_RANK() throw() : pFaction(0), cRank(0) {}

    void* pFaction;
    int8_t cRank;
};

bool BSTArrayHeapAllocator_Allocate(void* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

    void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i)
        {
            new (item) T;
            ++item;
        }
    }
};

// src: PC_PDB_2019 0x1400b61d0
template <>
bool BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else if (aiNewSize == size)
    {
        ok = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(FACTION_RANK));
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(FACTION_RANK));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        }
        else if (aiNewSize >= size)
        {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_SetSize

// @f4 0x1400b62c0
namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_SetSize {
struct ArrayEntry
{
    uint32_t key;
    uint32_t metadata;

    ArrayEntry() : key(0) {}
};

struct EntryArray
{
    ArrayEntry* data;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

bool BSTArrayHeapAllocator_Allocate(EntryArray* array, uint32_t capacity, uint32_t elementSize);
bool BSTArrayHeapAllocator_Reallocate(EntryArray* array, uint32_t capacity, uint32_t count,
                   uint32_t firstIndex, uint32_t flags, uint32_t elementSize);

inline void InitializeEntries(ArrayEntry* entry, uint32_t count)
{
    if (count)
    {
        size_t remaining = count;
        do
        {
            new (entry) ArrayEntry;
            ++entry;
        } while (--remaining);
    }
}

bool BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_SetSize(EntryArray* array, uint32_t count)
{
    bool resized = true;
    if (!count)
    {
        if (array->data)
            array->count = 0;
    }
    else if (count == array->count)
        resized = true;
    else
    {
        if (count > array->capacity)
        {
            if (!array->capacity)
                resized = BSTArrayHeapAllocator_Allocate(array, count, sizeof(ArrayEntry));
            else
                resized = BSTArrayHeapAllocator_Reallocate(array, count, array->count, 0, 0, sizeof(ArrayEntry));
            if (resized)
                InitializeEntries(array->data + array->count, count - array->count);
        }
        else if (count >= array->count)
        {
            InitializeEntries(array->data + array->count, count - array->count);
        }
    }
    if (resized)
        array->count = count;
    return resized;
}
}   // namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_SetSize

// @f4 0x1400b63b0
namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_SetSize {
struct ExtraGuardedRefData_GuardInfo;  // ExtraGuardedRefData::GuardInfo
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>
struct ExtraGuardedRefData_GuardInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool ExtraGuardedRefData_GuardInfoArray::SetSize(uint32_t newSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 24  /* sizeof(ExtraGuardedRefData::GuardInfo) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 24  /* sizeof(ExtraGuardedRefData::GuardInfo) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_SetSize

// @f4 0x1400b6440
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_SetSize {
// BSTSmallArrayHeapAllocatorCore::<unnamed_type_Buffer>  // src: PDB 1.10.155
union SmallArrayBuffer
{
    unsigned char internal[8];
    void* pExternal;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    SmallArrayBuffer Buffer;
};

// BSTSmallArrayHeapAllocator<16>  // src: PDB 1.10.155
struct SmallArrayAllocator
{
    union
    {
        SmallArrayCore Core;
        unsigned char BufferSpaceExtension[24];
    } ExtendedBuffer;
};

// SubgraphHandle  // src: PDB 1.10.155
struct SubgraphHandle
{
    unsigned __int64 ulHandle;
};

// BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<16>>  // src: PDB 1.10.155
struct SubgraphHandleArray : SmallArrayAllocator, BSTArrayBase
{
    // BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<16>>::SetSize  // src: PDB 1.10.155
    bool BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_SetSize(unsigned int aiNewSize);
};

// BSTSmallArrayHeapAllocatorCore::Allocate  // src: PDB 1.10.155
bool BSTSmallArrayHeapAllocatorCore_Allocate(SmallArrayCore* core, unsigned int count, unsigned int itemSize, unsigned int alignment);

// BSTSmallArrayHeapAllocatorCore::Reallocate  // src: PDB 1.10.155
bool BSTSmallArrayHeapAllocatorCore_Reallocate(SmallArrayCore* core, unsigned int minCount, unsigned int frontCount,
                   unsigned int shiftCount, unsigned int backCount, unsigned int itemSize,
                   unsigned int alignment);

// BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<16>>::ConstructDefaultItems  // src: PDB 1.10.155
void BSTArray_ConstructDefaultItems_SubgraphHandle_16(SmallArrayCore* array, unsigned int startIndex, unsigned int count);

bool SubgraphHandleArray::BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_SetSize(unsigned int aiNewSize)
{
    bool result = true;
    unsigned int iSize;

    if (aiNewSize == 0)
    {
        unsigned __int64 pBuffer;
        if (ExtendedBuffer.Core.uiUsingInternalBuffer != 0)
            pBuffer = reinterpret_cast<unsigned __int64>(&ExtendedBuffer.Core.Buffer);
        else
            pBuffer = reinterpret_cast<unsigned __int64>(ExtendedBuffer.Core.Buffer.pExternal);
        if (pBuffer != 0)
            size = 0;
        goto applyNewSize;
    }

    iSize = size;
    if (aiNewSize == iSize)
    {
        result = true;
        goto applyNewSize;
    }

    unsigned int uiAllocSize = ExtendedBuffer.Core.uiAllocSize;
    if (aiNewSize > uiAllocSize)
    {
        bool allocated;
        if (uiAllocSize == 0)
            allocated = BSTSmallArrayHeapAllocatorCore_Allocate(&ExtendedBuffer.Core, aiNewSize, 8u, 0x10u);
        else
            allocated = BSTSmallArrayHeapAllocatorCore_Reallocate(&ExtendedBuffer.Core, aiNewSize, iSize, 0, 0, 8u, 0x10u);
        result = allocated;
        if (!allocated)
            goto done;
        iSize = size;
        BSTArray_ConstructDefaultItems_SubgraphHandle_16(&ExtendedBuffer.Core, iSize, aiNewSize - iSize);
    }
    else
    {
        if (aiNewSize < iSize)
            goto applyNewSize;
        BSTArray_ConstructDefaultItems_SubgraphHandle_16(&ExtendedBuffer.Core, iSize, aiNewSize - iSize);
    }

applyNewSize:
    size = aiNewSize;
done:
    return result;
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_SetSize

// @f4 0x1400b6500
namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_SetSize {
struct FloatArray_BSTArray_AITimeStamp_BSTArrayHeapAllocator_SetSize {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

bool BSTArrayHeapAllocator_Allocate(FloatArray_BSTArray_AITimeStamp_BSTArrayHeapAllocator_SetSize* array, uint32_t newSize, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(FloatArray_BSTArray_AITimeStamp_BSTArrayHeapAllocator_SetSize* array, uint32_t newSize, uint32_t oldSize, uint32_t front, uint32_t shift, uint32_t itemSize);

static inline void FillLowest(float* e, uint32_t n)
{
    if (n) {
        size_t cnt = n;
        do {
            if (e)
                *e = -3.402823466e+38f;
            ++e;
            --cnt;
        } while (cnt);
    }
}

bool BSTArray_AITimeStamp_BSTArrayHeapAllocator_SetSize(FloatArray_BSTArray_AITimeStamp_BSTArrayHeapAllocator_SetSize* array, uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0) {
        if (array->allocator.data) {
            array->count.size = 0;
        }
    } else {
        uint32_t size = array->count.size;
        if (newSize == size) {
            ok = true;
        } else {
            uint32_t capacity = array->allocator.capacity;
            if (newSize > capacity) {
                if (capacity == 0)
                    ok = BSTArrayHeapAllocator_Allocate(array, newSize, 4);
                else
                    ok = BSTArrayHeapAllocator_Reallocate(array, newSize, size, 0, 0, 4);
                if (ok)
                    FillLowest(static_cast<float*>(array->allocator.data) + array->count.size, newSize - array->count.size);
            } else if (newSize >= size) {
                FillLowest(static_cast<float*>(array->allocator.data) + size, newSize - size);
            }
        }
    }
    if (ok)
        array->count.size = newSize;
    return ok;
}
}   // namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_SetSize

// @f4 0x1400b6610
namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_SetSize {
struct RefCountedObject
{
    virtual void vf0(int);
    long refCount;
};

struct BGSObjectInstance
{
    void* m0;
    RefCountedObject* m8;
};

extern "C" void BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_ConstructDefaultItems(void*, uint32_t, uint32_t);
extern "C" void BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_DestructItems(void*, uint32_t, uint32_t);
extern "C" bool BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
extern "C" bool BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

class BSTArray_BGSObjectInstance : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize);
};

bool BSTArray_BGSObjectInstance::BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        if (data != nullptr)
        {
            if (size != 0)
            {
                BGSObjectInstance* entry = (BGSObjectInstance*)data;
                uint64_t count = size;
                do
                {
                    RefCountedObject* obj = entry->m8;
                    if (obj != nullptr)
                    {
                        if (_InterlockedDecrement(&obj->refCount) == 0)
                        {
                            obj->vf0(1);
                        }
                    }
                    entry++;
                    count--;
                } while (count != 0);
            }
            size = 0;
        }
    }
    else
    {
        uint32_t oldSize = size;
        if (aiNewSize == oldSize)
        {
            result = true;
        }
        else if (aiNewSize > capacity)
        {
            if (capacity == 0)
            {
                result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 0x10);
            }
            else
            {
                result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, oldSize, 0, 0, 0x10);
            }
            if (result)
            {
                BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_ConstructDefaultItems(this, size, aiNewSize - size);
            }
        }
        else if (aiNewSize < oldSize)
        {
            BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_DestructItems(this, aiNewSize, oldSize - aiNewSize);
        }
        else
        {
            BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_ConstructDefaultItems(this, oldSize, aiNewSize - oldSize);
        }
    }
    if (result)
    {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_SetSize

// @f4 0x1400b6710
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTArray_ExtraAttachedArrows3D_DataItem_BSTArrayHeapAllocator_SetSize {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400b6710 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// The heap allocator's two accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248d0); the game's code inlines them.// src: PDB 1.10.155 (members, virtual slots 0 and 1, DecRefCount); the decremented count in a named local
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

protected:
    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (a reference-counted object; its own members are not used here)
class NiAVObject : public NiRefObject
{
};

// src: PDB 1.10.155 (member, the destructor)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (the nested item type); a private stand-in until include/ has it
class ExtraAttachedArrows3D
{
public:
    class DataItem;
};

// src: PDB 1.10.155 (the size, 0x18, and the arrow's pointer, whose destructor the item's compiler-generated one
// runs; the other members are not used here); a private stand-in until include/ has it
class ExtraAttachedArrows3D::DataItem
{
public:
    NiPointer<NiAVObject> spArrow3D;

private:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: SetSize, Clear, ConstructDefaultItems,
// DestructItems and their parameters); Clear and DestructItems with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

private:
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            item->~T();
            ++item;
        }
    }
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element and allocator. Size 0 empties the array; a
// larger size than the block holds grows the block first (a first allocation or a reallocation that keeps the items)
// and fails without changing the size when it cannot; new items are default-constructed, removed ones destroyed.
template <>
bool BSTArray<ExtraAttachedArrows3D::DataItem, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        Clear(false);
    }
    else if (aiNewSize == size)
    {
        result = true;
    }
    else if (aiNewSize > QAllocSize())
    {
        if (QAllocSize() == 0)
            result = Allocate(aiNewSize, sizeof(ExtraAttachedArrows3D::DataItem));
        else
            result = Reallocate(aiNewSize, size, 0, 0, sizeof(ExtraAttachedArrows3D::DataItem));
        if (result)
            ConstructDefaultItems(size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        DestructItems(aiNewSize, size - aiNewSize);
    }
    else
    {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result)
        size = aiNewSize;
    return result;
}
}   // namespace ns_BSTArray_ExtraAttachedArrows3D_DataItem_BSTArrayHeapAllocator_SetSize
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1400b6800
namespace ns_MagicCaster_SetSkipCheckCast {
// Does nothing (an empty override or callback).
void MagicCaster_SetSkipCheckCast()
{
}
}   // namespace ns_MagicCaster_SetSkipCheckCast

// @f4 0x1400b6810
namespace ns_ExtraSayToTopicInfo_SetSoundID {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[84];
    int value;
};

// Stores the incoming value into the object's field.
void ExtraSayToTopicInfo_SetSoundID(Owner* self, int value) { self->value = value; }
}   // namespace ns_ExtraSayToTopicInfo_SetSoundID

// @f4 0x1400b6820
namespace ns_BSTScatterTableKernel_SetTableCounters_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1400b6830
namespace ns_ExtraHeadingTarget_SetTarget {
// ExtraHeadingTarget_SetTarget: copy int from source pointer into field at 0x18.
// src: reasoned â€” load-then-store shape.
struct Self {
    void* f00; void* f08; void* f10;
    int value;
};
void ExtraHeadingTarget_SetTarget(Self* self, int* src) { self->value = *src; }
}   // namespace ns_ExtraHeadingTarget_SetTarget

// @f4 0x1400b68f0
namespace ns_BSTBTreePolicy_ShiftRight_BSPointerHandle {
struct Object
{
    uint32_t unknown000[10];
    uint64_t unknown028[2];
};

extern void (*imp_memmove_s)(void*, uint64_t, const void*, uint64_t);

void BSTBTreePolicy_ShiftRight_BSPointerHandle(Object* object, uint32_t first, uint32_t last)
{
    uint32_t count = last - first;
    if (count == 0)
        return;
    uint64_t bytes = (uint64_t)count * 4;
    imp_memmove_s(object->unknown000 + first + 1, bytes, object->unknown000 + first, bytes);
    uint64_t otherBytes = (uint64_t)count * 8;
    imp_memmove_s(object->unknown028 + first + 1, otherBytes, object->unknown028 + first, otherBytes);
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BSPointerHandle

// @f4 0x1400b69c0
namespace ns_MagicCaster_SpellCast {
// Does nothing (an empty override or callback).
void MagicCaster_SpellCast()
{
}
}   // namespace ns_MagicCaster_SpellCast

// @f4 0x1400b69d0
namespace ns_MagicCaster_StartCastImpl {
void MagicCaster_ReleaseCast(void*, int, unsigned char);

void MagicCaster_StartCastImpl(void* apArg1)
{
    MagicCaster_ReleaseCast(apArg1, 0, 1);
}
}   // namespace ns_MagicCaster_StartCastImpl

// @f4 0x1400b69e0
namespace ns_MagicCaster_StartChargeImpl {
struct Object;
void MagicCaster_StartReady(Object* object);

// Runs the update on the object and always reports success.
bool MagicCaster_StartChargeImpl(Object* object)
{
    MagicCaster_StartReady(object);
    return true;
}
}   // namespace ns_MagicCaster_StartChargeImpl

// @f4 0x1400b69f0
namespace ns_MagicCaster_StartReadyImpl {
extern "C" void MagicCaster_StartCast(void* self);
// src: PC_PDB_2019 0x1400b69f0
void MagicCaster_StartReadyImpl(void* self) { MagicCaster_StartCast(self); }
}   // namespace ns_MagicCaster_StartReadyImpl

// @f4 0x1400b6a00
namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_Swap {
struct Swap18 { void* p; uint32_t a; uint32_t pad; uint32_t b; };
template <class T> inline void Swap2(T& x, T& y) { T t = x; x = y; y = t; }
void SwapEntryFields(Swap18* x, Swap18* y) { Swap2(y->b, x->b); Swap2(y->a, x->a); Swap2(y->p, x->p); }
}   // namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_Swap

// @f4 0x1400b6a30
namespace ns_ExtraDataList_UnlinkExtra {
void BSReadWriteLock_LockForWrite( void* lock ) throw();
void BSReadWriteLock_UnlockWrite( void* lock ) throw();
void* BaseExtraList_UnlinkExtra( void* extraList, uint8_t type ) throw();

struct PresenceBitfield  // src: reasoned
{
	uint8_t bits[0x1b];

	bool HasType( uint32_t type ) const
	{
		uint32_t byteIndex = type >> 3;
		if ( byteIndex >= 0x1b )
		{
			return false;
		}
		return ( bits[byteIndex] & ( 1 << ( type & 7 ) ) ) != 0;
	}
};

struct BaseExtraList  // src: reasoned
{
	void* head;
	void* tail;
	PresenceBitfield* presence;

	bool HasType( uint8_t type ) const
	{
		return presence && presence->HasType( type );
	}
};

struct ScopedReadLock  // src: reasoned
{
	void* lock;
	ScopedReadLock( void* l ) : lock( l ) { BSReadWriteLock_LockForWrite( lock ); }
	~ScopedReadLock()
	{
		if ( lock )
		{
			BSReadWriteLock_UnlockWrite( lock );
		}
	}
};

struct ExtraDataHolder  // src: reasoned
{
	void* vftable;
	BaseExtraList extraData;
	uint64_t lockStorage;

	void* ExtraDataList_UnlinkExtra( uint8_t type );  // src: reasoned
};

void* ExtraDataHolder::ExtraDataList_UnlinkExtra( uint8_t type )
{
	ScopedReadLock guard( &lockStorage );
	if ( extraData.HasType( type ) )
	{
		return BaseExtraList_UnlinkExtra( &extraData, type );
	}
	return nullptr;
}
}   // namespace ns_ExtraDataList_UnlinkExtra

// @f4 0x1400b6ca0
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_begin {
struct IteratorOwner;

struct EntryBlock
{
    void* entries[32];
    void* continuation;
};

struct EntryIterator
{
    void* entry;
    IteratorOwner* owner;

    explicit EntryIterator(void* position) : entry(position), owner(0) {}
    EntryIterator(void* position, IteratorOwner* source)
        : entry(source ? position : 0), owner(source) {}
};

struct IteratorOwner
{
    void* virtualFunctions;
    IteratorOwner* nextOwner;
    void* allocationContext;
    EntryBlock* block;
    void* blockCursor;
    void* current;
    void* limit;

    EntryIterator BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_begin();
};

inline void* ResolvePosition(EntryBlock* block, void* position)
{
    if (block && position >= &block->continuation)
    {
        void* continuation = block->continuation;
        if (continuation)
        {
            position = continuation;
        }
    }
    return position;
}

EntryIterator IteratorOwner::BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_begin()
{
    void* end = limit;
    void* position = current;
    return end == position
        ? EntryIterator(ResolvePosition(block, position))
        : EntryIterator(end, nextOwner);
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x1400b6fb0
namespace ns_ourMemcpy {
void* ourMemcpy(void* dst, const void* src, size_t n)
{
    memcpy(dst, src, n);
    return dst;
}
}   // namespace ns_ourMemcpy

// @f4 0x1429a5ec0
namespace ns_init_BaseExtraList_ExtraCritSection {
extern uint32_t BaseExtraList_ExtraCritSection_uiLockCount;

void init_BaseExtraList_ExtraCritSection()
{
    BaseExtraList_ExtraCritSection_uiLockCount = 0;
}
}   // namespace ns_init_BaseExtraList_ExtraCritSection

// @f4 0x1429a5ed0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataList {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataList();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataList() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataList);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataList

// @f4 0x1429a5f00
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ExtraDataList {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ExtraDataList(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ExtraDataList

// @f4 0x1429a5f10
namespace ns_init_ExtraInteraction_Lock {
extern uint32_t ExtraInteraction_Lock_uiLockCount;

void init_ExtraInteraction_Lock()
{
    ExtraInteraction_Lock_uiLockCount = 0;
}
}   // namespace ns_init_ExtraInteraction_Lock

// @f4 0x1429a5f20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataList {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataList();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataList()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataList);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataList

// @f4 0x1429a5f30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExtraDataList {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExtraDataList();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExtraDataList()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExtraDataList);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExtraDataList

// @f4 0x1429a5f40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataList {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataList();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataList()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataList);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataList

// @f4 0x1429a5f50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataList {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataList();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataList()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataList);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataList

// @f4 0x1429a5f60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataList {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataList();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataList()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataList);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataList

// @f4 0x1429a5f70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataList {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataList();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataList()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataList);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataList

// @f4 0x1429a5f80
namespace ns_init_DEG_15_ExtraDataList {
extern float DEG_1_ExtraDataList;
extern float DEG_15_ExtraDataList;

// Derives one global setting from another at startup.
void init_DEG_15_ExtraDataList()
{
    DEG_15_ExtraDataList = DEG_1_ExtraDataList * 15.0f;
}
}   // namespace ns_init_DEG_15_ExtraDataList

// @f4 0x1429a5fa0
namespace ns_init_DEG_1_ExtraDataList {
extern float DEG_TO_RAD_ExtraDataList;
extern float DEG_1_ExtraDataList;

void init_DEG_1_ExtraDataList()
{
    DEG_1_ExtraDataList = DEG_TO_RAD_ExtraDataList;
}
}   // namespace ns_init_DEG_1_ExtraDataList

// @f4 0x1429a5fc0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ExtraDataList {
extern unsigned char EmptyIdentifierSC_ExtraDataList[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ExtraDataList()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ExtraDataList, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ExtraDataList

// @f4 0x1429a5fd0
namespace ns_init_bhkConvert_fBS2HkScaleSC_ExtraDataList {
extern float fHk2BSScaleSC_ExtraDataList;
extern float fBS2HkScaleSC_ExtraDataList;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_ExtraDataList()
{
    fBS2HkScaleSC_ExtraDataList = 1.0f / fHk2BSScaleSC_ExtraDataList;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ExtraDataList

// @f4 0x1429a5ff0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ExtraDataList {
extern float DEG_15_ExtraDataList;
extern float fMaxAngleToConsiderForwardC_ExtraDataList;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ExtraDataList()
{
    fMaxAngleToConsiderForwardC_ExtraDataList = DEG_15_ExtraDataList;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ExtraDataList

// @f4 0x1429a6010
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ExtraDataList {
extern float DEG_15_ExtraDataList;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ExtraDataList;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ExtraDataList()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ExtraDataList = DEG_15_ExtraDataList;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ExtraDataList

// @f4 0x1429a6030
namespace ns_init_Movement_Constants_fSmallAngleS_ExtraDataList {
extern float DEG_1_ExtraDataList;
extern float fSmallAngleS_ExtraDataList;

void init_Movement_Constants_fSmallAngleS_ExtraDataList()
{
    fSmallAngleS_ExtraDataList = DEG_1_ExtraDataList;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ExtraDataList

// @f4 0x1429a6050
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ExtraDataList {
extern float DEG_1_ExtraDataList;
extern float fSmallAngleSpeedS_ExtraDataList;

void init_Movement_Constants_fSmallAngleSpeedS_ExtraDataList()
{
    fSmallAngleSpeedS_ExtraDataList = DEG_1_ExtraDataList;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ExtraDataList

// @f4 0x1429a60d0
namespace ns_init_bhkConvert_vBS2HkScaleSC_ExtraDataList {
extern "C" float fBS2HkScaleSC_ExtraDataList;
extern "C" float vBS2HkScaleSC_ExtraDataList;
extern "C" float vBS2HkScaleSC_m128_f32_1_ExtraDataList;
extern "C" float vBS2HkScaleSC_m128_f32_2_ExtraDataList;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_ExtraDataList()
{
    float v = fBS2HkScaleSC_ExtraDataList;
    vBS2HkScaleSC_ExtraDataList = v;
    vBS2HkScaleSC_m128_f32_1_ExtraDataList = v;
    vBS2HkScaleSC_m128_f32_2_ExtraDataList = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ExtraDataList

// @f4 0x1429a6100
namespace ns_init_bhkConvert_vHk2BSScaleSC_ExtraDataList {
extern "C" float fHk2BSScaleSC_ExtraDataList;
extern "C" float vHk2BSScaleSC_ExtraDataList;
extern "C" float vHk2BSScaleSC_m128_f32_1_ExtraDataList;
extern "C" float vHk2BSScaleSC_m128_f32_2_ExtraDataList;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_ExtraDataList()
{
    float v = fHk2BSScaleSC_ExtraDataList;
    vHk2BSScaleSC_ExtraDataList = v;
    vHk2BSScaleSC_m128_f32_1_ExtraDataList = v;
    vHk2BSScaleSC_m128_f32_2_ExtraDataList = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ExtraDataList

// @f4 0x142b54320
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataList {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ExtraDataList

// @f4 0x142b54380
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataList {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataList()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ExtraDataList

// @f4 0x142b54390
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExtraDataList {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExtraDataList()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ExtraDataList

// @f4 0x142b543a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataList {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataList()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ExtraDataList

// @f4 0x142b543b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataList {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataList()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ExtraDataList

// @f4 0x142b543c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataList {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataList()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ExtraDataList

// @f4 0x142b543d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataList {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataList()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ExtraDataList

// @f4 0x142b543e0
namespace ns_atexit_BGSLocalizedString_QEmptyString_empty {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSLocalizedString_QEmptyString_empty;
void BSFixedStringCS_dtor(void *object);

void atexit_BGSLocalizedString_QEmptyString_empty() { BSFixedStringCS_dtor(&BGSLocalizedString_QEmptyString_empty); }
}   // namespace ns_atexit_BGSLocalizedString_QEmptyString_empty

// @f4 0x142b543f0
namespace ns_atexit_BSFixedStringCS_QEmptyString_empty {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSFixedStringCS_QEmptyString_empty;
void BSFixedStringCS_dtor(void *object);

void atexit_BSFixedStringCS_QEmptyString_empty() { BSFixedStringCS_dtor(&BSFixedStringCS_QEmptyString_empty); }
}   // namespace ns_atexit_BSFixedStringCS_QEmptyString_empty

// @f4 0x142b54440
namespace ns_atexit_ExtraDataList_GetBiped_spanim {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
struct Shared {
    long references;  // 00
};
extern Shared* spanim_ExtraDataList;
void BipedAnim_dtor(Shared* object);

// Drops the reference held at 0x1458d06a0; on the last one destroys the object (BipedAnim_dtor) and frees it on the engine heap.
void atexit_ExtraDataList_GetBiped_spanim()
{
    Shared* object = spanim_ExtraDataList;
    if (object && _InterlockedDecrement(&object->references) == 0) {
        BipedAnim_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
}
}   // namespace ns_atexit_ExtraDataList_GetBiped_spanim
