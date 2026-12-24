// Functions of Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x141777140
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpSpaceSplitter_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = static_cast<T*>(bufAlloc(n));
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// Type tags that choose plain copies or constructor calls.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// The storage of Havok's dynamic array.  src: modding community (Havok headers)
template <class T>
class hkArrayBase {
public:
    HK_FORCE_INLINE hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    HK_FORCE_INLINE hkArrayBase(T* buffer, int size, int capacityAndFlags) : m_data(buffer), m_size(size), m_capacityAndFlags(capacityAndFlags) {}
    // Adds n copies of the given elements, growing through the allocator.  src: PC_PDB_2019 (bound name)
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() {}
    // An array over a buffer it does not own.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(T* buffer, int size, int capacity)
        : hkArrayBase<T>(buffer, size, capacity | DONT_DEALLOCATE_FLAG) {}
    // An array of n elements.  src: modding community (Havok headers)
    HK_FORCE_INLINE explicit hkArray(int n)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        construct(this->m_data, n, typename hkIsPodType<T>::type());
    }
    // An array of n copies of fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(int n, const T& fill)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        constructWithCopy(this->m_data, n, fill, typename hkIsPodType<T>::type());
    }
    // Default-constructs n elements.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsPod) {}
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T;
    }
    // Grows the storage when needed, at least doubling it.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
    }
    // Grows to n elements, filling the new ones with fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n, const T& fill)
    {
        const int oldSize = this->m_size;
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
        for (int i = oldSize; i < n; i++)
            this->m_data[i] = fill;
    }
    // Adds n elements at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void append(const T* a, int numElems) { this->_append(Allocator::get(), a, numElems); }
    // A copy of another array.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(const hkArray& a) { this->_append(Allocator::get(), a.m_data, a.m_size); }
    // Makes room for n elements, at least doubling the storage.  src: modding community (Havok headers)
    HK_FORCE_INLINE void reserve(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
    }
    // Adds one element at the end and returns it, without constructing it.  src: modding community (Havok headers)
    HK_FORCE_INLINE T& expandOne()
    {
        if (this->m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        return this->m_data[this->m_size++];
    }
    // Adds an element at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (this->m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        this->m_data[this->m_size] = t;
        this->m_size++;
    }
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return this->m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(this->m_data, this->m_size);
        this->m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((this->m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, getCapacity() * (int)sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return this->m_size; }
    HK_FORCE_INLINE T* begin() { return this->m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return this->m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return this->m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(this->m_data + this->m_size, 1, t, typename hkIsPodType<T>::type());
        this->m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }

};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr& operator=(const char* s);
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};

// A counted reference to any Havok object.  src: modding community (Buffout 4 PDB)
class hkRefVariant : public hkRefPtr<hkReferencedObject> {
};

// An enum kept in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// A value padded to 16 bytes on the SPU build; a plain value here.  src: modding community (Havok headers)
template <class T>
struct hkPadSpu {
    HK_FORCE_INLINE hkPadSpu() {}
    HK_FORCE_INLINE hkPadSpu(T v) : m_storage(v) {}
    T m_storage;
};
// For each pair of grid cells (with 0 meaning "no cell" on that side), the index of the link between them; 0xff
// for no cell on either side.  src: reasoned; the symbol map does not name this table
extern unsigned char hknpSpaceSplitter_s_cellPairToLinkIdlookup[17][17];
// Splits the world into grid cells so the solver can run links between cells on several threads.
// src: PC_PDB_2019 0x141777140 (class, fields)
class hknpSpaceSplitter : public hkBaseObject {
public:
    // How the space is split.  src: PC_PDB_2019 (type name); values not needed here
    enum SpaceSplitterType {};
    // A pair of cells solved together.  src: PC_PDB_2019 (type name); fields src: reasoned
    struct Link {
        int m_cellA;
        int m_cellB;
    };
    // src: PC_PDB_2019 (bound name)
    hknpSpaceSplitter(SpaceSplitterType type);
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpSpaceSplitter();

    hkArray<Link, hkContainerHeapAllocator> m_linksSortedForMultithreadedSolving;    // +08
    hkPadSpu<unsigned int> m_type;                                                  // +18
    hkPadSpu<int> m_numGridCells;                                                   // +1C
    hkPadSpu<int> m_numLinks;                                                       // +20
};

