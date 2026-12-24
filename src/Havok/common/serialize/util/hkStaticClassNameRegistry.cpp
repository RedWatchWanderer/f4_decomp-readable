// Functions of Havok/common/serialize/util/hkStaticClassNameRegistry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <malloc.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417fb400
namespace ns_hkStaticClassNameRegistry_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
};

extern unsigned char hkStaticClassNameRegistry_vftable[];

Object* hkStaticClassNameRegistry_ctor(Object* apArg1, void* apArg2, int apArg3, void* apArg4)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m18 = apArg2;
    apArg1->m0 = hkStaticClassNameRegistry_vftable;
    apArg1->m20 = apArg3;
    apArg1->m24 = 1;
    apArg1->m10 = apArg4;
    return apArg1;
}
}   // namespace ns_hkStaticClassNameRegistry_ctor

// @f4 0x1417fb430
namespace ns_hkStaticClassNameRegistry_getName {
// hkStaticClassNameRegistry_getName: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkStaticClassNameRegistry_getName(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_hkStaticClassNameRegistry_getName

// @f4 0x1417fb440
namespace ns_hkStaticClassNameRegistry_getClassByName {
struct hkClass;

class hkStaticClassNameRegistry
{
public:
    virtual const hkClass* getClassByName(const char* className) const; // src: PC_PDB_2019 0x1417fb440

private:
    unsigned int m_refCount;
    unsigned char pad[4];
    const char* m_name;
    const hkClass* const* m_classes;
    int m_classVersion;
    unsigned int m_ready;
};

extern "C" {
void hkStaticClassNameRegistry_checkIfReady(void* thisPtr); // hkStaticClassNameRegistry::checkIfReady
const char* hkClass_getName(const hkClass* cls); // hkClass::getName
int hkString_strCmp(const char* lhs, const char* rhs); // hkString::strCmp
}

const hkClass* hkStaticClassNameRegistry::getClassByName(const char* className) const
{
    hkStaticClassNameRegistry_checkIfReady(const_cast<hkStaticClassNameRegistry*>(this));
    int index = 0;
    while (m_classes[index] != nullptr)
    {
        const char* name = hkClass_getName(m_classes[index]);
        if (hkString_strCmp(className, name) == 0)
            return m_classes[index];
        ++index;
    }
    return nullptr;
}
}   // namespace ns_hkStaticClassNameRegistry_getClassByName

// @f4 0x1417fb4d0
namespace ns_hkStaticClassNameRegistry_getClasses {
// src: PC_PDB_2019 0x1417fb4d0

class hkClass;
struct hkContainerHeapAllocator;
class hkMemoryAllocator;
struct hkResult {
    enum Result { HK_SUCCESS = 0, HK_FAILURE = 1 };
    Result m_enum;
    hkResult() : m_enum(HK_SUCCESS) {}
    hkResult(const hkResult& o) : m_enum(o.m_enum) {}
    ~hkResult() {}
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int n, int elemSize);
};

template <typename T, typename A>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkStaticClassNameRegistry {
    char pad[8];
    const char* m_name;
    const hkClass** m_classes;
    int m_classVersion;
    unsigned int m_ready;
    void checkIfReady() const;
public:
    virtual void getClasses(hkArray<const hkClass*, hkContainerHeapAllocator>& classes) const;
};

void hkStaticClassNameRegistry::getClasses(hkArray<const hkClass*, hkContainerHeapAllocator>& classes) const
{
    checkIfReady();

    int n = 0;
    const hkClass* const* p = m_classes;
    while (*p)
    {
        ++p;
        ++n;
    }

    int oldSize = classes.m_size;
    int needed = oldSize + n;
    int cap = classes.m_capacityAndFlags & 0x3fffffff;
    if (cap < needed)
    {
        int newCap = cap * 2;
        if (needed < newCap)
            needed = newCap;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &classes, needed, 8);
    }

    classes.m_size += n;

    const hkClass** dst = classes.m_data + oldSize;
    for (int i = 0; m_classes[i]; ++i)
        dst[i] = m_classes[i];
}
}   // namespace ns_hkStaticClassNameRegistry_getClasses

// @f4 0x1417fb5a0
namespace ns_hkStaticClassNameRegistry_checkIfReady {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
};

void hkVersionUtil_recomputeClassMemberOffsets(void*, int);

void hkStaticClassNameRegistry_checkIfReady(Object* apArg1)
{
    if (apArg1->m24 == 0)
    {
        hkVersionUtil_recomputeClassMemberOffsets(apArg1->m18, apArg1->m20);
        apArg1->m24 = 1;
    }
}
}   // namespace ns_hkStaticClassNameRegistry_checkIfReady

// @f4 0x1417fb5d0
namespace ns_hkStaticClassNameRegistry_operator_delete {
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

void hkStaticClassNameRegistry_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkStaticClassNameRegistry_operator_delete

// @f4 0x1417fb620
namespace ns_hkStaticClassNameRegistry_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkStaticClassNameRegistry_scalar_deleting_dtor

// @f4 0x1417fb680
namespace ns_hkArrayBase_hkClass_expandBy {
struct Buffer {
    uint64_t* data;
    int32_t count;
    int32_t capacity;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* source, Buffer* buffer, int32_t requiredCapacity, int32_t elementSize);

uint64_t* hkArrayBase_hkClass_expandBy(Buffer* object, void* source, uint32_t count)
{
    int64_t index = object->count;
    int32_t capacity = object->capacity & 0x3fffffff;
    int32_t required = (int32_t)(index + count);
    if (capacity < required) {
        capacity += capacity;
        if (required < capacity) required = capacity;
        uint32_t newCount;
        hkArrayUtil_reserve(&newCount, source, object, required, 8);
    }
    uint64_t* data = object->data;
    object->count += (int32_t)count;
    return data + index;
}
}   // namespace ns_hkArrayBase_hkClass_expandBy

// @f4 0x1417fb6f0
namespace ns_hkArrayBase_hkClass_reserve_hkStaticClassNameRegistry {
struct HashSlot_1417f2490;
struct HashTable_1417f2490;

struct HashSlot_1417fb6f0
{
    uint32_t value;
};

struct HashTable_1417fb6f0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1417f2490*,void*,HashTable_1417f2490*,int,int);

HashSlot_1417fb6f0* hkArrayBase_hkClass_reserve_hkStaticClassNameRegistry(HashTable_1417fb6f0* table, HashSlot_1417fb6f0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1417f2490*)slot, key, (HashTable_1417f2490*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkClass_reserve_hkStaticClassNameRegistry

// @f4 0x1417fb740
namespace ns_hkArray_hkClass_hkContainerHeapAllocator_expandBy {
// src: placeholder name hkArray_hkClass_hkContainerHeapAllocator_expandBy (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkElemStub { char bytes[8]; };
struct hkArrayStub {
    hkElemStub *data; int size; int capacityAndFlags;
    hkElemStub *hkArray_hkClass_hkContainerHeapAllocator_expandBy(int n);
};
hkElemStub *hkArrayStub::hkArray_hkClass_hkContainerHeapAllocator_expandBy(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize < want ? want : newSize, 8);
    }
    hkElemStub *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace ns_hkArray_hkClass_hkContainerHeapAllocator_expandBy
