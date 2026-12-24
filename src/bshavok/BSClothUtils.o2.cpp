// Functions of bshavok/BSClothUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x141db2150
namespace ns_hclTransformSetUsage_TransformTracker_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

struct Arrays
{
    hkArray<int> a;     // 0x00
    int pad10[2];
    hkArray<int> b;     // 0x18
    int pad28[2];
    hkArray<int> c;     // 0x30

    void hclTransformSetUsage_TransformTracker_dtor();
};

void Arrays::hclTransformSetUsage_TransformTracker_dtor()
{
    c.clearAndDeallocate();
    b.clearAndDeallocate();
    a.clearAndDeallocate();
}
}   // namespace ns_hclTransformSetUsage_TransformTracker_dtor

// @f4 0x141db22b0
namespace ns_hclTransformSetUsage_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(T* p, int numElem) { bufFree(p, numElem * int(sizeof(T))); }
};

// The heap allocator behind hkContainerHeapAllocator (unnamed in the symbol map).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

namespace hkArrayUtil {
template <typename T>
inline void destruct(T* t, int n)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~T();
}
}

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<T>(m_data, getCapacity());
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    __forceinline ~hkArray()
    {
        hkArrayUtil::destruct(this->m_data, this->m_size);
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

// Which transforms of a transform set a cloth instance reads or writes.
class hclTransformSetUsage {
public:
    // The per-component record of the transforms touched.
    struct TransformTracker {
        ~TransformTracker();
        char m_data[0x48];
    };

    ~hclTransformSetUsage();

    uint8_t m_perComponentFlags[2];
    hkArray<TransformTracker, hkContainerHeapAllocator> m_perComponentTransformTrackers;
};

// src: PC_PDB_2019 0x141db22b0
hclTransformSetUsage::~hclTransformSetUsage()
{
}
}   // namespace ns_hclTransformSetUsage_dtor

// @f4 0x141db2340
namespace ns_hclBuffer_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclBuffer_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclBuffer_operator_new

// @f4 0x141db2370
namespace ns_hclTransformSet_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclTransformSet_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclTransformSet_operator_new

// @f4 0x141db23a0
namespace ns_hclTransformSetUsage_TransformTracker_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: Havok SDK naming (reasoned from the slot this code calls)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};

// The slot of the calling thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The per-thread set of allocators.
struct hkMemoryRouter {
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* heap;
};

// Returns a 0x48-byte block to the calling thread's heap; a null pointer is ignored.
void hclTransformSetUsage_TransformTracker_operator_delete(void* block)
{
    if (block) {
        hkMemoryRouter::getInstance().heap->blockFree(block, 0x48);
    }
}
}   // namespace ns_hclTransformSetUsage_TransformTracker_operator_delete

// @f4 0x141db23e0
namespace ns_hclBuffer_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclBuffer_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclBuffer_operator_delete

// @f4 0x141db2430
namespace ns_hclInstantiationUtil_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclInstantiationUtil_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclInstantiationUtil_operator_delete

// @f4 0x141db2480
namespace ns_hclTransformSet_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclTransformSet_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclTransformSet_operator_delete

// @f4 0x141db2620
namespace ns_hkBitFieldBase_operator_assign {
void hkBitFieldStorage_operator_assign_hkBitFieldStorage_hkArray_u_int_hkContainerHeapAllocator(void* apThis);

void* hkBitFieldBase_operator_assign(void* apThis)
{
	hkBitFieldStorage_operator_assign_hkBitFieldStorage_hkArray_u_int_hkContainerHeapAllocator(apThis);
	return apThis;
}
}   // namespace ns_hkBitFieldBase_operator_assign

// @f4 0x141db2640
namespace ns_hkBitFieldStorage_operator_assign_hkBitFieldStorage_hkArray_u_int_hkContainerHeapAllocator {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int* size);
    virtual void unk20(void* block, uint32_t size);
};

