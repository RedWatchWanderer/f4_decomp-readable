// Functions of Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x141ac3750
namespace ns_hkDefaultMemoryTracker_addTypeDefinition {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
    inline void enter()
    {
        EnterCriticalSection(&m_section);
    }
    inline void leave()
    {
        LeaveCriticalSection(&m_section);
    }

protected:
    _RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSectionLock
{
public:
    inline hkCriticalSectionLock(hkCriticalSection* section)
    {
        m_section = section;
        section->enter();
    }
    inline ~hkCriticalSectionLock()
    {
        m_section->leave();
    }

protected:
    hkCriticalSection* m_section;
};

// Havok 2014.1 hkFreeList.h
class hkFreeList
{
public:
    struct Element
    {
        Element* m_next;
    };
    struct Block
    {
        Block* m_next;
        hkUint8* m_elementsAlloc;
        hkUint8* m_elements;
        hk_size_t m_numElements;
    };

protected:
    Element* m_free;
    hk_size_t m_elementSize;
    Block* m_lastIncrementalBlock;
    Block* m_activeBlocks;
    Block* m_freeBlocks;
    hk_size_t m_blockSize;
    hk_size_t m_align;
    hk_size_t m_numBlockElements;
    hkUint8* m_top;
    hkUint8* m_blockEnd;
    hkMemoryAllocator* m_elementAllocator;
    hkMemoryAllocator* m_blockAllocator;
    hk_size_t m_totalNumElements;
    hk_size_t m_numFreeElements;
};

// Havok 2014.1 hkCachedHashMap.h
struct hkStringMapOperations {};

template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
public:
    void insert(hkUlong key, hkUlong val);

protected:
    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    __forceinline void insert(const char* key, V val)
    {
        m_map.insert(hkUlong(key), hkUlong(val));
    }

protected:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkMemoryTracker.h
class hkMemoryTracker
{
public:
    struct TypeDefinition
    {
        const char* m_typeName;
        const char* m_library;
        hkUint16 m_size;
        hkUint8 m_alignment;
        hkUint8 m_type;
    };

    virtual void onNewReferencedObject(const char* typeName, hk_size_t size, void* ptr) = 0;
    virtual void onDeleteReferencedObject(void* ptr) = 0;
    virtual void onNewObject(const char* typeName, hk_size_t size, void* ptr) = 0;
    virtual void onDeleteObject(void* ptr) = 0;
    virtual void onNewRaw(const char* name, hk_size_t size, void* ptr) = 0;
    virtual void onDeleteRaw(void* ptr) = 0;
    virtual void addTypeDefinition(const TypeDefinition& def) = 0;
    virtual void clearTypeDefinitions() = 0;
    virtual const TypeDefinition* findTypeDefinition(const char* name) = 0;
    virtual const hkClass* getClassType() const { return 0; }
    virtual hk_size_t getTypeDefinitions(const TypeDefinition** typeDefinitions) = 0;
    virtual ~hkMemoryTracker() {}
};

// Havok 2014.1 hkDefaultMemoryTracker.h
struct hkDefaultMemoryTrackerAllocator
{
    hkMemoryRouter::Allocator& get(void*) { return *s_allocator; }
    static hkMemoryRouter::Allocator* s_allocator;
};

class hkDefaultMemoryTracker : public hkMemoryTracker
{
public:
    struct ClassAlloc
    {
        const char* m_typeName;
        hk_size_t m_size;
        void* m_ptr;
        int m_flags;
    };
    typedef hkPointerMap<void*, ClassAlloc*, hkDefaultMemoryTrackerAllocator> ClassAllocMapType;
    typedef hkPointerMap<void*, int, hkDefaultMemoryTrackerAllocator> DeletedMap;
    typedef hkPointerMap<void*, ClassAlloc*, hkDefaultMemoryTrackerAllocator> CreatedMap;

    virtual void onNewReferencedObject(const char* typeName, hk_size_t size, void* ptr);
    virtual void onDeleteReferencedObject(void* ptr);
    virtual void onNewObject(const char* typeName, hk_size_t size, void* ptr);
    virtual void onDeleteObject(void* ptr);
    virtual void onNewRaw(const char* name, hk_size_t size, void* ptr);
    virtual void onDeleteRaw(void* ptr);
    virtual void addTypeDefinition(const TypeDefinition& def);
    virtual void clearTypeDefinitions();
    virtual const TypeDefinition* findTypeDefinition(const char* name);
    virtual hk_size_t getTypeDefinitions(const TypeDefinition** typeDefinitions);

protected:
    typedef hkStringMap<const TypeDefinition*, hkDefaultMemoryTrackerAllocator> NameTypeMap;

    hkBool m_trackingEnabled;
    DeletedMap m_deletedMap;
    CreatedMap m_createdMap;
    hkFreeList m_classAllocFreeList;
    ClassAllocMapType m_classAllocMap;
    NameTypeMap m_nameTypeMap;
    const ClassAlloc* m_assertOnRemove;
    mutable hkCriticalSection m_criticalSection;
};

// src: PC_PDB_2019 0x141ac3750
void hkDefaultMemoryTracker::addTypeDefinition(const TypeDefinition& def)
{
    hkCriticalSectionLock lock(&m_criticalSection);
    if (!findTypeDefinition(def.m_typeName))
    {
        m_nameTypeMap.insert(def.m_typeName, &def);
    }
}
}   // namespace ns_hkDefaultMemoryTracker_addTypeDefinition