// Keeps the type and fills the table of link indexes: cell pair (a, b) with a <= b gets b * (b + 1) / 2 + a.
// src: PC_PDB_2019 0x141777140
hknpSpaceSplitter::hknpSpaceSplitter(SpaceSplitterType type)
{
    m_type = type;
    for (int i = 0; i < 17; i++) {
        for (int j = 0; j < 17; j++) {
            unsigned char& entry = hknpSpaceSplitter_s_cellPairToLinkIdlookup[j][i];
            if (i == 0 && j == 0) {
                entry = 0xff;
            } else {
                int a = i - 1;
                int b = j - 1;
                if (i == 0) a = b;
                if (j == 0) b = a;
                if (a <= b) {
                    entry = (unsigned char)(((b + 1) * b >> 1) + a);
                } else {
                    entry = (unsigned char)(((a + 1) * a >> 1) + b);
                }
            }
        }
    }
}
}   // namespace ns_hknpSpaceSplitter_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141777240
namespace ns_hknpSpaceSplitter_setNumCells {
class hknpSpaceSplitter
{
public:
    void setNumCells(int numCells);

    char pad_0[0x1c];
    int m_numGridCells;    // 0x1C
    int m_numLinks;        // 0x20
};

void hknpSpaceSplitter::setNumCells(int numCells) // src: PC_PDB_2019 0x141777240
{
    m_numGridCells = numCells;
    m_numLinks = (numCells * (numCells + 1)) >> 1;
}
}   // namespace ns_hknpSpaceSplitter_setNumCells

// @f4 0x141777810
namespace ns_hknpGridSpaceSplitter_getCellIdxImpl {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


struct hkVector4f
{
    __m128 value;
};

struct hknpGridSpaceSplitter
{
    uint8_t unknown000[0x40];
    hkVector4f offset;
    hkVector4f unknown050;
    hkVector4f scale;
    hkVector4f invScale;
    uint32_t stride;
    uint32_t mask;
};

void hknpGridSpaceSplitter_getCellIdxImpl(const hknpGridSpaceSplitter* object, const hkVector4f& point, int* result)
{
    __m128 scaledZ = object->invScale.value;
    __m128 scaledY = object->scale.value;
    scaledZ = _mm_mul_ps(scaledZ, point.value);
    scaledY = _mm_mul_ps(scaledY, point.value);
    uint32_t mask = object->mask;

    __m128 z0 = scaledZ;
    __m128 z1 = scaledZ;
    z0 = _mm_shuffle_ps(z0, scaledZ, _MM_SHUFFLE(1, 1, 1, 1));
    z1 = _mm_shuffle_ps(z1, scaledZ, 0);
    scaledZ = _mm_shuffle_ps(scaledZ, scaledZ, _MM_SHUFFLE(2, 2, 2, 2));
    z0 = _mm_add_ps(z0, z1);
    z0 = _mm_add_ps(z0, scaledZ);
    z0 = _mm_add_ps(z0, object->unknown050.value);
    __m128i zInt = _mm_cvttps_epi32(z0);

    __m128 y0 = scaledY;
    y0 = _mm_shuffle_ps(y0, scaledY, _MM_SHUFFLE(1, 1, 1, 1));
    uint32_t zi = _mm_cvtsi128_si32(zInt);
    __m128 y1 = scaledY;
    y1 = _mm_shuffle_ps(y1, scaledY, 0);
    scaledY = _mm_shuffle_ps(scaledY, scaledY, _MM_SHUFFLE(2, 2, 2, 2));
    zi &= mask;
    zi *= object->stride;
    y0 = _mm_add_ps(y0, y1);
    y0 = _mm_add_ps(y0, scaledY);
    y0 = _mm_add_ps(y0, object->offset.value);
    __m128i yInt = _mm_cvttps_epi32(y0);
    uint32_t yi = _mm_cvtsi128_si32(yInt);
    yi &= mask;
    zi += yi;
    *result = zi;
}
}   // namespace ns_hknpGridSpaceSplitter_getCellIdxImpl

// @f4 0x141777890
namespace ns_hknpGridSpaceSplitter_onShiftWorld {
// src: PC_PDB_2019 0x141777890

class hkSimdFloat32
{
public:
    __m128 m_real;

    __forceinline hkSimdFloat32() {}
    __forceinline hkSimdFloat32(__m128 q) : m_real(q) {}

    __forceinline void setSub(const hkSimdFloat32& a, const hkSimdFloat32& b) {
        m_real = _mm_sub_ps(a.m_real, b.m_real);
    }
};

extern "C" const hkSimdFloat32 g_vectorfConstants_13_m128_f32_0;

class hkVector4f
{
public:
    __m128 m_quad;

    __forceinline hkVector4f() {}
    __forceinline hkVector4f(__m128 q) : m_quad(q) {}

    __forceinline void add(const hkVector4f& a) {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }

    __forceinline hkVector4f& operator+=(const hkVector4f& a) {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
        return *this;
    }

