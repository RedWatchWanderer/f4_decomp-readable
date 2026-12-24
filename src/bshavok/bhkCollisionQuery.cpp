// Functions of bshavok/bhkCollisionQuery in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141dc1060
namespace ns_bhkCollisionQueryRequest_Cancel {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38;
    uint8_t pad40[0x4];
    int m44;
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void bhkCollisionQueryRequest_Cancel(Object* apArg1)
{
    int* pFlags = &apArg1->m44;
    *pFlags |= 7;
    void* p = apArg1->m38;
    if (p != 0)
    {
        HkRemoveReference(p);
    }
    apArg1->m38 = 0;
}
}   // namespace ns_bhkCollisionQueryRequest_Cancel

// @f4 0x141dc11c0
namespace ns_hkArrayBase_hknpShape_clearAndDeallocate {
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

void hkArrayBase_hknpShape_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_hknpShape_clearAndDeallocate

// @f4 0x141dc1220
namespace ns_hkArrayBase_hknpClosestPointsQuery_clearAndDeallocate {
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Object2 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArrayBase_hknpClosestPointsQuery_clearAndDeallocate(Object2* buffer, Object* allocator)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x38;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hknpClosestPointsQuery_clearAndDeallocate

// @f4 0x141dc1280
namespace ns_hkArrayBase_hknpRayCastQuery_clearAndDeallocate {
// src: PC_PDB_2019 0x0x
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem
{
	char m_pad[96];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hknpRayCastQuery_clearAndDeallocate

// @f4 0x141dc12d0
namespace ns_hkArrayBase_hknpShapeCastQuery_clearAndDeallocate {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

struct hknpShapeCastQuery
{
public:
	uint8_t raw[128];
};

template <class T> class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void _clearAndDeallocate(hkMemoryAllocator& alloc);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141dc12d0
template <>
void hkArrayBase<hknpShapeCastQuery>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
		alloc.bufFree(m_data, getCapacity() * sizeof(hknpShapeCastQuery));
	m_data = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hknpShapeCastQuery_clearAndDeallocate

// @f4 0x141dc1330
namespace ns_hkArrayBase_hkRotationf_clearAndDeallocate {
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
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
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
class hkRotationf { public: __m128 m_col0, m_col1, m_col2; };
typedef hkRotationf DynNodeCtx;

// src: PC_PDB_2019 0x141dc1330
template <>
void hkArrayBase<DynNodeCtx>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(DynNodeCtx));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkRotationf_clearAndDeallocate

// @f4 0x141dc1380
namespace ns_hkArrayBase_hknpBSCustomCollisionFilter_clearAndDeallocate {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141dc1380
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    unsigned char m_type;
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    virtual ~hknpBSCustomCollisionFilter();

    uint64_t unk18;
    uint64_t unk20;
};

template void hkArrayBase<hknpBSCustomCollisionFilter>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hknpBSCustomCollisionFilter_clearAndDeallocate

// @f4 0x141dc1430
namespace ns_hkArrayBase_hknpBSCustomCollisionFilter_expandOne {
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
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
};

extern unsigned char hknpBSCustomCollisionFilter_vftable[];
void hkArrayUtil_reserveMore(void*, Object*, int);

void* hkArrayBase_hknpBSCustomCollisionFilter_expandOne(Object* apArg1, void* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(apArg2, apArg1, 0x28);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m8 = 0xffff0001;
        sub->m10 = 4;
        sub->m0 = hknpBSCustomCollisionFilter_vftable;
        sub->m18 = 0;
        sub->m20 = 0;
        sub->m24 = 0;
    }
    void* value5 = (uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40;
    apArg1->m8 = apArg1->m8 + 1;
    return value5;
}
}   // namespace ns_hkArrayBase_hknpBSCustomCollisionFilter_expandOne

// @f4 0x141dc14b0
namespace ns_hkArrayBase_hknpShape_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hknpShape;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141dc14b0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<const hknpShape*>::_pushBack(hkMemoryAllocator& alloc, const hknpShape* const& t);
}   // namespace ns_hkArrayBase_hknpShape_pushBack

// @f4 0x141dc1500
namespace ns_hkArrayBase_hknpClosestPointsQuery_pushBack {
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
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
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
struct hknpClosestPointsQuery {
    hknpClosestPointsQuery();
    const void* m_shape;
    uint64_t m_filterData;
    const void* m_filter;
    uint64_t m_shapeTagCodec;
    uint64_t m_collisionFilterInfo;
    uint64_t m_userData;
    float m_maxDistance;
    uint32_t m_pad;
};

// src: PC_PDB_2019 0x141dc1500
template <>
void hkArrayBase<hknpClosestPointsQuery>::_pushBack(hkMemoryAllocator& alloc, const hknpClosestPointsQuery& t) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hknpClosestPointsQuery));
    ::new (static_cast<void*>(m_data + m_size)) hknpClosestPointsQuery(t);
    m_size++;
}
}   // namespace ns_hkArrayBase_hknpClosestPointsQuery_pushBack

