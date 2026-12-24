// Functions of Havok/common/serialize/util/xml/hkXmlParser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include "BSTArray.h"
#include <new>

// @f4 0x141945070
namespace ns_eatComment {
// Stand-in for Havok's hkBufferedStreamReader (vtable 0x142dc3388; no shared header declares it yet): the four
// hkReferencedObject slots, then isOk (+0x20, returns hkBool), read (+0x28), skip (+0x30) and peek (+0x38);
// isSeekTellSupported, seek and tell follow at +0x40..+0x50 and are not needed here.
// peek() fills buf without consuming it; skip() consumes.
class hkBufferedStreamReader : public hkReferencedObject
{
public:
    virtual bool isOk() const;
    virtual int read(char* buf, int capacity);
    virtual void skip(int count);
    virtual int peek(char* buf, int capacity);
};

// src: PC_PDB_2019 0x141945070
void eatComment(char* buf, int bufSize, int bufCapacity, hkBufferedStreamReader* sb)
{
    const char endMarker[4] = "-->";   // Q14: a string initializer (not a brace list) selects the register assignment
    size_t comment = 0;
    int consumed = 0;
    while (true)
    {
        const int64_t length = bufSize;
        if (bufSize > 0)   // Q14: the guard around the loop keeps `current = buf` in the loop preheader
        {
            char* current = buf;
            do
            {
                char c = *current;
                if (c == endMarker[comment])
                {
                    ++comment;
                    if (endMarker[comment] == 0)
                        break;
                }
                else if (c != '-')
                {
                    comment = 0;
                }
                ++current;
                ++consumed;
            } while (current - buf < length);
        }
        if (consumed != bufSize)
        {
            sb->skip(consumed + 1);
            return;
        }
        sb->skip(bufSize);
        bufSize = sb->peek(buf, bufCapacity);
        if (bufSize == 0)
            return;
        // Q14: the reset at the end of the body (not at its top) keeps the loop exit as `je` out / `jmp` back,
        // without loop alignment padding
        consumed = 0;
    }
}
}   // namespace ns_eatComment

// @f4 0x141945150
namespace ns_hkArrayUtil_constructWithCopy_hkXmlParser_Attribute {
extern void hkStringPtr_ctor_hkStringPtr(uint64_t, uint64_t);

void hkArrayUtil_constructWithCopy_hkXmlParser_Attribute(int64_t argument1,uint32_t argument2,int64_t argument3)
{
  uint64_t value1;

  if (0 < (int)argument2) {
    value1 = (uint64_t)argument2;
    do {
      if (argument1 != 0) {
        hkStringPtr_ctor_hkStringPtr((uint64_t)(argument1), (uint64_t)(argument3));
        hkStringPtr_ctor_hkStringPtr((uint64_t)(argument1 + 8), (uint64_t)(argument3 + 8));
      }
      argument1 = argument1 + 0x10;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkXmlParser_Attribute

// @f4 0x1419451c0
namespace ns_hkArrayUtil_destruct_hkXmlParser_Attribute {
void hkStringPtr_dtor(void* entry);

struct Object {
    uint64_t unk00;
    uint64_t unk08;
};

void hkArrayUtil_destruct_hkXmlParser_Attribute(Object* entries, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        Object* entry = &entries[index];
        hkStringPtr_dtor(&entry->unk08);
        hkStringPtr_dtor(entry);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkXmlParser_Attribute

// @f4 0x141945330
namespace ns_hkXmlParser_Attribute_ctor_hkXmlParser_Attribute {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor_hkStringPtr(void*, void*);

void* hkXmlParser_Attribute_ctor_hkXmlParser_Attribute(Object2* apArg1, Object* apArg2)
{
    hkStringPtr_ctor_hkStringPtr(apArg1, apArg2);
    hkStringPtr_ctor_hkStringPtr(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace ns_hkXmlParser_Attribute_ctor_hkXmlParser_Attribute

// @f4 0x141945360
namespace ns_hkXmlParser_Attribute_ctor_void {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor_void(void*);

void* hkXmlParser_Attribute_ctor_void(Object* apArg1)
{
    hkStringPtr_ctor_void(apArg1);
    hkStringPtr_ctor_void(&apArg1->m8);
    return apArg1;
}
}   // namespace ns_hkXmlParser_Attribute_ctor_void

// @f4 0x141945380
namespace ns_hkXmlParser_Characters_ctor_char {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

extern unsigned char hkXmlParser_Characters_vftable[];
void hkStringPtr_ctor_char(void*);

void* hkXmlParser_Characters_ctor_char(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 3;
    apArg1->m0 = hkXmlParser_Characters_vftable;
    hkStringPtr_ctor_char(&apArg1->m18);
    return apArg1;
}
}   // namespace ns_hkXmlParser_Characters_ctor_char

// @f4 0x1419453c0
namespace ns_hkXmlParser_Characters_ctor_char_int {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

extern unsigned char hkXmlParser_Characters_vftable[];
void hkStringPtr_ctor_char_int(void*);

void* hkXmlParser_Characters_ctor_char_int(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 3;
    apArg1->m0 = hkXmlParser_Characters_vftable;
    hkStringPtr_ctor_char_int(&apArg1->m18);
    return apArg1;
}
}   // namespace ns_hkXmlParser_Characters_ctor_char_int

// @f4 0x141945400
namespace ns_hkXmlParser_EndElement_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

extern unsigned char hkXmlParser_EndElement_vftable[];
void hkStringPtr_ctor_char(void*);

void* hkXmlParser_EndElement_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 2;
    apArg1->m0 = hkXmlParser_EndElement_vftable;
    hkStringPtr_ctor_char(&apArg1->m18);
    return apArg1;
}
}   // namespace ns_hkXmlParser_EndElement_ctor

// @f4 0x1419454c0
namespace ns_hkXmlParser_StartElement_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
};

extern unsigned char hkXmlParser_StartElement_vftable[];
void hkStringPtr_ctor_char(void*);

void* hkXmlParser_StartElement_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 1;
    apArg1->m0 = hkXmlParser_StartElement_vftable;
    hkStringPtr_ctor_char(&apArg1->m18);
    apArg1->m2c = 0x80000000;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    return apArg1;
}
}   // namespace ns_hkXmlParser_StartElement_ctor

// @f4 0x141945510
namespace ns_hkArray_hkXmlParser_Node_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141945510)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkXmlParser_Node_hkContainerHeapAllocator_dtor

// @f4 0x141945620
namespace ns_hkRefPtr_hkXmlParser_Node_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkXmlParser_Node_dtor

// @f4 0x141945680
namespace ns_hkXmlParser_Attribute_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void hkXmlParser_Attribute_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
    hkStringPtr_dtor(apArg1);
}
}   // namespace ns_hkXmlParser_Attribute_dtor

// @f4 0x1419456a0
namespace ns_hkXmlParser_Characters_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
void hkStringPtr_dtor(void*);

void* hkXmlParser_Characters_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m18);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkXmlParser_Characters_dtor

