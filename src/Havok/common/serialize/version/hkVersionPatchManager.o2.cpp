// Functions of Havok/common/serialize/version/hkVersionPatchManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417f9090
namespace ns_hkArray_clearAndDeallocate_hkVersionPatchManager {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f9090)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkVersionPatchManager

// @f4 0x1417f90f0
namespace ns_hkArray_ClassVersion_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f90f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_ClassVersion_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417f9150
namespace ns_hkArray_UidItem_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f9150)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_UidItem_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417f91b0
namespace ns_hkArray_clearAndDeallocate_hkVersionPatchManager_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f91b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkVersionPatchManager_2

// @f4 0x1417f9210
namespace ns_hkArray_clearAndDeallocate_hkVersionPatchManager_3 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f9210)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkVersionPatchManager_3

// @f4 0x1417f9270
namespace ns_hkArray_clearAndDeallocate_hkVersionPatchManager_4 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f9270)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkVersionPatchManager_4

// @f4 0x1417f92d0
namespace ns_hkArray_expandOne_hkVersionPatchManager {
struct QwordArray_1417f92d0 {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern char hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray_1417f92d0* array, uint32_t itemSize);

uint64_t* hkArray_expandOne_hkVersionPatchManager(QwordArray_1417f92d0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_expandOne_hkVersionPatchManager

// @f4 0x1417f9320
namespace ns_hkArray_expandOne_hkVersionPatchManager_2 {
struct QwordArray_1417f92d0;

struct QwordArray_1417f9320 {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*, QwordArray_1417f92d0*, uint32_t);

uint64_t* hkArray_expandOne_hkVersionPatchManager_2(QwordArray_1417f9320* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(reinterpret_cast<uint32_t*>(&hkContainerHeapAllocator_s_alloc), reinterpret_cast<QwordArray_1417f92d0*>(array), 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_expandOne_hkVersionPatchManager_2

// @f4 0x1417f9370
namespace ns_hkArray_expandOne_hkVersionPatchManager_3 {
struct QwordArray_1417f92d0;

struct QwordArray_1417f9370 {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*, QwordArray_1417f92d0*, uint32_t);

uint64_t* hkArray_expandOne_hkVersionPatchManager_3(QwordArray_1417f9370* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(reinterpret_cast<uint32_t*>(&hkContainerHeapAllocator_s_alloc), reinterpret_cast<QwordArray_1417f92d0*>(array), 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_expandOne_hkVersionPatchManager_3

// @f4 0x1417f9420
namespace ns_hkSerializeMultiMap_getFirstIndex_int {
void hkMapBase_getWithDefault_u_int64_u_int64(void* self, int64_t index, int64_t count);

void hkSerializeMultiMap_getFirstIndex_int(void* self, int32_t index)
{
    hkMapBase_getWithDefault_u_int64_u_int64(static_cast<char*>(self) + 0x10, index, -1);
}
}   // namespace ns_hkSerializeMultiMap_getFirstIndex_int

// @f4 0x1417f9430
namespace ns_hkSerializeMultiMap_getFirstIndex_char {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkMapBase_getWithDefault_u_int64_u_int64(void*, void*, __int64);

void hkSerializeMultiMap_getFirstIndex_char(Object* apArg1, void* apArg2)
{
    hkMapBase_getWithDefault_u_int64_u_int64(&apArg1->m10, apArg2, -1);
}
}   // namespace ns_hkSerializeMultiMap_getFirstIndex_char

// @f4 0x1417f9440
namespace ns_hkSerializeMultiMap_getFirstIndex_u_int64 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkMapBase_getWithDefault_u_int64_u_int64(void*, void*, __int64);

void hkSerializeMultiMap_getFirstIndex_u_int64(Object* apArg1, void* apArg2)
{
    hkMapBase_getWithDefault_u_int64_u_int64(&apArg1->m10, apArg2, -1);
}
}   // namespace ns_hkSerializeMultiMap_getFirstIndex_u_int64

// @f4 0x1417f9450
namespace ns_hkSerializeMultiMap_getFreeIndex_hkVersionPatchManager {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    T& expandOne() {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        return this->m_data[this->m_size++];
    }
    T& operator[](int i) { return this->m_data[i]; }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
template <class K, class V, class A> class hkPointerMap { public: uint64_t m_a, m_b; };
template <class K, class V, class M>
class hkSerializeMultiMap {
protected:
    struct Value { V value; int next; };
    int getFreeIndex();
public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;   // 00
    M m_indexMap;                                            // 10
    int m_freeChainStart;                                    // 20
};
typedef hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator> > IntMultiMap;

// src: PC_PDB_2019 0x1417f9450
template <>
int IntMultiMap::getFreeIndex() {
    int index = m_freeChainStart;
    if (index != -1) {
        m_freeChainStart = m_valueChain[index].next;
        return index;
    }
    index = m_valueChain.m_size;
    m_valueChain.expandOne();
    return index;
}
}   // namespace ns_hkSerializeMultiMap_getFreeIndex_hkVersionPatchManager

// @f4 0x1417f94b0
namespace ns_hkSerializeMultiMap_getFreeIndex_hkVersionPatchManager_2 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elemSize);
};

template <typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    struct Item
    {
        V value;
        int next;
    };

    int getFreeIndex();

    Item* m_data;               // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    char m_indexMap[0x10];      // 0x10
    int m_freeList;             // 0x20
};

template <typename K, typename V, typename A> class hkPointerMap { };
struct hkContainerHeapAllocator { };

// src: PC_PDB_2019 0x1417f94b0
template <>
int hkSerializeMultiMap<const char*, int, hkPointerMap<const char*, int, hkContainerHeapAllocator> >::getFreeIndex()
{
    int index = m_freeList;
    if (index != -1)
    {
        m_freeList = m_data[index].next;
        return index;
    }
    index = m_size;
    if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, 8);
    ++m_size;
    return index;
}
}   // namespace ns_hkSerializeMultiMap_getFreeIndex_hkVersionPatchManager_2

// @f4 0x1417f9510
namespace ns_hkSerializeMultiMap_getFreeIndex_hkVersionPatchManager_3 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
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

template<typename T, typename Allocator>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getSize() const { return m_size; }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        return m_data[m_size++];
    }