// @f4 0x141dc1590
namespace ns_hkArrayBase_hknpRayCastQuery_pushBack {
// src: PC_PDB_2019 0x141dc1590

class hkMemoryAllocator { public: uint8_t pad[8]; };
extern "C" void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* self, int size);

struct Query {
    uint64_t a, b, c, d;
    __m128 e, f, g;
    uint32_t tail;
};

struct Array {
    void* data;
    uint32_t size;
    uint32_t flags;
};

void PushBack(Array* self, hkMemoryAllocator& alloc, const Query& value)
{
    uint32_t cap = self->flags & 0x3fffffff;
    if (self->size == cap) hkArrayUtil_reserveMore(alloc, self, 0x60);
    int32_t idx = (int32_t)self->size;
    Query* dst = (Query*)((uint8_t*)self->data + (int64_t)idx * 0x60);
    if (dst) {
        dst->a = value.a; dst->b = value.b; dst->c = value.c; dst->d = value.d;
        dst->e = value.e; dst->f = value.f; dst->g = value.g;
        dst->tail = value.tail;
    }
    ++self->size;
}
}   // namespace ns_hkArrayBase_hknpRayCastQuery_pushBack

// @f4 0x141dc1620
namespace ns_hkArrayBase_hknpShapeCastQuery_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

class hkVector4f
{
public:
    hkVector4f() throw() {}
    hkVector4f(const hkVector4f& rhs) throw() : m_quad(rhs.m_quad) {}
    __m128 m_quad;
};

class hkcdRay
{
public:
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

template <typename T>
class hkPadSpu
{
public:
    hkPadSpu() throw() {}
    hkPadSpu(const hkPadSpu& rhs) throw() : m_storage(rhs.m_storage) {}
    T m_storage;
};

class hknpShape;
class hknpBody;

struct hknpCollisionQuery
{
    uint64_t m_filter;
    uint64_t m_filterData;
    uint64_t m_userData;
    uint64_t m_flags;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _pushBack(hkMemoryAllocator& alloc, const T& e);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141dc1620
template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    T* p = m_data;
    p += m_size;
    new (p) T(e);
    m_size++;
}

template void hkArrayBase<hknpShapeCastQuery>::_pushBack(hkMemoryAllocator& alloc, const hknpShapeCastQuery& e);
}   // namespace ns_hkArrayBase_hknpShapeCastQuery_pushBack

// @f4 0x141dc16d0
namespace ns_hkArrayBase_hkRotationf_pushBack {
class Allocator;

struct Object
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t capacity;
};

extern Allocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArrayBase_hkRotationf_pushBack(EntryArray* array, void* allocator, const Object* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, array, 0x30);

    Object* slot = array->data + array->size;
    slot->unk00 = entry->unk00;
    slot->unk10 = entry->unk10;
    slot->unk20 = entry->unk20;

    ++array->size;
}
}   // namespace ns_hkArrayBase_hkRotationf_pushBack

// @f4 0x141dc1790
namespace ns_hkArrayBase_hknpBSCustomCollisionFilter_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x141dc1790
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    unsigned char m_type;
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    virtual ~hknpBSCustomCollisionFilter();

    uint64_t unk18;
    uint64_t unk20;
};

