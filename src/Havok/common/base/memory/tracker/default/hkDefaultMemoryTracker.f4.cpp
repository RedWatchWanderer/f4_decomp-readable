// Functions of Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "shared/hkStringMapOperations.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "shared/hkDefaultMemoryTrackerAllocator.h"
#include "havok_base.h"

// @f4 0x141ac3750
namespace ns_hkDefaultMemoryTracker_addTypeDefinition {
// Windows critical section (the kit has no windows.h)
class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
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
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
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

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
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
        hkDefaultMemoryTracker::addTypeDefinition(s_defaultTypes[i]);
    }
    m_assertOnRemove = 0;
    m_trackingEnabled = false;
}
}   // namespace ns_hkDefaultMemoryTracker_ctor
#pragma pop_macro("HK_FORCE_INLINE")
