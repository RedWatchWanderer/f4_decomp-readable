// Functions of Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x1417ea1a0
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clear {
void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clear(int64_t *argument1)
{
  int value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    value2 = 0;
    do {
      *(uint64_t *)(value2 + *argument1) = 0xffffffffffffffff;
      value3 = value3 + -1;
      value2 = value2 + 0x18;
    } while (value3 != 0);
  }
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument1 + 1) & 0x80000000;
  return;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clear

// @f4 0x1417ea1d0
namespace ns_hkArray_hkDataObject_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1417ea1d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkDataObject_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1417ea230
namespace ns_hkArray_Writer_ObjectDetails_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417ea230)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_Writer_ObjectDetails_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1417ea290
namespace ns_hkArray_Writer_TodoItem_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417ea290)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_Writer_TodoItem_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1417ea2f0
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clearAndDeallocate {
struct Object;
struct Entry;

struct Object
{
    uint64_t unknown000;
    uint32_t unknown008;
    int unknown00c;
};

struct Entry
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(uint64_t, int);
};

void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clear();

void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clearAndDeallocate(Object* object, Entry* entry)
{
    hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clear();
    if ((object->unknown008 & 0x80000000) == 0)
    {
        entry->unknown010(object->unknown000, (object->unknown00c + 1) * 0x18);
    }
    object->unknown00c = 0xffffffff;
    object->unknown000 = 0;
    object->unknown008 = 0;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clearAndDeallocate

// @f4 0x1417ea370
namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_expandBy {
extern unsigned char hkContainerTempAllocator_s_alloc[];

extern "C" void hkArrayUtil_reserve(int* result, void* alloc, void* data, int newCapacity, int elemSize);

struct hkContainerTempAllocator;

template <typename T, typename ALLOC>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* expandBy(int n);
};

unsigned char* hkArray<unsigned char, hkContainerTempAllocator>::expandBy(int n) // src: PC_PDB_2019 0x1417ea370
{
    int m_size = this->m_size;
    int newCapacity = m_size + n;
    int capacity = this->m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < newCapacity)
    {
        int doubled = 2 * capacity;
        if (newCapacity < doubled)
            newCapacity = doubled;
        int result;
        hkArrayUtil_reserve(&result, hkContainerTempAllocator_s_alloc, (void*)&this->m_data, newCapacity, 1);
    }
    this->m_size += n;
    return &this->m_data[m_size];
}
}   // namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_expandBy

// @f4 0x1417ea3e0
namespace ns_hkArray_hkDataObject_hkContainerTempAllocator_expandOne {
struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerTempAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray* array, uint32_t itemSize);

uint64_t* hkArray_hkDataObject_hkContainerTempAllocator_expandOne(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_hkDataObject_hkContainerTempAllocator_expandOne

// @f4 0x1417ea430
namespace ns_hkArray_Writer_ObjectDetails_hkContainerTempAllocator_expandOne {
// Havok's container allocator interface (only passed through here).
struct hkMemoryAllocator;

// hkArrayUtil::_reserveMore: grows an array's storage by one step.
void hkArrayUtil_reserveMore(hkMemoryAllocator* a_allocator, void* a_array, int a_elementSize);

// The allocator used by this Havok container.
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

// A 24-byte element appended by expandOne.
struct ObjectDetails
{
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
};

// Havok's dynamic array.
struct ObjectDetailsArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    ObjectDetails* hkArray_Writer_ObjectDetails_hkContainerTempAllocator_expandOne();

    ObjectDetails* m_data;  // 00
    int m_size;                       // 08
    int m_capacityAndFlags;           // 0C
};

// src: PC_PDB_2019 0x1417ea430
ObjectDetails* ObjectDetailsArray::hkArray_Writer_ObjectDetails_hkContainerTempAllocator_expandOne()
{
    if (m_size == getCapacity()) {
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, this, sizeof(ObjectDetails));
    }
    ObjectDetails& result = m_data[m_size++];
    return &result;
}
}   // namespace ns_hkArray_Writer_ObjectDetails_hkContainerTempAllocator_expandOne

// @f4 0x1417ea480
namespace ns_hkArray_Writer_TodoItem_hkContainerTempAllocator_expandOne {
// Havok's container allocator interface (only passed through here).
struct hkMemoryAllocator;

// hkArrayUtil::_reserveMore: grows an array's storage by one step.
void hkArrayUtil_reserveMore(hkMemoryAllocator* a_allocator, void* a_array, int a_elementSize);

// The allocator used by this Havok container.
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

// A 24-byte element appended by expandOne.
struct TodoItem
{
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
};

// Havok's dynamic array.
struct TodoItemArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    TodoItem* hkArray_Writer_TodoItem_hkContainerTempAllocator_expandOne();

