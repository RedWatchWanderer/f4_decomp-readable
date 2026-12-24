// Functions of Havok/animation/animation/rig/hkaSkeletonUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141888040
namespace ns_hkBitFieldInplaceStorage_8_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    unsigned char m10; // +0x10
    uint8_t pad11[0x1f];
    int m30; // +0x30
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, Object*, int, int);

Object* hkBitFieldInplaceStorage_8_ctor(Object* apArg1, void* apArg2, int apArg3)
{
    int tmp;
    apArg1->mc = 0x80000008;
    apArg1->m0 = &apArg1->m10;
    apArg1->m8 = (apArg3 + 0x1f) >> 5;
    (&apArg1->m30)[0] = apArg3;
    if (((int)(apArg1->mc & 0x3fffffff)) < ((apArg3 + 0x1f) >> 5))
    {
        hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, apArg1, (((apArg3 + 0x1f) >> 5) < ((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : (apArg3 + 0x1f) >> 5), 4);
    }
    apArg1->m8 = (apArg3 + 0x1f) >> 5;
    return apArg1;
}
}   // namespace ns_hkBitFieldInplaceStorage_8_ctor

// @f4 0x1418880c0
namespace ns_hkBitFieldStorage_ctor {
struct hkResult { hkResult() {} int res; };
class hkMemoryAllocator;
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int n, int elemSize); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkInplaceUintArray8
{
    uint32_t* m_data;
    int m_size;
    uint32_t m_capacityAndFlags;
    uint32_t m_storage[8];

    hkInplaceUintArray8() : m_data(m_storage), m_size(0), m_capacityAndFlags(0x80000008) {}

    void reserve(int n)
    {
        int capacity = m_capacityAndFlags & 0x3fffffff;
        if (capacity < n)
        {
            int grown = capacity * 2;
            if (n < grown)
                n = grown;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, n, 4);
        }
    }
    void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }
};

struct hkBitFieldStorage
{
    hkInplaceUintArray8 m_words;
    int m_numBits;

    hkBitFieldStorage(int startBit, int numBits);
};

// src: PC_PDB_2019 0x1418880c0
hkBitFieldStorage::hkBitFieldStorage(int startBit, int numBits)
{
    int numWords = (numBits + 31) >> 5;
    m_words.m_size = numWords;
    m_numBits = numBits;
    m_words.reserve(numWords);
    m_words.m_size = numWords;
}
}   // namespace ns_hkBitFieldStorage_ctor

// @f4 0x141888160
namespace ns_hkInplaceBitField_256_ctor {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    unsigned char m10; // +0x10
    uint8_t pad11[0x1f];
    int m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserve(void*, void*, Object*, int, int);

Object* hkInplaceBitField_256_ctor(Object* apArg1)
{
    __int64 tmp;
    apArg1->m8 = 8;
    apArg1->mc = 0x80000008;
    (&apArg1->m0)[0] = (Object2*)&apArg1->m10;
    apArg1->m30 = 0x100;
    if (((int)((&apArg1->mc)[0] & 0x3fffffff)) < 8)
    {
        hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, apArg1, (((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) > 8 ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : 8), 4);
    }
    apArg1->m8 = 8;
    Object2* value2 = (&apArg1->m0)[0];
    (&apArg1->m0->m0)[0] = 0;
    value2->m8 = 0;
    value2->m10 = 0;
    value2->m18 = 0;
    return apArg1;
}
}   // namespace ns_hkInplaceBitField_256_ctor

// @f4 0x1418881f0
namespace ns_hkLocalArray_hkBool_ctor {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkLocalArray {
    uint8_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint8_t* m_localMemory;
    int32_t m_initialCapacity;