// @f4 0x1419456d0
namespace ns_hkXmlParser_EndElement_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
void hkStringPtr_dtor(void*);

void* hkXmlParser_EndElement_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m18);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkXmlParser_EndElement_dtor

// @f4 0x141945700
namespace ns_hkTree_Node_dtor {
// src: PC_PDB_2019 0x141945700

class hkReferencedObject {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void DeleteThis();

    unsigned short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

class Node {
public:
    Node* m_firstChild;
    Node* m_nextSibling;
    Node* m_parent;
    hkReferencedObject* m_value;
};

void hkTree_Node_dtor(Node* self) {
    hkReferencedObject* object = self->m_value;
    if (object && object->m_memSizeAndFlags != 0) {
        unsigned int* refCount = reinterpret_cast<unsigned int*>(
            reinterpret_cast<char*>(object) + 8);
        unsigned int oldValue;
        unsigned int newValue;
        do {
            oldValue = *refCount;
            unsigned int difference = (oldValue - 1) ^ oldValue;
            newValue = (difference & 0xffff) ^ oldValue;
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(refCount),
                     static_cast<long>(newValue), static_cast<long>(oldValue)) !=
                 static_cast<long>(oldValue));
        if (static_cast<unsigned short>(newValue) == 0)
            object->DeleteThis();
    }
    self->m_value = 0;
}
}   // namespace ns_hkTree_Node_dtor

// @f4 0x141945780
namespace ns_hkXmlParser_StartElement_dtor {
struct Object;
struct Object2;

void hkStringPtr_dtor(void*);

struct Attribute
{
    uint64_t m0; // +0x0
    uint64_t m8; // +0x8