struct Object {
    uint32_t* data;
    int32_t size;
    int32_t capacity;
    uint32_t unk10;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline Allocator* GlobalAllocator()
{
    return reinterpret_cast<Allocator*>(hkContainerHeapAllocator_s_alloc);
}

Object* hkBitFieldStorage_operator_assign_hkBitFieldStorage_hkArray_u_int_hkContainerHeapAllocator(Object* dest, Object* source)
{
    int32_t capacity = dest->capacity;
    int32_t available = capacity & 0x3fffffff;

    if (available < source->size) {
        if (capacity >= 0)
            GlobalAllocator()->unk20(dest->data, (uint32_t)(available * 4));
        int bytes = source->size * 4;
        dest->data = (uint32_t*)GlobalAllocator()->unk18(&bytes);
        dest->capacity = bytes / 4;
    }

    int32_t count = source->size;
    uint32_t* destData = dest->data;
    dest->size = count;
    uint32_t* sourceData = source->data;

    for (int32_t i = 0; i < count; ++i)
        destData[i] = sourceData[i];

    dest->unk10 = source->unk10;
    return dest;
}
}   // namespace ns_hkBitFieldStorage_operator_assign_hkBitFieldStorage_hkArray_u_int_hkContainerHeapAllocator

// @f4 0x141db2700
namespace ns_hclTransformSetUsage_TransformTracker_operator_assign {
void hkBitFieldStorage_operator_assign_hkBitFieldStorage_hkArray_u_int_hkContainerHeapAllocator(void* target, const void* source);

// Copies the three 0x18-byte parts of the source into the target (hkBitFieldStorage_operator_assign_hkBitFieldStorage_hkArray_u_int_hkContainerHeapAllocator each); returns the target.
char* hclTransformSetUsage_TransformTracker_operator_assign(char* target, const char* source)
{
    hkBitFieldStorage_operator_assign_hkBitFieldStorage_hkArray_u_int_hkContainerHeapAllocator(target, source);
    hkBitFieldStorage_operator_assign_hkBitFieldStorage_hkArray_u_int_hkContainerHeapAllocator(target + 0x18, source + 0x18);
    hkBitFieldStorage_operator_assign_hkBitFieldStorage_hkArray_u_int_hkContainerHeapAllocator(target + 0x30, source + 0x30);
    return target;
}
}   // namespace ns_hclTransformSetUsage_TransformTracker_operator_assign

// @f4 0x141db28a0
namespace ns_hkBitField_operator_assign {
struct ChainedObject
{
    ChainedObject* hkBitField_operator_assign();
};

void hkBitFieldStorage_operator_assign_hkBitFieldStorage_hkArray_u_int_hkContainerHeapAllocator(ChainedObject* object);

// Runs the setup step and returns the object for chaining.
ChainedObject* ChainedObject::hkBitField_operator_assign()
{
    hkBitFieldStorage_operator_assign_hkBitFieldStorage_hkArray_u_int_hkContainerHeapAllocator(this);
    return this;
}
}   // namespace ns_hkBitField_operator_assign

