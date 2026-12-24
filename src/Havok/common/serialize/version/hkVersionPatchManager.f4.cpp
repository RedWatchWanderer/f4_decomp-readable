// Functions of Havok/common/serialize/version/hkVersionPatchManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "havok_base.h"
#include "hkMultiMap.h"

// @f4 0x1417f4ea0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkVersionPatchManager_ctor {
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
// A lock for code that only one thread may run at a time.  src: modding community (Buffout 4 PDB); fields not needed
// here
class hkCriticalSection {
public:
    // src: PC_PDB_2019 (bound name)
    hkCriticalSection(int spinCount = 0);
    unsigned char pad00[0x28];
};
// One object of the class, made when Havok starts.  src: modding community (Havok headers)
template <class T>
class hkSingleton {
};
// Finds the patches that turn old saved classes into new ones.  src: PC_PDB_2019 0x1417f4ea0 (class, fields)
class hkVersionPatchManager : public hkReferencedObject, public hkSingleton<hkVersionPatchManager> {
public:
    // A patch for one class version.  src: PC_PDB_2019 (type name); fields not needed here
    struct PatchInfo;
    // Gives each class name and version pair a number.  src: PC_PDB_2019 (type name); fields src: reasoned
    struct UidFromClassVersion {
        // Objects of this class come from the thread's heap.  src: modding community (Havok headers)
        HK_FORCE_INLINE void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
        HK_FORCE_INLINE UidFromClassVersion() {}
        hkStringMap<int, hkContainerHeapAllocator> m_indexFromName;          // +00
        hkArray<const char*, hkContainerHeapAllocator> m_names;              // +18
        hkStringMap<const char*, hkContainerHeapAllocator> m_cachedNames;    // +28
    };
    // src: PC_PDB_2019 (bound name)
    hkVersionPatchManager();

    UidFromClassVersion* m_uidFromClassVersion;                                    // +10
    hkArray<const PatchInfo*, hkContainerHeapAllocator> m_patchInfos;              // +18
    hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> m_patchIndexFromUid;    // +28
    hkCriticalSection m_section;                                                   // +38
};

// Starts with no patches and an empty class number table.  src: PC_PDB_2019 0x1417f4ea0
hkVersionPatchManager::hkVersionPatchManager() : m_section(0)
{
    m_uidFromClassVersion = new UidFromClassVersion();
}
}   // namespace ns_hkVersionPatchManager_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1417f5030
namespace ns_hkVersionPatchManager_applyPatches {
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

class hkDataWorld;
class hkDataClassImpl;

// Havok 2014.1 hkClassNameRegistry.h
class hkClassNameRegistry : public hkReferencedObject
{
};

// Havok 2014.1 hkVersionPatchManager.h
class hkVersionPatchManager : public hkReferencedObject, public hkSingleton<hkVersionPatchManager>
{
	public:
		struct PatchInfo;

		class ClassWrapper : public hkReferencedObject
		{
			public:
				virtual hkDataClassImpl* wrapClass(hkDataWorld* world, const char* typeName) = 0;
		};

		hkResult applyPatches(hkDataWorld& world, ClassWrapper* wrapper = 0) const;

	private:
		class UidFromClassVersion;

		UidFromClassVersion* m_uidFromClassVersion;
		mutable hkArray<const PatchInfo*> m_patchInfos;
		mutable hkPointerMap<hkUint64, hkInt32> m_patchIndexFromUid;

		mutable hkCriticalSection m_section;

	private:
		hkResult preparePatches(hkDataWorld& worldToUpdate, ClassWrapper* wrapper, hkArray<const PatchInfo*>& patchInfosOut) const;
};

// Havok 2014.1 hkVersionPatchManager.h
class hkDefaultClassWrapper : public hkVersionPatchManager::ClassWrapper
{
	public:
		virtual hkDataClassImpl* wrapClass(hkDataWorld* world, const char* typeName);

		hkDefaultClassWrapper(const hkClassNameRegistry* nameReg = 0);

	protected:
		hkRefPtr<const hkClassNameRegistry> m_nameReg;
};

// patch application step in hkVersionPatchManager.cpp (not in the shared map)
hkResult applyPatchesFinally(hkDataWorld& world, hkArray<const hkVersionPatchManager::PatchInfo*>& patchInfos);

// src: PC_PDB_2019 0x1417f5030
hkResult hkVersionPatchManager::applyPatches(hkDataWorld& world, ClassWrapper* wrapper) const
{
	hkDefaultClassWrapper defaultWrapper;
	if( wrapper == 0 )
	{
		wrapper = &defaultWrapper;
	}
	hkArray<const PatchInfo*> patchInfos;
	hkResult res;
	hkCriticalSectionLock lock(&m_section);
	res = preparePatches(world, wrapper, patchInfos);
	if( res == HK_SUCCESS )
	{
		res = applyPatchesFinally(world, patchInfos);
	}
	return res;
}
}   // namespace ns_hkVersionPatchManager_applyPatches

// @f4 0x1417f6080
namespace ns_hkVersionPatchManager_clearPatches {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    char m_pad[0x58];
    hkMemoryAllocator* m_heap;

    static hkMemoryRouter& getInstance() {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() {
        return *m_heap;
    }
};

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    void* m_pad10;

    hkCachedHashMap(Operations ops = Operations());
};

template <class K, class V, class Operations>
class hkMapBase {
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;

    void clear();
};

template <class K>
struct hkMapOperations {};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    void clear() {
        m_size = 0;
    }
};

class hkReferencedObject {
public:
    void* m_vtable;
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
    uint32_t m_pad0C;
};

class hkVersionPatchManager : public hkReferencedObject {
public:
    class UidFromClassVersion {
    public:
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map0;
        hkArrayBase<void*> m_array;
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map1;

        UidFromClassVersion() : m_map0(), m_array(), m_map1() {}
        ~UidFromClassVersion();

        void* operator new(size_t n) {
            return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(n));
        }

        void operator delete(void* p) {
            if (p) {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(UidFromClassVersion));
            }
        }
    };

    UidFromClassVersion* m_uidFromClassVersion;
    hkArrayBase<const void*> m_patchInfos;
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_patchIndexFromUid;

    void clearPatches();
};

