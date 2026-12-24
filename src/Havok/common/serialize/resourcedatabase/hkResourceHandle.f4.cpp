// Functions of Havok/common/serialize/resourcedatabase/hkResourceHandle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141ef7c80
namespace ns_hkMemoryResourceHandle_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ef7c80 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkResourceHandle
{
public:
    virtual ~hkResourceHandle();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkMemoryResourceHandle : public hkResourceHandle
{
public:
    hkMemoryResourceHandle(hkFinishLoadedObjectFlag);

    uint8_t m_variant[0x8];   // 10 hkRefVariant
    hkStringPtr m_name;   // 18
    uint8_t m_references[0x10];   // 20 hkArray<hkMemoryResourceHandle::ExternalLink,hkContainerHeapAllocator>
};

hkMemoryResourceHandle::hkMemoryResourceHandle(hkFinishLoadedObjectFlag flag)
    : m_name(flag)
{
}
}   // namespace ns_hkMemoryResourceHandle_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ef7cb0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkMemoryResourceHandle_dtor {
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
    hkLifoAllocator m_stack;    // +00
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
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(m_data, m_size);
        m_size = 0;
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
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return m_size; }
    HK_FORCE_INLINE T* begin() { return m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(m_data + m_size, 1, t, typename hkIsPodType<T>::type());
        m_size++;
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
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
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
class hkResourceBase : public hkReferencedObject {
};
class hkResourceHandle : public hkResourceBase {
};
// A resource handle kept in memory.  src: PC_PDB_2019 0x141ef7cb0 (class, field names and types)
class hkMemoryResourceHandle : public hkResourceHandle {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hkMemoryResourceHandle();

    // A named link to another resource.  src: PC_PDB_2019 (class name)
    struct ExternalLink {
        hkStringPtr m_memberName;            // +00
        hkStringPtr m_externalId;            // +08
    };

    hkRefVariant m_variant;                  // +10
    hkStringPtr m_name;                      // +18
    hkArray<ExternalLink> m_references;      // +20
};

// The members release their links, name and object.  src: PC_PDB_2019 0x141ef7cb0
hkMemoryResourceHandle::~hkMemoryResourceHandle()
{
}
}   // namespace ns_hkMemoryResourceHandle_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ef7eb0
namespace ns_hkMemoryResourceHandle_removeExternalLink {
// hkMemoryResourceHandle::removeExternalLink  // src: PC_PDB_2019 0x141ef7eb0
// Drops the external link whose member name is memberName from the reference list.

struct hkStringPtr  // src: PDB 1.10.155
{
    const char* m_stringAndFlag;   // 0x00, low bit is a storage flag

    ~hkStringPtr();
    const char* cString() const { return (const char*)((uintptr_t)m_stringAndFlag & ~(uintptr_t)1); }
};

namespace hkString  // src: PDB 1.10.155
{
    int strCmp(const char* a, const char* b);
}

namespace hkMemUtil  // src: PDB 1.10.155
{
    template <unsigned int NBYTES> struct TypeFromAlign;
    template <> struct TypeFromAlign<4> { typedef __int32 type; };
    template <> struct TypeFromAlign<8> { typedef __int64 type; };

    // Copies one array element as ELEMENT_SIZE / sizeof(CopyType) aligned words.
    template <unsigned int ELEMENT_SIZE, unsigned int ELEMENT_ALIGN>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        typedef typename TypeFromAlign<ELEMENT_ALIGN>::type CopyType;
        unsigned int i = 0;
        do
        {
            ((CopyType*)dst)[i] = ((const CopyType*)src)[i];
        } while (++i < ELEMENT_SIZE / sizeof(CopyType));
    }
}

struct hkMemoryResourceHandle  // src: PDB 1.10.155
{
    struct ExternalLink
    {
        hkStringPtr m_memberName;   // 0x00
        hkStringPtr m_externalId;   // 0x08
    };

    struct LinkArray
    {
        ExternalLink* m_data;       // 0x00
        int m_size;                 // 0x08
        int m_capacityAndFlags;     // 0x0c

