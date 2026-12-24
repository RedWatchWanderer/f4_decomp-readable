// Functions of Havok/behavior/behavior/utils/hkbMessageLog in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f2b040
namespace ns_hkbMessageLog_ctor_void {
extern DWORD hkMemoryRouter_s_memoryRouter;

struct Object {
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

struct TlsData {
    uint8_t unk00[0x58];
    Object* allocator;
};

struct Result {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

Result* hkbMessageLog_ctor_void(Result* result)
{
    result->size = 0x7fffffff;

    TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* block = tls->allocator->unk08(0x10);

    if (block != 0) {
        Result* obj = (Result*)block;
        obj->data = 0;
        obj->size = 0;
        obj->capacity = 0x80000000;
        result->data = obj;
    } else {
        result->data = 0;
    }

    return result;
}
}   // namespace ns_hkbMessageLog_ctor_void

// @f4 0x141f2b0a0
namespace ns_hkbMessageLog_dtor {
extern void hkArray_hkStringPtr_hkContainerHeapAllocator_scalar_deleting_dtor(uint64_t, uint64_t);

void hkbMessageLog_dtor(int64_t *argument1)
{
  if (*argument1 == 0) {
    return;
  }
  hkArray_hkStringPtr_hkContainerHeapAllocator_scalar_deleting_dtor((uint64_t)(*argument1), (uint64_t)(1));
  return;
}
}   // namespace ns_hkbMessageLog_dtor

// @f4 0x141f2b0c0
namespace ns_hkbMessageLog_getNumMessages {
struct Node
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int value;
};
struct Record
{
    Node* target;
};
unsigned int hkbMessageLog_getNumMessages(const Record* record)
{
    return record->target->value;
}
}   // namespace ns_hkbMessageLog_getNumMessages

// @f4 0x141f2b0d0
namespace ns_hkbMessageLog_getMessage {
uint64_t hkbMessageLog_getMessage(uint64_t *argument1,int argument2)
{
  return *(uint64_t *)(*(int64_t *)*argument1 + (int64_t)argument2 * 8) & 0xfffffffffffffffe;
}
}   // namespace ns_hkbMessageLog_getMessage

// @f4 0x141f2b180
namespace ns_hkbMessageLog_clearMessages {
// hkbMessageLog_clearMessages: 74 bytes.
// src: PC_PDB_2019 0x141f2b180

extern void hkStringPtr_dtor(void*);

struct Array
{
    void* m_data;
    int m_size;
    int m_capacity;
};

struct Owner
{
    Array* m_messages;
    int m_maxMessages;
};

void hkbMessageLog_clearMessages(Owner* self)
{
    Array* a = self->m_messages;
    int i = a->m_size;
    void* base = a->m_data;
    while (--i >= 0)
    {
        void** p = (void**)base + i;
        hkStringPtr_dtor(p);
    }
    a->m_size = 0;
}
}   // namespace ns_hkbMessageLog_clearMessages

// @f4 0x141f2b1e0
namespace ns_hkArrayBase_hkStringPtr_operator_new {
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

void* hkArrayBase_hkStringPtr_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkArrayBase_hkStringPtr_operator_new

// @f4 0x141f2b210
namespace ns_hkArrayBase_hkStringPtr_operator_delete {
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

void hkArrayBase_hkStringPtr_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_hkStringPtr_operator_delete

// @f4 0x141f2b250
namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_scalar_deleting_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

class FreeSink {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk20(void* block, uint32_t size);
};

struct TlsBlock {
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
    FreeSink* sink;
};

struct PtrArray {
    void** data;
    uint32_t size;
    uint32_t capacity;
};

extern void* hkContainerHeapAllocator_s_alloc;
extern DWORD hkMemoryRouter_s_memoryRouter;

void hkStringPtr_dtor(void** slot);

void* hkArray_hkStringPtr_hkContainerHeapAllocator_scalar_deleting_dtor(PtrArray* array, int flags)
{
    void** items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index)
        hkStringPtr_dtor(&items[index]);

    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0) {
        Allocator* allocator = reinterpret_cast<Allocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->unk20(array->data, (capacity & 0x3fffffff) * 8);
    }
    array->data = 0;
    array->capacity = 0x80000000;

    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->sink->unk20(array, 0x10);
    }

    return array;
}
}   // namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_scalar_deleting_dtor