// src: PC_PDB_2019 0x1417f6080
void hkVersionPatchManager::clearPatches() {
    m_patchInfos.clear();
    m_patchIndexFromUid.clear();
    delete m_uidFromClassVersion;
    m_uidFromClassVersion = new UidFromClassVersion();
}
}   // namespace ns_hkVersionPatchManager_clearPatches

// @f4 0x1417f6290
namespace ns_hkVersionPatchManager_UidFromClassVersion_dtor {
// src: PC_PDB_2019 0x1417f6290 (symbol map: hkVersionPatchManager::UidFromClassVersion::~UidFromClassVersion();
//      hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> getIterator, isValid, getNext, getValue and
//      destructor, hkMemoryRouter::easyFree; Havok 2014.1 hkStringMap and hkDeallocate)

class Dummy;
struct hkStringMapOperations;

template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    ~hkCachedHashMap();

    Iterator getIterator() const;
    hkUlong getValue(Iterator it) const;
    Iterator getNext(Iterator it) const;
    hkBool isValid(Iterator it) const;

    void* m_elem;      // 00
    int m_numElems;    // 08
    int m_hashMod;     // 0c
    hkUlong unk10;
};

template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

    Iterator getIterator() const { return m_map.getIterator(); }
    V getValue(Iterator it) const { return (V)m_map.getValue(it); }
    Iterator getNext(Iterator it) const { return m_map.getNext(it); }
    hkBool isValid(Iterator it) const { return m_map.isValid(it); }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

class hkVersionPatchManager
{
public:
    // src: PC_PDB_2019 0x1417f6290
    class UidFromClassVersion
    {
    public:
        ~UidFromClassVersion();

        hkStringMap<int> m_indexFromName;     // 00
        hkArray<const char*> m_names;         // 18
        hkStringMap<char*> m_cachedNames;     // 28
    };
};

hkVersionPatchManager::UidFromClassVersion::~UidFromClassVersion()
{
    for (hkStringMap<char*>::Iterator it = m_cachedNames.getIterator(); m_cachedNames.isValid(it);
         it = m_cachedNames.getNext(it)) {
        hkDeallocate<char>(m_cachedNames.getValue(it));
    }
}
}   // namespace ns_hkVersionPatchManager_UidFromClassVersion_dtor

// @f4 0x1417f64d0
namespace ns_hkVersionPatchManager_preparePatches {
// src: Havok 2013.2 Common/Serialize/Version/hkVersionPatchManager.cpp:736 (preparePatches)
// src: PC_PDB_2019 0x1417f64d0

// src: Havok 2013.2 Common/Base/Container/StringMap/hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
	public:
		typedef class Dummy* Iterator;

		hkCachedHashMap(Operations ops = Operations());
		~hkCachedHashMap();

		Iterator getIterator() const;
		hkUlong getKey( Iterator i ) const;
		hkUlong getValue( Iterator i ) const;
		Iterator getNext( Iterator i ) const;
		hkBool isValid( Iterator i ) const;
		void insert( hkUlong key, hkUlong val );
		Iterator findKey( hkUlong key ) const;
		hkBool hasKey( hkUlong key ) const { return isValid(findKey(key)); }
		hkUlong getWithDefault( hkUlong key, hkUlong def ) const;
		hkResult remove( hkUlong key );
		void clear();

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

// src: Havok 2013.2 Common/Base/Container/StringMap/hkStringMap.h
struct hkStringMapOperations
{
};

template <typename V, typename Allocator=hkContainerHeapAllocator>
class hkStringMap
{
	public:
		typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

		hkStringMap()
		{
		}
		__forceinline void insert( const char* key, V val )
		{
			m_map.insert( hkUlong(key), hkUlong(val) );
		}
		__forceinline V getWithDefault( const char* key, V def ) const
		{
			return (V)m_map.getWithDefault( hkUlong(key), hkUlong(def) );
		}
		__forceinline hkResult remove( const char* key )
		{
			return m_map.remove( hkUlong(key) );
		}
		__forceinline Iterator getIterator() const
		{
			return m_map.getIterator();
		}
		__forceinline V getValue( Iterator i ) const
		{
			return (V)m_map.getValue(i);
		}
		__forceinline Iterator getNext( Iterator i ) const
		{
			return m_map.getNext(i);
		}
		__forceinline hkBool isValid( Iterator i ) const
		{
			return m_map.isValid(i);
		}

	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: Havok 2013.2 Common/Base/Container/StringMap/hkStorageStringMap.h
template <typename V, typename Allocator=hkContainerHeapAllocator>
class hkStorageStringMap : public hkStringMap<V, Allocator>
{
};

// src: Havok 2013.2 Common/Base/Memory/Allocator/FreeList/hkFreeList.h
class hkFreeList
{
	protected:
		void* m_free;
		hk_size_t m_elementSize;
		void* m_lastIncrementalBlock;
		void* m_activeBlocks;
		void* m_freeBlocks;
		hk_size_t m_blockSize;
		hk_size_t m_align;
		hk_size_t m_numBlockElements;
		hkUint8* m_top;
		hkUint8* m_blockEnd;
		hkMemoryAllocator* m_elementAllocator;
		hkMemoryAllocator* m_blockAllocator;
		hk_size_t m_totalNumElements;
	public:
		hk_size_t m_numFreeElements;
};

// src: Havok 2013.2 Common/Serialize/TypeManager/hkTypeManager.h
struct hkLegacyType
{
	public:
		enum Type
		{
			TYPE_VOID = 0,
			TYPE_BYTE,
			TYPE_INT,
			TYPE_REAL,
			TYPE_VEC_4,
			TYPE_VEC_8,
			TYPE_VEC_12,
			TYPE_VEC_16,
			TYPE_OBJECT,
			TYPE_STRUCT,
			TYPE_CSTRING,
			TYPE_NUM_BASIC_TYPES,
			TYPE_MASK_BASIC_TYPES = 0xf,
			TYPE_ARRAY = 0x10,
			TYPE_TUPLE = 0x20
		};
};

class hkTypeManager : public hkReferencedObject
{
	public:
		enum SubType
		{
			SUB_TYPE_INVALID,
			SUB_TYPE_VOID,
			SUB_TYPE_BYTE,
			SUB_TYPE_REAL,
			SUB_TYPE_INT,
			SUB_TYPE_CSTRING,
			SUB_TYPE_CLASS,
			SUB_TYPE_POINTER,
			SUB_TYPE_ARRAY,
			SUB_TYPE_TUPLE,
			SUB_TYPE_COUNT_OF
		};
		struct Type
		{
			SubType m_subType;
			Type* m_parent;
			union
			{
				const char* m_name;
				int m_size;
			} m_extra;
		};
		Type* getType(hkLegacyType::Type type, const char* className, int numTupleSize);