        void removeAt(int index)
        {
            m_data[index].~ExternalLink();
            --m_size;
            if (m_size != index)
            {
                hkMemUtil::memCpyOneAligned<sizeof(ExternalLink), 8>(m_data + index, m_data + m_size);
            }
        }
    };

    char m_resourceBase[0x08];      // 0x00 rest of hkResourceHandle
    void* m_variant;                // 0x10 hkRefVariant
    hkStringPtr m_name;             // 0x18
    LinkArray m_references;         // 0x20

    virtual void removeExternalLink(char const* memberName);
};

void hkMemoryResourceHandle::removeExternalLink(char const* memberName)
{
    for (int index = 0; index < m_references.m_size; ++index)
    {
        if (hkString::strCmp(m_references.m_data[index].m_memberName.cString(), memberName) == 0)
        {
            m_references.removeAt(index);
            return;
        }
    }
}
}   // namespace ns_hkMemoryResourceHandle_removeExternalLink

// @f4 0x141ef8250
namespace ns_hkMemoryResourceHandle_clearExternalLinks {
class hkResourceHandle : public hkReferencedObject {
public:
    virtual void clearExternalLinks() = 0;
};

class hkMemoryResourceHandle : public hkResourceHandle {
public:
    virtual void clearExternalLinks();

private:
    struct ExternalLink {
        hkStringPtr m_memberName;
        hkStringPtr m_externalId;
    };

    hkReferencedObject* m_object;
    hkStringPtr m_name;
    hkArray<ExternalLink> m_externalLinks;
};

// src: PC_PDB_2019 0x141ef8250
void hkMemoryResourceHandle::clearExternalLinks()
{
    m_externalLinks.clear();
}
}   // namespace ns_hkMemoryResourceHandle_clearExternalLinks

// @f4 0x141ef8310
namespace ns_hkMemoryResourceContainer_ctor_hkFinishLoadedObjectFlag {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    const char* m_string;
};

class hkMemoryResourceContainer;

class hkResourceContainer
{
public:
    virtual ~hkResourceContainer();
    unsigned long long m_unknown08;
};

class hkMemoryResourceContainer : public hkResourceContainer
{
public:
    hkMemoryResourceContainer(hkFinishLoadedObjectFlag flag);

    hkStringPtr m_name;
    hkMemoryResourceContainer* m_parent;
    hkArray<unsigned long long> m_resourceHandles;
    hkArray<hkMemoryResourceContainer*> m_children;
};

// src: PC_PDB_2019 0x141ef8310
hkMemoryResourceContainer::hkMemoryResourceContainer(hkFinishLoadedObjectFlag flag)
    : m_name(flag)
{
    if (flag.m_finishing)
    {
        for (int i = 0; i < m_children.m_size; ++i)
        {
            m_children.m_data[i]->m_parent = this;
        }
    }
}
}   // namespace ns_hkMemoryResourceContainer_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ef8370
namespace ns_hkMemoryResourceContainer_dtor {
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
    static hkMemoryAllocator& get() {
        return hkContainerHeapAllocator_s_alloc;
    }
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    virtual void vfunc1() {}
    virtual void vfunc2() {}
    virtual void deleteThis() {}

    union {
        volatile long m_refCountAndFlags;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
    uint32_t pad0C;

