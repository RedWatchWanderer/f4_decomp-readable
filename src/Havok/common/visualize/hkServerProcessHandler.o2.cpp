// Functions of Havok/common/visualize/hkServerProcessHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141a780c0
namespace ns_hkCommandRouter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot

class hkMemoryAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);   // 0x10
};

struct hkMemoryRouter
{
    char pad00[0x58];
    hkMemoryAllocator* heap;   // 0x58
};

// src: RTTI (vtable ??_7hkBaseObject@@6B@)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    static void operator delete(void* memory, size_t bytes)
    {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(memory);
        int size = object->memSizeAndFlags == 0xffff ? (int)bytes : object->memSizeAndFlags;
        static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->BlockFree(memory, size);
    }

    uint16_t referenceCount;    // 0x08
    uint16_t memSizeAndFlags;   // 0x0A
};

class hkMultiMap_dtor_hkMultiMap_
{
public:
    ~hkMultiMap_dtor_hkMultiMap_() throw();
    void* storage[2];
};

// src: PC_PDB_2019 0x141a780c0
class hkCommandRouter : public hkReferencedObject
{
public:
    void* hkCommandRouter_scalar_deleting_dtor(uint32_t flags);
    hkMultiMap_dtor_hkMultiMap_ m_commandMap;   // 0x10
    bool m_haveClientVersion;                // 0x20
};

void* hkCommandRouter::hkCommandRouter_scalar_deleting_dtor(uint32_t flags)
{
    m_commandMap.~hkMultiMap_dtor_hkMultiMap_();
    this->hkReferencedObject::~hkReferencedObject();
    if (flags & 1)
        operator delete(this, sizeof(hkCommandRouter));
    return this;
}
}   // namespace ns_hkCommandRouter_scalar_deleting_dtor

// @f4 0x141a78130
namespace ns_hkProcessHandler_scalar_deleting_dtor {
void operator_delete_void(void *object);

extern void *hkProcessHandler_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *hkProcessHandler_scalar_deleting_dtor(UnkObject *object, unsigned char flags)
{
    object->vftable = &hkProcessHandler_vftable;
    if (flags & 1)
        operator_delete_void(object);
    return object;
}
}   // namespace ns_hkProcessHandler_scalar_deleting_dtor

// @f4 0x141a78160
namespace ns_hkServerProcessHandler_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141a78160
// Tears the server process handler down, then gives its block back to the heap allocator
// owned by the thread's memory router.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);              // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);   // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

class hkServerProcessHandler;

void* hkServerProcessHandler_scalar_deleting_dtor(hkServerProcessHandler* self, unsigned int flags);

class hkServerProcessHandler
{
    friend void* hkServerProcessHandler_scalar_deleting_dtor(hkServerProcessHandler* self, unsigned int flags);

public:
    // The reference count and, above it, the size the object was allocated with.
    unsigned short m_refCount;   // +0x08
    unsigned short m_memSize;    // +0x0a

    virtual ~hkServerProcessHandler();

protected:
    char m_baseTail[0x84];
};

void* hkServerProcessHandler_scalar_deleting_dtor(hkServerProcessHandler* self, unsigned int flags)
{
    self->hkServerProcessHandler::~hkServerProcessHandler();
    if (flags & 1)
    {
        unsigned int numBytes = sizeof(hkServerProcessHandler);
        unsigned short recorded = self->m_memSize;
        if (recorded != 0xFFFF)
            numBytes = recorded;
        hkMemoryRouter::getInstance().heap().blockFree(self, numBytes);
    }
    return self;
}
}   // namespace ns_hkServerProcessHandler_scalar_deleting_dtor

// @f4 0x141a781c0
namespace ns_hkArrayBase_hkProcess_pushBack {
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

class hkProcess;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141a781c0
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

template void hkArrayBase<hkProcess*>::_pushBack(hkMemoryAllocator& alloc, hkProcess* const& t);
}   // namespace ns_hkArrayBase_hkProcess_pushBack

// @f4 0x141a78240
namespace ns_hkArrayBase_hkProcessContext_copyFromArray {
// src: PC_PDB_2019 0x141a78240

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase* target(hkArrayBase* self, hkMemoryAllocator& alloc, const hkArrayBase& other) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < other.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = other.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = other.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = other.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace ns_hkArrayBase_hkProcessContext_copyFromArray

// @f4 0x141a78300
namespace ns_hkServerProcessHandler_getProcessId {
extern void* hkSingleton_hkProcessFactory_s_instance;
void hkProcessFactory_getProcessId(void*);

void hkServerProcessHandler_getProcessId()
{
    hkProcessFactory_getProcessId(hkSingleton_hkProcessFactory_s_instance);
}
}   // namespace ns_hkServerProcessHandler_getProcessId

// @f4 0x141a78310
namespace ns_hkServerProcessHandler_getProcessName {
extern void* hkSingleton_hkProcessFactory_s_instance;
void hkProcessFactory_getProcessName(void*);

void hkServerProcessHandler_getProcessName()
{
    hkProcessFactory_getProcessName(hkSingleton_hkProcessFactory_s_instance);
}
}   // namespace ns_hkServerProcessHandler_getProcessName

// @f4 0x141a78320
namespace ns_hkServerProcessHandler_getProcessTag {
extern int hkServerProcessHandler_m_tag;

class hkServerProcessHandler {
public:
    virtual int getProcessTag();
};

// src: PC_PDB_2019 0x141a78320
int hkServerProcessHandler::getProcessTag() {
    return hkServerProcessHandler_m_tag;
}
}   // namespace ns_hkServerProcessHandler_getProcessTag

// @f4 0x141a78330
namespace ns_hkArray_hkProcess_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkProcess_hkContainerHeapAllocator_pushBack