		Type* m_homogenousClass;
		Type* m_builtInTypes[SUB_TYPE_COUNT_OF];
		hkStorageStringMap<Type*> m_classMap;
		hkPointerMultiMap<hkUint32, Type*> m_typeMultiMap;
		hkFreeList m_typeFreeList;
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObjectDeclarations.h
class hkDataObject;
class hkDataArray;
class hkDataClass;
class hkDataWorld;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef int hkDataObject_Iterator;
typedef hkTypeManager::Type* hkDataObject_Type;
struct hkDataObject_Handle
{
	void* p0;
	void* p1;
};
struct hkDataClass_MemberInfo
{
	const char* m_name;
	const hkDataClassImpl* m_owner;
	hkTypeManager::Type* m_type;
	const void* m_valuePtr;
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObjectImpl.h
class hkDataRefCounted
{
	public:
		virtual ~hkDataRefCounted() {}
		mutable hkUint16 m_memSize;
		mutable hkInt16 m_externalCount;
		mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
	public:
		virtual const hkDataWorld* getWorld() const = 0;
		virtual const char* getName() const = 0;
		virtual int getVersion() const = 0;
		virtual hkDataClassImpl* getParent() const = 0;
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObject.h
class hkDataClass
{
	public:
		typedef hkDataClass_MemberInfo MemberInfo;
		struct Cinfo
		{
			struct Member
			{
				const char* name;
				hkDataObject_Type type;
				const void* valuePtr;
			};
			const char* name;
			int version;
			const char* parent;
			hkArray<Member> members;
		};

		__forceinline hkDataClass( hkDataClassImpl* impl ) : m_impl(impl) {}
		__forceinline ~hkDataClass() {}
		__forceinline hkBool32 isNull() const { return m_impl == 0; }
		__forceinline const char* getName() const { return m_impl->getName(); }
		__forceinline int getVersion() const { return m_impl->getVersion(); }
		__forceinline hkDataClassImpl* getImplementation() { return m_impl; }
		__forceinline const hkDataClassImpl* getImplementation() const { return m_impl; }

	private:
		hkDataClassImpl* m_impl;
};

class hkDataObject
{
	public:
		typedef hkDataObject_Type Type;
		typedef hkDataObject_MemberHandle MemberHandle;
		typedef hkDataObject_Iterator Iterator;
		typedef hkDataObject_Handle Handle;
};

class hkDataWorld : public hkReferencedObject
{
	public:
		enum DataWorldType
		{
			TYPE_NATIVE,
			TYPE_DICTIONARY
		};