    void removeReference() {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long newVal;
            do {
                oldVal = m_refCountAndFlags;
                newVal = (oldVal & ~0xffff) | ((oldVal - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refCountAndFlags, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
class hkRefPtr {
public:
    T* m_pntr;

    void release() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void deallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

class hkMemoryResourceHandle : public hkBaseObject {};

class hkMemoryResourceContainer : public hkBaseObject {
public:
    hkStringPtr m_name;
    hkMemoryResourceContainer* m_parent;
    hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator> m_resourceHandles;
    hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator> m_children;

    virtual ~hkMemoryResourceContainer();
};

// src: PC_PDB_2019 0x141ef8370
hkMemoryResourceContainer::~hkMemoryResourceContainer() {
    hkRefPtr<hkMemoryResourceContainer>* children = m_children.m_data;
    for (int i = m_children.m_size - 1; i >= 0; --i) {
        children[i].release();
    }
    m_children.deallocate();

    hkRefPtr<hkMemoryResourceHandle>* handles = m_resourceHandles.m_data;
    for (int i = m_resourceHandles.m_size - 1; i >= 0; --i) {
        handles[i].release();
    }
    m_resourceHandles.deallocate();
}
}   // namespace ns_hkMemoryResourceContainer_dtor

// @f4 0x141ef8500
namespace ns_hkMemoryResourceContainer_createResource {
class hkClass;

class hkMemoryResourceHandle : public hkReferencedObject {
public:
    char pad[0x20];
    hkMemoryResourceHandle();
    virtual void vfn_20() {}
    virtual void vfn_28() {}
    virtual void setName(const char* name) {}
    virtual void vfn_38() {}
    virtual void vfn_40() {}
    virtual void setObject(void* obj, const hkClass* klass) {}
};

struct ResContainer_ef8500 {
    char pad_00[0x20];
    hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator> m_handles;

    hkMemoryResourceHandle* addObject(const char* name, void* obj, const hkClass* klass);
};

hkMemoryResourceHandle* ResContainer_ef8500::addObject(const char* name, void* obj, const hkClass* klass) {
    hkMemoryResourceHandle* h = new hkMemoryResourceHandle();
    h->setName(name);
    h->setObject(obj, klass);
    m_handles.pushBack(hkRefPtr<hkMemoryResourceHandle>(h));
    h->removeReference();
    return h;
}
}   // namespace ns_hkMemoryResourceContainer_createResource

// @f4 0x141ef8a20
namespace ns_hkMemoryResourceContainer_createContainer {
// hkMemoryResourceContainer::createContainer
// src: PDB 1.10.155 0x141ef8a20


extern unsigned long hkMemoryRouter_s_memoryRouter;
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hkMemoryResourceContainer : public hkReferencedObject
{
    public:
        hkMemoryResourceContainer(const char* name);

        // The class vtable slots above the lookup used below.
        virtual void* getResource(const char* name);
        virtual void addResource(const char* name, void* resource);
        virtual void removeResource(const char* name);
        virtual int getResourceCount() const;
        virtual const char* getName() const;
        virtual void setName(const char* name);
        virtual void* getResourceByIndex(int index);
        virtual void clearResources();
        virtual hkReferencedObject* getParent() const;
        virtual void setParent(hkMemoryResourceContainer* parent);

        virtual hkMemoryResourceContainer* findChild(const char* name, int flags);

        hkMemoryResourceContainer* createContainer(const char* name);

        struct ChildList
        {
            hkRefPtr<hkMemoryResourceContainer>* m_data;
            int m_size;
            int m_capacityAndFlags;
        };

    protected:
        const char* m_name;                     // 0x10
        hkMemoryResourceContainer* m_parent;    // 0x18
        void* m_resource;                       // 0x20
        void* m_userData;                       // 0x28
        ChildList m_children;                   // 0x30
};

static __forceinline void appendChild(hkMemoryResourceContainer::ChildList& list,
                                      const hkRefPtr<hkMemoryResourceContainer>& ref)
{
    if (list.m_size == (list.m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, &list, sizeof(hkRefPtr<hkMemoryResourceContainer>));

    hkRefPtr<hkMemoryResourceContainer>* slot = list.m_data + list.m_size;
    if (slot)
        new (slot) hkRefPtr<hkMemoryResourceContainer>(ref);
    ++list.m_size;
}

hkMemoryResourceContainer* hkMemoryResourceContainer::createContainer(const char* name)
{
    hkMemoryResourceContainer* existing = findChild(name, 0);
    if (existing)
        return existing;

    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* memory = router->heap().blockAlloc(sizeof(hkMemoryResourceContainer));
    hkMemoryResourceContainer* container =
        memory ? new (memory) hkMemoryResourceContainer(name) : 0;

    appendChild(m_children, container);

    container->m_parent = this;
    container->removeReference();
    return container;
}
}   // namespace ns_hkMemoryResourceContainer_createContainer

// @f4 0x141ef8cd0
namespace ns_hkMemoryResourceContainer_parentTo {
// hkResourceBase, hkResourceContainer, hkMemoryResourceContainer: // src: PDB 1.10.155
class hkResourceHandle;
class hkResourceMap;

class hkResourceBase : public hkReferencedObject {
public:
    enum Type {
        TYPE_RESOURCE,
        TYPE_CONTAINER
    };

    virtual Type getType() const = 0;
    virtual const char* getName(hkStringBuf& buffer) const = 0;
};

class hkMemoryResourceHandle : public hkResourceBase {};

class hkResourceContainer : public hkResourceBase {
public:
    virtual hkResourceHandle* createResource(const char* name, void* object, const hkClass* klass) = 0;
    virtual void destroyResource(hkResourceHandle* handle) = 0;
    virtual int getNumResources() = 0;
    virtual hkResourceHandle* findResourceByName(const char* resourceName, const hkClass* klass = 0, const hkResourceHandle* prevObject = 0) const = 0;
    virtual hkResourceContainer* getParent() = 0;
    virtual hkResourceContainer* createContainer(const char* name) = 0;
    virtual void destroyContainer(hkResourceContainer* container) = 0;
    virtual int getNumContainers() = 0;
    virtual hkResourceContainer* findContainerByName(const char* containerName, const hkResourceContainer* prevContainer = 0) const = 0;
    virtual hkResult parentTo(hkResourceContainer* newParent) = 0;
    virtual void tryToResolveLinks(hkResourceMap& resourceMap) = 0;
};

class hkMemoryResourceContainer : public hkResourceContainer {
public:
    virtual hkResult parentTo(hkResourceContainer* newParent);

protected:
    hkStringPtr m_name;
    hkMemoryResourceContainer* m_parent;
    hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator> m_resourceHandles;
    hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator> m_children;
};

// hkError::messageWarning is not yet bound in the shared symbol map.
extern int __cdecl hkError_messageWarning(int id, const char* description, const char* file, int line);

// src: PC_PDB_2019 0x141ef8cd0
hkResult hkMemoryResourceContainer::parentTo(hkResourceContainer* newParent)
{
    for (hkResourceContainer* parent = newParent; parent != 0; parent = parent->getParent()) {
        if (parent == this) {
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Cannot parent '" << m_name << "' to '"
                     << static_cast<hkMemoryResourceContainer*>(newParent)->m_name
                     << "' as this would create a circular dependency ";
                hkError_messageWarning(0xabba4554, assertBuf, "ResourceDatabase\\hkResourceHandle.cpp", 408);
            }
            return HK_FAILURE;
        }
    }

    addReference();
    int childIdx = m_parent->m_children.indexOf(this);
    m_parent->m_children.removeAtAndCopy(childIdx);

    hkMemoryResourceContainer* newParentMem = static_cast<hkMemoryResourceContainer*>(newParent);
    newParentMem->m_children.pushBack(this);
    m_parent = newParentMem;
    removeReference();

    return HK_SUCCESS;
}
}   // namespace ns_hkMemoryResourceContainer_parentTo

// @f4 0x141ef90c0
namespace ns_hkContainerResourceMap_ctor {
// src: PC_PDB_2019 0x141ef90c0
extern "C" void* hkContainerTempAllocator_s_alloc[];
extern "C" void* hkContainerHeapAllocator_s_alloc[];

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <typename K, typename V>
class hkCachedHashMap {
public:
    unsigned long long m_fields[3];
    hkCachedHashMap(K ops);
    void insert(unsigned long long key, unsigned long long val);
};

struct hkStringBuf;

class hkResourceHandle {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual const char* getName(hkStringBuf& buf) const = 0;
};

template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000) {}
    __forceinline ~hkArray() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

struct hkStringBuf {
    char* m_string;
    int m_length;
    int m_capacityAndFlags;
    char m_storage[128];

    hkStringBuf() {
        m_capacityAndFlags = (int)0x80000080;
        m_string = m_storage;
        m_length = 1;
        m_storage[0] = 0;
    }
    __forceinline ~hkStringBuf() {
        m_length = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerTempAllocator_s_alloc)->bufFree(
                m_string, m_capacityAndFlags & 0x3fffffff);
        }
    }
};

class hkResourceContainer {
public:
    void findAllResourceRecursively(hkArray<hkResourceHandle*, hkContainerHeapAllocator>& out);
};

class hkContainerResourceMap {
public:
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;

    hkContainerResourceMap(hkResourceContainer* container);
    virtual ~hkContainerResourceMap() {}
};

hkContainerResourceMap::hkContainerResourceMap(hkResourceContainer* container)
    : m_map(hkStringMapOperations()) {
    hkArray<hkResourceHandle*> handles;
    container->findAllResourceRecursively(handles);
    for (int i = 0; i < handles.m_size; ++i) {
        hkResourceHandle* h = handles.m_data[i];
        hkStringBuf buf;
        const char* name = h->getName(buf);
        m_map.insert((unsigned long long)name, (unsigned long long)h);
    }
}
}   // namespace ns_hkContainerResourceMap_ctor

// @f4 0x141ef9410
namespace ns_hkArrayUtil_destruct_hkMemoryResourceHandle_ExternalLink {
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

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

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

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

struct hkStringMapOperations
{
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
	~hkCachedHashMap();

	char m_pad[24];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

struct Elem
{
	hkStringPtr m_a;
	hkStringPtr m_b;

	~Elem() {}
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkMemoryResourceHandle_ExternalLink

// @f4 0x141ef99b0
namespace ns_hkArray_dtor_hkMemoryResourceHandle {
// src: PC_PDB_2019 0x141ef99b0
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

namespace hkMemoryResourceHandle
{
	struct ExternalLink
	{
	public:
		hkStringPtr m_name;
		hkStringPtr m_value;

		~ExternalLink() {}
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

// src: PC_PDB_2019 0x141ef99b0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141ef99b0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkMemoryResourceHandle::ExternalLink, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_dtor_hkMemoryResourceHandle

// @f4 0x141efa4b0
namespace ns_hkArrayBase_hkMemoryResourceHandle_ExternalLink_clearAndDeallocate {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

class hkStringPtr
{
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

struct hkMemoryResourceHandle
{
    struct ExternalLink
    {
        hkStringPtr m_memberName;
        hkStringPtr m_externalId;
    };
};

template <class T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

// src: PC_PDB_2019 0x141efa4b0
template <>
void hkArrayBase<hkMemoryResourceHandle::ExternalLink>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hkMemoryResourceHandle::ExternalLink* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~ExternalLink();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkMemoryResourceHandle::ExternalLink));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkMemoryResourceHandle_ExternalLink_clearAndDeallocate

// @f4 0x141efa9d0
namespace ns_hkArrayBase_hkMemoryResourceHandle_ExternalLink_clear {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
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
    // src: PC_PDB_2019 0x141efa9d0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkMemoryResourceHandle { struct ExternalLink
{
    hkStringPtr m_string00;
    hkStringPtr m_string08;
};
}

template void hkArrayBase<hkMemoryResourceHandle::ExternalLink>::clear();
}   // namespace ns_hkArrayBase_hkMemoryResourceHandle_ExternalLink_clear

// @f4 0x141efac00
namespace ns_hkArray_clearAndDeallocate_ExternalLink {
// src: PC_PDB_2019 0x141efac00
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

namespace hkMemoryResourceHandle
{
	struct ExternalLink
	{
	public:
		hkStringPtr m_name;
		hkStringPtr m_value;

		~ExternalLink() {}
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

// src: PC_PDB_2019 0x141efac00
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141efac00
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkMemoryResourceHandle::ExternalLink, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_ExternalLink
