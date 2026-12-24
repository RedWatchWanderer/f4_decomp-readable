// Functions of Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x1417e81b0
namespace ns_hkBinaryTagfileWriter_save {
typedef void (*Callback1V)(uint64_t);
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern void Writer_ctor(uint64_t, uint64_t, uint64_t, uint64_t);
extern void Writer_dtor(uint64_t);
extern void Writer_writeObjectTree(uint64_t, uint64_t, uint64_t);

uint32_t * hkBinaryTagfileWriter_save(uint64_t argument1,uint32_t *argument2,uint64_t argument3,int64_t *argument4, uint64_t argument5,uint64_t argument6)
{
  char *value1;
  uint8_t buffer10 [8];
  uint8_t bufferc8 [192];

  Writer_ctor((uint64_t)(bufferc8), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument6));
  Writer_writeObjectTree((uint64_t)(bufferc8), (uint64_t)(buffer10), (uint64_t)(argument3));
  ((Callback1V)(*(uint64_t *)(*argument4 + 0x30)))((uint64_t)(argument4));
  value1 = (char *)((Callback2R)(*(uint64_t *)(*argument4 + 0x20)))((uint64_t)(argument4), (uint64_t)(buffer10));
  *argument2 = (uint32_t)(*value1 == '\0');
  Writer_dtor((uint64_t)(bufferc8));
  return argument2;
}
}   // namespace ns_hkBinaryTagfileWriter_save

// @f4 0x1417e86a0
namespace ns_hkMap_ctor_int_hkBinaryTagfileWriter {
extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_reserve(void* self, const char* name, uint32_t length);

struct State
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State* hkMap_ctor_int_hkBinaryTagfileWriter(State* self, uint32_t length)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (length != 0)
        hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_reserve(self, &hkContainerHeapAllocator_s_alloc, length);

    return self;
}
}   // namespace ns_hkMap_ctor_int_hkBinaryTagfileWriter

// @f4 0x1417e86e0
namespace ns_hkMap_ctor_void_int_hkBinaryTagfileWriter {
void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_ctor(void*);

void* hkMap_ctor_void_int_hkBinaryTagfileWriter(void* apArg1)
{
    hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_ctor(apArg1);
    return apArg1;
}
}   // namespace ns_hkMap_ctor_void_int_hkBinaryTagfileWriter

// @f4 0x1417e8720
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_ctor {
void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_init(void*);

void* hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_ctor(void* apArg1)
{
    hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_init(apArg1);
    return apArg1;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_ctor

// @f4 0x1417e8a70
namespace ns_hkArray_hkDataObject_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e8a70)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkDataObject_hkContainerTempAllocator_dtor

// @f4 0x1417e8ad0
namespace ns_hkArray_Writer_ObjectDetails_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417e8ad0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_Writer_ObjectDetails_hkContainerTempAllocator_dtor

// @f4 0x1417e8b30
namespace ns_hkArray_Writer_TodoItem_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417e8b30)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_Writer_TodoItem_hkContainerTempAllocator_dtor

// @f4 0x1417e8cd0
namespace ns_Writer_MemberWriteFlags_dtor {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerTempAllocator_s_alloc;

struct ByteBuffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void Writer_MemberWriteFlags_dtor(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_Writer_MemberWriteFlags_dtor

// @f4 0x1417e8d30
namespace ns_Writer_dtor {
struct Allocator
{
    virtual void vf0() {}
    virtual void vf1() {}
    virtual void vf2() {}
    virtual void vf3() {}
    virtual void Free(void*, int) {}
};

extern "C" void* hkContainerTempAllocator_s_alloc;
extern "C" void* hkContainerHeapAllocator_s_alloc;
extern "C" void hkOArchive_dtor(void*);
extern "C" void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
extern "C" void Writer_ListenerCache_dtor(void*);
extern "C" void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clearAndDeallocate(void*, void*);

template <typename T>
struct hkArray
{
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    ~hkArray() throw()
    {
        size = 0;
        if (capacityAndFlags >= 0)
        {
            ((Allocator*)&hkContainerTempAllocator_s_alloc)->Free(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        data = 0;
        capacityAndFlags = (int32_t)0x80000000;
    }
};

struct Elem24
{
    uint8_t pad[0x18];
};

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x17];
    unsigned char m38;
    uint8_t pad39[0x1f];
    unsigned char m58;
    uint8_t pad59[0xf];
    hkArray<uint8_t> m68;
    hkArray<Elem24> m78;
    unsigned char m88;
};

void Writer_dtor(Object* apArg1)
{
    Writer_ListenerCache_dtor(&apArg1->m88);
    apArg1->m78.~hkArray();
    apArg1->m68.~hkArray();
    hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clearAndDeallocate(&apArg1->m58, &hkContainerHeapAllocator_s_alloc);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&apArg1->m38);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&apArg1->m20);
    hkOArchive_dtor(apArg1);
}
}   // namespace ns_Writer_dtor