    __forceinline hkSimdFloat32 dot3(const hkVector4f& b) const
    {
        __m128 p = _mm_mul_ps(m_quad, b.m_quad);
        __m128 y = _mm_shuffle_ps(p, p, 0x55);
        __m128 x = _mm_shuffle_ps(p, p, 0x00);
        __m128 z = _mm_shuffle_ps(p, p, 0xaa);
        __m128 xy = _mm_add_ps(y, x);
        return hkSimdFloat32(_mm_add_ps(xy, z));
    }
};

class hknpSpaceSplitter
{
public:
    virtual ~hknpSpaceSplitter();
    virtual void func1();
    virtual void onShiftWorld(const hkVector4f& offset) = 0;

    char m_padSpaceSplitter[40];
};

class hknpGridSpaceSplitter : public hknpSpaceSplitter
{
public:
    virtual ~hknpGridSpaceSplitter();
    virtual void onShiftWorld(const hkVector4f& offset);

    hkVector4f m_origin;
    hkSimdFloat32 m_shiftAxis0;
    hkSimdFloat32 m_shiftAxis1;
    hkVector4f m_axis0;
    hkVector4f m_axis1;
    int m_numSplits;
    int m_splitMask;
};

void hknpGridSpaceSplitter::onShiftWorld(const hkVector4f& offset)
{
    m_origin += offset;
    m_shiftAxis0.setSub(g_vectorfConstants_13_m128_f32_0, m_axis0.dot3(m_origin));
    m_shiftAxis1.setSub(g_vectorfConstants_13_m128_f32_0, m_axis1.dot3(m_origin));
}
}   // namespace ns_hknpGridSpaceSplitter_onShiftWorld

// @f4 0x141777900
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpDynamicSpaceSplitter_ctor {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019, constructor and member function symbols
class hknpSpaceSplitter : public hkBaseObject
{
public:
    enum SpaceSplitterType
    {
        SST_DYNAMIC = 1
    };

    hknpSpaceSplitter(SpaceSplitterType type);
    virtual ~hknpSpaceSplitter();
    virtual void onShiftWorld(const hkVector4f& offset);

    void setNumCells(int numCells) throw(); // Q14: Cell setup does not throw.
    void initSortedLinks(int numCells) throw(); // Q14: Link setup does not throw.

private:
    struct Link;

    // src: reasoned names for the splitter type, cell and link counts, and sorted links
    SpaceSplitterType m_type;
    int m_numCells;
    int m_numLinks;
    hkArray<Link> m_sortedLinks;
};

// src: PC_PDB_2019, class and member layout
class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
    hknpDynamicSpaceSplitter(int numCells);
    virtual ~hknpDynamicSpaceSplitter();
    virtual void onShiftWorld(const hkVector4f& offset);

private:
    int m_totalPopulation;
    int m_populationCount[16];
    hkVector4f m_clusterCenters[16];
};

// src: PC_PDB_2019 0x141777900
hknpDynamicSpaceSplitter::hknpDynamicSpaceSplitter(int numCells)
    : hknpSpaceSplitter(SST_DYNAMIC)
{
    m_totalPopulation = 0;
    for (int cell = 0; cell < numCells; ++cell)
    {
        m_clusterCenters[cell].set(static_cast<hkFloat32>(cell % 4) * 10.0f,
                                   static_cast<hkFloat32>(cell / 4) * 10.0f,
                                   static_cast<hkFloat32>(cell / 4) * 5.0f);
        m_populationCount[cell] = 0;
    }
    setNumCells(numCells);
    initSortedLinks(numCells);
}
}   // namespace ns_hknpDynamicSpaceSplitter_ctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417779c0
namespace ns_hknpDynamicSpaceSplitter_getCellIdxImpl {
// src: PC_PDB_2019 0x1417779c0 (hknpSpaceSplitter.cpp)
class hknpSpaceSplitter : public hkReferencedObject
{
public:
	int m_type;
	int m_numLinks;
	int m_linkStride;
	int m_numGrids;
	int m_cellIdxBits;
	int m_maxNumGrids;
};

class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
	void getCellIdxImpl(const hkVector4f& pos, int* cellOut) const;

	int m_totalPopulation;
	int m_populationCount[16];
	hkVector4f m_clusterCenters[16];
};

// Havok int-vector constants (0,1,2,3) and (4,4,4,4)
extern const hkIntVector g_intVectorConstants_5_0;
extern const hkIntVector g_intVectorConstants_4_0;