template void hkArrayBase<hknpBSCustomCollisionFilter>::clear();
}   // namespace ns_hkArrayBase_hknpBSCustomCollisionFilter_clear

// @f4 0x141dc1800
namespace ns_hkArray_hknpShape_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x141dc1800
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

struct BodyIdPair
{
	char m_pad[8];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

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

template void hkArray<BodyIdPair, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_hknpShape_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141dc1860
namespace ns_hkArray_clearAndDeallocate_bhkCollisionQuery {
// src: PC_PDB_2019 0x141dc1860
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

struct Elem
{
	char m_pad[56];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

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
template void hkArray<Elem, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_bhkCollisionQuery

// @f4 0x141dc18c0
namespace ns_hkArray_hknpRayCastQuery_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x0x
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem
{
	char m_pad[96];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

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
template void hkArray<Elem, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_hknpRayCastQuery_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141dc1920
namespace ns_hkArray_hknpShapeCastQuery_hkContainerHeapAllocator_clearAndDeallocate {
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

void hkArray_hknpShapeCastQuery_hkContainerHeapAllocator_clearAndDeallocate(Object* apArg1)
{
    int value = apArg1->mc;
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m0, (value & 0x3fffffff) * 0x80);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
}
}   // namespace ns_hkArray_hknpShapeCastQuery_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141dc1980
namespace ns_hkArray_hkRotationf_hkContainerHeapAllocator_clearAndDeallocate {
// Vftable of the Havok heap allocator. Slot 4 frees a previously allocated block.
struct hkContainerHeapAllocatorVtable {
    unsigned char reserved[0x20];
    void (*bufFree)(void* allocator, void* block, unsigned int byteCount);
};

struct hkContainerHeapAllocator {
    hkContainerHeapAllocatorVtable* vftable;
};

extern "C" hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkRotationf {
public:
    unsigned char storage[0x30];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
struct hkArray : hkArrayBase<T> {
    void clearAndDeallocate();
};

void hkArray<hkRotationf, hkContainerHeapAllocator>::clearAndDeallocate()  // src: PC_PDB_2019 0x141dc1980
{
    int capacityAndFlags = this->m_capacityAndFlags;
    hkArray* self = this;
    this->m_size = 0;

    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc.vftable->bufFree(&hkContainerHeapAllocator_s_alloc, this->m_data,
                                       48 * (capacityAndFlags & 0x3FFFFFFF));
        self->m_data = nullptr;
        self->m_capacityAndFlags = 0x80000000;
    } else {
        this->m_data = nullptr;
        this->m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace ns_hkArray_hkRotationf_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141dc19e0
namespace ns_hkArray_clearAndDeallocate_bhkCollisionQuery_2 {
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
    static __forceinline void destruct(T* p, int n) {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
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
    void clearAndDeallocate();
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
class hknpBSCustomCollisionFilter {
public:
    virtual ~hknpBSCustomCollisionFilter();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 0x141dc19e0
template <>
void hkArray<hknpBSCustomCollisionFilter, hkContainerHeapAllocator>::clearAndDeallocate() {
    destruct(this->m_data, this->m_size);
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_clearAndDeallocate_bhkCollisionQuery_2

// @f4 0x141dc1a80
namespace ns_hkArray_hknpBSCustomCollisionFilter_hkContainerHeapAllocator_expandOne {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// hknpBSCustomCollisionFilter's vtable
extern unsigned char hknpBSCustomCollisionFilter_vftable[];
// the container heap allocator instance
extern unsigned char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator;

class hknpBSCustomCollisionFilter
{
public:
    void* vtable;
    unsigned int m_memSizeAndRefCount;
    uint8_t padc[0x4];
    unsigned char m_type; // hknpCollisionFilter
    unsigned __int64 CollideAgainstLayers;
    int CustomFilter;
    bool IgnoreNoCollisionFlag;
};

template <class T, class Allocator>
class hkArray
{
public:
    T& expandOne();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(void*, void*, int);

// src: PC_PDB_2019 0x141dc1a80
template <>
hknpBSCustomCollisionFilter& hkArray<hknpBSCustomCollisionFilter, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hknpBSCustomCollisionFilter));
    }
    if (&m_data[m_size] != 0)
    {
        hknpBSCustomCollisionFilter* filter = &m_data[m_size];
        filter->m_memSizeAndRefCount = 0xffff0001;
        filter->m_type = 4;
        filter->vtable = hknpBSCustomCollisionFilter_vftable;
        filter->CollideAgainstLayers = 0;
        filter->CustomFilter = 0;
        filter->IgnoreNoCollisionFlag = false;
    }
    hknpBSCustomCollisionFilter* added = &m_data[m_size];
    m_size = m_size + 1;
    return *added;
}
}   // namespace ns_hkArray_hknpBSCustomCollisionFilter_hkContainerHeapAllocator_expandOne

// @f4 0x141dc1bd0
namespace ns_hkArray_hknpShape_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hknpShape_hkContainerHeapAllocator_pushBack

// @f4 0x141dc1c30
namespace ns_hkArray_hknpClosestPointsQuery_hkContainerHeapAllocator_pushBack {
inline void* operator new(size_t, void* p) throw() { return p; }

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct hknpClosestPointsQuery
{
    uint64_t q[7];
};

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const T& e);
};

// src: PC_PDB_2019 0x141dc1c30
template <>
void hkArray<hknpClosestPointsQuery>::pushBack(const hknpClosestPointsQuery& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hknpClosestPointsQuery));
    new (&m_data[m_size]) hknpClosestPointsQuery(e);
    ++m_size;
}
}   // namespace ns_hkArray_hknpClosestPointsQuery_hkContainerHeapAllocator_pushBack

// @f4 0x141dc1cc0
namespace ns_hkArray_hknpRayCastQuery_hkContainerHeapAllocator_pushBack {
class Allocator;

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    uint32_t unk50;
    uint32_t unk54;
    uint64_t unk58;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Allocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArray_hknpRayCastQuery_hkContainerHeapAllocator_pushBack(EntryArray* array, const Object* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x60);