    T& expandOne() { return _expandOne(Allocator::get(this)); }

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

protected:
    // A recycled slot from the free list, or a new one at the end of the value chain.
    // src: PC_PDB_2019 0x1417f9510
    int getFreeIndex()
    {
        int i;
        if (m_freeChainStart != -1)
        {
            i = m_freeChainStart;
            m_freeChainStart = m_valueChain[i].next;
        }
        else
        {
            i = m_valueChain.getSize();
            m_valueChain.expandOne();
        }
        return i;
    }

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    void* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template int hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> >::getFreeIndex();
}   // namespace ns_hkSerializeMultiMap_getFreeIndex_hkVersionPatchManager_3

// @f4 0x1417f9760
namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_hasKey {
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

void* hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_hasKey(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = (hkMapBase_findKey_u_int64(apArg1, apArg3, apArg3) <= apArg1->mc);
    return apArg2;
}
}   // namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_hasKey

// @f4 0x1417f9790
namespace ns_HeapArray_UidItem_insert {
// src: PC_PDB_2019 0x1417f9790
// HeapArray<UidItem>::insert
// Keeps the uid list ordered by patch index: inserts before the first entry whose patch index is greater,
// otherwise appends at the end.

class hkMemoryAllocator;

// The heap allocator instance this unit's containers use.
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

struct UidItem
{
	unsigned __int64 uid;	// 0x00
	int patchIndex;			// 0x08
};

struct hkContainerHeapAllocator
{
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int index, T const& t);

	int getSize() const
	{
		return m_size;
	}

	T& operator[](int index)
	{
		return m_data[index];
	}

protected:
	T* m_data;				// 0x00
	int m_size;				// 0x08
	int m_capacityAndFlags;	// 0x0C

	int getCapacity() const
	{
		return m_capacityAndFlags & 0x3FFFFFFF;
	}
};

template <class T, class A>
class hkArray : public hkArrayBase<T>
{
public:
	void pushBack(const T& e)
	{
		if (m_size == getCapacity())
			hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));

		T* slot = &m_data[m_size];
		if (slot)
			new (slot) T(e);
		++m_size;
	}
};

template <class T>
struct HeapArray
{
	void insert(const T& e);

	hkArray<T, hkContainerHeapAllocator> m_elems;
};

inline bool patchIndexLess(int key, UidItem item)
{
	return key < item.patchIndex;
}

template <>
void HeapArray<UidItem>::insert(const UidItem& e)
{
	for (int i = 0; i < m_elems.getSize(); ++i)
	{
		if (patchIndexLess(e.patchIndex, m_elems[i]))
		{
			m_elems._insertAt(hkContainerHeapAllocator_s_alloc, i, e);
			return;
		}
	}
	m_elems.pushBack(e);
}
}   // namespace ns_HeapArray_UidItem_insert

// @f4 0x1417f9870
namespace ns_hkSerializeMultiMap_insert_int_int {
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
    // src: PC_PDB_2019 0x1417f9870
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

template hkBool32 hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator> >::insert(int k, const int& v);
}   // namespace ns_hkSerializeMultiMap_insert_int_int