    ~Attribute()
    {
        hkStringPtr_dtor((uint8_t*)this + 8);
        hkStringPtr_dtor(this);
    }
};

struct Object
{
    void* __restrict m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[7];
    hkArray<Attribute, hkContainerHeapAllocator> attributes; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
void hkStringPtr_dtor(void*);

void* hkXmlParser_StartElement_dtor(Object* apArg1)
{
    apArg1->attributes.clearAndDeallocate();
    hkStringPtr_dtor(&apArg1->m18);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkXmlParser_StartElement_dtor

// @f4 0x141945820
namespace ns_hkXmlParser_Characters_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkXmlParser_Characters_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkXmlParser_Characters_operator_new

// @f4 0x141945850
namespace ns_hkXmlParser_EndElement_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkXmlParser_EndElement_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkXmlParser_EndElement_operator_new

// @f4 0x141945880
namespace ns_hkTree_Node_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkTree_Node_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace ns_hkTree_Node_operator_new

// @f4 0x1419458b0
namespace ns_hkXmlParser_StartElement_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkXmlParser_StartElement_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkXmlParser_StartElement_operator_new

// @f4 0x1419458e0
namespace ns_hkXmlParser_Attribute_operator_delete {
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

void hkXmlParser_Attribute_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkXmlParser_Attribute_operator_delete

// @f4 0x141945920
namespace ns_hkXmlParser_Characters_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
};

class hkXmlParser {
public:
    class Characters : public hkReferencedObject {
    public:
        static void operator delete(void* p, size_t nbytes);
    };
};

// src: PC_PDB_2019 0x141945920
void hkXmlParser::Characters::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(b->m_memSizeAndFlags == 0xffff ? nbytes : b->m_memSizeAndFlags));
}
}   // namespace ns_hkXmlParser_Characters_operator_delete

// @f4 0x141945970
namespace ns_hkXmlParser_EndElement_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkXmlParser_EndElement_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkXmlParser_EndElement_operator_delete

// @f4 0x1419459c0
namespace ns_hkTree_Node_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkTree_Node_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace ns_hkTree_Node_operator_delete

// @f4 0x141945a00
namespace ns_hkXmlParser_Node_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkXmlParser_Node_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkXmlParser_Node_operator_delete

// @f4 0x141945a50
namespace ns_hkXmlParser_StartElement_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkXmlParser_StartElement_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkXmlParser_StartElement_operator_delete

// @f4 0x141945aa0
namespace ns_hkXmlParser_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkXmlParser_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkXmlParser_operator_delete

// @f4 0x141945b30
namespace ns_hkXmlParser_Attribute_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkStringPtr_dtor(void* object);

struct ThreadContext
{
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
    void* allocator;
};

struct AllocatorDispatch
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t flags);
};

void* hkXmlParser_Attribute_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkStringPtr_dtor((char*)object + 8);
    hkStringPtr_dtor(object);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadContext* context = (ThreadContext*)tls;
        AllocatorDispatch* dispatch = (AllocatorDispatch*)context->allocator;
        void** vtable = *(void***)dispatch;
        ((void (*)(void*, void*, uint32_t))vtable[2])(dispatch, object, 0x10);
    }

    return object;
}
}   // namespace ns_hkXmlParser_Attribute_scalar_deleting_dtor

// @f4 0x141945b90
namespace ns_hkXmlParser_Characters_scalar_deleting_dtor {
void hkStringPtr_dtor(void* self);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern char hkBaseObject_vftable;

struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t size);
};

struct TlsBlock {
    char pad00[0x58];
    Allocator* allocator;
};

struct Object {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

Object* hkXmlParser_Characters_scalar_deleting_dtor(Object* self, int flags)
{
    hkStringPtr_dtor((char*)self + 0x18);
    self->vtable = &hkBaseObject_vftable;

    if (flags & 1)
    {
        uint32_t size = 0x20;
        if (self->memSize != 0xffff)
            size = self->memSize;

        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = tls->allocator;
        allocator->unk10(self, size);
    }

    return self;
}
}   // namespace ns_hkXmlParser_Characters_scalar_deleting_dtor

// @f4 0x141945c00
namespace ns_hkXmlParser_EndElement_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkXmlParserEndElement;
struct hkMemoryRouter;
struct hkMemoryAllocator;

struct hkXmlParserEndElement
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short m_memSize; // +0xa, upper half of m_memSizeAndRefCount
    uint8_t padc[0xc];
    unsigned char m18; // +0x18
};

struct hkMemoryRouter
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void* blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
void* hkStringPtr_dtor(void*, int);
extern "C" __declspec(dllimport) hkMemoryRouter* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x141945c00 (hkXmlParser::EndElement vector deleting destructor)
void* hkXmlParserEndElement_VectorDeletingDestructor(hkXmlParserEndElement* self, int flags)
{
    hkStringPtr_dtor(&self->m18, flags);
    self->m0 = hkBaseObject_vftable;
    int value5 = flags;
    if ((flags & 1) != 0)
    {
        int value2 = 0x20;
        if (self->m_memSize != 0xffff)
        {
            value2 = self->m_memSize;
        }
        hkMemoryRouter* result2 = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m_heap->blockFree(self, value2);
        value5 = value2;
    }
    return self;
}
}   // namespace ns_hkXmlParser_EndElement_scalar_deleting_dtor