// @f4 0x1417e8e00
namespace ns_hkMap_operator_new_hkBinaryTagfileWriter {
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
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

void* hkMap_operator_new_hkBinaryTagfileWriter()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMap_operator_new_hkBinaryTagfileWriter

// @f4 0x1417e8e40
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_operator_new {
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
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

void* hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_operator_new

// @f4 0x1417e8e80
namespace ns_hkDataObject_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkDataObject_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(8));
  return;
}
}   // namespace ns_hkDataObject_operator_new

// @f4 0x1417e8ec0
namespace ns_hkMap_operator_delete_hkBinaryTagfileWriter {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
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
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMap_operator_delete_hkBinaryTagfileWriter(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMap_operator_delete_hkBinaryTagfileWriter

// @f4 0x1417e8f10
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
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
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_operator_delete

// @f4 0x1417e8f50
namespace ns_hkDataObject_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkDataObject_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkDataObject_operator_delete

// @f4 0x1417e8f90
namespace ns_hkDataObject_operator_eq {
struct hkDataObject_Handle
{
    void* p0;
    void* p1;

};

inline bool operator==(const hkDataObject_Handle& a, const hkDataObject_Handle& b)
{
    return b.p0 == a.p0 && b.p1 == a.p1;
}

class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl();
    virtual hkDataObject_Handle getHandle() const = 0;
};

class hkDataObject
{
public:
    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }

    bool operator==(const hkDataObject& o);

    bool operator!=(const hkDataObject& o);

    hkDataObjectImpl* m_impl;
};

// src: PC_PDB_2019 0x1417e8f90
bool hkDataObject::operator==(const hkDataObject& o)
{
    hkDataObject_Handle h = getHandle();
    return o.getHandle() == h;
}
}   // namespace ns_hkDataObject_operator_eq

// @f4 0x1417e9040
namespace ns_hkDataObject_operator_ne {
struct hkDataObject_Handle
{
    void* p0;
    void* p1;

};

inline bool operator==(const hkDataObject_Handle& a, const hkDataObject_Handle& b)
{
    return b.p0 == a.p0 && b.p1 == a.p1;
}

class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl();
    virtual hkDataObject_Handle getHandle() const = 0;
};

class hkDataObject
{
public:
    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }

    bool operator==(const hkDataObject& o)
    {
        return getHandle() == o.getHandle();
    }

    bool operator!=(const hkDataObject& o);

    hkDataObjectImpl* m_impl;
};

// src: PC_PDB_2019 0x1417e9040
bool hkDataObject::operator!=(const hkDataObject& o)
{
    return !(o.getHandle() == getHandle());
}
}   // namespace ns_hkDataObject_operator_ne

// @f4 0x1417e9120
namespace ns_hkDataObject_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl() throw() {}

    void removeReference() throw()
    {
        m_refFlags--;
        if (--m_refCount == 0)
            delete this;
    }

    uint16_t m_refFlags;    // 0x08
    uint16_t pad0a;
    int m_refCount;         // 0x0c
};

class hkDataObject
{
public:
    ~hkDataObject() throw()
    {
        if (m_impl)
            m_impl->removeReference();
    }