		virtual hkDataClassImpl* newClass(const hkDataClass::Cinfo& cinfo) = 0;
		virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching = false) const = 0;
		virtual hkDataArrayImpl* newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass::MemberInfo& minfo) const = 0;
		virtual hkEnum<DataWorldType, hkInt32> getType() const = 0;
		virtual hkDataObject getContents() const = 0;
		virtual void findAllClasses(hkArray<hkDataClassImpl*>::Temp& classesOut) const = 0;
		virtual hkDataClassImpl* findClass(const char* name) const = 0;
		virtual hkDataObject findObject(const hkDataObject::Handle& handle) const = 0;
		virtual hkTypeManager& getTypeManager() = 0;
		virtual void renameClass(hkDataClass& klass, const char* newName);
		virtual void removeClass(hkDataClass& klass);
		virtual void setClassVersion(hkDataClass& klass, int newVersion);
		virtual void setClassParent(hkDataClass& klass, hkDataClass& parent);
		virtual void addClassMember(hkDataClass& klass, const char* name, hkDataObject::Type type, const void* valuePtr);
		virtual void setClassMemberDefault(hkDataClass& klass, const char* name, const void* valuePtr);
		virtual void renameClassMember(hkDataClass& klass, const char* oldName, const char* newName);
		virtual void removeClassMember(hkDataClass& klass, const char* name);
		virtual void findObjectsByBaseClass(const char* baseClassName, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const;
		virtual void findObjectsByExactClass(const char* className, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const;
		virtual void castObject(hkDataObject& obj, const hkDataClass& newClass);
		virtual hkDataClassImpl* copyClassFromWorld(const char* name, const hkDataWorld& worldFrom);
};

// src: Havok 2013.2 Common/Serialize/Data/Dict/hkDataObjectDict.h
class hkDataWorldDict : public hkDataWorld
{
	public:
		hkDataWorldDict();
		~hkDataWorldDict();
		virtual hkDataObject getContents() const;
		virtual hkDataClassImpl* newClass(const hkDataClass::Cinfo& cinfo);
		virtual hkDataArrayImpl* newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass::MemberInfo& minfo) const;
		virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching = false) const;
		virtual hkEnum<hkDataWorld::DataWorldType, hkInt32> getType() const;
		virtual void findAllClasses(hkArray<hkDataClassImpl*>::Temp& classesOut) const;
		virtual hkDataClassImpl* findClass(const char* name) const;
		virtual hkDataObject findObject(const hkDataObject::Handle& handle) const;
		virtual hkDataClassImpl* copyClassFromWorld(const char* name, const hkDataWorld& worldFrom);
		virtual void renameClass(hkDataClass& klass, const char* newName);
		virtual void removeClass(hkDataClass& klass);
		virtual void setClassVersion(hkDataClass& klass, int newVersion);
		virtual void setClassParent(hkDataClass& klass, hkDataClass& parent);
		virtual void addClassMember(hkDataClass& klass, const char* name, hkDataObject::Type type, const void* valuePtr);
		virtual void setClassMemberDefault(hkDataClass& klass, const char* name, const void* valuePtr);
		virtual void renameClassMember(hkDataClass& klass, const char* oldName, const char* newName);
		virtual void removeClassMember(hkDataClass& klass, const char* name);
		virtual void findObjectsByBaseClass(const char* baseClassName, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const;
		virtual void findObjectsByExactClass(const char* className, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const;
		virtual void castObject(hkDataObject& obj, const hkDataClass& newClass);

		hkTypeManager& getTypeManager() { return m_typeManager; }

		class ObjectTracker;
		ObjectTracker* m_tracker;
		hkMemoryAllocator* m_allocator;
		hkTypeManager m_typeManager;
};

// src: Havok 2013.2 Common/Serialize/Version/hkVersionPatchManager.h
class hkVersionPatchManager : public hkReferencedObject
{
	public:
		enum PatchType
		{
			PATCH_INVALID,
			PATCH_MEMBER_ADDED,
			PATCH_MEMBER_REMOVED,
			PATCH_MEMBER_RENAMED,
			PATCH_MEMBER_DEFAULT_SET,
			PATCH_FUNCTION,
			PATCH_CAST,
			PATCH_DEPENDS,
			PATCH_PARENT_SET,
			PATCH_END
		};
		struct PatchInfo
		{
			struct Component
			{
				PatchType type;
				const void* patch;
			};
			const char* oldName;
			const char* newName;
			hkInt32 oldVersion;
			hkInt32 newVersion;
			const Component* component;
			hkInt32 numComponent;
		};
		struct DependsPatch
		{
			const char* name;
			hkInt32 version;
		};
		struct MemberRenamedPatch
		{
			const char* oldName;
			const char* newName;
		};
		struct MemberRemovedPatch
		{
			const char* name;
			hkLegacyType::Type type;
			const char* typeName;
			hkInt32 tuples;
		};
		struct MemberAddedPatch
		{
			const char* name;
			hkLegacyType::Type type;
			const char* typeName;
			hkInt32 tuples;
			const void* defaultPtr;
		};
		struct SetParentPatch
		{
			const char* oldParent;
			const char* newParent;
		};

		class ClassWrapper : public hkReferencedObject
		{
			public:
				virtual hkDataClassImpl* wrapClass(hkDataWorld* world, const char* typeName) = 0;
		};

		const char* getClassName( hkUint64 uid ) const;
		__forceinline const PatchInfo* getPatch( hkInt32 patchIndex ) const { return m_patchInfos[patchIndex]; }

		class UidFromClassVersion
		{
			public:
				hkUint64 get( const char* name, int ver ) const;
		};

		UidFromClassVersion* m_uidFromClassVersion;
		mutable hkArray<const PatchInfo*> m_patchInfos;
		mutable hkPointerMap<hkUint64, hkInt32> m_patchIndexFromUid;

	private:
		hkResult preparePatches(hkDataWorld& worldToUpdate, ClassWrapper* wrapper, hkArray<const PatchInfo*>& patchInfosOut) const;
};

// src: Havok 2013.2 Common/Serialize/Version/hkVersionPatchManager.cpp
namespace
{
	struct ClassVersion
	{
		const char* name;
		int version;
	};
}

template <typename Elem>
class HeapArray
{
	public:
		const Elem& top() const
		{
			return m_elems[0];
		}
		int getSize() const
		{
			return m_elems.getSize();
		}
		void popTop()
		{
			m_elems.removeAtAndCopy(0);
		}
		hkArray<Elem> m_elems;
};

struct UidItem
{
	hkUint64 uid;
	int patchIndex;
};

hkBool32 isValidPatch(const hkVersionPatchManager::PatchInfo* patch);
void setAllDependeciesToDo(HeapArray<UidItem>& todo, const char* classname, int version,
	const hkDataWorld& worldToUpdate, const hkVersionPatchManager& man, const hkPointerMap<hkUint64, hkInt32>& idxNewSrcFromUid,
	const hkPointerMap<hkUint64, hkInt32>& patchesDone);

int hkVersionPatchManager_getClassVersion(const hkVersionPatchManager* self, hkUint64 uid); // src: PC_PDB_2019 0x1417f5fb0 hkVersionPatchManager::getClassVersion
int hkError_messageWarning(int id, const char* description, const char* file, int line); // src: PC_PDB_2019 0x1416ddfb0 hkError::messageWarning

hkResult hkVersionPatchManager::preparePatches(hkDataWorld& worldToUpdate, ClassWrapper* wrapper, hkArray<const hkVersionPatchManager::PatchInfo*>& patchInfosOut) const
{
	hkArray<hkDataClassImpl*>::Temp originalClasses;
	worldToUpdate.findAllClasses(originalClasses);

	hkArray<ClassVersion> classes;
	classes.reserveExactly(originalClasses.getSize());
	for( int i = 0; i < originalClasses.getSize(); ++i )
	{
		const hkDataClassImpl* c = originalClasses[i];
		if( c->getVersion() >= 0 )
		{
			ClassVersion info = {c->getName(), c->getVersion()};
			classes.pushBackUnchecked(info);
		}
	}

	hkDataWorldDict localWorld;
	hkPointerMap<hkUint64, hkInt32> idxNewSrcFromUid;
	for( int i = 0; i < m_patchInfos.getSize(); ++i )
	{
		const PatchInfo* p = m_patchInfos[i];
		if( !isValidPatch(p) )
		{
			return HK_FAILURE;
		}
		if( p->oldVersion == -1 )
		{
			hkUint64 uid = m_uidFromClassVersion->get(p->newName, p->newVersion);
			if( idxNewSrcFromUid.hasKey(uid) == false )
			{
				idxNewSrcFromUid.insert( uid, i );
			}
			else
			{
				return HK_FAILURE;
			}
		}
	}

	hkPointerMap<hkUint64, hkInt32> patchesDone;
	patchInfosOut.clear();
	{
		HeapArray<UidItem> todo;
		for( int versionIndex = 0; versionIndex < classes.getSize(); ++versionIndex )
		{
			const ClassVersion& ver = classes[versionIndex];
			setAllDependeciesToDo(todo, ver.name, ver.version, worldToUpdate, *this, idxNewSrcFromUid, patchesDone);
		}

		while( todo.getSize() )
		{
			const UidItem top = todo.top();
			todo.popTop();
			if( top.patchIndex != -1 && m_patchInfos[top.patchIndex]->oldVersion == -1 )
			{
				patchesDone.insert(top.uid, 1);
			}
			else
			{
				patchesDone.insert(top.uid, 2);
			}
			if( top.patchIndex >= 0 )
			{
				patchInfosOut.pushBack( getPatch(top.patchIndex) );
				const hkVersionPatchManager::PatchInfo* pinfo = getPatch(top.patchIndex);
				const char* newName = pinfo->newName ? pinfo->newName : pinfo->oldName;
				setAllDependeciesToDo(todo, newName, pinfo->newVersion, worldToUpdate, *this, idxNewSrcFromUid, patchesDone);
			}
			else
			{
				const char* name = getClassName(top.uid);
				int version = hkVersionPatchManager_getClassVersion(this, top.uid);
				if( version == -1 )
				{
				}
				else
				{
					hkDataClass klass = wrapper->wrapClass(&localWorld, name);

					if (klass.getImplementation() == 0)
					{
						{
							char assertBuf[512];
							hkErrStream ostr(assertBuf, sizeof(assertBuf));
							ostr << "Class " << name << " is not registered. If this is a Havok class, make sure the class's product reflection is enabled near where hkProductFeatures.cxx is included. Otherwise, check your own class registration.";
							hkError_messageWarning(0x3f79ddb0, assertBuf, "Version\\hkVersionPatchManager.cpp", 0x346);
						}
						return HK_FAILURE;
					}
					if( klass.getVersion() != version )
					{
						{
							char assertBuf[512];
							hkErrStream ostr(assertBuf, sizeof(assertBuf));
							ostr << "Source contains " << name << " version " << version
								<< ", but  " << klass.getVersion() << " is the current version.\n"
								<< "Make sure required patches are registered to update this class.";
							hkError_messageWarning(0x3f79ddb1, assertBuf, "Version\\hkVersionPatchManager.cpp", 0x34d);
						}
						return HK_FAILURE;
					}
				}
			}
		}
	}

	for( int patchIndex = patchInfosOut.getSize()-1; patchIndex >= 0; --patchIndex )
	{
		const hkVersionPatchManager::PatchInfo* pinfo = patchInfosOut[patchIndex];
		const char* oldClassName = pinfo->oldName;
		const char* newClassName = pinfo->newName ? pinfo->newName : pinfo->oldName;
		hkDataClassImpl* klassImpl = localWorld.findClass( newClassName );
		hkDataClass klass( klassImpl );
		if( klass.isNull() )
		{
			hkDataClass::Cinfo cinfo;
			cinfo.name = newClassName;
			cinfo.version = pinfo->oldVersion;
			cinfo.parent = 0;
			klass = localWorld.newClass(cinfo);
		}

		for( int componentIndex = pinfo->numComponent - 1; componentIndex >= 0 ; --componentIndex )
		{
			const hkVersionPatchManager::PatchInfo::Component& pc = pinfo->component[componentIndex];
			switch( pc.type )
			{
				case hkVersionPatchManager::PATCH_MEMBER_RENAMED:
				{
					const hkVersionPatchManager::MemberRenamedPatch* mem = reinterpret_cast<const hkVersionPatchManager::MemberRenamedPatch*>(pc.patch);
					localWorld.renameClassMember(klass, mem->newName, mem->oldName);
					break;
				}
				case hkVersionPatchManager::PATCH_MEMBER_REMOVED:
				{
					const hkVersionPatchManager::MemberRemovedPatch* mem = reinterpret_cast<const hkVersionPatchManager::MemberRemovedPatch*>(pc.patch);
					hkDataObject::Type type = localWorld.getTypeManager().getType(mem->type, mem->typeName, mem->tuples);

					localWorld.addClassMember(klass, mem->name, type, 0);
					break;
				}
				case hkVersionPatchManager::PATCH_MEMBER_ADDED:
				{
					const hkVersionPatchManager::MemberAddedPatch* mem = reinterpret_cast<const hkVersionPatchManager::MemberAddedPatch*>(pc.patch);
					localWorld.removeClassMember(klass, mem->name);
					break;
				}
				case hkVersionPatchManager::PATCH_FUNCTION:
				{
					break;
				}
				case hkVersionPatchManager::PATCH_MEMBER_DEFAULT_SET:
				{
					break;
				}
				case hkVersionPatchManager::PATCH_DEPENDS:
				{
					const hkVersionPatchManager::DependsPatch* dp = reinterpret_cast<const hkVersionPatchManager::DependsPatch*>(pc.patch);
					hkDataClass k( localWorld.findClass( dp->name ) );
					break;
				}
				case hkVersionPatchManager::PATCH_CAST:
				{
					break;
				}
				case hkVersionPatchManager::PATCH_PARENT_SET:
				{
					const hkVersionPatchManager::SetParentPatch* spp = reinterpret_cast<const hkVersionPatchManager::SetParentPatch*>(pc.patch);
					if( spp->oldParent )
					{
						hkDataClass oldP( localWorld.findClass( spp->oldParent ) );
						localWorld.setClassParent(klass, oldP);
					}
					else
					{
						hkDataClass oldP( 0 );
						localWorld.setClassParent(klass, oldP);
					}
					break;
				}
				default:
				{
					break;
				}
			}
		}
		if( pinfo->oldVersion == -1 )
		{
			localWorld.removeClass(klass);
		}
		else
		{
			if( (newClassName != oldClassName) && hkString::strCmp(newClassName,oldClassName) )
			{
				localWorld.renameClass(klass, oldClassName);
			}
			localWorld.setClassVersion(klass, pinfo->oldVersion);
		}
	}

	{
		hkArray<hkDataClassImpl*>::Temp calculatedClasses;
		localWorld.findAllClasses(calculatedClasses);

		hkStringMap<hkDataClassImpl*> calcClassFromName;
		hkStringMap<int> doneClasses;
		for( int i = 0; i < calculatedClasses.getSize(); ++i )
		{
			calcClassFromName.insert(calculatedClasses[i]->getName(), calculatedClasses[i]);
		}
		for( int i = 0; i < originalClasses.getSize(); ++i )
		{
			hkDataClassImpl* origClass = originalClasses[i];
			hkDataClassImpl* calcClass = calcClassFromName.getWithDefault(origClass->getName(), 0);
			if( !calcClass )
			{
				if( origClass->getVersion() >= 0 )
				{
				}
				continue;
			}
			calcClassFromName.remove(origClass->getName());
		}
		for( hkStringMap<hkDataClassImpl*>::Iterator it = calcClassFromName.getIterator(); calcClassFromName.isValid(it); it = calcClassFromName.getNext(it) )
		{
			worldToUpdate.copyClassFromWorld(calcClassFromName.getValue(it)->getName(), localWorld);
		}
	}
	return HK_SUCCESS;
}
}   // namespace ns_hkVersionPatchManager_preparePatches

// @f4 0x1417f7080
namespace ns_hkDefaultClassWrapper_ctor {
class hkClass;
class hkDataClassImpl;

class hkReferencedObject
{
public:
    hkReferencedObject() throw() : m_referenceCount(1), m_memSizeAndFlags(0xffff) {}
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject() const;   // 0x18

