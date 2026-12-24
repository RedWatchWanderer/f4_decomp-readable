// Functions of Havok/common/base/container/commandstream/hkCommandStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x1417696d0
namespace ns_hkBlockStreamCommandWriter_ctor {
// src: PC_PDB_2019 0x1417696d0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkSecondaryCommandDispatcher
{
public:
    hkSecondaryCommandDispatcher() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkSecondaryCommandDispatcher();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct hkBlockStream_hkCommand_Writer
{
    hkBlockStream_hkCommand_Writer() : unk00(0) {}

    uint64_t unk00;   // 00
    uint8_t pad08[0x20];
};

class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
    hkBlockStreamCommandWriter();

    hkBlockStream_hkCommand_Writer m_writer;   // 10 hkBlockStream<hkCommand>::Writer
};

hkBlockStreamCommandWriter::hkBlockStreamCommandWriter()
    : m_writer()
{
}
}   // namespace ns_hkBlockStreamCommandWriter_ctor

// @f4 0x141769700
namespace ns_hkBlockStreamCommandWriter_exec {
struct Object;
struct hkBlockStreamCommandWriter;
struct Object3;
struct Object4;

struct Object
{
    unsigned short m0;
};

struct hkBlockStreamCommandWriter
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8;
    int m10;
    int m14;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Object3*, Object*);