// @f4 0x141945c70
namespace ns_hkTree_Node_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};


extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* hkTree_Node_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m18 = 0;
    if ((apArg2 & 1) != 0)
    {
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(apArg1, 0x20);
    }
    return apArg1;
}
}   // namespace ns_hkTree_Node_scalar_deleting_dtor

// @f4 0x141945d00
namespace ns_hkXmlParser_Node_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkXmlParser_Node_scalar_deleting_dtor

// @f4 0x141945d60
namespace ns_hkXmlParser_StartElement_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkXmlParser_StartElement_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkXmlParser_StartElement_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkXmlParser_StartElement_scalar_deleting_dtor

// @f4 0x141945dc0
namespace ns_hkXmlParser_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkXmlParser_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkXmlParser_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkXmlParser_scalar_deleting_dtor

// @f4 0x141945e20
namespace ns_hkArrayBase_hkXmlParser_Node_clearAndDeallocate {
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

void hkArrayBase_hkXmlParser_Node_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_hkXmlParser_Node_clearAndDeallocate

// @f4 0x141945f10
namespace ns_hkArrayBase_hkXmlParser_Node_pushBack {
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

namespace hkXmlParser { struct Node; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141945f10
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

template void hkArrayBase<hkXmlParser::Node*>::_pushBack(hkMemoryAllocator& alloc, hkXmlParser::Node* const& t);
}   // namespace ns_hkArrayBase_hkXmlParser_Node_pushBack

// @f4 0x141945f60
namespace ns_hkArrayBase_hkXmlParser_Attribute_pushBack {
struct PointerArray;

struct PairEntry
{
    uint64_t unk00;
    uint64_t unk08;
};

struct PairEntryArray
{
    PairEntry* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,PointerArray*,uint32_t);
void hkStringPtr_ctor_hkStringPtr(void* dest, const void* src);

void hkArrayBase_hkXmlParser_Attribute_pushBack(PairEntryArray* array, void* lock, const PairEntry* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (PointerArray*)array, 0x10);

    PairEntry* slot = array->data + array->size;
    if (slot != 0)
    {
        hkStringPtr_ctor_hkStringPtr(&slot->unk00, &entry->unk00);
        hkStringPtr_ctor_hkStringPtr(&slot->unk08, &entry->unk08);
    }

    array->size++;
}
}   // namespace ns_hkArrayBase_hkXmlParser_Attribute_pushBack

// @f4 0x141945fd0
namespace ns_hkTree_hkRefPtr_hkXmlParser_Node_appendChild {
// src: PC_PDB_2019 0x141945fd0
// hkTree<hkRefPtr<hkXmlParser::Node> >::appendChild -- named hkTree_hkRefPtr_hkXmlParser_Node_appendChild (Q9 flag accepted per pack.json)

namespace hkXmlParser
{
    struct Node : public hkReferencedObject
    {
    };
}

struct TreeListNode
{
    TreeListNode* m_firstChild;    // +0x00
    TreeListNode* m_nextSibling;   // +0x08
    TreeListNode* m_parent;        // +0x10
    hkRefPtr<hkXmlParser::Node> m_value; // +0x18

    TreeListNode(const hkRefPtr<hkXmlParser::Node>& value)
        : m_firstChild(0), m_nextSibling(0), m_parent(0), m_value(value)
    {
    }
};

struct TreeHolder
{
    TreeListNode* m_root;          // +0x00
};

extern "C" TreeListNode* hkTree_hkRefPtr_hkXmlParser_Node_appendChild(TreeHolder* self, TreeListNode* iter, const hkRefPtr<hkXmlParser::Node>& value)
{
    void* mem = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(TreeListNode));
    TreeListNode* n = ::new (mem) TreeListNode(value);
    n->m_parent = iter;

    if (iter)
    {
        TreeListNode* child = iter->m_firstChild;
        if (child)
        {
            TreeListNode* next = child->m_nextSibling;
            while (next)
            {
                child = next;
                next = child->m_nextSibling;
            }
            child->m_nextSibling = n;
        }
        else
        {
            iter->m_firstChild = n;
        }
    }
    else
    {
        TreeListNode* child = self->m_root;
        if (child)
        {
            TreeListNode* next = child->m_nextSibling;
            while (next)
            {
                child = next;
                next = child->m_nextSibling;
            }
            child->m_nextSibling = n;
        }
        else
        {
            self->m_root = n;
        }
    }
    return n;
}
}   // namespace ns_hkTree_hkRefPtr_hkXmlParser_Node_appendChild