    void addReference() const
    {
        if (m_memSizeAndFlags)
        {
            long* refAndSize = (long*)&m_referenceCount;
            long expected;
            long updated;
            do
            {
                expected = *refAndSize;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(refAndSize, updated, expected) != expected);
        }
    }

    void removeReference() const
    {
        if (m_memSizeAndFlags)
        {
            long* refAndSize = (long*)&m_referenceCount;
            long expected;
            long updated;
            do
            {
                expected = *refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr() throw() : m_pntr(0) {}
    T* m_pntr;
};

class hkClassNameRegistry : public hkReferencedObject
{
};

class hkBuiltinTypeRegistry
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual hkClassNameRegistry* getClassNameRegistry();    // 0x28

    static hkBuiltinTypeRegistry& getInstance() { return *s_instance; }
    static hkBuiltinTypeRegistry* s_instance;
};

extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;

class hkVersionPatchManager
{
public:
    class ClassWrapper : public hkReferencedObject
    {
    public:
        virtual hkDataClassImpl* wrapClass(void* world, const char* typeName) = 0;    // slot 4
    };
};

class hkDefaultClassWrapper : public hkVersionPatchManager::ClassWrapper
{
public:
    hkDefaultClassWrapper(const hkClassNameRegistry* nameReg);
    virtual hkDataClassImpl* wrapClass(void* world, const char* typeName);

    hkRefPtr<const hkClassNameRegistry> m_nameReg;      // 0x10
};

// src: PC_PDB_2019 0x1417f7080
hkDefaultClassWrapper::hkDefaultClassWrapper(const hkClassNameRegistry* nameReg)
{
    const hkClassNameRegistry* reg = nameReg ? nameReg : hkSingleton_hkBuiltinTypeRegistry_s_instance->getClassNameRegistry();
    if (reg)
        reg->addReference();
    const hkClassNameRegistry* old = m_nameReg.m_pntr;
    if (old)
        old->removeReference();
    m_nameReg.m_pntr = reg;
}
}   // namespace ns_hkDefaultClassWrapper_ctor

// @f4 0x1417f7590
namespace ns_applyPatchesFinally {
// src: Havok 2014.1.0 SDK, hkDataObject.h (hkDataWorld, hkDataClass and hkDataObject layouts and virtual order)
// src: Havok 2014.1.0 SDK, hkDataObjectImpl.h (hkDataRefCounted reference counting)
// src: Havok 2014.1.0 SDK, hkVersionPatchManager.h (patch record layouts)
// src: Havok 2014.1.0 SDK, hkTypeManager.h (hkLegacyType and hkTypeManager::getType)

struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;

class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataWorld;

struct hkLegacyType
{
    enum Type
    {
        TYPE_VOID = 0,
        TYPE_BYTE,
        TYPE_INT,
        TYPE_REAL,
        TYPE_VEC_4,
        TYPE_VEC_8,
        TYPE_VEC_12,
        TYPE_VEC_16,
        TYPE_OBJECT,
        TYPE_STRUCT,
        TYPE_CSTRING,
        TYPE_NUM_BASIC_TYPES,
        TYPE_MASK_BASIC_TYPES = 0xf,
        TYPE_ARRAY = 0x10,
        TYPE_ARRAY_BYTE = TYPE_ARRAY | TYPE_BYTE,
        TYPE_ARRAY_INT = TYPE_ARRAY | TYPE_INT,
        TYPE_ARRAY_REAL = TYPE_ARRAY | TYPE_REAL,
        TYPE_ARRAY_VEC_4 = TYPE_ARRAY | TYPE_VEC_4,
        TYPE_ARRAY_VEC_8 = TYPE_ARRAY | TYPE_VEC_8,
        TYPE_ARRAY_VEC_12 = TYPE_ARRAY | TYPE_VEC_12,
        TYPE_ARRAY_VEC_16 = TYPE_ARRAY | TYPE_VEC_16,
        TYPE_ARRAY_OBJECT = TYPE_ARRAY | TYPE_OBJECT,
        TYPE_ARRAY_STRUCT = TYPE_ARRAY | TYPE_STRUCT,
        TYPE_ARRAY_CSTRING = TYPE_ARRAY | TYPE_CSTRING,
        TYPE_TUPLE = 0x20,
        TYPE_TUPLE_BYTE = TYPE_TUPLE | TYPE_BYTE,
        TYPE_TUPLE_INT = TYPE_TUPLE | TYPE_INT,
        TYPE_TUPLE_REAL = TYPE_TUPLE | TYPE_REAL,
        TYPE_TUPLE_VEC_4 = TYPE_TUPLE | TYPE_VEC_4,
        TYPE_TUPLE_VEC_8 = TYPE_TUPLE | TYPE_VEC_8,
        TYPE_TUPLE_VEC_12 = TYPE_TUPLE | TYPE_VEC_12,
        TYPE_TUPLE_VEC_16 = TYPE_TUPLE | TYPE_VEC_16,
        TYPE_TUPLE_OBJECT = TYPE_TUPLE | TYPE_OBJECT,
        TYPE_TUPLE_STRUCT = TYPE_TUPLE | TYPE_STRUCT,
        TYPE_TUPLE_CSTRING = TYPE_TUPLE | TYPE_CSTRING
    };
};

class hkTypeManager
{
public:
    struct Type;