// @f4 0x1417f98f0
namespace ns_hkSerializeMultiMap_insert_char_int {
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
    // src: PC_PDB_2019 0x1417f98f0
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

typedef const char* ConstCharPtr;

template hkBool32 hkSerializeMultiMap<ConstCharPtr, int, hkPointerMap<ConstCharPtr, int, hkContainerHeapAllocator> >::insert(ConstCharPtr k, const int& v);
}   // namespace ns_hkSerializeMultiMap_insert_char_int

// @f4 0x1417f9970
namespace ns_hkSerializeMultiMap_insert_u_int64_int {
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
    // src: PC_PDB_2019 0x1417f9970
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

template hkBool32 hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> >::insert(unsigned __int64 k, const int& v);
}   // namespace ns_hkSerializeMultiMap_insert_u_int64_int

// @f4 0x1417f9a30
namespace ns_hkStringMap_hkDataClassImpl_hkContainerHeapAllocator_isValid {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_hkDataClassImpl_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkStringMap_hkDataClassImpl_hkContainerHeapAllocator_isValid

// @f4 0x1417f9a90
namespace ns_hkArray_pushBack_hkVersionPatchManager_PatchInfo {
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
}   // namespace ns_hkArray_pushBack_hkVersionPatchManager_PatchInfo

// @f4 0x1417f9af0
namespace ns_hkArray_UidItem_hkContainerHeapAllocator_pushBack {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, Array* array, int entrySize);

void hkArray_UidItem_hkContainerHeapAllocator_pushBack(Array* array, const Entry* source)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->unknown000 = source->unknown000;
        entry->unknown008 = source->unknown008;
    }
    array->count++;
}
}   // namespace ns_hkArray_UidItem_hkContainerHeapAllocator_pushBack

// @f4 0x1417f9b70
namespace ns_hkStringMap_hkDataClassImpl_hkContainerHeapAllocator_remove {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_u_int64(void*, void*);

void* hkStringMap_hkDataClassImpl_hkContainerHeapAllocator_remove(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_u_int64(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkStringMap_hkDataClassImpl_hkContainerHeapAllocator_remove

// @f4 0x1417f9c10
namespace ns_hkArray_ClassVersion_hkContainerHeapAllocator_reserveExactly {
struct Source
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t count;
};

extern const char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserve(void* dest, const char* format, Source* source, int index, int size);

uint32_t* hkArray_ClassVersion_hkContainerHeapAllocator_reserveExactly(Source* source, uint32_t* dest, int index)
{
    if ((int)(source->count & 0x3fffffff) < index)
    {
        hkArrayUtil_reserve(dest, hkContainerHeapAllocator_s_alloc, source, index, 0x10);
        return dest;
    }

    *dest = 0;
    return dest;
}
}   // namespace ns_hkArray_ClassVersion_hkContainerHeapAllocator_reserveExactly

// @f4 0x1417f9c60
namespace ns_hkArray_int_hkContainerHeapAllocator_setSize_int_int {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1417f9c60
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<int, hkContainerHeapAllocator>::setSize(int n, int const& fill);
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_setSize_int_int

// @f4 0x1417f9d00
namespace ns_hkArray_hkVersionPatchManager_PatchInfo_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1417f9d00 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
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
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417f9d00
template <>
void hkArray<Elem, Alloc_1417f9d00>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1417f9d00::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hkVersionPatchManager_PatchInfo_hkContainerHeapAllocator_setSize

// @f4 0x1417f9d60
namespace ns_hkArray_hkDataClass_MemberInfo_hkContainerHeapAllocator_setSize {
struct hkDataClass_MemberInfo {
 void* field00; void* field08; void* field10; void* field18;
 hkDataClass_MemberInfo():field00(0),field08(0),field10(0),field18(0){}
};
// src: PC_PDB_2019 0x1417f9d60
void hkArray_hkDataClass_MemberInfo_hkContainerHeapAllocator_setSize(hkArray<hkDataClass_MemberInfo,hkContainerHeapAllocator>* self,int size){self->setSize(size);}
}   // namespace ns_hkArray_hkDataClass_MemberInfo_hkContainerHeapAllocator_setSize

// @f4 0x1417f9df0
namespace ns_hkArray_hkVersionPatchManager_PatchInfo_hkContainerHeapAllocator_swap {
void hkArray_hkVersionPatchManager_PatchInfo_hkContainerHeapAllocator_swap(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace ns_hkArray_hkVersionPatchManager_PatchInfo_hkContainerHeapAllocator_swap

// @f4 0x1417f9e20
namespace ns_HeapArray_UidItem_top {
// src: PC_PDB_2019 0x1417f9e20  HeapArray<UidItem>::top
struct HeapArray
{
    void* topPtr;             // 0x00
    void* top() const;
};

void* HeapArray::top() const
{
    return topPtr;
}
}   // namespace ns_HeapArray_UidItem_top