    void operator delete(void* p, size_t nbytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
    }

    // src: PC_PDB_2019 0x1417e9120
    void* hkDataObject_scalar_deleting_dtor(uint32_t flags);

    hkDataObjectImpl* m_impl;   // 0x00
};

void* hkDataObject::hkDataObject_scalar_deleting_dtor(uint32_t flags)
{
    this->hkDataObject::~hkDataObject();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkDataObject_scalar_deleting_dtor

// @f4 0x1417e91d0
namespace ns_hkArrayBase_hkDataObject_clearAndDeallocate_hkBinaryTagfileWriter {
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

void hkArrayBase_hkDataObject_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_hkDataObject_clearAndDeallocate_hkBinaryTagfileWriter

// @f4 0x1417e9230
namespace ns_hkArrayBase_Writer_ObjectDetails_clearAndDeallocate {
// src: PC_PDB_2019 0x1417e9230

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_Writer_ObjectDetails_clearAndDeallocate

// @f4 0x1417e9280
namespace ns_hkArrayBase_Writer_TodoItem_clearAndDeallocate {
// src: PC_PDB_2019 0x1417e9280

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_Writer_TodoItem_clearAndDeallocate

// @f4 0x1417e92d0
namespace ns_hkArrayBase_hkDataObject_expandOne_hkBinaryTagfileWriter {
// src: PC_PDB_2019 0x1417e92d0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417e92d0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed>;
}   // namespace ns_hkArrayBase_hkDataObject_expandOne_hkBinaryTagfileWriter

// @f4 0x1417e9320
namespace ns_hkArrayBase_Writer_ObjectDetails_expandOne {
// src: PC_PDB_2019 0x1417e9320
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed
{
	char m_pad[24];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417e9320
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed>;
}   // namespace ns_hkArrayBase_Writer_ObjectDetails_expandOne

// @f4 0x1417e9370
namespace ns_hkArrayBase_Writer_TodoItem_expandOne {
// src: PC_PDB_2019 0x1417e9370
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed
{
	char m_pad[24];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417e9370
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed>;
}   // namespace ns_hkArrayBase_Writer_TodoItem_expandOne

// @f4 0x1417e93c0
namespace ns_hkArrayBase_Writer_ObjectDetails_reserve {
struct HashSlot_1417e1cc0;
struct HashTable_1417e1cc0;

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
void hkArrayUtil_reserve(HashSlot_1417e1cc0*,void*,HashTable_1417e1cc0*,int,int);

HashSlot* hkArrayBase_Writer_ObjectDetails_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1417e1cc0*)slot, key, (HashTable_1417e1cc0*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_Writer_ObjectDetails_reserve

// @f4 0x1417e9410
namespace ns_hkArrayBase_Writer_TodoItem_reserve {
struct HashSlot_1417e1cc0;
struct HashTable_1417e1cc0;

struct HashSlot_1417e9410
{
    uint32_t value;
};

struct HashTable_1417e9410
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1417e1cc0*, void*, HashTable_1417e1cc0*, int, int);

HashSlot_1417e9410* hkArrayBase_Writer_TodoItem_reserve(HashTable_1417e9410* table, HashSlot_1417e9410* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot_1417e1cc0*>(slot), key, reinterpret_cast<HashTable_1417e1cc0*>(table), capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_Writer_TodoItem_reserve

// @f4 0x1417e9e40
namespace ns_hkDataArray_Value_asObject {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int64_t * hkDataArray_Value_asObject(uint64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*argument1 + 0xa8)))((uint64_t)((int64_t *)*argument1), (uint64_t)(*(uint32_t *)(argument1 + 1)));
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace ns_hkDataArray_Value_asObject

// @f4 0x1417e9e70
namespace ns_hkDataObject_Value_asObject {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int64_t * hkDataObject_Value_asObject(uint64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*argument1 + 0x68)))((uint64_t)((int64_t *)*argument1), (uint64_t)(argument1[1]));
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace ns_hkDataObject_Value_asObject