    Type* getType(hkLegacyType::Type type, const char* className, int numTupleSize);
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;

    bool operator==(const hkDataObject_Handle& h) const { return p0 == h.p0 && p1 == h.p1; }
    bool operator!=(const hkDataObject_Handle& h) const { return p0 != h.p0 || p1 != h.p1; }
};

struct hkDataClass_MemberInfo
{
    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}

    const char* m_name;
    const hkDataClassImpl* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    hkDataRefCounted() : m_memSizeAndExternalCount(0xffff0000), m_count(0) {}

    void addReference() const
    {
        ++m_count;
    }

    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }

    void addExternalReference() const
    {
        m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) + 1) & 0xFFFF);
        addReference();
    }

    void removeExternalReference() const
    {
        m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) - 1) & 0xFFFF);
        removeReference();
    }

    mutable hkUint32 m_memSizeAndExternalCount;
    mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    typedef hkDataClass_MemberInfo MemberInfo;

    virtual const hkDataWorld* getWorld() const = 0;
    virtual const char* getName() const = 0;
    virtual int getVersion() const = 0;
    virtual hkDataClassImpl* getParent() const = 0;
    virtual hkBool isSuperClass(const hkDataClassImpl* k) const = 0;
    virtual int getNumDeclaredMembers() const = 0;
    virtual void getDeclaredMemberInfo(int i, MemberInfo& info) const = 0;
    virtual int getDeclaredMemberIndexByName(const char* name) const = 0;
    virtual int getNumMembers() const = 0;
    virtual void getMemberInfo(int i, MemberInfo& info) const = 0;
    virtual int getMemberIndexByName(const char* name) const = 0;
    virtual void getAllMemberInfo(hkArrayBase<MemberInfo>& infos) const = 0;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