// src: PC_PDB_2019 0x1417779c0
void hknpDynamicSpaceSplitter::getCellIdxImpl(const hkVector4f& pos, int* cellOut) const
{
	hkIntVector minIndex = g_intVectorConstants_5_0;
	hkIntVector index = minIndex;
	hkVector4f minDist;
	{
		hkVector4f d0; d0.setSub(m_clusterCenters[0], pos);
		hkVector4f d1; d1.setSub(m_clusterCenters[1], pos);
		hkVector4f d2; d2.setSub(m_clusterCenters[2], pos);
		hkVector4f d3; d3.setSub(m_clusterCenters[3], pos);
		hkVector4Util::dot3_4vs4(d0, d0, d1, d1, d2, d2, d3, d3, minDist);
	}
	for (int i = 4; i < m_numGrids; i += 4)
	{
		index.setAddU32(index, g_intVectorConstants_4_0);
		hkVector4f d0; d0.setSub(m_clusterCenters[i + 0], pos);
		hkVector4f d1; d1.setSub(m_clusterCenters[i + 1], pos);
		hkVector4f d2; d2.setSub(m_clusterCenters[i + 2], pos);
		hkVector4f d3; d3.setSub(m_clusterCenters[i + 3], pos);
		hkVector4f dist;
		hkVector4Util::dot3_4vs4(d0, d0, d1, d1, d2, d2, d3, d3, dist);
		hkVector4fComparison closer = minDist.less(dist);
		minIndex.setSelect(closer, minIndex, index);
		minDist.setSelect(closer, minDist, dist);
	}
	{
		hkIntVector j; j.setPermutation<hkVectorPermutation::ZWXY>(minIndex);
		hkVector4f d; d.setPermutation<hkVectorPermutation::ZWXY>(minDist);
		hkVector4fComparison closer = minDist.less(d);
		minIndex.setSelect(closer, minIndex, j);
		minDist.setSelect(closer, minDist, d);
	}
	{
		hkIntVector j; j.setPermutation<hkVectorPermutation::YZWX>(minIndex);
		hkVector4f d; d.setPermutation<hkVectorPermutation::YZWX>(minDist);
		hkVector4fComparison closer = minDist.less(d);
		minIndex.setSelect(closer, minIndex, j);
	}
	minIndex.store<1>((hkUint32*)cellOut);
}
}   // namespace ns_hknpDynamicSpaceSplitter_getCellIdxImpl

// @f4 0x141777b90
namespace ns_hknpDynamicSpaceSplitter_islandActivatedImpl {
class hknpSpaceSplitter {
public:
    virtual ~hknpSpaceSplitter();

protected:
    struct Link { hkUint8 m_cellA; hkUint8 m_cellB; };
    hkArray<Link> m_sortedLinks;
    enum SpaceSplitterType { SINGLE, DYNAMIC, GRID };
    SpaceSplitterType m_type;
    int m_numCells;
};

class hknpDynamicSpaceSplitter : public hknpSpaceSplitter {
public:
    void islandActivatedImpl(int numBodies, const hkAabb& aabb);

private:
    unsigned char m_otherCellState[8];
    int m_numBodies;
    int m_cellPopulation[16];
    hkVector4f m_cellCenters[16];
};

// src: PC_PDB_2019 0x141777b90
void hknpDynamicSpaceSplitter::islandActivatedImpl(int numBodies, const hkAabb& aabb)
{
    if (numBodies == 0)
        return;

    const int maxCount = numBodies >> 3;
    const int totalBodies = m_numBodies + numBodies;
    m_numBodies = totalBodies;
    const int proportionalCount = m_numCells * numBodies / totalBodies;
    const int numCells = proportionalCount < maxCount ? proportionalCount : maxCount;
    if (numCells > 0) {
        hkVector4f diagonal;
        diagonal.setSub(aabb.m_max, aabb.m_min);
        const int population = numBodies / numCells;
        for (int i = 0; i < numCells; ++i) {
            int bestCell = -1;
            int minPopulation = m_numBodies;
            for (int cell = 0; cell < m_numCells; ++cell) {
                const int cellPopulation = m_cellPopulation[cell];
                if (cellPopulation < minPopulation) {
                    minPopulation = cellPopulation;
                    bestCell = cell;
                }
            }
            const float step = 1.0f / (numCells + 1);
            const hkSimdFloat32 fraction = hkSimdFloat32::fromFloat((i + 1.0f) * step);
            m_cellCenters[bestCell].setAddMul(aabb.m_min, diagonal, fraction);
            m_cellPopulation[bestCell] = population;
        }
    }
}
}   // namespace ns_hknpDynamicSpaceSplitter_islandActivatedImpl

// @f4 0x141777ca0
namespace ns_hknpDynamicSpaceSplitter_applyThreadDataImpl {
class hknpDynamicSpaceSplitter;
void hknpDynamicSpaceSplitter_updateCenters(hknpDynamicSpaceSplitter* splitter, int cellCount);

class hknpSpaceSplitter
{
public:
    struct Link;
    enum SpaceSplitterType : int;
    virtual ~hknpSpaceSplitter();