void hkBlockStreamCommandWriter_exec(hkBlockStreamCommandWriter* apThis, Object* command)
{
    Object3* sub = (Object3*)&apThis->m10;
    void* value5;
    int value6;
    if (((int)(sub->m10 + (&command->m0)[0])) <= 0xfe0)
    {
        value5 = (uint8_t*)&sub->m8->m20 + (__int64)sub->m10;
        value6 = command->m0;
    }
    else
    {
        int value2 = command->m0;
        void* result = hkBlockStreamBase_Writer_allocateAndAccessNewBlock(sub, command);
        value5 = result;
        value6 = value2;
    }
    if ((value6 >> 2) > 0)
    {
        Object* cur = command;
        __int64 base = (uint8_t*)value5 - (uint8_t*)command;
        unsigned __int64 cur2 = (unsigned int)(value6 >> 2);
        do
        {
            (*(int*)((uint8_t*)cur + 4 + base + -0x4)) = (*(int*)&cur->m0);
            cur = (Object*)((uint8_t*)cur + 4);
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    sub->m10 += value6;
    ++sub->m14;
}
}   // namespace ns_hkBlockStreamCommandWriter_exec

// @f4 0x141769780
namespace ns_hkBlockStreamCommandWriter_append {
struct Object;
struct hkBlockStreamCommandWriter;
struct Object3;
struct Object4;

struct Object
{
    unsigned short m0;
};

struct hkBlockStreamCommandWriter
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8;
    int m10;
    int m14;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Object3*, Object*);

void hkBlockStreamCommandWriter_append(hkBlockStreamCommandWriter* apThis, Object* command)
{
    Object3* sub = (Object3*)&apThis->m10;
    void* value5;
    int value6;
    if (((int)(sub->m10 + (&command->m0)[0])) <= 0xfe0)
    {
        value5 = (uint8_t*)&sub->m8->m20 + (__int64)sub->m10;
        value6 = command->m0;
    }
    else
    {
        int value2 = command->m0;
        void* result = hkBlockStreamBase_Writer_allocateAndAccessNewBlock(sub, command);
        value5 = result;
        value6 = value2;
    }
    if ((value6 >> 2) > 0)
    {
        Object* cur = command;
        __int64 base = (uint8_t*)value5 - (uint8_t*)command;
        unsigned __int64 cur2 = (unsigned int)(value6 >> 2);
        do
        {
            (*(int*)((uint8_t*)cur + 4 + base + -0x4)) = (*(int*)&cur->m0);
            cur = (Object*)((uint8_t*)cur + 4);
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    sub->m10 += value6;
    ++sub->m14;
}
}   // namespace ns_hkBlockStreamCommandWriter_append

// @f4 0x141769950
namespace ns_hkPrimaryCommandDispatcher_registerDispatcher {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    // Takes the new reference, drops the old one.
    __forceinline LocalHkRefPtr& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// src: reasoned name (stores a reference-counted pointer at an index)
void SetHavokReference(LocalHkRefPtr* references, int index, hkReferencedObject* pointer)
{
    references[index] = pointer;
}
}   // namespace ns_hkPrimaryCommandDispatcher_registerDispatcher

// @f4 0x1417699f0
namespace ns_hkPrimaryCommandDispatcher_exec {
// src: reasoned; a message whose byte at +3 selects the handler
struct Message {
    unsigned char unk00[3];
    unsigned char kind;  // 03
};

class Handler {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void* Slot04(const Message* message);
};

struct Dispatcher {
    Handler* handlers[1];
};

// src: reasoned; passes the message to slot 4 of the handler its kind selects. Name unknown.
void* hkPrimaryCommandDispatcher_exec(const Dispatcher* dispatcher, const Message* message)
{
    return dispatcher->handlers[message->kind]->Slot04(message);
}
}   // namespace ns_hkPrimaryCommandDispatcher_exec

// @f4 0x141769a10
namespace ns_hkPrimaryCommandDispatcher_print {
// src: reasoned; a message whose byte at +3 selects the handler
struct Message {
    unsigned char unk00[3];
    unsigned char kind;  // 03
};

class Handler {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void* Slot04(const Message* message);
    virtual void* Slot05(const Message* message);
};

struct Dispatcher {
    Handler* handlers[1];
};

// src: reasoned; passes the message to slot 5 of the handler its kind selects. Name unknown.
void* hkPrimaryCommandDispatcher_print(const Dispatcher* dispatcher, const Message* message)
{
    return dispatcher->handlers[message->kind]->Slot05(message);
}
}   // namespace ns_hkPrimaryCommandDispatcher_print

// @f4 0x141769a20
namespace ns_ErrorCommandDispatcher_ctor {
struct Object
{
	void** pVtable;
	unsigned int u8;
};
extern void* ErrorCommandDispatcher_vftable[];

Object* ErrorCommandDispatcher_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = ErrorCommandDispatcher_vftable;
	return apThis;
}
}   // namespace ns_ErrorCommandDispatcher_ctor

// @f4 0x141769a40
namespace ns_hkBlockStream_Writer_ctor {
struct Pointer {
    void* ptr;
};

Pointer* hkBlockStream_Writer_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_hkBlockStream_Writer_ctor

// @f4 0x141769a50
namespace ns_ErrorCommandDispatcher_dtor {
struct LocalC {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char hkBaseObject_vftable;

void ErrorCommandDispatcher_dtor(LocalC* self)
{
    self->vptr = &hkBaseObject_vftable;
}
}   // namespace ns_ErrorCommandDispatcher_dtor

// @f4 0x141769a60
namespace ns_hkBlockStream_Writer_dtor {
// Does nothing (an empty override or callback).
void hkBlockStream_Writer_dtor()
{
}
}   // namespace ns_hkBlockStream_Writer_dtor

// @f4 0x141769a70
namespace ns_hkBlockStreamCommandWriter_dtor {
// src: RTTI
class hkBaseObject
{
public:
    hkBaseObject() {}
    virtual ~hkBaseObject();

    void hkBlockStreamCommandWriter_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void hkBaseObject::hkBlockStreamCommandWriter_dtor()
{
    this->hkBaseObject::hkBaseObject();
}
}   // namespace ns_hkBlockStreamCommandWriter_dtor

// @f4 0x141769a80
namespace ns_hkBlockStreamCommandWriter_operator_delete {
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
void hkBlockStreamCommandWriter_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkBlockStreamCommandWriter_operator_delete

// @f4 0x141769af0
namespace ns_ErrorCommandDispatcher_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI ErrorCommandDispatcher; REASONED destroys the object and conditionally releases its storage.
void* DeleteErrorCommandDispatcher(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 16 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_ErrorCommandDispatcher_scalar_deleting_dtor

// @f4 0x141769b50
namespace ns_hkBlockStreamCommandWriter_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkBlockStreamCommandWriter_scalar_deleting_dtor

// @f4 0x141769bb0
namespace ns_ErrorCommandDispatcher_exec {
class ErrorCommandDispatcher;

void ErrorCommandDispatcher_exec(ErrorCommandDispatcher*)
{
}
}   // namespace ns_ErrorCommandDispatcher_exec

// @f4 0x141769bc0
namespace ns_ErrorCommandDispatcher_print {
class ErrorCommandDispatcher;

void ErrorCommandDispatcher_print(ErrorCommandDispatcher*)
{
}
}   // namespace ns_ErrorCommandDispatcher_print

// @f4 0x141769bd0
namespace ns_hkBlockStream_Writer_reserve {
void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(void* buffer, int size);

struct Buffer {
    void* unk00;      // 00
    char* data;       // 08
    int used;         // 10
};

// src: reasoned; the next free spot in the inline 0xfe0-byte block, or hkBlockStreamBase_Writer_allocateAndAccessNewBlock when it would overflow. Name unknown.
void* hkBlockStream_Writer_reserve(Buffer* buffer, int size)
{
    long long used = buffer->used;
    if ((int)used + size <= 0xfe0) {
        return buffer->data + 0x20 + used;
    }
    return hkBlockStreamBase_Writer_allocateAndAccessNewBlock(buffer, size);
}
}   // namespace ns_hkBlockStream_Writer_reserve

// @f4 0x142ae1a40
namespace ns_init_g_errorDispatcher {
void atexit_g_errorDispatcher();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object g_errorDispatcher is statically initialised with the ErrorCommandDispatcher vtable)
// Registers the exit-time destructor of that ErrorCommandDispatcher object.
int RegisterExitDestructor_ErrorCommandDispatcher()
{
    return atexit_atonexit(atexit_g_errorDispatcher);
}
}   // namespace ns_init_g_errorDispatcher

// @f4 0x142bfca80
namespace ns_atexit_g_errorDispatcher {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char hkBaseObject_vftable;
extern void* g_errorDispatcher;

void atexit_g_errorDispatcher()
{
    g_errorDispatcher = &hkBaseObject_vftable;
}
}   // namespace ns_atexit_g_errorDispatcher