class hkDataClass
{
public:
    typedef hkDataClass_MemberInfo MemberInfo;

    struct Cinfo
    {
        struct Member
        {
            const char* name;
            hkTypeManager::Type* type;
            const void* valuePtr;
        };
        const char* name;
        int version;
        const char* parent;
        hkArray<Member> members;
    };

    __forceinline hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
    __forceinline ~hkDataClass() {}

    __forceinline int getNumMembers() const { return m_impl->getNumMembers(); }
    __forceinline void getAllMemberInfo(hkArrayBase<MemberInfo>& members) const { m_impl->getAllMemberInfo(members); }

private:
    hkDataClassImpl* m_impl;
};

class hkDataObject
{
public:
    typedef hkTypeManager::Type* Type;
    typedef hkDataObject_MemberHandle MemberHandle;
    typedef hkDataObject_Handle Handle;

    __forceinline hkDataObject() : m_impl(0) {}
    __forceinline hkDataObject(hkDataObjectImpl* i) : m_impl(i)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    __forceinline hkDataObject(const hkDataObject& o) : m_impl(o.m_impl)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    __forceinline ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

    void destroyMember(const char* name);

private:
    hkDataObjectImpl* m_impl;
};

class hkDataWorld : public hkReferencedObject
{
public:
    enum DataWorldType
    {
        TYPE_NATIVE,
        TYPE_DICTIONARY
    };