    hkArray<Link> m_links;
    SpaceSplitterType m_type;
    int m_numCells;
    int m_maxNumCells;
};

struct hknpSpaceSplitterData
{
    struct Int64Vector4
    {
        hkInt64 m_x;
        hkInt64 m_y;
        hkInt64 m_z;
        hkInt64 m_w;

        inline void setZero()
        {
            m_x = 0;
            m_y = 0;
            m_z = 0;
            m_w = 0;
        }
        inline void add(const Int64Vector4& other)
        {
            m_x += other.m_x;
            m_y += other.m_y;
            m_z += other.m_z;
            m_w += other.m_w;
        }
        inline void convertToVector4(hkVector4f& out) const
        {
            out.set(static_cast<float>(m_x),
                    static_cast<float>(m_y),
                    static_cast<float>(m_z),
                    static_cast<float>(m_w));
        }
    };
    Int64Vector4 m_cellCenter[16];
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
    int m_totalPopulation;
    int m_populationCount[16];
    hkVector4f m_clusterCenters[16];

    void applyThreadDataImpl(hknpSpaceSplitterData const* threadData, int numThreads, hkIntSpaceUtil const* intSpaceUtil);
};

// src: PC_PDB_2019 0x141777ca0
void hknpDynamicSpaceSplitter::applyThreadDataImpl(
    hknpSpaceSplitterData const* threadData, int numThreads, hkIntSpaceUtil const* intSpaceUtil)
{
    hknpSpaceSplitterData::Int64Vector4 accumulatedCellPositions[16];

    for (int i = 0; i < m_numCells; ++i) {
        accumulatedCellPositions[i].setZero();
    }
    for (int t = 0; t < numThreads; ++t) {
        for (int i = 0; i < m_numCells; ++i) {
            accumulatedCellPositions[i].add(threadData[t].m_cellCenter[i]);
        }
    }

    m_totalPopulation = 0;

    for (int i = 0; i < m_numCells; ++i) {
        int pop = static_cast<int>(accumulatedCellPositions[i].m_w);
        m_populationCount[i] = pop;
        if (pop) {
            m_totalPopulation += pop;
            hkVector4f raw;
            accumulatedCellPositions[i].convertToVector4(raw);
            hkSimdFloat32 invPop;
            invPop.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(raw.getComponent<3>());
            raw.mul(invPop);
            raw.mul(intSpaceUtil->m_bitScaleInv);
            raw.sub(intSpaceUtil->m_bitOffsetLow);
            m_clusterCenters[i] = raw;
        } else {
            m_clusterCenters[i].setZero();
        }
    }

    hknpDynamicSpaceSplitter_updateCenters(this, m_numCells);
}
}   // namespace ns_hknpDynamicSpaceSplitter_applyThreadDataImpl

// @f4 0x141777e20
namespace ns_hknpDynamicSpaceSplitter_onShiftWorld {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4f
{
public:
    __m128 quad;
};

class hknpDynamicSpaceSplitter
{
public:
    uint8_t unknown000[0x1c];
    int32_t count;
    uint8_t unknown020[0xc];
    int32_t flags[16];
    hkVector4f vectors[16];
};

void hknpDynamicSpaceSplitter_onShiftWorld(hknpDynamicSpaceSplitter* object, const hkVector4f& shift)
{
    for (int32_t i = 0; i < object->count; ++i)
    {
        if (object->flags[i] != 0)
        {
            object->vectors[i].quad = _mm_add_ps(object->vectors[i].quad, shift.quad);
        }
    }
}
}   // namespace ns_hknpDynamicSpaceSplitter_onShiftWorld

// @f4 0x141778230
namespace ns_hknpDynamicSpaceSplitter_updateCenters {
struct ClusterNode
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    int32_t counts[17];
    __m128 points[16];
};

extern "C" __m128 g_vectorfConstants_35_m128_f32_0;
extern "C" __m128 g_vectorfConstants_14_m128_f32_0;
extern "C" __m128 g_vectorfConstants_15_m128_f32_0;

