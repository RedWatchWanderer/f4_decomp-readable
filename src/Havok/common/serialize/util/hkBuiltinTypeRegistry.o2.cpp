// Functions of Havok/common/serialize/util/hkBuiltinTypeRegistry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x1415054a0
namespace ns_hkBuiltinTypeRegistry_addType {
class hkTypeInfo { public: const char* m_typeName; const char* m_scopedName; void* m_finish; void* m_cleanup; const void* m_vtable; unsigned long long m_size; };
class hkClass {
public:
    const char* getName() const;
    int getNumInterfaces() const;
};

class hkClassNameRegistry_x {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void registerClass(const hkClass* klass, const char* name);
};
class hkTypeInfoRegistry_x {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void addType(const hkTypeInfo* info);
};
class hkVtableClassRegistry_x {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void registerVtable(const void* vtable, const hkClass* klass);
};
extern hkClassNameRegistry_x* hkSingleton_hkDefaultClassNameRegistry_s_instance;
extern hkTypeInfoRegistry_x* hkSingleton_hkTypeInfoRegistry_s_instance;
extern hkVtableClassRegistry_x* hkSingleton_hkVtableClassRegistry_s_instance;

class hkBuiltinTypeRegistry {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void addType(const hkTypeInfo* info, const hkClass* klass);
};

// src: PC_PDB_2019 0x1415054a0
void hkBuiltinTypeRegistry::addType(const hkTypeInfo* info, const hkClass* klass)
{
    hkClassNameRegistry_x* names = hkSingleton_hkDefaultClassNameRegistry_s_instance;
    names->registerClass(klass, klass->getName());
    hkSingleton_hkTypeInfoRegistry_s_instance->addType(info);
    if (klass->getNumInterfaces() > 0)
        hkSingleton_hkVtableClassRegistry_s_instance->registerVtable(info->m_vtable, klass);
}
}   // namespace ns_hkBuiltinTypeRegistry_addType

// @f4 0x1415056d0
namespace ns_hkStringMap_hkClass_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x1415056d0
// hkStringMap<hkClass const*, hkContainerHeapAllocator>::hkStringMap
// Starts the map empty.

class hkClass;

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

// The hash table a string map is built on.
template <typename OPS, typename ALLOC>
struct hkCachedHashMap
{
public:
	hkCachedHashMap(OPS a_ops);
};

template <typename KEY, typename ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
public:
	hkStringMap();
};

template <typename KEY, typename ALLOC>
hkStringMap<KEY, ALLOC>::hkStringMap()
	: hkCachedHashMap<hkStringMapOperations, ALLOC>(hkStringMapOperations())
{
}

template class hkStringMap<hkClass const*, hkContainerHeapAllocator>;
}   // namespace ns_hkStringMap_hkClass_hkContainerHeapAllocator_ctor

// @f4 0x141505730
namespace ns_hkDefaultBuiltinTypeRegistry_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkDefaultBuiltinTypeRegistry_vftable[];
void hkDefaultBuiltinTypeRegistry_init(Object*);

void* hkDefaultBuiltinTypeRegistry_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkDefaultBuiltinTypeRegistry_vftable;
    hkDefaultBuiltinTypeRegistry_init(apArg1);
    return apArg1;
}
}   // namespace ns_hkDefaultBuiltinTypeRegistry_ctor

// @f4 0x141505760
namespace ns_hkDefaultClassNameRegistry_ctor {
// addr: 0x141505760
// src: reasoned name -- hkDefaultClassNameRegistry constructor

struct hkStringMapOperations {};

struct hkCachedHashMap {
    void* impl;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(hkCachedHashMap* self, hkStringMapOperations ops);

extern void* hkDynamicClassNameRegistry_vftable[];
extern const char string_1388[];
extern void* hkDefaultClassNameRegistry_vftable[];

struct hkDefaultClassNameRegistry_141505760 {
    void* vtable;
    uint32_t memSizeAndRefCount;
    const char* name;
    hkCachedHashMap map;
};

hkDefaultClassNameRegistry_141505760* hkDefaultClassNameRegistry_ctor(hkDefaultClassNameRegistry_141505760* self)
{
    self->memSizeAndRefCount = 0xffff0001u;
    self->vtable = hkDynamicClassNameRegistry_vftable;
    self->name = string_1388;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(&self->map, hkStringMapOperations());
    self->vtable = hkDefaultClassNameRegistry_vftable;
    return self;
}
}   // namespace ns_hkDefaultClassNameRegistry_ctor

// @f4 0x1415057b0
namespace ns_hkDynamicClassNameRegistry_ctor {
extern const void* const hkDynamicClassNameRegistry_vftable[];

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

struct hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator
{
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map, hkStringMapOperations operations);

struct hkClassNameRegistry
{
    const void* vtable;
    uint32_t field08;
    uint8_t pad0C[4];
};

struct hkDynamicClassNameRegistry : hkClassNameRegistry
{
    const char* m_name;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator m_map;