// @f4 0x141ac3a40
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkDefaultMemoryTracker_ctor {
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
// The allocator the memory tracker's own maps use.  src: PC_PDB_2019 (type name)
struct hkDefaultMemoryTrackerAllocator;
// A hash map from pointer-sized keys.  src: modding community (Buffout 4 PDB); fields src: modding community (Havok
// headers)
template <class K, class V, class Allocator>
class hkPointerMap {
public:
    HK_FORCE_INLINE hkPointerMap() : m_elem(0), m_numElems(0), m_hashMod(-1) {}
    void* m_elem;      // +00
    int m_numElems;    // +08
    int m_hashMod;     // +0C
};
// How a string map hashes and compares its keys.  src: PC_PDB_2019 (type name)
struct hkStringMapOperations {
};
// A hash map that keeps each key's hash.  src: PC_PDB_2019 (type name); fields not needed here
template <class OPS, class Allocator>
class hkCachedHashMap {
public:
    // src: PC_PDB_2019 (bound name)
    hkCachedHashMap(OPS ops = OPS());
    unsigned char pad00[0x18];
};
// A map from strings to values.  src: PC_PDB_2019 (type name)
template <class V, class Allocator>
class hkStringMap {
public:
    HK_FORCE_INLINE hkStringMap() {}
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};
// Blocks of equal-sized elements handed out from a list.  src: modding community (Buffout 4 PDB); fields not needed
// here
class hkFreeList {
public:
    // src: PC_PDB_2019 (bound name)
    hkFreeList(size_t elementSize, size_t alignment, size_t blockSize, hkMemoryAllocator* elementAllocator, hkMemoryAllocator* blockAllocator);
    unsigned char pad00[0x70];
};
// A lock for code that only one thread may run at a time.  src: modding community (Buffout 4 PDB); fields not needed
// here
class hkCriticalSection {
public:
    // src: PC_PDB_2019 (bound name)
    hkCriticalSection(int spinCount = 0);
    unsigned char pad00[0x28];
};
// Watches the creation and deletion of Havok objects.  src: modding community (Buffout 4 PDB)
class hkMemoryTracker {
public:
    // The size, alignment and members of a type.  src: PC_PDB_2019 (type name); fields not needed here
    struct TypeDefinition {
        unsigned char pad00[0x18];
    };
    HK_FORCE_INLINE hkMemoryTracker() {}
    HK_FORCE_INLINE virtual ~hkMemoryTracker() {}
    virtual void onNewObject(const char* typeName, size_t size, void* ptr) = 0;
    virtual void onDeleteReferencedObject(void* ptr) = 0;
    virtual void onDeleteObject(void* ptr) = 0;
    virtual void onDeleteRaw(void* ptr) = 0;
    virtual void addTypeDefinition(const TypeDefinition& def) = 0;
};
// The types the tracker knows from the start.  src: reasoned; the symbol map does not name this table
extern const hkMemoryTracker::TypeDefinition s_defaultTypes[27];
// The memory tracker Havok uses unless the program gives another.  src: PC_PDB_2019 0x141ac3a40 (class, fields)
class hkDefaultMemoryTracker : public hkMemoryTracker {
public:
    // One tracked object.  src: PC_PDB_2019 (type name); fields src: reasoned
    struct ClassAlloc {
        const char* m_typeName;
        size_t m_size;
        void* m_ptr;
        int m_flags;
    };
    // src: PC_PDB_2019 (bound name)
    hkDefaultMemoryTracker(hkMemoryAllocator* allocator);
    // src: PC_PDB_2019 (bound names)
    virtual void onNewObject(const char* typeName, size_t size, void* ptr);
    virtual void onDeleteReferencedObject(void* ptr);
    virtual void onDeleteObject(void* ptr);
    virtual void onDeleteRaw(void* ptr);
    virtual void addTypeDefinition(const TypeDefinition& def);

    hkBool m_trackingEnabled;                                                             // +08
    hkPointerMap<void*, int, hkDefaultMemoryTrackerAllocator> m_deletedMap;               // +10
    hkPointerMap<void*, ClassAlloc*, hkDefaultMemoryTrackerAllocator> m_createdMap;       // +20
    hkFreeList m_classAllocFreeList;                                                      // +30
    hkPointerMap<void*, ClassAlloc*, hkDefaultMemoryTrackerAllocator> m_classAllocMap;    // +A0
    hkStringMap<const TypeDefinition*, hkDefaultMemoryTrackerAllocator> m_nameTypeMap;    // +B0
    const ClassAlloc* m_assertOnRemove;                                                   // +C8
    hkCriticalSection m_criticalSection;                                                  // +D0
};

// Sets up the maps and the free list of tracked objects, then adds the built-in types.  src: PC_PDB_2019 0x141ac3a40
hkDefaultMemoryTracker::hkDefaultMemoryTracker(hkMemoryAllocator* allocator)
    : m_classAllocFreeList(sizeof(ClassAlloc), 8, 4096, allocator, 0), m_criticalSection(0)
{
    for (int i = 0; i < 27; i++) {
        addTypeDefinition(s_defaultTypes[i]);
    }
    m_assertOnRemove = 0;
    m_trackingEnabled = false;
}
}   // namespace ns_hkDefaultMemoryTracker_ctor
#pragma pop_macro("HK_FORCE_INLINE")