void hknpDynamicSpaceSplitter_updateCenters(ClusterNode* node, int32_t count)
{
    int32_t minIndex = -1;
    int32_t total = 0;
    int32_t i = count - 1;
    int32_t maxCount = 0;
    int32_t positiveCount = 0;
    int32_t minCount = 0x7fffffff;
    int32_t maxIndex = minIndex;
    int32_t emptyIndex = minIndex;

    for (; i >= 0; --i)
    {
        int32_t value = node->counts[i];
        if (value > 0)
        {
            total += value;
            ++positiveCount;
            if (value > maxCount)
            {
                maxCount = value;
                maxIndex = i;
            }
            if (value <= minCount)
            {
                minCount = value;
                minIndex = i;
            }
        }
        else
        {
            emptyIndex = i;
        }
    }

    int32_t average = total >> 3;
    int32_t limit = 1;
    int32_t candidate = count;
    if (average < candidate)
        candidate = average;
    if (candidate > limit)
        limit = candidate;

    if (positiveCount > limit)
    {
        int32_t moved = node->counts[minIndex];
        node->counts[minIndex] = 0;
        node->counts[maxIndex] += moved;
    }
    else if (positiveCount < limit)
    {
        if (maxCount > 14)
        {
            __m128 color = _mm_mul_ps(g_vectorfConstants_35_m128_f32_0, g_vectorfConstants_14_m128_f32_0);
            color = _mm_add_ps(color, node->points[maxIndex]);
            node->points[emptyIndex] = color;
            int32_t halfCount = maxCount >> 1;
            node->counts[maxIndex] = halfCount;
            node->counts[emptyIndex] = halfCount;
        }
    }

    for (int32_t index = 0; index < count; ++index)
    {
        if (node->counts[index] == 0)
            node->points[index] = g_vectorfConstants_15_m128_f32_0;
    }
}
}   // namespace ns_hknpDynamicSpaceSplitter_updateCenters

// @f4 0x141778370
namespace ns_calc4DistsSquared {
// src: PC_PDB_2019 0x141778370
void calc4DistsSquared(const __m128& v, const __m128& a0, const __m128& a1, const __m128& a2, const __m128& a3, __m128& distOut)
{
    __m128 origin = v;
    __m128 d0 = _mm_sub_ps(a0, origin);
    __m128 d1 = _mm_sub_ps(a1, origin);
    __m128 d2 = _mm_sub_ps(a2, origin);
    __m128 d3 = _mm_sub_ps(a3, origin);

    d0 = _mm_mul_ps(d0, d0);
    d1 = _mm_mul_ps(d1, d1);
    d2 = _mm_mul_ps(d2, d2);
    d3 = _mm_mul_ps(d3, d3);

    __m128 lo01 = _mm_shuffle_ps(d0, d1, 0x44);
    __m128 hi01 = _mm_shuffle_ps(d0, d1, 0xee);
    __m128 lo23 = _mm_shuffle_ps(d2, d3, 0x44);
    __m128 hi23 = _mm_shuffle_ps(d2, d3, 0xee);

    __m128 xs = _mm_shuffle_ps(lo01, lo23, 0x88);
    __m128 ys = _mm_shuffle_ps(lo01, lo23, 0xdd);
    __m128 zs = _mm_shuffle_ps(hi01, hi23, 0x88);

    distOut = _mm_add_ps(zs, _mm_add_ps(ys, xs));
}
}   // namespace ns_calc4DistsSquared

// @f4 0x141778500
namespace ns_hkArray_hknpSpaceSplitter_Link_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    hkMemoryAllocator& get(const void*) {
        return hkContainerHeapAllocator_s_alloc;
    }
};