    hkLocalArray(int32_t capacity);
};

// Constructs a Havok LIFO-backed local array with the requested initial capacity.
// src: PC_PDB_2019 0x1418881f0
hkLocalArray::hkLocalArray(int32_t capacity)
    : m_data(nullptr)
    , m_size(0)
    , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
    , m_initialCapacity(capacity)
{
    uint8_t* mem = nullptr;
    if (capacity != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint8_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint8_t*>(cur);
        } else {
            mem = static_cast<uint8_t*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkLocalArray_hkBool_ctor

// @f4 0x141888270
namespace ns_hkArray_hkBool_hkContainerHeapAllocator_dtor {
// addr: 0x141888270
// src: reasoned buffer release with allocator free

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct ByteBuffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArray_hkBool_hkContainerHeapAllocator_dtor(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkBool_hkContainerHeapAllocator_dtor

// @f4 0x1418882e0
namespace ns_hkBitFieldBase_hkBitFieldInplaceStorage_8_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkBitFieldBase_hkBitFieldInplaceStorage_8_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkBitFieldBase_hkBitFieldInplaceStorage_8_dtor

// @f4 0x141888340
namespace ns_hkBitFieldInplaceStorage_8_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141888340)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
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
}   // namespace ns_hkBitFieldInplaceStorage_8_dtor

// @f4 0x1418883a0
namespace ns_hkBitFieldStorage_dtor {
struct hkContainerHeapAllocator
{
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

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, int N, typename Allocator>
class hkInplaceArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T m_inlineStorage[N];
};

template <typename Storage>
class hkBitFieldStorage
{
public:
    Storage m_words;
    int m_numBits;

    ~hkBitFieldStorage();
};

// src: PC_PDB_2019 0x1418883a0
template <>
hkBitFieldStorage<hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator> >::~hkBitFieldStorage()
{
    m_words.m_size = 0;
    if (m_words.m_capacityAndFlags >= 0)
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(m_words.m_data, static_cast<int>((m_words.m_capacityAndFlags & 0x3fffffff) * 4));
    }
    m_words.m_data = nullptr;
    m_words.m_capacityAndFlags = static_cast<int>(0x80000000u);
}
}   // namespace ns_hkBitFieldStorage_dtor

// @f4 0x141888400
namespace ns_hkInplaceArray_unsigned_int_8_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141888400)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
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
}   // namespace ns_hkInplaceArray_unsigned_int_8_hkContainerHeapAllocator_dtor

// @f4 0x141888460
namespace ns_hkInplaceBitField_256_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141888460)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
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
}   // namespace ns_hkInplaceBitField_256_dtor

// @f4 0x141888570
namespace ns_hkBitFieldBase_hkBitFieldInplaceStorage_8_operator_assign {
void hkBitFieldStorage_operator_assign_hkaSkeletonUtils(void*);

void* hkBitFieldBase_hkBitFieldInplaceStorage_8_operator_assign(void* apArg1)
{
    hkBitFieldStorage_operator_assign_hkaSkeletonUtils(apArg1);
    return apArg1;
}
}   // namespace ns_hkBitFieldBase_hkBitFieldInplaceStorage_8_operator_assign

// @f4 0x141888590
namespace ns_hkBitFieldInplaceStorage_8_operator_assign {
void hkBitFieldStorage_operator_assign_hkaSkeletonUtils(void*);

void* hkBitFieldInplaceStorage_8_operator_assign(void* apArg1)
{
    hkBitFieldStorage_operator_assign_hkaSkeletonUtils(apArg1);
    return apArg1;
}
}   // namespace ns_hkBitFieldInplaceStorage_8_operator_assign

// @f4 0x1418885b0
namespace ns_hkBitFieldStorage_operator_assign_hkaSkeletonUtils {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);         // 0x18
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void reserveExactly(int n)
    {
        if (!(m_capacityAndFlags & DONT_DEALLOCATE_FLAG))
            Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
        int numBytes = n * (int)sizeof(T);
        m_data = (T*)Allocator::get().bufAlloc(numBytes);
        m_capacityAndFlags = numBytes / (int)sizeof(T);
    }

    hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        if (getCapacity() < n)
            reserveExactly(n);
        m_size = n;
        const T* src = a.m_data;
        T* dst = m_data;
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
        return *this;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, int N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

template <typename Storage>
struct hkBitFieldStorage
{
    hkBitFieldStorage& operator=(const hkBitFieldStorage& that);

    Storage m_words;
    int m_numBits;
};

