// Functions of bshavok/bhkUtilFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <type_traits>
#include <emmintrin.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141d95010
namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_InsertUninitialized {
struct ArrayStorage
{
    uint8_t pad0[0x8];
    void* data;
    uint32_t capacity;
    uint8_t pad14[0x4];
    uint8_t elements;
};

struct Functor
{
    void* vtable;
    void* allocator;
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
bool BSTArrayBase_InsertUninitialized(void*, void*, void*, uint32_t, uint32_t, uint32_t);

bool BSTArray_AVLevel_BSScrapArrayAllocator_InsertUninitialized(void* storage, uint32_t index)
{
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    Functor functor;
    uint32_t capacity = array->capacity;
    void* data = array->data;
    functor.allocator = storage;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    return BSTArrayBase_InsertUninitialized(&array->elements, &functor, data, capacity, index, 0x10);
}
}   // namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_InsertUninitialized

// @f4 0x141d95050
namespace ns_BSTScatterTableKernel_NoOpFunctor_MaterialData_u_short {
// Empty stub: returns immediately without touching any state.
void BSTScatterTableKernel_NoOpFunctor_MaterialData_u_short() {
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_MaterialData_u_short

// @f4 0x141d95060
namespace ns_BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QKey {
// src: PC_PDB_2019 0x141d95060
struct BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QKey
{
    BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QKey();
};

BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QKey::BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QKey()
{
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QKey

// @f4 0x141d95070
namespace ns_BSTScatterTableEntry_QKey_bhkUtilFunctions {
// src: PC_PDB_2019 0x141d95070  `anonymous namespace'::MaterialData const& BSTScatterTableEntry<`anonymous namespace'::MaterialData,unsigned short,BSTScatterTableDefaultKVStorage>::QKey() const
struct BSTScatterTableEntry_QKey_bhkUtilFunctions
{
    BSTScatterTableEntry_QKey_bhkUtilFunctions();
};

BSTScatterTableEntry_QKey_bhkUtilFunctions::BSTScatterTableEntry_QKey_bhkUtilFunctions()
{
}
}   // namespace ns_BSTScatterTableEntry_QKey_bhkUtilFunctions

// @f4 0x141d95080
namespace ns_BSTHashMapBase_QSize_bhkUtilFunctions {
// src: PC_PDB_2019 0x141d95080
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int BSTHashMapBase_QSize_bhkUtilFunctions() const;
};

int hkArrayBase::BSTHashMapBase_QSize_bhkUtilFunctions() const
{
    return size;
}
}   // namespace ns_BSTHashMapBase_QSize_bhkUtilFunctions

// @f4 0x141d95090
namespace ns_BSTHashMapBase_QSize_bhkUtilFunctions_2 {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
};
unsigned int BSTHashMapBase_QSize_bhkUtilFunctions_2(const Record* record)
{
    return record->unk0c - record->unk10;
}
}   // namespace ns_BSTHashMapBase_QSize_bhkUtilFunctions_2

// @f4 0x141d950a0
namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_QSize {
// src: PC_PDB_2019 0x141d950a0
struct BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_QSize
{
    uint8_t pad0[0x38];   // 0x00
    int value;                // 0x38
    int get() const;
};

int BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_QSize::get() const
{
    return value;
}
}   // namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_QSize

// @f4 0x141d950b0
namespace ns_BSTScrapSet_unsigned_int_QSize {
// src: PC_PDB_2019 0x141d950b0  unsigned int BSTScrapSet<unsigned int>::QSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int BSTScrapSet_unsigned_int_QSize() const;
};

int hkArrayBase::BSTScrapSet_unsigned_int_QSize() const
{
    return size;
}
}   // namespace ns_BSTScrapSet_unsigned_int_QSize

// @f4 0x141d950c0
namespace ns_BSTBTreePolicy_QSizeImpl {
// src: PC_PDB_2019 0x141d950c0  unsigned int BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::QSizeImpl() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int BSTBTreePolicy_QSizeImpl() const;
};

int hkArrayBase::BSTBTreePolicy_QSizeImpl() const
{
    return size;
}
}   // namespace ns_BSTBTreePolicy_QSizeImpl

// @f4 0x141d950d0
namespace ns_BSTScatterTableBase_QSizeImpl_bhkUtilFunctions {
struct Unk {
    int unk00;
    int unk04;
    int unk08;
};

int BSTScatterTableBase_QSizeImpl_bhkUtilFunctions(Unk* self) {
    return self->unk04 - self->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_bhkUtilFunctions

// @f4 0x141d950e0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_bhkUtilFunctions {
extern unsigned char BSTScatterTableKernel_deadbeef_376[];

void* BSTScatterTableKernel_QTerminatorAddr_bhkUtilFunctions()
{
    return BSTScatterTableKernel_deadbeef_376;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_bhkUtilFunctions

// @f4 0x141d950f0
namespace ns_BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QValue {
namespace {
struct MaterialData {
    uint64_t uiKey;
};
}

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage {
    Key key;       // 00
    Value value;   // 08
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value> {
    const Value& QValue() const;
    BSTScatterTableEntry* pNext;   // 10
};

// src: PC_PDB_2019 0x141d950f0
template <>
const uint16_t& BSTScatterTableEntry<MaterialData, uint16_t, BSTScatterTableDefaultKVStorage>::QValue() const {
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_MaterialData_unsigned_short_QValue

// @f4 0x141d95100
namespace ns_BSTScatterTableEntry_QValue_bhkUtilFunctions {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* BSTScatterTableEntry_QValue_bhkUtilFunctions(Object* object)
{
    return &object->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_bhkUtilFunctions

// @f4 0x141d95110
namespace ns_BSTScatterTableBase_Rehash_bhkUtilFunctions {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_bhkUtilFunctions();
};

extern void* ScrapHeap_Allocate_u_int64_u_int64(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_bhkUtilFunctions_2(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_bhkUtilFunctions()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate_u_int64_u_int64(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_bhkUtilFunctions_2(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_bhkUtilFunctions

// @f4 0x141d951f0
namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Reserve {
class hknpBody;

struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int aSize) const;

    void* pHeap;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x141d951f0
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<const hknpBody*, BSTObjectArenaScrapAlloc, 32>;
}   // namespace ns_BSTObjectArena_hknpBody_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x141d95290
namespace ns_BSTScatterTableKernel_SetAt_bhkUtilFunctions_2 {
class BSTScatterTable {
public:
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    bool BSTScatterTableKernel_SetAt_bhkUtilFunctions_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_bhkUtilFunctions(BSTScatterTable* table, BSTScatterTable::Entry* entries);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_bhkUtilFunctions_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_bhkUtilFunctions(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_bhkUtilFunctions_2

// @f4 0x141d953e0
namespace ns_BSTScatterTableBase_SetAtImpl_MaterialData_u_short {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt_bhkUtilFunctions(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash_bhkUtilFunctions();  // grows the table
    void BSTScatterTableBase_SetAtImpl_MaterialData_u_short(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_MaterialData_u_short(const uint64_t& key, const uint64_t& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!BSTScatterTableKernel_SetAt_bhkUtilFunctions(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash_bhkUtilFunctions();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_MaterialData_u_short

// @f4 0x141d954a0
namespace ns_hkArrayBase_hknpBSMaterial_expandOne {
extern unsigned char hknpBSMaterial_vftable[];

class hkReferencedObject_d954a0
{
public:
    void* vtable;
    unsigned int m_memSizeAndRefCount;
    uint8_t pad0c[0x4];
};

class hknpBSMaterial : public hkReferencedObject_d954a0
{
public:
    unsigned int m_uiFilterInfo;
    unsigned int m_uiMaterialCRC;
};

class hkMemoryAllocator
{
public:
    void* vtable;
};

template <class T>
class hkArrayBase
{
public:
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern "C" void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);

// src: PC_PDB_2019 0x141d954a0
hknpBSMaterial& hkArrayBase<hknpBSMaterial>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(alloc, this, sizeof(hknpBSMaterial));
    }
    if (&m_data[m_size] != 0)
    {
        hknpBSMaterial* material = &m_data[m_size];
        material->m_memSizeAndRefCount = 0xffff0001;
        material->vtable = hknpBSMaterial_vftable;
        material->m_uiFilterInfo = 0;
        material->m_uiMaterialCRC = 0;
    }
    hknpBSMaterial* added = &m_data[m_size];
    m_size = m_size + 1;
    return *added;
}
}   // namespace ns_hkArrayBase_hknpBSMaterial_expandOne

// @f4 0x141d95510
namespace ns_hkArrayBase_hknpShapeInstance_pushBack {
struct BigEntryArray
{
    void* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, BigEntryArray* array, int itemSize);
void hknpShapeInstance_ctor_hknpShapeInstance(void* dest, const void* src);

void hkArrayBase_hknpShapeInstance_pushBack(BigEntryArray* array, void* lock, const void* src)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x80);

    char* slot = (char*)array->data + ((int64_t)array->size << 7);
    if (slot != 0)
        hknpShapeInstance_ctor_hknpShapeInstance(slot, src);

    array->size++;
}
}   // namespace ns_hkArrayBase_hknpShapeInstance_pushBack

// @f4 0x141d95570
namespace ns_hkArrayBase_hknpBSMaterial_reserve {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hknpBSMaterial_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpBSMaterial_reserve

// @f4 0x141d955c0
namespace ns_hkArrayBase_hknpBSMaterial_setSize {
// src: PDB 1.10.155
class hknpBSMaterial : public hkReferencedObject
{
public:
	unsigned int m_uiFilterInfo;
	unsigned int m_uiMaterialCRC;

	hknpBSMaterial() : m_uiFilterInfo(0), m_uiMaterialCRC(0) {}
};

class MaterialArray : public hkArrayBase<hknpBSMaterial>
{
public:
	// src: PC_PDB_2019 0x141d955c0
	void hkArrayBase_hknpBSMaterial_setSize(hkMemoryAllocator& alloc, int n);
};

void MaterialArray::hkArrayBase_hknpBSMaterial_setSize(hkMemoryAllocator& alloc, int n)
{
	_reserve(alloc, n);
	hkArrayUtil::destruct(m_data + n, m_size - n, hkTrait::IsPodType<hknpBSMaterial>::type());
	hkArrayUtil::construct(m_data + m_size, n - m_size, hkTrait::IsPodType<hknpBSMaterial>::type());
	m_size = n;
}
}   // namespace ns_hkArrayBase_hknpBSMaterial_setSize

// @f4 0x141d957b0
namespace ns_hknpCompressedMeshShapeCinfo_getConvexShapeTag {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hknpCompressedMeshShapeCinfo_getConvexShapeTag();
};

int BGSActionData::hknpCompressedMeshShapeCinfo_getConvexShapeTag() {
    return 0;
}
}   // namespace ns_hknpCompressedMeshShapeCinfo_getConvexShapeTag

// @f4 0x141d957c0
namespace ns_hkArrayBase_hknpBSMaterial_getSize {
// src: PC_PDB_2019 0x141d957c0  int hkArrayBase<hknpBSMaterial>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hknpBSMaterial_getSize

// @f4 0x141d957d0
namespace ns_hknpCompressedMeshShapeCinfo_getTriangleShapeTag {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hknpCompressedMeshShapeCinfo_getTriangleShapeTag();
};

int BGSActionData::hknpCompressedMeshShapeCinfo_getTriangleShapeTag() {
    return 0;
}
}   // namespace ns_hknpCompressedMeshShapeCinfo_getTriangleShapeTag

// @f4 0x141d957e0
namespace ns_hkArrayBase_hkGeometry_Triangle_isEmpty {
// A one-byte yes/no result returned by value.
struct BoolResult
{
	bool m_value;  // 00
};

// An object holding a 32-bit count at +8.
struct CountedObject
{
	void* unk00;
	unsigned int m_count;  // 08

	BoolResult hkArrayBase_hkGeometry_Triangle_isEmpty() const;
};

// Returns whether the count is zero.
BoolResult CountedObject::hkArrayBase_hkGeometry_Triangle_isEmpty() const
{
	BoolResult result;
	result.m_value = m_count == 0;
	return result;
}
}   // namespace ns_hkArrayBase_hkGeometry_Triangle_isEmpty

// @f4 0x141d957f0
namespace ns_hkcdRayCastResult_isInsideHit {
// Stand-in for the object whose first dword is a flags word.
class FlagObject {
public:
    int flags;
    int hkcdRayCastResult_isInsideHit();
};

// Returns the flags word masked with bit 2 (value 4).
int FlagObject::hkcdRayCastResult_isInsideHit()
{
    return flags & 4;
}
}   // namespace ns_hkcdRayCastResult_isInsideHit

// @f4 0x141d95800
namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_pushBack {
struct HavokAllocator;
struct HavokReferencedObject;

struct CollisionEntry
{
    __m128 firstTransformColumn;
    __m128 secondTransformColumn;
    __m128 thirdTransformColumn;
    __m128 translation;
    __m128 bounds;
    HavokReferencedObject* shape;
    std::aligned_storage<0x28, 8>::type shapeState;
};

struct CollisionEntries
{
    CollisionEntry* entries;
    int32_t count;
    uint32_t capacityAndFlags;
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(HavokAllocator* allocator, CollisionEntries* array, int32_t entrySize);
void hknpShapeInstance_ctor_hknpShapeInstance(CollisionEntry* destination, const CollisionEntry& source);

void hkArray_hknpShapeInstance_hkContainerHeapAllocator_pushBack(CollisionEntries* array, const CollisionEntry& source)
{
    if (static_cast<uint32_t>(array->count) == (array->capacityAndFlags & 0x3fffffffu))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, sizeof(CollisionEntry));

    CollisionEntry* destination = array->entries + array->count;
    if (destination)
        hknpShapeInstance_ctor_hknpShapeInstance(destination, source);
    ++array->count;
}
}   // namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_pushBack