    virtual hkDataClassImpl* newClass(const hkDataClass::Cinfo& cinfo) = 0;
    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching = false) const = 0;
    virtual hkDataArrayImpl* newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass::MemberInfo& minfo) const = 0;
    virtual hkEnum<DataWorldType, hkInt32> getType() const = 0;
    virtual hkDataObject getContents() const = 0;
    virtual void findAllClasses(hkArray<hkDataClassImpl*>::Temp& classesOut) const = 0;
    virtual hkDataClassImpl* findClass(const char* name) const = 0;
    virtual hkDataObject findObject(const hkDataObject::Handle& handle) const = 0;
    virtual hkTypeManager& getTypeManager() = 0;
    virtual void renameClass(hkDataClass& klass, const char* newName);
    virtual void removeClass(hkDataClass& klass);
    virtual void setClassVersion(hkDataClass& klass, int newVersion);
    virtual void setClassParent(hkDataClass& klass, hkDataClass& parent);
    virtual void addClassMember(hkDataClass& klass, const char* name, hkDataObject::Type type, const void* valuePtr);
    virtual void setClassMemberDefault(hkDataClass& klass, const char* name, const void* valuePtr);
    virtual void renameClassMember(hkDataClass& klass, const char* oldName, const char* newName);
    virtual void removeClassMember(hkDataClass& klass, const char* name);
    virtual void findObjectsByBaseClass(const char* baseClassName, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const;
    virtual void findObjectsByExactClass(const char* className, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const;
    virtual void castObject(hkDataObject& obj, const hkDataClass& newClass);
    virtual hkDataClassImpl* copyClassFromWorld(const char* name, const hkDataWorld& worldFrom);
};

class hkVersionPatchManager
{
public:
    enum PatchType
    {
        PATCH_INVALID,
        PATCH_MEMBER_ADDED,
        PATCH_MEMBER_REMOVED,
        PATCH_MEMBER_RENAMED,
        PATCH_MEMBER_DEFAULT_SET,
        PATCH_FUNCTION,
        PATCH_CAST,
        PATCH_DEPENDS,
        PATCH_PARENT_SET,
        PATCH_END
    };

    struct PatchInfo
    {
        struct Component
        {
            PatchType type;
            const void* patch;
        };
        const char* oldName;
        const char* newName;
        hkInt32 oldVersion;
        hkInt32 newVersion;
        const Component* component;
        hkInt32 numComponent;
    };

    typedef void (*Function)(hkDataObject& o);

    struct DependsPatch
    {
        const char* name;
        hkInt32 version;
    };

    struct MemberRenamedPatch
    {
        const char* oldName;
        const char* newName;
    };

    struct MemberAddedPatch
    {
        const char* name;
        hkLegacyType::Type type;
        const char* typeName;
        hkInt32 tuples;
        const void* defaultPtr;
    };

    struct MemberRemovedPatch
    {
        const char* name;
        hkLegacyType::Type type;
        const char* typeName;
        hkInt32 tuples;
    };

    struct SetParentPatch
    {
        const char* oldParent;
        const char* newParent;
    };

    struct FunctionPatch
    {
        const char* name;
        Function function;
    };

    struct CastPatch
    {
        const char* name;
    };

    struct DefaultChangedPatch
    {
        const char* name;
        const void* defaultPtr;
    };
};

// src: Havok 2013.2.0 SDK, hkVersionPatchManager.cpp
// src: PDB 1.10.155 0x1417f7590
hkResult applyPatchesFinally(hkDataWorld& worldToUpdate, const hkArray<const hkVersionPatchManager::PatchInfo*, hkContainerHeapAllocator>& patchInfos)
{
    for (int patchIndex = 0; patchIndex < patchInfos.getSize(); ++patchIndex)
    {
        const hkVersionPatchManager::PatchInfo* pinfo = patchInfos[patchIndex];

        const char* className = pinfo->oldName ? pinfo->oldName : pinfo->newName;
        if (pinfo->oldVersion == -1)
        {
            hkDataClass::Cinfo cinfo;
            cinfo.name = className;
            cinfo.version = pinfo->newVersion;
            cinfo.parent = 0;
            if (worldToUpdate.findClass(className) != 0)
            {
                return HK_FAILURE;
            }
            worldToUpdate.newClass(cinfo);
        }
        hkDataClass klass(worldToUpdate.findClass(className));

        if (pinfo->oldName && pinfo->newName && hkString::strCmp(pinfo->oldName, pinfo->newName) != 0)
        {
            worldToUpdate.renameClass(klass, pinfo->newName);
            className = pinfo->newName;
        }
        for (int componentIndex = 0; componentIndex < pinfo->numComponent; ++componentIndex)
        {
            const hkVersionPatchManager::PatchInfo::Component& pc = pinfo->component[componentIndex];

            switch (pc.type)
            {
                case hkVersionPatchManager::PATCH_MEMBER_RENAMED:
                {
                    const hkVersionPatchManager::MemberRenamedPatch* mem = reinterpret_cast<const hkVersionPatchManager::MemberRenamedPatch*>(pc.patch);
                    worldToUpdate.renameClassMember(klass, mem->oldName, mem->newName);
                    break;
                }
                case hkVersionPatchManager::PATCH_MEMBER_ADDED:
                {
                    const hkVersionPatchManager::MemberAddedPatch* mem = reinterpret_cast<const hkVersionPatchManager::MemberAddedPatch*>(pc.patch);
                    hkDataObject::Type type = worldToUpdate.getTypeManager().getType(mem->type, mem->typeName, mem->tuples);
                    worldToUpdate.addClassMember(klass, mem->name, type, mem->defaultPtr);
                    break;
                }
                case hkVersionPatchManager::PATCH_MEMBER_REMOVED:
                {
                    const hkVersionPatchManager::MemberRemovedPatch* mem = reinterpret_cast<const hkVersionPatchManager::MemberRemovedPatch*>(pc.patch);
                    worldToUpdate.removeClassMember(klass, mem->name);
                    break;
                }
                case hkVersionPatchManager::PATCH_MEMBER_DEFAULT_SET:
                {
                    const hkVersionPatchManager::DefaultChangedPatch* mem = reinterpret_cast<const hkVersionPatchManager::DefaultChangedPatch*>(pc.patch);
                    worldToUpdate.setClassMemberDefault(klass, mem->name, mem->defaultPtr);
                    break;
                }

                case hkVersionPatchManager::PATCH_FUNCTION:
                {
                    const hkVersionPatchManager::Function func = reinterpret_cast<const hkVersionPatchManager::FunctionPatch*>(pc.patch)->function;
                    hkArray<hkDataObjectImpl*>::Temp objs;
                    worldToUpdate.findObjectsByBaseClass(className, objs);
                    for (int index = 0; index < objs.getSize(); ++index)
                    {
                        hkDataObject obj(objs[index]);
                        (*func)(obj);
                    }
                    break;
                }
                case hkVersionPatchManager::PATCH_PARENT_SET:
                {
                    const hkVersionPatchManager::SetParentPatch* spp = reinterpret_cast<const hkVersionPatchManager::SetParentPatch*>(pc.patch);
                    if (spp->oldParent)
                    {
                        hkDataClass oldP(worldToUpdate.findClass(spp->oldParent));
                        hkArray<hkDataClass_MemberInfo, hkContainerHeapAllocator> members;
                        members.setSize(oldP.getNumMembers());
                        oldP.getAllMemberInfo(members);
                        hkArray<hkDataObjectImpl*>::Temp objs;
                        worldToUpdate.findObjectsByBaseClass(className, objs);
                        for (int index = 0; index < objs.getSize(); ++index)
                        {
                            hkDataObject obj(objs[index]);
                            for (int memberIndex = 0; memberIndex < members.getSize(); ++memberIndex)
                            {
                                obj.destroyMember(members[memberIndex].m_name);
                            }
                        }
                    }
                    hkDataClass newP(spp->newParent ? worldToUpdate.findClass(spp->newParent) : 0);
                    worldToUpdate.setClassParent(klass, newP);
                    break;
                }
                case hkVersionPatchManager::PATCH_DEPENDS:
                {
                    break;
                }
                case hkVersionPatchManager::PATCH_CAST:
                {
                    const hkVersionPatchManager::CastPatch* cp = reinterpret_cast<const hkVersionPatchManager::CastPatch*>(pc.patch);
                    hkDataClass castClass(worldToUpdate.findClass(cp->name));
                    hkArray<hkDataObjectImpl*>::Temp objs;
                    worldToUpdate.findObjectsByExactClass(className, objs);
                    for (int index = 0; index < objs.getSize(); ++index)
                    {
                        hkDataObject obj(objs[index]);
                        {
                            worldToUpdate.castObject(obj, castClass);
                        }
                    }
                    break;
                }
                default:
                {
                }
            }
        }
        if (pinfo->newVersion == -1)
        {
            worldToUpdate.removeClass(klass);
        }
        else if (pinfo->oldVersion != -1 && pinfo->oldVersion != pinfo->newVersion)
        {
            worldToUpdate.setClassVersion(klass, pinfo->newVersion);
        }
    }

    return HK_SUCCESS;
}
}   // namespace ns_applyPatchesFinally