class hknpSpaceSplitter {
public:
    struct Link {
        uint16_t m_value;
    };
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

// src: PC_PDB_2019 0x141778500
template <typename T, typename Allocator>
hkArray<T, Allocator>::~hkArray() {
    this->_clearAndDeallocate(Allocator().get(this));
}

template hkArray<hknpSpaceSplitter::Link, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpSpaceSplitter_Link_hkContainerHeapAllocator_dtor

// @f4 0x141778570
namespace ns_hknpDynamicSpaceSplitter_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern const void* const hknpSpaceSplitter_vftable[];
extern const void* const hkBaseObject_vftable[];

struct SplitterBuffer {
    const void* const* vtable;
    void* data;
    uint32_t field10;
    int32_t count;
};

void hknpDynamicSpaceSplitter_dtor(SplitterBuffer* buffer)
{
    const void* const** vtableSlot = &buffer->vtable;
    *vtableSlot = hknpSpaceSplitter_vftable;
    int32_t count = buffer->count;
    buffer->field10 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hknpDynamicSpaceSplitter_dtor

// @f4 0x1417785e0
namespace ns_hknpGridSpaceSplitter_dtor {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl
{
    void* slots[4];
    void (*BufFree)(hkMemoryAllocator* self, void* memory, int bytes);   // 0x20
};

struct hkMemoryAllocator
{
    hkMemoryAllocatorVtbl* vtbl;
    void BufFree(void* memory, int bytes) { vtbl->BufFree(this, memory, bytes); }
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

struct hkSplitArray
{
    void* data;                 // 0x08
    int size;                   // 0x10
    int capacityAndFlags;       // 0x14

    ~hkSplitArray() throw()
    {
        size = 0;
        if (capacityAndFlags >= 0)
            hkContainerHeapAllocator_s_alloc.BufFree(data, (capacityAndFlags & 0x3fffffff) * 2);
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

class hknpSpaceSplitter : public hkBaseObject
{
public:
    virtual ~hknpSpaceSplitter() throw() {}
    hkSplitArray splits;  // 0x08
};

// src: PC_PDB_2019 0x1417785e0
class hknpGridSpaceSplitter : public hknpSpaceSplitter
{
public:
    virtual ~hknpGridSpaceSplitter() throw();
    char pad18[0x90 - 0x18];
};

hknpGridSpaceSplitter::~hknpGridSpaceSplitter() throw()
{
}
}   // namespace ns_hknpGridSpaceSplitter_dtor

// @f4 0x141778650
namespace ns_hknpSingleCellSpaceSplitter_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern const void* const hknpSpaceSplitter_vftable[];
extern const void* const hkBaseObject_vftable[];

struct SplitterBuffer {
    const void* const* vtable;
    void* data;
    uint32_t field10;
    int32_t count;
};

void hknpSingleCellSpaceSplitter_dtor(SplitterBuffer* buffer)
{
    const void* const** vtableSlot = &buffer->vtable;
    *vtableSlot = hknpSpaceSplitter_vftable;
    int32_t count = buffer->count;
    buffer->field10 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hknpSingleCellSpaceSplitter_dtor

// @f4 0x141778730
namespace ns_hknpDynamicSpaceSplitter_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct ThreadContext
{
    uint8_t unk00[0x58];
    Object* allocator;
};

void hknpDynamicSpaceSplitter_operator_delete(void* object)
{
    if (object == 0)
        return;

    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadContext* context = (ThreadContext*)tls;
    Object* allocator = context->allocator;
    allocator->unk10(object, 0x170);
}
}   // namespace ns_hknpDynamicSpaceSplitter_operator_delete

// @f4 0x141778770
namespace ns_hknpGridSpaceSplitter_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpGridSpaceSplitter_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x90));
  }
  return;
}
}   // namespace ns_hknpGridSpaceSplitter_operator_delete

// @f4 0x1417787b0
namespace ns_hknpSingleCellSpaceSplitter_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hknpSingleCellSpaceSplitter_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace ns_hknpSingleCellSpaceSplitter_operator_delete

// @f4 0x1417787f0
namespace ns_hknpSpaceSplitter_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hknpSpaceSplitter_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace ns_hknpSpaceSplitter_operator_delete

// @f4 0x141778840
namespace ns_hknpDynamicSpaceSplitter_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hknpSpaceSplitter_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hknpDynamicSpaceSplitter_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hknpSpaceSplitter_vftable;
    int value = (&apArg1->m14)[0];
    apArg1->m10 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m8, (value & 0x3fffffff) + (value & 0x3fffffff));
    }
    apArg1->m8 = 0;
    apArg1->m14 = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, 0x170);
    }
    return apArg1;
}
}   // namespace ns_hknpDynamicSpaceSplitter_scalar_deleting_dtor

// @f4 0x1417788e0
namespace ns_hknpGridSpaceSplitter_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hknpSpaceSplitter_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hknpGridSpaceSplitter_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hknpSpaceSplitter_vftable;
    int value = (&apArg1->m14)[0];
    apArg1->m10 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m8, (value & 0x3fffffff) + (value & 0x3fffffff));
    }
    apArg1->m8 = 0;
    apArg1->m14 = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, 0x90);
    }
    return apArg1;
}
}   // namespace ns_hknpGridSpaceSplitter_scalar_deleting_dtor

// @f4 0x141778980
namespace ns_hknpSingleCellSpaceSplitter_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hknpSpaceSplitter_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hknpSingleCellSpaceSplitter_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hknpSpaceSplitter_vftable;
    int value = (&apArg1->m14)[0];
    apArg1->m10 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m8, (value & 0x3fffffff) + (value & 0x3fffffff));
    }
    apArg1->m8 = 0;
    apArg1->m14 = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, 0x28);
    }
    return apArg1;
}
}   // namespace ns_hknpSingleCellSpaceSplitter_scalar_deleting_dtor