// src: PC_PDB_2019 0x1418885b0
template <>
hkBitFieldStorage<hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator> >&
hkBitFieldStorage<hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator> >::operator=(const hkBitFieldStorage& that)
{
    if ((m_words.m_capacityAndFlags & 0x3FFFFFFF) < that.m_words.m_size)
    {
        if (m_words.m_capacityAndFlags >= 0)
            hkContainerHeapAllocator::get().bufFree(m_words.m_data, (m_words.m_capacityAndFlags & 0x3FFFFFFF) * 4);
        int numBytes = that.m_words.m_size * 4;
        m_words.m_data = (unsigned int*)hkContainerHeapAllocator::get().bufAlloc(numBytes);
        m_words.m_capacityAndFlags = numBytes / 4;
    }
    int n = that.m_words.m_size;
    m_words.m_size = n;
    unsigned int* dst = m_words.m_data;
    const unsigned int* src = that.m_words.m_data;
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
    m_numBits = that.m_numBits;
    return *this;
}
}   // namespace ns_hkBitFieldStorage_operator_assign_hkaSkeletonUtils

// @f4 0x141888670
namespace ns_hkInplaceArray_unsigned_int_8_hkContainerHeapAllocator_operator_assign {
class Object_141884eb0;

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int32_t* sizeInBytes);
    virtual void unk20(void* block, int32_t sizeInBytes);
};

struct Object_141888670 {
    uint32_t* data;
    int32_t size;
    int32_t capacity;
};

extern Object_141884eb0 hkContainerHeapAllocator_s_alloc;

static inline Allocator* GlobalAllocator()
{
    return reinterpret_cast<Allocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

Object_141888670* hkInplaceArray_unsigned_int_8_hkContainerHeapAllocator_operator_assign(Object_141888670* destination, const Object_141888670* source)
{
    int32_t capacity = destination->capacity;
    int32_t decoded = capacity & 0x3fffffff;
    if (decoded < source->size)
    {
        if (capacity >= 0)
            GlobalAllocator()->unk20(destination->data, decoded * 4);
        int32_t sizeInBytes = source->size * 4;
        destination->data = (uint32_t*)GlobalAllocator()->unk18(&sizeInBytes);
        destination->capacity = sizeInBytes / 4;
    }
    int32_t count = source->size;
    uint32_t* dst = destination->data;
    destination->size = count;
    const uint32_t* src = source->data;
    for (int32_t index = 0; index < count; ++index)
        dst[index] = src[index];
    return destination;
}
}   // namespace ns_hkInplaceArray_unsigned_int_8_hkContainerHeapAllocator_operator_assign

// @f4 0x141888720
namespace ns_hkInplaceBitField_256_operator_assign {
void hkBitFieldStorage_operator_assign_hkaSkeletonUtils(void*);

void* hkInplaceBitField_256_operator_assign(void* apArg1)
{
    hkBitFieldStorage_operator_assign_hkaSkeletonUtils(apArg1);
    return apArg1;
}
}   // namespace ns_hkInplaceBitField_256_operator_assign

// @f4 0x141888750
namespace ns_hkArrayBase_hkBool_clearAndDeallocate {
// src: PC_PDB_2019 0x141888750
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct FlagByte
{
	char m_pad[1];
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
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<FlagByte>;
}   // namespace ns_hkArrayBase_hkBool_clearAndDeallocate

// @f4 0x1418887b0
namespace ns_hkArrayBase_hkBool_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418887b0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkBool_reserve

// @f4 0x141888800
namespace ns_hkArrayBase_hkQsTransformf_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141888800
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkQsTransformf_reserve

// @f4 0x141888850
namespace ns_hkArrayBase_short_setSize_hkMemoryAllocator_int {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[2];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141888850
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_short_setSize_hkMemoryAllocator_int

// @f4 0x1418888b0
namespace ns_hkArrayBase_hkBool_setSize_hkMemoryAllocator_int_hkBool {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hkBool
{
public:
    char unk00;
};

// src: PC_PDB_2019 0x1418888b0
template <>
void hkArrayBase<hkBool>::_setSize(hkMemoryAllocator& alloc, int n, hkBool const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(hkBool)));
    }
    hkArrayUtil::destruct<hkBool>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<hkBool>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkBool_setSize_hkMemoryAllocator_int_hkBool

// @f4 0x141888940
namespace ns_hkArrayBase_hkQsTransformf_setSize_hkMemoryAllocator_int {
struct hkResult {
    int m_enum;
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

class hkQsTransformf {
    float m_data[12];
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141888940
template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & CAPACITY_MASK;
    if (cap < n) {
        int cap2 = 2 * cap;
        int req = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, req, static_cast<int>(sizeof(T)));
    }
    m_size = n;
}

template void hkArrayBase<hkQsTransformf>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkQsTransformf_setSize_hkMemoryAllocator_int

// @f4 0x141888a00
namespace ns_hkBitFieldBase_hkBitFieldInplaceStorage_8_assignAll {
struct BitField
{
    uint32_t* words;
    uint32_t wordCount;
};

void hkBitFieldBase_hkBitFieldInplaceStorage_8_assignAll(BitField* field, int bitVal)
{
    uint32_t* dest = field->words;
    uint32_t last = field->wordCount;
    --last;
    if ((int)last >= 0)
        for (uint32_t i = 0; i <= last; ++i)
            dest[i] = (uint32_t)-bitVal;
}
}   // namespace ns_hkBitFieldBase_hkBitFieldInplaceStorage_8_assignAll

// @f4 0x141888a20
namespace ns_hkBitFieldBase_hkBitFieldInplaceStorage_8_assignRange {
typedef uint32_t hkUint32;

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, unsigned N, typename Allocator = hkContainerHeapAllocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

namespace hkString
{
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void memSet4(void* dst, const int value, int numWords)
    {
        hkUint32* dst32 = reinterpret_cast<hkUint32*>(dst);
        for (int i = numWords - 1; i >= 0; --i)
            *(dst32++) = value;
    }
}

template<unsigned NUM_WORDS>
struct hkBitFieldInplaceStorage
{
    hkInplaceArray<hkUint32, NUM_WORDS> m_words;
    int m_numBits;
};

template<typename STORAGE>
class hkBitFieldBase
{
public:
    void assignRange(int startBit, int numBits, int bitVal);