    Object* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk08 = entry->unk08;
        slot->unk10 = entry->unk10;
        slot->unk18 = entry->unk18;
        slot->unk20 = entry->unk20;
        slot->unk30 = entry->unk30;
        slot->unk40 = entry->unk40;
        slot->unk50 = entry->unk50;
    }

    array->size++;
}
}   // namespace ns_hkArray_hknpRayCastQuery_hkContainerHeapAllocator_pushBack

// @f4 0x141dc1d50
namespace ns_hkArray_hknpShapeCastQuery_hkContainerHeapAllocator_pushBack {
class Allocator;

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    uint64_t unk70;
    uint64_t unk78;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Allocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArray_hknpShapeCastQuery_hkContainerHeapAllocator_pushBack(EntryArray* array, const Object* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x80);

    Object* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk08 = entry->unk08;
        slot->unk10 = entry->unk10;
        slot->unk18 = entry->unk18;
        slot->unk20 = entry->unk20;
        slot->unk30 = entry->unk30;
        slot->unk40 = entry->unk40;
        slot->unk50 = entry->unk50;
        slot->unk60 = entry->unk60;
        slot->unk64 = entry->unk64;
        slot->unk68 = entry->unk68;
        slot->unk70 = entry->unk70;
    }

    array->size++;
}
}   // namespace ns_hkArray_hknpShapeCastQuery_hkContainerHeapAllocator_pushBack

// @f4 0x141dc1e00
namespace ns_hkArray_hkRotationf_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void pushBackUnchecked(const T& e)
    {
        m_data[m_size] = e;
        m_size++;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& e);
};

// src: PC_PDB_2019 0x141dc1e00
template <>
void hkArray<hkRotationf, hkContainerHeapAllocator>::pushBack(const hkRotationf& e)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(hkRotationf));
    pushBackUnchecked(e);
}
}   // namespace ns_hkArray_hkRotationf_hkContainerHeapAllocator_pushBack