// @f4 0x141778a20
namespace ns_hknpSpaceSplitter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkMemoryAllocatorR
{
public:
    virtual ~hkMemoryAllocatorR();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocatorR& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocatorR* m_heap;          // 0x58
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

template <typename T>
class hkArray
{
public:
    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpSpaceSplitter : public hkBaseObject
{
public:
    struct Link { short pad; };

    virtual ~hknpSpaceSplitter() throw() {}

    static void operator delete(void* p, size_t nbytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
    }

    void* hknpSpaceSplitter_scalar_deleting_dtor(uint32_t flags);

    hkArray<Link> m_linksSortedForMultithreadedSolving;     // 0x08
    unsigned int m_type;                                    // 0x18
    int m_numGridCells;                                     // 0x1c
    int m_numLinks;                                         // 0x20
};

// src: PC_PDB_2019 0x141778a20
void* hknpSpaceSplitter::hknpSpaceSplitter_scalar_deleting_dtor(uint32_t flags)
{
    this->hknpSpaceSplitter::~hknpSpaceSplitter();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hknpSpaceSplitter_scalar_deleting_dtor

// @f4 0x141778ac0
namespace ns_hkArrayBase_hknpSpaceSplitter_Link_clearAndDeallocate {
// src: PC_PDB_2019 0x141778ac0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct StandIn
{
	unsigned short m_value;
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

// src: PC_PDB_2019 0x141778ac0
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

template class hkArrayBase<StandIn>;
}   // namespace ns_hkArrayBase_hknpSpaceSplitter_Link_clearAndDeallocate

// @f4 0x141778b20
namespace ns_hkArrayBase_unsigned_char_pushBack_hknpSpaceSplitter {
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


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141778b20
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

template void hkArrayBase<unsigned char>::_pushBack(hkMemoryAllocator& alloc, unsigned char const& t);
}   // namespace ns_hkArrayBase_unsigned_char_pushBack_hknpSpaceSplitter

// @f4 0x141778b70
namespace ns_hkArrayBase_hknpSpaceSplitter_Link_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x1414e1240 (the real name: void hkArrayBase<struct hknpMotionPropertiesId>::_pushBack(class hkMemoryAllocator &,struct hknpMotionPropertiesId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionPropertiesId
{
    uint8_t unknown000[0x2];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x1414e1240); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpMotionPropertiesId>::_pushBack(hkMemoryAllocator& alloc, const hknpMotionPropertiesId& t);
}   // namespace ns_hkArrayBase_hknpSpaceSplitter_Link_pushBack

// @f4 0x141778bd0
namespace ns_hkArrayBase_hknpSpaceSplitter_Link_reserve {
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

HashSlot* hkArrayBase_hknpSpaceSplitter_Link_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 2);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpSpaceSplitter_Link_reserve

// @f4 0x141778c20
namespace ns_hkArrayBase_hknpSpaceSplitter_Link_setSize {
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

// src: PC_PDB_2019 0x141778c20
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
}   // namespace ns_hkArrayBase_hknpSpaceSplitter_Link_setSize

// @f4 0x141778cd0
namespace ns_hkArray_clearAndDeallocate_hknpSpaceSplitter {
// src: PC_PDB_2019 0x141778cd0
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

namespace hknpSpaceSplitter
{
	class Link;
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

// src: PC_PDB_2019 0x141778cd0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141778cd0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hknpSpaceSplitter::Link, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hknpSpaceSplitter

// @f4 0x141778da0
namespace ns_hknpSingleCellSpaceSplitter_onShiftWorld {
// src: PC_PDB_2019 (hkVector4f), 16 bytes
class hkVector4f {
public:
    float m_fX;
    float m_fY;
    float m_fZ;
    float m_fW;
};

// src: PC_PDB_2019 (hknpSingleCellSpaceSplitter), 40 bytes
class hknpSingleCellSpaceSplitter {
public:
    virtual void onShiftWorld(const hkVector4f& offset);
};

// The single-cell splitter covers the whole world and never shifts.
// src: PC_PDB_2019 0x141778da0
void hknpSingleCellSpaceSplitter::onShiftWorld(const hkVector4f& offset)
{
}
}   // namespace ns_hknpSingleCellSpaceSplitter_onShiftWorld

// @f4 0x141778db0
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_pushBack_hknpSpaceSplitter {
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


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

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

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141778db0
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<unsigned char, hkContainerHeapAllocator>::pushBack(unsigned char const& e);
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_pushBack_hknpSpaceSplitter

// @f4 0x141778e00
namespace ns_hkArray_hknpSpaceSplitter_Link_hkContainerHeapAllocator_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e27b0 (the real name: void hkArray<struct hknpMotionPropertiesId,struct hkContainerTempAllocator>::pushBack(struct hknpMotionPropertiesId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionPropertiesId
{
    uint8_t unknown000[0x2];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void pushBack(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x1414e27b0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::pushBack(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpMotionPropertiesId, hkContainerTempAllocator>::pushBack(const hknpMotionPropertiesId& e);
}   // namespace ns_hkArray_hknpSpaceSplitter_Link_hkContainerHeapAllocator_pushBack

// @f4 0x141778e60
namespace ns_hkArray_hknpSpaceSplitter_Link_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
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
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141778e60
template <>
void hkArray<Elem, LocalAlloc>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hknpSpaceSplitter_Link_hkContainerHeapAllocator_setSize