    STORAGE m_storage;
};

// Sets bits [startBit, startBit + numBits) to bitVal (0 or 1).
// src: PC_PDB_2019 0x141888a20
template<typename STORAGE>
void hkBitFieldBase<STORAGE>::assignRange(int startBit, int numBits, int bitVal)
{
    const int endBit = startBit + numBits;
    const int startWord = startBit >> 5;
    const int endWord = endBit >> 5;
    const hkUint32 startMask = 0xffffffff << (startBit & 31);
    const hkUint32 endMask = ~(0xffffffff << (endBit & 31));
    const hkUint32 fillValue = hkUint32(-bitVal);
    hkUint32* words = m_storage.m_words.m_data;

    if (startWord != endWord)
    {
        words[startWord] = (words[startWord] & ~startMask) | (fillValue & startMask);
        if (endMask)
            words[endWord] = (words[endWord] & ~endMask) | (fillValue & endMask);
        hkString::memSet4(&words[startWord + 1], fillValue, endWord - startWord - 1);
    }
    else
    {
        const hkUint32 mask = startMask & endMask;
        if (mask)
            words[startWord] = (words[startWord] & ~mask) | (fillValue & mask);
    }
}

template void hkBitFieldBase<hkBitFieldInplaceStorage<8> >::assignRange(int startBit, int numBits, int bitVal);
}   // namespace ns_hkBitFieldBase_hkBitFieldInplaceStorage_8_assignRange

// @f4 0x141888c90
namespace ns_hkArray_hkBool_hkContainerHeapAllocator_clearAndDeallocate {
// addr: 0x141888c90
// src: reasoned from disassembly

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct ByteBuffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArray_hkBool_hkContainerHeapAllocator_clearAndDeallocate(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkBool_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141888d90
namespace ns_hkArray_short_hkContainerHeapAllocator_setSize_int {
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
    void setSize(int size);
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

// src: PC_PDB_2019 0x141888d90
template <>
void hkArray<short, hkContainerHeapAllocator>::setSize(int size) {
    reserve(size);
    m_size = size;
}
}   // namespace ns_hkArray_short_hkContainerHeapAllocator_setSize_int

// @f4 0x141888df0
namespace ns_hkArray_hkBool_hkContainerHeapAllocator_setSize_int_hkBool {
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

class hkBool
{
public:
    char m_bool;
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
    // src: PC_PDB_2019 0x141888df0
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<hkBool, hkContainerHeapAllocator>::setSize(int n, hkBool const& fill);
}   // namespace ns_hkArray_hkBool_hkContainerHeapAllocator_setSize_int_hkBool

// @f4 0x141888e80
namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_setSize_int {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141888e80 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[48];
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

// src: PC_PDB_2019 0x141888e80
template <>
void hkArray<Elem, Alloc_141888e80>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141888e80::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_setSize_int