    TodoItem* m_data;  // 00
    int m_size;                  // 08
    int m_capacityAndFlags;      // 0C
};

// src: PC_PDB_2019 0x1417ea480
TodoItem* TodoItemArray::hkArray_Writer_TodoItem_hkContainerTempAllocator_expandOne()
{
    if (m_size == getCapacity()) {
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, this, sizeof(TodoItem));
    }
    TodoItem& result = m_data[m_size++];
    return &result;
}
}   // namespace ns_hkArray_Writer_TodoItem_hkContainerTempAllocator_expandOne

// @f4 0x1417ea4d0
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findKey {
// src: PC_PDB_2019 0x1417ea4d0
struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

struct Pair {
    hkDataObject_Handle key;
    int value;
};

struct Dummy { };

struct hkMapBase {
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;

    Dummy* findKey(hkDataObject_Handle key) const;
};

Dummy* hkMapBase::findKey(hkDataObject_Handle key) const
{
    int mod = m_hashMod;
    if (mod > 0) {
        unsigned __int64 h = (unsigned __int64)key.p0 >> 4;
        unsigned int idx = (unsigned int)(h * 0x9e3779b1ULL) & (unsigned int)mod;
        while (m_elem[idx].key.p0 != (void*)-1) {
            Pair* elem = &m_elem[idx];
            if (elem->key.p0 == key.p0 && elem->key.p1 == key.p1)
                return (Dummy*)(unsigned __int64)idx;
            idx = (idx + 1) & (unsigned int)mod;
        }
    }
    return (Dummy*)(__int64)(mod + 1);
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findKey

// @f4 0x1417ea530
namespace ns_hkMap_findOrInsertKey_hkBinaryTagfileWriter {
// The key a map stores: 16 bytes, always taken by value.
class MapKey
{
public:
    unsigned char Data[16];
};

// The shared object the map inserts through (the shared symbols do not name it).
class MapGlobal
{
public:
    unsigned char Data[8];
};

extern MapGlobal hkContainerHeapAllocator_s_alloc;

// The storage every map type shares; the insert does the actual work.
class MapBase
{
public:
    void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findOrInsertKey(MapGlobal& global, MapKey key, int value);
};

// A map of one key type.
class Map : public MapBase
{
public:
    void hkMap_findOrInsertKey_hkBinaryTagfileWriter(MapKey key, int value);
};

// src: PC_PDB_2019 0x1417ea530

// src: PC_PDB_2019 0x1417ea530
void Map::hkMap_findOrInsertKey_hkBinaryTagfileWriter(MapKey key, int value)
{
    hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findOrInsertKey(hkContainerHeapAllocator_s_alloc, key, value);
}
}   // namespace ns_hkMap_findOrInsertKey_hkBinaryTagfileWriter

// @f4 0x1417ea560
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findOrInsertKey {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

// hkMapBase::resizeTable returns an hkResult through a hidden pointer; only its slot address is modelled here.
struct ResultSlot
{
    hkUint32 m_enum;
};

extern "C" void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_resizeTable(void* self, ResultSlot* pResult, hkMemoryAllocator& alloc, int newcap);

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

// hkMapBase<KEY, VAL, OPS> (the shared header's type, spelled with a unit-local name so this unit defines only
// the target).  src: Havok hkMapBase
template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class MapBase
{
public:
    struct Entry
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

public:
    // The slot of key, inserting it with value def when absent.
    // src: PC_PDB_2019 0x1417ea560
    Iterator findOrInsertKey(hkMemoryAllocator& alloc, KEY key, VAL def)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                ResultSlot result;
                hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_resizeTable(this, &result, alloc, m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); true; i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                return reinterpret_cast<Iterator>(hkUlong(i));
            }
            if (!OPS::isValid(m_elem[i].key))
            {
                break;
            }
        }

        m_elem[i].key = key;
        m_elem[i].val = def;
        m_numElems++;
        return reinterpret_cast<Iterator>(hkUlong(i));
    }

    Entry* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template MapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::Iterator
MapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::findOrInsertKey(
    hkMemoryAllocator& alloc, hkDataObject_Handle key, int def);
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findOrInsertKey

// @f4 0x1417ea620
namespace ns_Writer_MemberWriteFlags_fromBytes {
namespace
{
    struct Writer
    {
        struct MemberWriteFlags
        {
            void fromBytes(const unsigned char* inb, int numBytes);

            hkArray<hkUint8>::Temp m_flags;
        };
    };
}

// src: PC_PDB_2019 0x1417ea620
void Writer::MemberWriteFlags::fromBytes(const unsigned char* inb, int numBytes)
{
    int oldSize = m_flags.getSize();
    m_flags.setSize((oldSize + 7) & ~7, 0);
    int flagIndex = 0;
    for (int byteIndex = 0; byteIndex < numBytes; ++byteIndex)
    {
        unsigned char bits = inb[byteIndex];
        for (int bit = 0; bit < 8; ++bit)
        {
            m_flags[flagIndex++] = bits & 1;
            bits >>= 1;
        }
    }
    m_flags.setSize(oldSize);
}
}   // namespace ns_Writer_MemberWriteFlags_fromBytes

// @f4 0x1417ea810
namespace ns_Writer_ListenerCache_getCachedDataObject {
struct Key {
    __m128 value;
};

struct ResultObject {
    virtual void unk00() = 0;
    virtual Key* unk08(Key* out) = 0;
    uint16_t weakRefCount;
    uint32_t strongRefCount;
};

struct Object {
    ResultObject* object;
};

struct Container {
    void* unk00;
    uint8_t unk08[0x10];
    Object** valueArray;
};

int32_t hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(void* table, Key* key, int32_t start);

ResultObject** Writer_ListenerCache_getCachedDataObject(Container* container, ResultObject** out, ResultObject** defaultHolder)
{
    ResultObject* result;
    if (container->unk00 == 0 || *defaultHolder == 0)
        goto fallback;
    {
        Key key;
        Key* keyPtr = (*defaultHolder)->unk08(&key);
        key.value = _mm_loadu_ps(reinterpret_cast<const float*>(keyPtr));
        int32_t index = hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(&container->unk08, &key, -1);
        if (index == -1)
            goto fallback;
        result = container->valueArray[index]->object;
    }
    goto store;
fallback:
    result = *defaultHolder;
store:
    *out = result;
    if (result != 0)
    {
        ++result->weakRefCount;
        ++result->strongRefCount;
    }
    return out;
}
}   // namespace ns_Writer_ListenerCache_getCachedDataObject

// @f4 0x1417ea9a0
namespace ns_hkDataObject_getMemberValue {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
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
    virtual void vf9(void*);
};


void* hkDataObject_getMemberValue(Object* apArg1, void* apArg2)
{
    apArg1->m0->vf9(apArg2);
    return apArg2;
}
}   // namespace ns_hkDataObject_getMemberValue

