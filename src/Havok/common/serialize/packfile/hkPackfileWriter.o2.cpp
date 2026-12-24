// Functions of Havok/common/serialize/packfile/hkPackfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1417c8010
namespace ns_hkArrayBase_clearAndDeallocate_hkPackfileWriter {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_hkPackfileWriter(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkPackfileWriter

// @f4 0x1417c8070
namespace ns_hkArrayBase_expandOne_hkPackfileWriter {
// src: PC_PDB_2019 0x1417c8070
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417c8070
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed>;
}   // namespace ns_hkArrayBase_expandOne_hkPackfileWriter

// @f4 0x1417c80c0
namespace ns_hkArrayBase_char_pushBack_hkPackfileWriter {
class hkMemoryAllocator;

// src: PC_PDB_2019 (hkArrayUtil::_reserveMore)
struct hkArrayUtil
{
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// Copy-constructs n elements in place (Havok's hkArrayUtil::construct).
template <class T>
inline void hkConstructElements(T* p, int n, const T& t)
{
	for (int i = 0; i < n; ++i)
		p[i] = t;
}

// src: PC_PDB_2019 (hkArrayBase<T>: data, size, capacity and flags)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff };

	void _pushBack(hkMemoryAllocator& alloc, const T& e);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417c80c0
template <class T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& e)
{
	if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	hkConstructElements(m_data + m_size, 1, e);
	m_size++;
}

template void hkArrayBase<char*>::_pushBack(hkMemoryAllocator& alloc, char* const& e);
}   // namespace ns_hkArrayBase_char_pushBack_hkPackfileWriter

// @f4 0x1417c8110
namespace ns_hkArrayBase_hkPackfileWriter_PendingWrite_pushBack {
struct QwordArray;

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct EntryArray {
    Object* items;
    int32_t size;
    uint32_t sizeAndFlags;
};
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void hkArrayBase_hkPackfileWriter_PendingWrite_pushBack(EntryArray* array, void* lock, const Object* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (QwordArray*)array, 0x28);

    Object* slot = &array->items[array->size];
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk08 = entry->unk08;
        slot->unk10 = entry->unk10;
        slot->unk18 = entry->unk18;
        slot->unk20 = entry->unk20;
    }
    ++array->size;
}
}   // namespace ns_hkArrayBase_hkPackfileWriter_PendingWrite_pushBack