// @f4 0x141db29a0
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_fbc51225_operator_call {
struct StringHolder
{
    char* text;
};

struct NameRef
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Matcher
{
    void* unk00;
    char* text;
};

struct Target
{
    void** slot;
};

int hkStringPtr_getLength(void* stringBase);

bool BSTSetBase_SetForEachConstShimFunctor_lambda_fbc51225_operator_call(Matcher** matcher, NameRef** source)
{
    Matcher* self = *matcher;
    NameRef* name = *source;
    char* text = (char*)(name->unk10 & 0xfffffffffffffffe);
    int length = hkStringPtr_getLength(&name->unk10);
    if (strncmp(self->text, text, length) == 0)
    {
        *(void**)self->unk00 = name;
    }
    return *(void**)self->unk00 == 0;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_fbc51225_operator_call

// @f4 0x141db2a20
namespace ns_BSClothUtils_BSInstantiationUtil_scalar_deleting_dtor {
struct Object;
struct Result1;
class Type2_58;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
	char pad0c[0x1c];
	Member28_Object k28;
};

struct Result1
{
	char pad00[0x58];
	Type2_58* p58;
};

class Type2_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(Object*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern void* hkBaseObject_vftable[];
void BSTObjectArena_dtor_BSClothExtraData(void*);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* BSClothUtils_BSInstantiationUtil_scalar_deleting_dtor(Object* apThis, unsigned int auiArg1)
{
	BSTObjectArena_dtor_BSClothExtraData(&apThis->k28);
	apThis->pVtable = hkBaseObject_vftable;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x68;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace ns_BSClothUtils_BSInstantiationUtil_scalar_deleting_dtor

// @f4 0x141db2a90
namespace ns_BSClothUtils_BSTransformSet_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void BSClothUtils_BSTransformSet_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* BSClothUtils_BSTransformSet_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    BSClothUtils_BSTransformSet_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x1c0);
    }
    return self;
}
}   // namespace ns_BSClothUtils_BSTransformSet_scalar_deleting_dtor

// @f4 0x141db2af0
namespace ns_BSClothUtils_BSTriShapeBuffer_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void BSClothUtils_BSTriShapeBuffer_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* BSClothUtils_BSTriShapeBuffer_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    BSClothUtils_BSTriShapeBuffer_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x140);
    }
    return self;
}
}   // namespace ns_BSClothUtils_BSTriShapeBuffer_scalar_deleting_dtor

// @f4 0x141db2b50
namespace ns_hclTransformSetUsage_TransformTracker_scalar_deleting_dtor {
struct Result1;
class Type1_58;

struct Result1
{
	char pad00[0x58];
	Type1_58* p58;
};

class Type1_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
void hclTransformSetUsage_TransformTracker_dtor();
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

unsigned __int64 hclTransformSetUsage_TransformTracker_scalar_deleting_dtor(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	hclTransformSetUsage_TransformTracker_dtor();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	if (auiArg0)
	{
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->V2(auiArg0, 0x48);
	}
	}
	return auiArg0;
}
}   // namespace ns_hclTransformSetUsage_TransformTracker_scalar_deleting_dtor

// @f4 0x141db2ba0
namespace ns_hclInstantiationUtil_scalar_deleting_dtor {
struct Object;
struct Result0;
class Type2_58;

struct Object
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
};

struct Result0
{
	char pad00[0x58];
	Type2_58* p58;
};

class Type2_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(Object*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern void* hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* hclInstantiationUtil_scalar_deleting_dtor(Object* apThis, unsigned char auiArg1)
{
	apThis->pVtable = hkBaseObject_vftable;
	if (((unsigned char)auiArg1 & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x20;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result0* r0 = (Result0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r0->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace ns_hclInstantiationUtil_scalar_deleting_dtor

// @f4 0x141db2c00
namespace ns_hclTransformSet_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hclTransformSet_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* hclTransformSet_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hclTransformSet_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x30);
    }
    return self;
}
}   // namespace ns_hclTransformSet_scalar_deleting_dtor

// @f4 0x141db2c60
namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(value));
    new (array->elements + index) void*(value);
    return index;
}
}   // namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_Add

// @f4 0x141db2cc0
namespace ns_BSTArray_Add_BSClothUtils_BSTransformSet_DeformationBone {
namespace BSClothUtils
{
class BSTransformSet
{
public:
    struct DeformationBone
    {
        hkQsTransformf PreviousStepTransform;
        unsigned int uiBoneIndex;
        DeformationBone(DeformationBone&& other) : PreviousStepTransform(other.PreviousStepTransform), uiBoneIndex(other.uiBoneIndex) {}
    };
};
}
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& amValue);
};
// src: PC_PDB_2019 0x141db2cc0
template<>
unsigned int BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>::Add(BSClothUtils::BSTransformSet::DeformationBone&& amValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    const unsigned int index = AddUninitialized(allocator, capacity, sizeof(BSClothUtils::BSTransformSet::DeformationBone));
    new (static_cast<BSClothUtils::BSTransformSet::DeformationBone*>(data) + index)
        BSClothUtils::BSTransformSet::DeformationBone(static_cast<BSClothUtils::BSTransformSet::DeformationBone&&>(amValue));
    return index;
}
}   // namespace ns_BSTArray_Add_BSClothUtils_BSTransformSet_DeformationBone