    // src: PC_PDB_2019 0x1415057b0
    hkDynamicClassNameRegistry(char const* name);
};

hkDynamicClassNameRegistry::hkDynamicClassNameRegistry(char const* name)
{
    m_name = name;
    vtable = hkDynamicClassNameRegistry_vftable;
    field08 = 0xffff0001u;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(&m_map, hkStringMapOperations());
}
}   // namespace ns_hkDynamicClassNameRegistry_ctor

// @f4 0x141505820
namespace ns_hkArray_hkClass_hkContainerHeapAllocator_dtor {
class hkClass;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141505820
template <>
hkArray<const hkClass*, hkContainerHeapAllocator>::~hkArray()
{
    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(const hkClass*)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_hkClass_hkContainerHeapAllocator_dtor

// @f4 0x141505890
namespace ns_hkPointerMap_void_hkClass_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_void_hkClass_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_void_hkClass_hkContainerHeapAllocator_dtor

// @f4 0x141505900
namespace ns_hkDefaultClassNameRegistry_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);

void* hkDefaultClassNameRegistry_dtor(Object* apArg1)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&apArg1->m18);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkDefaultClassNameRegistry_dtor

// @f4 0x141505930
namespace ns_hkDynamicClassNameRegistry_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);

void* hkDynamicClassNameRegistry_dtor(Object* apArg1)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&apArg1->m18);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkDynamicClassNameRegistry_dtor

// @f4 0x141505970
namespace ns_hkVtableClassRegistry_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void* hkVtableClassRegistry_dtor(Object* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(&apArg1->m10, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkVtableClassRegistry_dtor

// @f4 0x1415059b0
namespace ns_hkBuiltinTypeRegistry_operator_new {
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

void hkBuiltinTypeRegistry_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkBuiltinTypeRegistry_operator_new

// @f4 0x1415059e0
namespace ns_hkDefaultClassNameRegistry_operator_new {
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

void hkDefaultClassNameRegistry_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkDefaultClassNameRegistry_operator_new

// @f4 0x141505a10
namespace ns_hkTypeInfoRegistry_operator_new {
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

void hkTypeInfoRegistry_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkTypeInfoRegistry_operator_new

// @f4 0x141505a40
namespace ns_hkVtableClassRegistry_operator_new {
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

void hkVtableClassRegistry_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkVtableClassRegistry_operator_new

// @f4 0x141505a70
namespace ns_hkBuiltinTypeRegistry_operator_delete {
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

void hkBuiltinTypeRegistry_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkBuiltinTypeRegistry_operator_delete

// @f4 0x141505ac0
namespace ns_hkClassNameRegistry_operator_delete {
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

void hkClassNameRegistry_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkClassNameRegistry_operator_delete

// @f4 0x141505b10
namespace ns_hkDefaultClassNameRegistry_operator_delete {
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

void hkDefaultClassNameRegistry_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkDefaultClassNameRegistry_operator_delete

// @f4 0x141505b60
namespace ns_hkDynamicClassNameRegistry_operator_delete {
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

void hkDynamicClassNameRegistry_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkDynamicClassNameRegistry_operator_delete

// @f4 0x141505bb0
namespace ns_hkVtableClassRegistry_operator_delete {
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

void hkVtableClassRegistry_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkVtableClassRegistry_operator_delete

// @f4 0x141505c10
namespace ns_hkBuiltinTypeRegistry_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkBuiltinTypeRegistry_scalar_deleting_dtor

// @f4 0x141505c70
namespace ns_hkClassNameRegistry_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkClassNameRegistry_scalar_deleting_dtor

// @f4 0x141505cd0
namespace ns_hkDefaultBuiltinTypeRegistry_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDefaultBuiltinTypeRegistry_scalar_deleting_dtor

// @f4 0x141505d30
namespace ns_hkDefaultClassNameRegistry_scalar_deleting_dtor {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void* self);

extern char hkBaseObject_vftable;
extern uint32_t hkMemoryRouter_s_memoryRouter;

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
    char pad0c[0x0c];
};

Object* hkDefaultClassNameRegistry_scalar_deleting_dtor(Object* self, int flags)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor((char*)self + 0x18);
    self->vtable = &hkBaseObject_vftable;

    if (flags & 1)
    {
        uint32_t size = 0x38;
        if (self->memSize != 0xffff)
            size = self->memSize;

        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = tls->allocator;
        allocator->unk10(self, size);
    }

    return self;
}
}   // namespace ns_hkDefaultClassNameRegistry_scalar_deleting_dtor

// @f4 0x141505da0
namespace ns_hkDynamicClassNameRegistry_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0xc];
    unsigned char m18; // +0x18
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
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkDynamicClassNameRegistry_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&apArg1->m18, apArg2);
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        int value = 0x30;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(apArg1, value);
    }
    return apArg1;
}
}   // namespace ns_hkDynamicClassNameRegistry_scalar_deleting_dtor

// @f4 0x141505e10
namespace ns_hkVtableClassRegistry_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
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
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkVtableClassRegistry_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    hkMapBase_clearAndDeallocate_hkMap(&apArg1->m10, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        int value = 0x20;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(apArg1, value);
    }
    return apArg1;
}
}   // namespace ns_hkVtableClassRegistry_scalar_deleting_dtor

// @f4 0x141505ed0
namespace ns_hkArrayBase_hkClass_clearAndDeallocate_hkBuiltinTypeRegistry {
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

void hkArrayBase_hkClass_clearAndDeallocate_hkBuiltinTypeRegistry(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_hkClass_clearAndDeallocate_hkBuiltinTypeRegistry

// @f4 0x141505f30
namespace ns_hkArrayBase_hkClass_expandOne {
// src: PC_PDB_2019 0x141505f30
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

struct hkClass
{
	struct hkClass;;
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

// src: PC_PDB_2019 0x141505f30
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<const hkClass*>;
}   // namespace ns_hkArrayBase_hkClass_expandOne

// @f4 0x141505f80
namespace ns_hkArrayBase_hkClass_pushBack {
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

class hkClass;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141505f80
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

template void hkArrayBase<const hkClass*>::_pushBack(hkMemoryAllocator& alloc, const hkClass* const& t);
}   // namespace ns_hkArrayBase_hkClass_pushBack

// @f4 0x141505fe0
namespace ns_hkArray_hkClass_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141505fe0)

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
}   // namespace ns_hkArray_hkClass_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x142adfe90
namespace ns_init_hkHavokCurrentClasses_hkHavokDefaultClassRegistry {
extern unsigned char hkBuiltinTypeRegistry_StaticLinkedClasses[];
extern unsigned char hkHavokCurrentClasses_hkHavokDefaultClassRegistry[];

void hkStaticClassNameRegistry_ctor(void*, void*, uint32_t, const char*);
void atexit_atonexit(void (*)());
void atexit_hkHavokCurrentClasses_hkHavokDefaultClassRegistry();

void init_hkHavokCurrentClasses_hkHavokDefaultClassRegistry(void*, void*, uint32_t value3)
{
    hkStaticClassNameRegistry_ctor(hkHavokCurrentClasses_hkHavokDefaultClassRegistry, hkBuiltinTypeRegistry_StaticLinkedClasses, value3 | 0xffffffff, "hk_2014.1.0-r1");
    atexit_atonexit(atexit_hkHavokCurrentClasses_hkHavokDefaultClassRegistry);
}
}   // namespace ns_init_hkHavokCurrentClasses_hkHavokDefaultClassRegistry

// @f4 0x142adfed0
namespace ns_init_hkSingletonRegisterhkBuiltinTypeRegistry {
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkBuiltinTypeRegistry_m_next;
    extern float hkSingletonRegisterhkBuiltinTypeRegistry;
}

void init_hkSingletonRegisterhkBuiltinTypeRegistry() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkBuiltinTypeRegistry_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkBuiltinTypeRegistry;
}
}   // namespace ns_init_hkSingletonRegisterhkBuiltinTypeRegistry