// @f4 0x1417c8200
namespace ns_hkArray_char_hkContainerHeapAllocator_clearAndDeallocate_hkPackfileWriter {
// The heap every array's block comes from: an object with a virtual free entry.
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_char_hkContainerHeapAllocator_clearAndDeallocate_hkPackfileWriter(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object* allocator = reinterpret_cast<Object*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_clearAndDeallocate_hkPackfileWriter

// @f4 0x1417c8260
namespace ns_hkArray_clearAndDeallocate_hkPackfileWriter {
// src: PC_PDB_2019 0x1417c8260
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkRelocationInfo
{
	struct Finish
	{
	public:
		char m_pad[16];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1417c8260
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_clearAndDeallocate_hkPackfileWriter

// @f4 0x1417c82c0
namespace ns_hkArray_clearAndDeallocate_hkPackfileWriter_2 {
// src: PC_PDB_2019 0x1417c82c0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkRelocationInfo
{
	struct Global
	{
		char m_pad[32];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1417c82c0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1417c82c0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hkPackfileWriter_2

// @f4 0x1417c8320
namespace ns_hkArray_clearAndDeallocate_hkPackfileWriter_3 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

// hkArray<hkRelocationInfo::Import,hkContainerHeapAllocator>::clearAndDeallocate in the 2019 PC symbols; placeholder name kept (template: hkArray<hkRelocationInfo::Import,hkContainerHeapAllocator>::clearAndDeallocate)
void hkArray_clearAndDeallocate_hkPackfileWriter(Object* apArg1)
{
    int value = apArg1->mc;
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m0, (value & 0x3fffffff) * 0x10);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkPackfileWriter_3

// @f4 0x1417c8380
namespace ns_hkArray_clearAndDeallocate_hkPackfileWriter_4 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_clearAndDeallocate_hkPackfileWriter_2(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object* allocator = reinterpret_cast<Object*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkPackfileWriter_4

// @f4 0x1417c83e0
namespace ns_hkArray_clearAndDeallocate_hkPackfileWriter_5 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

// the container heap allocator instance
extern unsigned char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator;

class hkPackfileWriter
{
public:
    struct PendingWrite
    {
        uint8_t pad0[0x28];
    };
};

template <class T, class Allocator>
class hkArray
{
public:
    void clearAndDeallocate();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417c83e0
template <>
void hkArray<hkPackfileWriter::PendingWrite, hkContainerHeapAllocator>::clearAndDeallocate()
{
    int capacityAndFlags = m_capacityAndFlags;
    m_size = 0;
    if (capacityAndFlags >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * int(sizeof(hkPackfileWriter::PendingWrite)));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkPackfileWriter_5

// @f4 0x1417c8440
namespace ns_hkArray_clearAndDeallocate_hkPackfileWriter_6 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_clearAndDeallocate_hkPackfileWriter_3(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object* allocator = reinterpret_cast<Object*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkPackfileWriter_6

// @f4 0x1417c84a0
namespace ns_hkArray_expandOne_hkPackfileWriter {
struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray* array, uint32_t itemSize);

uint64_t* hkArray_expandOne_hkPackfileWriter(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_expandOne_hkPackfileWriter

// @f4 0x1417c8560
namespace ns_hkSerializeMultiMap_getFreeIndex_hkPackfileWriter {
// The static member hkContainerHeapAllocator::s_alloc, declared as a placeholder global because the checker binds only
// placeholders.

// src: Havok 2014.1.0 SDK, Common/Serialize/Util/hkSerializeMultiMap.h and .inl, Common/Base/Container/Array/hkArray.h
// and .inl, hkArrayUtil.h, Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1417c8560 (hkSerializeMultiMap<const void*, int, hkPointerMap<const void*, int,
// hkContainerHeapAllocator> >::getFreeIndex), 0x1414d7200 (hkArrayUtil::_reserveMore)
// src: PDB 1.10.155 (the layout of hkSerializeMultiMap)
class hkMemoryAllocator;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        return m_data[m_size++];
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    T& expandOne() { return this->_expandOne(Allocator().get(this)); }
};

template <typename KEY, typename VALUE, typename ALLOC>
class hkPointerMap;

template <typename KEY, typename VALUE, typename INDEXMAPTYPE>
class hkSerializeMultiMap
{
protected:
    int getFreeIndex();

public:
    struct Value
    {
        uint8_t unknown000[0x4];
        int next;
    };

    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    uint8_t unknown010[0x10];
    int m_freeChainStart;
};

template <typename KEY, typename VALUE, typename INDEXMAPTYPE>
int hkSerializeMultiMap<KEY, VALUE, INDEXMAPTYPE>::getFreeIndex()
{
    int i;
    if (m_freeChainStart != -1)
    {
        i = m_freeChainStart;
        m_freeChainStart = m_valueChain[m_freeChainStart].next;
    }
    else
    {
        i = m_valueChain.getSize();
        m_valueChain.expandOne();
    }
    return i;
}

template int hkSerializeMultiMap<const void*, int, hkPointerMap<const void*, int, hkContainerHeapAllocator> >::getFreeIndex();
}   // namespace ns_hkSerializeMultiMap_getFreeIndex_hkPackfileWriter

// @f4 0x1417c8630
namespace ns_hkPointerMap_void_int_hkContainerHeapAllocator_hasKey {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int hkMapBase_findKey_u_int64(void*, void*, void*);

void* hkPointerMap_void_int_hkContainerHeapAllocator_hasKey(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = (hkMapBase_findKey_u_int64(apArg1, apArg3, apArg3) <= apArg1->mc);
    return apArg2;
}
}   // namespace ns_hkPointerMap_void_int_hkContainerHeapAllocator_hasKey

// @f4 0x1417c8660
namespace ns_hkPointerMap_void_unsigned_int_hkContainerHeapAllocator_hasKey {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int hkMapBase_findKey_u_int64(void*, void*, void*);

void* hkPointerMap_void_unsigned_int_hkContainerHeapAllocator_hasKey(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = (hkMapBase_findKey_u_int64(apArg1, apArg3, apArg3) <= apArg1->mc);
    return apArg2;
}
}   // namespace ns_hkPointerMap_void_unsigned_int_hkContainerHeapAllocator_hasKey

// @f4 0x1417c8710
namespace ns_hkSerializeMultiMap_insert_void_int {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    VAL getWithDefault(KEY key, VAL def) const;

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    V getWithDefault(K key, V def) const { return V(m_map.getWithDefault(hkUlong(key), hkUlong(def))); }

    hkBool32 insert(K key, V val) { return m_map.insert(hkUlong(key), hkUlong(val)); }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Adds v to the front of the chain of k.
    // src: PC_PDB_2019 0x1417c8710
    hkBool32 insert(K k, const V& v)
    {
        int next = m_indexMap.getWithDefault(k, -1);
        int i = getFreeIndex();
        Value& slot = m_valueChain[i];
        slot.value = v;
        slot.next = next;
        return m_indexMap.insert(k, i);
    }

protected:
    int getFreeIndex();

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

typedef const void* ConstVoidPtr;

template hkBool32 hkSerializeMultiMap<ConstVoidPtr, int, hkPointerMap<ConstVoidPtr, int, hkContainerHeapAllocator> >::insert(ConstVoidPtr k, const int& v);
}   // namespace ns_hkSerializeMultiMap_insert_void_int

// @f4 0x1417c87b0
namespace ns_hkArray_char_hkContainerHeapAllocator_pushBack_hkPackfileWriter {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_pushBack_hkPackfileWriter

// @f4 0x1417c8810
namespace ns_hkArray_hkPackfileWriter_PendingWrite_hkContainerHeapAllocator_pushBack {
struct QwordArray;

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct EntryArray {
    Object* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void hkArray_hkPackfileWriter_PendingWrite_hkContainerHeapAllocator_pushBack(EntryArray* array, const Object* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 0x28);

    Object* slot = &array->items[array->size];
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk08 = entry->unk08;
        slot->unk10 = entry->unk10;
        slot->unk18 = entry->unk18;
        slot->unk20 = entry->unk20;
    }
    ++array->size;
}
}   // namespace ns_hkArray_hkPackfileWriter_PendingWrite_hkContainerHeapAllocator_pushBack