// @f4 0x141db2d30
namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_AddUninitialized {
struct Array : public BSScrapArrayAllocator, public BSTArrayBase {
};

// Adds one uninitialised 8-byte item to a scrap-heap array; returns its index.
uint32_t BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_AddUninitialized(Array* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 8);
}
}   // namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_AddUninitialized

// @f4 0x141db2d70
namespace ns_BSTArray_AddUninitialized_BSClothUtils {
struct BSClothUtils_BSTransformSet_DeformationBone;  // BSClothUtils::BSTransformSet::DeformationBone

// BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>
struct BSClothUtils_BSTransformSet_DeformationBoneArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSClothUtils_BSTransformSet_DeformationBoneArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(BSClothUtils::BSTransformSet::DeformationBone) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSClothUtils

// @f4 0x141db2db0
namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_AddUninitialized {
struct NiPoint3A;  // NiPoint3A

// BSTArray<NiPoint3A, BSTArrayHeapAllocator>
struct NiPoint3AArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPoint3AArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(NiPoint3A) */);
}
}   // namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141db2df0
namespace ns_BSTObjectArena_Allocate_BSClothUtils {
uint64_t BSTObjectArena_Reserve_BSClothUtils();
uint64_t BSTArrayBase_ctor(uint64_t);

uint64_t BSTObjectArena_Allocate_BSClothUtils()
{
    const uint64_t callResult1 = BSTObjectArena_Reserve_BSClothUtils();
    if (!(callResult1 == 0)) {
        *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x10) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x18) = 0;
        BSTArrayBase_ctor(callResult1 + 0x20);
        return callResult1;
    }
    return callResult1;
}
}   // namespace ns_BSTObjectArena_Allocate_BSClothUtils

// @f4 0x141db2e30
namespace ns_BSTArray_Clear_BSClothUtils {
struct BSClothUtils_BSTransformSet_DeformationBone;  // BSClothUtils::BSTransformSet::DeformationBone

// BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>
struct BSClothUtils_BSTransformSet_DeformationBoneArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSClothUtils_BSTransformSet_DeformationBoneArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSClothUtils

// @f4 0x141db2e60
namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_Clear {
struct NiPoint3A;  // NiPoint3A

// BSTArray<NiPoint3A, BSTArrayHeapAllocator>
struct NiPoint3AArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiPoint3AArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_Clear

// @f4 0x141db2ee0
namespace ns_BSTArray_InitialReserve_BSClothUtils {
// BSTArray_InitialReserve_BSClothUtils: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 64-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_BSClothUtils(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_InitialReserve_BSClothUtils(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 64);
}
}   // namespace ns_BSTArray_InitialReserve_BSClothUtils

// @f4 0x141db2f70
namespace ns_BSTObjectArena_Reserve_BSClothUtils {
struct Pool;

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, unsigned int size);

struct Block
{
    unsigned char data[0x500];
    Block* next;
};

struct Pool
{
    unsigned char pad_0[0x10];
    Block** tail;
    Block* current;
    Block* recycled;
    unsigned char* cursor;
    Block* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc(Pool* pool)
{
    Block* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x500)
    {
        Block* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x508);
        }
        if (fresh != 0)
        {
            Block** link = &fresh->next;
            *link = 0;
            Block** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x28;
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_BSClothUtils