// @f4 0x1417eaac0
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault {
struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

struct HandleMapPair
{
    hkDataObject_Handle key;
    int value;
};

class HandleMap
{
public:
    int hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(hkDataObject_Handle key, int def) const;

    HandleMapPair* m_elem;
    int m_numElems;
    int m_hashMod;
};

static inline bool IsEmpty(const hkDataObject_Handle& k) { return k.p0 == (void*)-1; }
static inline bool Equal(const hkDataObject_Handle& a, const hkDataObject_Handle& b) { return a.p0 == b.p0 && a.p1 == b.p1; }
int HandleMap::hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(hkDataObject_Handle key, int def) const
{
    int mask = m_hashMod;
    if (mask > 0)
    {
        uint32_t i = (((uint32_t)((uint64_t)key.p0 >> 4)) * 0x9e3779b1u) & mask;
        while (!IsEmpty(m_elem[i].key))
        {
            if (Equal(m_elem[i].key, key))
                return m_elem[i].value;
            i = (i + 1) & mask;
        }
    }
    return def;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault

// @f4 0x1417eab50
namespace ns_Writer_getWrittenClassId {
struct LookupSource_1417eab50
{
    virtual void unk00();
    virtual void unk08();
    virtual long long unk10();
};

struct SearchContext_1417eab50
{
    char unk00[0x38];
    long long unk38;
};

long long hkCachedHashMap_getWithDefault_hkStringMap(long long* slot, long long key, long long notFound);

long long Writer_getWrittenClassId(SearchContext_1417eab50* context, LookupSource_1417eab50** source)
{
    LookupSource_1417eab50* provider = *source;
    if (provider == 0)
        return 0;

    long long key = provider->unk10();
    return hkCachedHashMap_getWithDefault_hkStringMap(&context->unk38, key, -1);
}
}   // namespace ns_Writer_getWrittenClassId

// @f4 0x1417eab90
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_hasKey {
class hkBool {
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

// hkMapBase<hkDataObject_Handle, int, Writer::HandleOps> from the packfile writer; its operations class lives in an
// anonymous namespace, so the members keep their placeholder names.
class HandleIndexMap {
public:
    struct Pair {
        hkDataObject_Handle key;
        int val;
    };

    int hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findKey(hkDataObject_Handle key) const;
    hkBool hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_hasKey(hkDataObject_Handle key) const;

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1417eab90 (hkMapBase<...>::hasKey)
hkBool HandleIndexMap::hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_hasKey(hkDataObject_Handle key) const {
    return hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findKey(key) <= m_hashMod;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_hasKey

// @f4 0x1417eabe0
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_init {
// One entry of the map: an object handle and the value stored with it.
struct hkMapPair
{
    uint64_t key;
    uint64_t value;
    uint64_t reserved;
};

class hkWriterMap
{
public:
    void init(void* ptr, int sizeInBytes);

    hkMapPair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1417eabe0
void hkWriterMap::init(void* ptr, int sizeInBytes)
{
    m_numElems = (int)0x80000000u;

    int numElems = (int)((unsigned)sizeInBytes / sizeof(hkMapPair));
    m_elem = (hkMapPair*)ptr;
    m_hashMod = numElems - 1;

    for (int i = 0; i < numElems; ++i)
        m_elem[i].key = 0xFFFFFFFFFFFFFFFF;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_init

// @f4 0x1417eac40
namespace ns_hkMap_insert_hkBinaryTagfileWriter {
// The interface of a Havok memory allocator.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// A handle of a tagfile data object.
struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

// hkMapBase<hkDataObject_Handle,int,Writer::HandleOps>::insert(hkMemoryAllocator&, key, val)
unsigned int hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_insert(void* map, hkMemoryAllocator& alloc, hkDataObject_Handle key, int val);

// src: PC_PDB_2019 0x1417eac40
// hkMap<hkDataObject_Handle,int,Writer::HandleOps,hkContainerHeapAllocator>::insert:
// inserts through the map base with the container heap allocator.
unsigned int hkMap_insert_hkBinaryTagfileWriter(void* map, hkDataObject_Handle key, int val)
{
    return hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_insert(map, hkContainerHeapAllocator_s_alloc, key, val);
}
}   // namespace ns_hkMap_insert_hkBinaryTagfileWriter

// @f4 0x1417eac70
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_insert {
class hkMemoryAllocator;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

struct hkResult
{
    int m_enum;
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
};

namespace {
struct Writer { struct HandleOps {}; };
}

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        K key;
        V value;
    };
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

protected:
    hkResult hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_resizeTable(hkMemoryAllocator& alloc, int numElems);

public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

static inline bool IsEmpty(const hkDataObject_Handle& k) { return k.p0 == (void*)-1; }
static inline bool Equal(const hkDataObject_Handle& a, const hkDataObject_Handle& b) { return a.p0 == b.p0 && a.p1 == b.p1; }

// src: PC_PDB_2019 0x1417eac70
template <>
unsigned int hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::insert(hkMemoryAllocator& alloc, hkDataObject_Handle key, int val)
{
    if (((m_numElems & 0x7fffffff) * 2) > m_hashMod)
        hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_resizeTable(alloc, m_hashMod * 2 + 2);
    uint32_t i = (((uint32_t)((uint64_t)key.p0 >> 4)) * 0x9e3779b1u) & m_hashMod;
    unsigned int isNew = 1;
    while (!IsEmpty(m_elem[i].key))
    {
        if (Equal(m_elem[i].key, key))
        {
            isNew = 0;
            break;
        }
        i = (i + 1) & m_hashMod;
    }
    m_numElems += isNew;
    m_elem[i].key = key;
    m_elem[i].value = val;
    return isNew;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_insert

// @f4 0x1417ead60
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_isOk {
struct hkPair
{
    unsigned __int64 m_key;
    unsigned __int64 m_value;
    unsigned __int64 m_other;
};

struct hkMap
{
    hkPair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1417ead60
void* hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_isOk(const hkMap* self, unsigned char* valid)
{
    unsigned char* out = valid;
    int mod = self->m_hashMod;
    if (mod >= 0)
    {
        unsigned __int64* table = (unsigned __int64*)self->m_elem;
        hkPair* pairs = self->m_elem;
        unsigned __int64 left = (unsigned __int64)mod + 1;
        do
        {
            unsigned __int64 key = pairs->m_key;
            if (key != (unsigned __int64)-1)
            {
                unsigned int slot = (unsigned int)(key >> 4) * 0x9e3779b1u & (unsigned int)mod;
                for (;;)
                {
                    unsigned __int64 idx = (unsigned __int64)slot * 3;
                    if (table[idx] == key && table[idx + 1] == pairs->m_value)
                        break;
                    slot = (slot + 1) & (unsigned int)mod;
                }
            }
            ++pairs;
        } while (--left != 0);
        *out = 1;
        return out;
    }
    *valid = 1;
    return out;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_isOk

// @f4 0x1417eae10
namespace ns_Writer_mayContainPointers {
class hkTypeManager {
public:
    enum SubType { SUB_TYPE_POINTER = 6 };
    struct Type {
        Type* findTerminal();
        SubType m_subType;
        Type* m_parent;
        uint64_t m_extra;
    };
};

// (anonymous namespace)::Writer::mayContainPointers(hkTypeManager::Type* t)
unsigned int Writer_mayContainPointers(void* apWriter, hkTypeManager::Type* t) {
    return t->findTerminal()->m_subType == hkTypeManager::SUB_TYPE_POINTER;
}
}   // namespace ns_Writer_mayContainPointers

// @f4 0x1417eae50
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_hkDataObject_Handle {
struct hkDataObject_Handle { long long p0; long long p1; };
struct hkResult { int res; };
class HandleMap
{
public:
    char unk00[0xc];
    int m_hashMod;
    unsigned long long hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findKey(hkDataObject_Handle key) const;
    void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_Dummy(unsigned long long idx);
    hkResult hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_hkDataObject_Handle(hkDataObject_Handle key);
};
// src: PC_PDB_2019 0x1417eae50
hkResult HandleMap::hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_hkDataObject_Handle(hkDataObject_Handle key)
{
    unsigned long long idx = hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findKey(key);
    hkResult r;
    if ((int)idx <= m_hashMod)
    {
        hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_Dummy(idx);
        r.res = 0;
        return r;
    }
    r.res = 1;
    return r;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_hkDataObject_Handle

// @f4 0x1417eaeb0
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_Dummy {
struct Handle
{
    void* p0;
    void* p1;
};

struct Entry
{
    Handle key;
    int val;
};

struct Map
{
    void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_Dummy(void* it);

    Entry* m_elem;
    int m_numElems;
    int m_hashMod;
};

static inline uint32_t hashHandle(const Handle& key, uint32_t mod)
{
    return (uint32_t)((uint64_t)key.p0 >> 4) * 2654435761U & mod;
}

static inline void invalidateHandle(Handle& key)
{
    key.p0 = (void*)(uint64_t)-1;
}

static inline int isValidHandle(const Handle& key)
{
    return key.p0 != (void*)(uint64_t)-1;
}

void Map::hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_Dummy(void* it)
{
    uint32_t i = (uint32_t)(uint64_t)it;

    --m_numElems;
    invalidateHandle(m_elem[i].key);

    uint32_t lo = (i + m_hashMod) & m_hashMod;
    while (isValidHandle(m_elem[lo].key))
    {
        lo = (lo + m_hashMod) & m_hashMod;
    }
    lo = (lo + 1) & m_hashMod;

    uint32_t empty = i;

    for (i = (i + 1) & m_hashMod; isValidHandle(m_elem[i].key); i = (i + 1) & m_hashMod)
    {
        uint32_t hash = hashHandle(m_elem[i].key, m_hashMod);
        if ((i >= lo) && (hash > empty))
        {
            continue;
        }
        else if ((i < empty) && (hash > empty || hash <= i))
        {
            continue;
        }
        else if (hash > empty && hash < lo)
        {
            continue;
        }
        m_elem[empty].key = m_elem[i].key;
        m_elem[empty].val = m_elem[i].val;
        invalidateHandle(m_elem[i].key);
        empty = i;
    }
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_Dummy

// @f4 0x1417eafd0
namespace ns_hkArray_Writer_ObjectDetails_hkContainerTempAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_1417eafd0 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1417eafd0
template <>
hkResult hkArray<Elem, Alloc_1417eafd0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1417eafd0::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_Writer_ObjectDetails_hkContainerTempAllocator_reserve

// @f4 0x1417ec080
namespace ns_hkMap_tryInsert_hkBinaryTagfileWriter {
// The key a map stores: 16 bytes, always taken by value.
class MapKey
{
public:
    unsigned char Data[16];
};

// The shared object the map operations go through (the shared symbols do not name it).
class MapGlobal
{
public:
    unsigned char Data[8];
};

// What a failed insert reports.
class HkResult
{
public:
    int Value;          // 0x00
};

extern MapGlobal hkContainerHeapAllocator_s_alloc;

// The storage every map type shares; the insert does the actual work.
class MapBase
{
public:
    unsigned int hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_tryInsert(MapGlobal& global, MapKey key, int value, HkResult& result);
};

// A map of one key type.
class Map : public MapBase
{
public:
    unsigned int hkMap_tryInsert_hkBinaryTagfileWriter(MapKey key, int value, HkResult& result);
};

// src: PC_PDB_2019 0x1417ec080
unsigned int Map::hkMap_tryInsert_hkBinaryTagfileWriter(MapKey key, int value, HkResult& result)
{
    return hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_tryInsert(hkContainerHeapAllocator_s_alloc, key, value, result);
}
}   // namespace ns_hkMap_tryInsert_hkBinaryTagfileWriter

// @f4 0x1417ec0b0
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_tryInsert {
struct Container
{
    uint64_t unk00;
    uint32_t countAndFlag;
    uint32_t capacity;
};

struct GrowContext
{
    uint64_t unk00;
};

struct GrowResult
{
    uint32_t status;
};

struct ValuePair
{
    uint64_t unk00;
    uint64_t unk08;
};

GrowResult* hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_resizeTable(Container* container, GrowContext* context, void* key, uint32_t newCapacity);
uint32_t hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_insert(Container* container, void* key, ValuePair value, uint32_t arg4);

uint32_t hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_tryInsert(Container* container, void* key, const ValuePair* value, uint32_t arg4, uint32_t* out)
{
    int32_t doubled = static_cast<int32_t>(container->countAndFlag & 0x7fffffff) * 2;
    int32_t capacity = static_cast<int32_t>(container->capacity);

    if (doubled > capacity)
    {
        GrowContext context;
        uint32_t status = hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_resizeTable(container, &context, key, capacity * 2 + 2)->status;
        *out = status;
        if (status != 0)
            return 0;
    }
    else
        *out = 0;

    return hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_insert(container, key, *value, arg4);
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_tryInsert

// @f4 0x1417ec7d0
namespace ns_Writer_writeHeader {
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write16u(uint64_t, uint64_t);
extern void hkOArchive_write32(uint64_t, uint64_t);
extern void Writer_writeString(uint64_t, uint64_t);

void Writer_writeHeader(int64_t argument1)
{
  int64_t value1;
  int value2;
  int64_t value3;

  hkOArchive_write32((uint64_t)(argument1), (uint64_t)(0xcab00d1e));
  hkOArchive_write32((uint64_t)(argument1), (uint64_t)(0xd011face));
  hkOArchive_write8u((uint64_t)(argument1), (uint8_t)(2));
  hkOArchive_write8u((uint64_t)(argument1), (uint8_t)(10));
  Writer_writeString((uint64_t)(argument1), (uint64_t)("hk_2014.1.0-r1"));
  hkOArchive_write16u((uint64_t)(argument1), (uint64_t)(0x15));
  hkOArchive_write16u((uint64_t)(argument1), (uint64_t)(*(uint16_t *)(*(int64_t *)(argument1 + 0xb8) + 0x10)));
  value1 = *(int64_t *)(argument1 + 0xb8);
  value2 = 0;
  if (0 < *(int *)(value1 + 0x10)) {
    value3 = 0;
    do {
      hkOArchive_write16u((uint64_t)(argument1), (uint64_t)(*(uint16_t *)(*(int64_t *)(value1 + 8) + value3)));
      value1 = *(int64_t *)(argument1 + 0xb8);
      value2 = value2 + 1;
      value3 = value3 + 2;
    } while (value2 < *(int *)(value1 + 0x10));
  }
  return;
}
}   // namespace ns_Writer_writeHeader

// @f4 0x1417ec890
namespace ns_Writer_writeInt {
void hkOArchive_write8u(void* writer, uint8_t byte);

void Writer_writeInt(void* writer, int64_t value)
{
    uint64_t encoded;
    if (value == INT64_MIN) {
        hkOArchive_write8u(writer, 0x81);
        encoded = 0x200000000000000ULL;
    } else if (value < 0) {
        encoded = (uint64_t)(-value);
        encoded = (encoded << 1) | 1;
    } else {
        encoded = (uint64_t)value << 1;
    }

    uint8_t byte = (uint8_t)encoded;
    encoded >>= 7;
    byte &= 0x7f;
    while (encoded != 0) {
        byte |= 0x80;
        hkOArchive_write8u(writer, byte);
        byte = (uint8_t)encoded;
        encoded >>= 7;
        byte &= 0x7f;
    }
    hkOArchive_write8u(writer, byte);
}
}   // namespace ns_Writer_writeInt

// @f4 0x1417ec920
namespace ns_Writer_writeObjectReal {
// src: PC_PDB_2019 0x1417ec920

class hkDataClassImpl;
class hkDataObjectImpl;

struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

class hkOArchive {
public:
    void* m_vftable;                    // 00
    hkUint32 m_memSizeAndExternalCount; // 08
    int m_count;                        // 0c
    hkStreamWriter* m_writer;           // 10
    unsigned char m_byteSwap;           // 18
    unsigned char m_unused[7];          // 19
};

struct hkStringMapOperations {};

class hkCachedHashMap {
public:
    struct Elem {
        unsigned __int64 hash;
        unsigned __int64 key;
        unsigned __int64 value;
    };

    Elem* m_elem;                // 00
    int m_numElems;              // 08
    int m_hashMod;               // 0c
    hkStringMapOperations m_ops; // 10
};

template <typename V>
struct hkStringMap {
    hkCachedHashMap m_map;
};

class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted() {}

    void addExternalReference() {
        ++m_externalCount;
        ++m_count;
    }

    void removeExternalReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }

protected:
    union {
        hkUint32 m_memSizeAndExternalCount;
        struct {
            hkUint16 m_externalCount;
            hkUint16 m_memSize;
        };
    };
    int m_count;
};

class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl() {}
    virtual const void* getWorld();
    virtual const char* getName() const;
};

class hkDataObjectImpl : public hkDataRefCounted {
public:
    virtual hkDataObject_Handle getHandle() const;
    virtual const hkDataClassImpl* getClass();
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;

    inline hkDataObject_Handle getHandle() const {
        hkDataObject_Handle nullHandle;
        nullHandle.p0 = 0;
        nullHandle.p1 = 0;
        return m_impl != 0 ? m_impl->getHandle() : nullHandle;
    }
};

namespace {
class Writer {
public:
    struct HandleOps {};

    struct ObjectDetails {
        hkDataObject_Handle handle; // 00
        int bitfieldStartIndex;     // 10
        int objectRememberTag;      // 14
    };

    class ListenerCache {
    public:
        void* m_listener;                                                  // 00
        hkMap<hkDataObject_Handle, int, HandleOps> m_indexFromHandle;      // 08
        hkArray<hkDataObject*, hkContainerTempAllocator> m_cachedObjects;  // 18
    };

    hkOArchive m_oa;                                                     // 00
    hkStringMap<int> m_writtenStrings;                                   // 20
    hkStringMap<int> m_doneClasses;                                      // 38
    int m_currentRememberTag;                                            // 50
    hkMap<hkDataObject_Handle, int, HandleOps> m_detailIndexFromObject;  // 58
    hkArray<unsigned char, hkContainerTempAllocator> m_bitfieldBuf;      // 68
    hkArray<ObjectDetails, hkContainerTempAllocator> m_details;          // 78
    ListenerCache m_listenerCache;                                       // 88
    void* m_log;                                                         // b0
    const void* m_options;                                               // b8

    void writeObjectReal(const hkDataObject& obj);
};
}

void hkOArchive_write8u(hkOArchive* archive, hkUchar value);
int hkCachedHashMap_getWithDefault_hkStringMap(hkCachedHashMap* map, const char* key, __int64 defaultValue);
void Writer_writeMembersCommon(Writer* writer, const hkDataObject* obj, const Writer::ObjectDetails* details);
int hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(hkMap<hkDataObject_Handle, int, Writer::HandleOps>* map, hkDataObject_Handle key, int defaultValue);
void Writer_writeInt(Writer* writer, __int64 value);

// src: PC_PDB_2019 0x1417ec920
void Writer::writeObjectReal(const hkDataObject& obj) {
    hkDataObject resolvedObj;
    int index;
    if (m_listenerCache.m_listener != 0 && obj.m_impl != 0 &&
        (index = hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(&m_listenerCache.m_indexFromHandle, obj.getHandle(), -1)) != -1) {
        resolvedObj.m_impl = m_listenerCache.m_cachedObjects[index]->m_impl;
    } else {
        resolvedObj.m_impl = obj.m_impl;
    }

    if (resolvedObj.m_impl != 0) {
        resolvedObj.m_impl->addExternalReference();
    }

    int classIndex = 0;

    const ObjectDetails* details = &m_details[hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(&m_detailIndexFromObject, resolvedObj.getHandle(), -1)];

    hkOArchive_write8u(&m_oa, 8);

    const hkDataClassImpl* dataClass = resolvedObj.m_impl->getClass();
    if (dataClass != 0) {
        classIndex = hkCachedHashMap_getWithDefault_hkStringMap(&m_doneClasses.m_map, dataClass->getName(), -1);
    }

    Writer_writeInt(this, classIndex);
    Writer_writeMembersCommon(this, &obj, details);

    resolvedObj.m_impl->removeExternalReference();
}
}   // namespace ns_Writer_writeObjectReal

// @f4 0x1417ecb80
namespace ns_Writer_writeObjectTree {
struct Entry { char pad[20]; int id; };          // 24-byte entries
struct Ref {
    virtual void Release(int);
    unsigned short uses;                          // +0x08
    short pad;
    int refs;                                     // +0x0c
};
struct Table {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual void Lookup(Ref** out, Entry* e);     // +0x58
};
struct Inner { virtual void v0(); virtual Table* GetTable(); };
struct Source { virtual void v0(); virtual void v1(); virtual Inner* GetInner(); };
struct Owner { char pad[120]; Entry* entries; int count; };   // +0x78, +0x80

void hkOArchive_write8u(Owner*, unsigned char);
__int64 Writer_scanObjectTree(Owner*, Table*, Source**, int);
void Writer_writeHeader(Owner*);
void Writer_writeObjectReal(Owner*, Ref**);

int* Writer_writeObjectTree(Owner* self, int* result, Source** src)
{
    Table* table = (*src)->GetInner()->GetTable();
    Writer_writeHeader(self);
    Writer_scanObjectTree(self, table, src, 0);
    for (int i = 1; i < self->count; ++i) {
        Entry* e = &self->entries[i];
        if (e->id != -1) {
            Ref* ref;
            table->Lookup(&ref, e);
            Writer_writeObjectReal(self, &ref);
            Ref* r = ref;
            if (r) {
                --r->uses;
                if (--r->refs == 0)
                    r->Release(1);
            }
        }
    }
    hkOArchive_write8u(self, 14);
    *result = 0;
    return result;
}
}   // namespace ns_Writer_writeObjectTree

// @f4 0x1417ecc80
namespace ns_Writer_writeString {
// src: PC_PDB_2019 0x1417ecc80 (declaration types; members are read and written at byte offsets)

int32_t hkString_strLen(uint8_t*);
int32_t hkOArchive_writeRaw(uint8_t*, uint8_t*, int32_t);
uint64_t hkCachedHashMap_getWithDefault_hkStringMap(uint8_t*, uint64_t, uint64_t);
void hkOArchive_write8u(uint64_t, uint8_t);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(uint8_t*, uint64_t, uint64_t);
void Writer_writeInt(uint64_t, int64_t);

void Writer_writeString(uint64_t a0, uint64_t a1, uint64_t a2)
{
    uint64_t r0;
    int32_t r1;
    if ((a1 != (uint64_t)0)) {
        r0 = hkCachedHashMap_getWithDefault_hkStringMap((uint8_t*)(a0 + (uint64_t)0x20), a1, (a2 | 0xffffffffffffffffull));
        if (((uint32_t)r0 == 0xffffffffu)) {
            r1 = hkString_strLen((uint8_t*)a1);
            Writer_writeInt(a0, (int64_t)r1);
            hkOArchive_writeRaw((uint8_t*)a0, (uint8_t*)a1, (int32_t)r1);
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((uint8_t*)(a0 + (uint64_t)0x20), a1, (uint64_t)(int64_t)(int32_t)(*(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x28) + 1));
            return;
        } else {
            Writer_writeInt(a0, (int64_t)(int32_t)((0 - (uint32_t)r0)));
            return;
        }
    } else {
        hkOArchive_write8u(a0, (uint8_t)0x3);
        return;
    }
}
}   // namespace ns_Writer_writeString

// @f4 0x1417ecd30
namespace ns_Writer_writeStructReal {
struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

class hkDataObjectImpl {
public:
    virtual ~hkDataObjectImpl();
    virtual hkDataObject_Handle getHandle() const = 0;
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;

    hkDataObject_Handle getHandle() const {
        hkDataObject_Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }
};

struct RememberedObject {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
};

class Writer;

extern int hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(const void* apMap, hkDataObject_Handle aKey, int aDefault);
extern void Writer_writeMembersCommon(Writer* apSelf, const hkDataObject& arObj, const RememberedObject& arRemembered);

class Writer {
public:
    uint8_t pad00[0x58];
    uint8_t m_objectMap[0x20];
    RememberedObject* m_rememberedObjects;

    void writeStructReal(const hkDataObject& obj);
};

// src: PC_PDB_2019 0x1417ecd30
void Writer::writeStructReal(const hkDataObject& obj) {
    int idx = hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(&m_objectMap, obj.getHandle(), -1);
    Writer_writeMembersCommon(this, obj, m_rememberedObjects[idx]);
}
}   // namespace ns_Writer_writeStructReal
