// Functions of Havok/common/serialize/resource/hkObjectResource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141940b70
namespace ns_hkObjectResource_getName {
struct Obj
{
    void* hkObjectResource_getName();
};

void* Obj::hkObjectResource_getName()
{
    return 0;
}
}   // namespace ns_hkObjectResource_getName

// @f4 0x141940d00
namespace ns_hkObjectResource_getImportsExports {
// src: PC_PDB_2019 0x141940d00

struct hkContainerHeapAllocator
{
};

class hkResource
{
public:
    struct Import
    {
    };

    struct Export
    {
    };

    virtual void getClassName() const;

    char data[8];
};

template <class T>
class hkArrayBase
{
    const T* m_data;
    unsigned int m_size;
};

template <class T, class A>
class hkArray : hkArrayBase<T>
{
};

struct hkVariant
{
    unsigned char data[16];
};

template <class T>
struct hkRefPtr
{
    T* m_p;
};

class hkClassNameRegistry
{
};

class hkTypeInfoRegistry
{
};

class hkObjectResource : public hkResource
{
public:
    virtual void getImportsExports(hkArray<hkResource::Import, hkContainerHeapAllocator>& impOut, hkArray<hkResource::Export, hkContainerHeapAllocator>& expOut) const;

    hkVariant m_topLevelObject;
    hkRefPtr<hkClassNameRegistry const> m_classRegistry;
    hkRefPtr<hkTypeInfoRegistry const> m_typeRegistry;
};

static_assert(sizeof(hkResource) == 16, "hkResource size");
static_assert(sizeof(hkArray<hkResource::Import, hkContainerHeapAllocator>) == 16, "hkArray Import size");
static_assert(sizeof(hkArray<hkResource::Export, hkContainerHeapAllocator>) == 16, "hkArray Export size");
static_assert(sizeof(hkVariant) == 16, "hkVariant size");
static_assert(sizeof(hkRefPtr<hkClassNameRegistry const>) == 8, "hkRefPtr size");
static_assert(offsetof(hkObjectResource, m_topLevelObject) == 16, "m_topLevelObject offset");
static_assert(offsetof(hkObjectResource, m_classRegistry) == 32, "m_classRegistry offset");
static_assert(offsetof(hkObjectResource, m_typeRegistry) == 40, "m_typeRegistry offset");
static_assert(sizeof(hkObjectResource) == 48, "hkObjectResource size");

void hkObjectResource::getImportsExports(hkArray<hkResource::Import, hkContainerHeapAllocator>& impOut, hkArray<hkResource::Export, hkContainerHeapAllocator>& expOut) const
{
}
}   // namespace ns_hkObjectResource_getImportsExports

// @f4 0x141940d10
namespace ns_hkObjectResource_getContentsPointer {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t hkClass_getName(uint64_t);
extern uint64_t hkClass_isSuperClass(uint64_t, uint64_t, uint64_t);

uint64_t hkObjectResource_getContentsPointer(int64_t argument1,int64_t argument2)
{
  int64_t *value1;
  uint64_t value2;
  uint64_t value3;
  char *value4;
  uint8_t buffer10 [8];

  if (argument2 != 0) {
    value1 = *(int64_t **)(argument1 + 0x20);
    value2 = hkClass_getName((uint64_t)(*(uint64_t *)(argument1 + 0x18)));
    value2 = ((Callback2R)(*(uint64_t *)(*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(value2));
    value3 = ((Callback2R)(*(uint64_t *)(*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument2));
    value4 = (char *)hkClass_isSuperClass((uint64_t)(value3), (uint64_t)(buffer10), (uint64_t)(value2));
    if (*value4 == '\0') {
      return 0;
    }
  }
  return *(uint64_t *)(argument1 + 0x10);
}
}   // namespace ns_hkObjectResource_getContentsPointer

// @f4 0x141940da0
namespace ns_hkObjectResource_stealContentsPointer {
// An object resource: the vtable, then the two object pointers it can give away.
struct hkObjectResource {
    void** m_vtable;
    void* unk08;
    void* m_topLevelObject;   // 10
    void* m_secondaryObject;  // 18
};

// Calls the virtual function in slot 7 (taking the contents pointer); when it returns something, forgets both
// cached object pointers. Returns the pointer from the virtual call.
void* hkObjectResource_stealContentsPointer(hkObjectResource* self) {
    void* result = ((void* (*)(hkObjectResource*))self->m_vtable[7])(self);
    if (result) {
        self->m_topLevelObject = 0;
        self->m_secondaryObject = 0;
    }
    return result;
}
}   // namespace ns_hkObjectResource_stealContentsPointer

// @f4 0x141940dd0
namespace ns_hkObjectResource_getContentsTypeName {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void hkClass_getName(void*);

void hkObjectResource_getContentsTypeName(Object* apArg1)
{
    hkClass_getName(apArg1->m18);
}
}   // namespace ns_hkObjectResource_getContentsTypeName

// @f4 0x141940de0
namespace ns_hkObjectResource_setClassNameRegistry {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int32_t m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o;
    o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        unsigned long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o;
    o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word;
        word = (long*)&o->m8;
        unsigned long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = ((oldVal - 1) & 0xffff) | (oldVal & 0xffff0000);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkObjectResource_setClassNameRegistry(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m20)
    {
        auto t1 = apArg1->m20;
        HkRemoveReference(t1);
    }
    apArg1->m20 = apArg2;
}
}   // namespace ns_hkObjectResource_setClassNameRegistry

// @f4 0x141940e70
namespace ns_hkObjectResource_setTypeInfoRegistry {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    void* m28;
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8;
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o;
    o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* __restrict p)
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

void hkObjectResource_setTypeInfoRegistry(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m28)
    {
        HkRemoveReference(apArg1->m28);
    }
    apArg1->m28 = apArg2;
}
}   // namespace ns_hkObjectResource_setTypeInfoRegistry

// @f4 0x141940f00
namespace ns_baseOrSameClass_hkObjectResource {
class hkBool
{
public:
	hkBool();
	hkBool(bool b);
	hkBool(const hkBool& b);
	operator bool() const { return m_bool != 0; }
	bool m_bool;
};

class hkClass
{
public:
	hkBool isSuperClass(const hkClass& klass) const;
};

class hkClassNameRegistry
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual const hkClass* getClassByName(const char* name) const;
};

// src: PC_PDB_2019 0x141940f00
bool baseOrSameClass(const char* typeName, const char* topLevelClassName, const hkClassNameRegistry& classReg)
{
	const hkClass* topLevelClass = classReg.getClassByName(topLevelClassName);
	const hkClass* typeClass = classReg.getClassByName(typeName);
	return typeClass->isSuperClass(*topLevelClass);
}
}   // namespace ns_baseOrSameClass_hkObjectResource

// @f4 0x141940f70
namespace ns_hkMemHeapBlockFree_void {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMemHeapBlockFree_void(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(argument2));
  return;
}
}   // namespace ns_hkMemHeapBlockFree_void

// @f4 0x141941000
namespace ns_hkObjectResource_operator_delete {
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

void hkObjectResource_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkObjectResource_operator_delete

// @f4 0x141941060
namespace ns_hkObjectResource_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkObjectResource_dtor(void* self);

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
    hkObjectResource_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkObjectResource_scalar_deleting_dtor
