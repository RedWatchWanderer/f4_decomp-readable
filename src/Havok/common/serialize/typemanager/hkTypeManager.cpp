// Functions of Havok/common/serialize/typemanager/hkTypeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141937110
namespace ns_hkTypeManager_getTerminalLegacyType {
// src: PC_PDB_2019 0x141937110

extern "C" const char* hkTypeManager_Type_getTypeName(void* type);
extern "C" int hkTypeManager_Type_getTupleSize(void* type);

struct Type {
    int m_subType;
    unsigned char pad04[4];
    Type* m_parent;
    unsigned char extra[8];
};

int hkTypeManager_getTerminalLegacyType(Type* type, const char** classNameOut)
{
    *classNameOut = 0;
    switch (type->m_subType) {
    case 1:
    case 8:
        return 0;
    case 2:
        return 1;
    case 4:
        return 2;
    case 3:
        return 3;
    case 5:
        return 10;
    case 6:
        *classNameOut = hkTypeManager_Type_getTypeName(type);
        return 9;
    case 7:
        if (type->m_parent->m_subType != 6) {
            break;
        }
        *classNameOut = hkTypeManager_Type_getTypeName(type->m_parent);
        return 8;
    case 9:
        if (type->m_parent->m_subType != 3) {
            break;
        }
        switch (hkTypeManager_Type_getTupleSize(type)) {
        case 4: return 4;
        case 8: return 5;
        case 12: return 6;
        case 16: return 7;
        }
        break;
    }
    return 0;
}
}   // namespace ns_hkTypeManager_getTerminalLegacyType

// @f4 0x141937230
namespace ns_hkTypeManager_getLegacyType {
struct Node
{
    uint32_t kind;
    uint32_t unk04;
    void* child;
    uint32_t subKind;
};

int hkTypeManager_getTerminalLegacyType(void* node, void** out);
int hkTypeManager_Type_getTupleSize(Node* node);

int hkTypeManager_getLegacyType(Node* node, void** out, uint32_t* outKind)
{
    *out = 0;
    *outKind = 0;

    switch (node->kind)
    {
    case 9:
    {
        Node* child = (Node*)node->child;
        if (child->kind == 3)
        {
            uint32_t mask = node->subKind - 4;
            if ((mask & 0xfffffff3) == 0)
                return hkTypeManager_getTerminalLegacyType(node, out);
        }
        break;
    }
    case 8:
    {
        int inner = hkTypeManager_getTerminalLegacyType(node->child, out);
        return inner | 0x10;
    }
    default:
        return hkTypeManager_getTerminalLegacyType(node, out);
    }

    int result = hkTypeManager_Type_getTupleSize(node);
    *outKind = result;
    int inner = hkTypeManager_getTerminalLegacyType(node->child, out);
    return inner | 0x20;
}
}   // namespace ns_hkTypeManager_getLegacyType

// @f4 0x141937430
namespace ns_hkTypeManager_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    unsigned char m68; // +0x68
    uint8_t pad69[0x17];
    unsigned char m80; // +0x80
    uint8_t pad81[0xf];
    unsigned char m90; // +0x90
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkTypeManager_vftable[];
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_clear(void*);
void hkFreeList_freeAllMemory(void*);
void hkMultiMap_dtor_hkMultiMap(void*);

void* hkTypeManager_dtor(Object* apArg1)
{
    apArg1->m0 = hkTypeManager_vftable;
    hkFreeList_freeAllMemory(&apArg1->m90);
    hkMultiMap_dtor_hkMultiMap(&apArg1->m80);
    hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_clear(&apArg1->m68);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&apArg1->m68);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkTypeManager_dtor

// @f4 0x141937490
namespace ns_hkTypeManager_addBuiltIn {
struct Key
{
    int index;
    uint64_t unk08;
    uint64_t unk10;
};

struct Container
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* items[1];
};

void* hkTypeManager_addType(void* self, Key* key);

void* hkTypeManager_addBuiltIn(Container* self, int index)
{
    Key key;
    key.index = index;
    key.unk08 = 0;
    key.unk10 = 0;

    void* result = hkTypeManager_addType(self, &key);
    self->items[index] = result;
    return result;
}
}   // namespace ns_hkTypeManager_addBuiltIn

// @f4 0x1419376b0
namespace ns_freeListCallback {
struct EntryArray;

struct PtrArray {
    void** data;
    uint32_t size;
    uint32_t capacityBits;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,EntryArray*,uint32_t);

void freeListCallback(int* flag, void* unused, uint8_t enabled, void* unused2, PtrArray* array)
{
    if (!enabled)
        return;

    if (*flag != 0)
        return;

    if (array->size == (array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (EntryArray*)array, 8);

    array->data[(int64_t)(int32_t)array->size] = flag;
    array->size++;
}
}   // namespace ns_freeListCallback

// @f4 0x141937820
namespace ns_hkPointerMultiMap_unsigned_int_hkTypeManager_Type_ctor {
void hkMultiMap_ctor_hkMultiMap(void*);

void* hkPointerMultiMap_unsigned_int_hkTypeManager_Type_ctor(void* apArg1)
{
    hkMultiMap_ctor_hkMultiMap(apArg1);
    return apArg1;
}
}   // namespace ns_hkPointerMultiMap_unsigned_int_hkTypeManager_Type_ctor

// @f4 0x141937840
namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x141937840

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkTypeManager
{
public:
    struct Type
    {
    };
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>;
}   // namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_ctor

// @f4 0x141937860
namespace ns_hkStringMap_hkTypeManager_Type_hkContainerHeapAllocator_ctor {
struct hkContainerHeapAllocator;
struct hkStringMapOperations {
};

template <typename Operations, typename Allocator>
class hkCachedHashMap {
public:
    hkCachedHashMap(Operations ops = Operations());
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class hkTypeManager {
public:
    class Type;
};

template <typename V, typename Allocator>
class hkStringMap {
public:
    hkStringMap();
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: PC_PDB_2019 0x141937860
template <>
hkStringMap<hkTypeManager::Type*, hkContainerHeapAllocator>::hkStringMap() {
}
}   // namespace ns_hkStringMap_hkTypeManager_Type_hkContainerHeapAllocator_ctor

// @f4 0x141937880
namespace ns_hkArray_hkTypeManager_Type_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141937880)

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
}   // namespace ns_hkArray_hkTypeManager_Type_hkContainerHeapAllocator_dtor

// @f4 0x1419378f0
namespace ns_hkInplaceArray_hkTypeManager_Type_16_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419378f0)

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
}   // namespace ns_hkInplaceArray_hkTypeManager_Type_16_hkContainerHeapAllocator_dtor

// @f4 0x141937960
namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_dtor {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_clear(void*);

void hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_clear(apArg1);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(apArg1);
}
}   // namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_dtor

// @f4 0x1419379a0
namespace ns_hkTypeManager_operator_delete {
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

void hkTypeManager_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkTypeManager_operator_delete

// @f4 0x141937a00
namespace ns_hkTypeManager_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkTypeManager_dtor(void* self);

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
    hkTypeManager_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x100 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTypeManager_scalar_deleting_dtor

// @f4 0x141937a80
namespace ns_hkArrayBase_hkTypeManager_Type_clearAndDeallocate {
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

void hkArrayBase_hkTypeManager_Type_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_hkTypeManager_Type_clearAndDeallocate

// @f4 0x141937ae0
namespace ns_hkArrayBase_hkTypeManager_Type_pushBack {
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

namespace hkTypeManager { struct Type; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141937ae0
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

template void hkArrayBase<hkTypeManager::Type*>::_pushBack(hkMemoryAllocator& alloc, hkTypeManager::Type* const& t);
}   // namespace ns_hkArrayBase_hkTypeManager_Type_pushBack

// @f4 0x141937b90
namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_clear {
class hkMemoryAllocator;

// Heap allocator instance used by hkContainerHeapAllocator.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

namespace hkString {
void strFree(char* s, hkMemoryAllocator& alloc);
}

class hkBool {
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

class Dummy;

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <class Operations, class Allocator> class hkCachedHashMap {
public:
    Dummy* getIterator() const;
    hkBool isValid(Dummy* it) const;
    unsigned __int64 getKey(Dummy* it) const;
    Dummy* getNext(Dummy* it) const;
    void clear();

    void* m_elem;      // +0x00
    int m_numElems;    // +0x08
    int m_hashMod;     // +0x0C
};

template <class V, class Allocator> class hkStringMap {
public:
    Dummy* getIterator() const { return m_map.getIterator(); }
    Dummy* getNext(Dummy* it) const { return m_map.getNext(it); }
    hkBool isValid(Dummy* it) const { return m_map.isValid(it); }
    void clear() { m_map.clear(); }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map; // +0x00
};

template <class V, class Allocator> class hkStorageStringMap : public hkStringMap<V, Allocator> {
public:
    void clear();
};

struct hkTypeManager {
    struct Type;
};

// Frees every stored key string, then empties the underlying map.
template <>
void hkStorageStringMap<hkTypeManager::Type*, hkContainerHeapAllocator>::clear()
// src: PC_PDB_2019 0x141937b90
{
    typedef hkStringMap<hkTypeManager::Type*, hkContainerHeapAllocator> StringMap;
    for (Dummy* it = StringMap::getIterator(); StringMap::isValid(it); it = StringMap::getNext(it)) {
        hkString::strFree(reinterpret_cast<char*>(m_map.getKey(it)), hkContainerHeapAllocator_s_alloc);
    }
    StringMap::clear();
}
}   // namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_clear

// @f4 0x141937c30
namespace ns_hkArray_hkTypeManager_Type_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141937c30)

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
}   // namespace ns_hkArray_hkTypeManager_Type_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141937cd0
namespace ns_hkFreeList_garbageCollect {
void hkFreeList_findGarbage(void*);
void hkFreeList_freeAllFreeBlocks(void*);

void hkFreeList_garbageCollect(void* apArg1)
{
    hkFreeList_findGarbage(apArg1);
    hkFreeList_freeAllFreeBlocks(apArg1);
}
}   // namespace ns_hkFreeList_garbageCollect

// @f4 0x141937f30
namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_insert {
extern char hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x1417c8ad0
class Dummy;

// src: PC_PDB_2019 0x141654ea0
class hkMemoryAllocator;

// src: PC_PDB_2019 hkBool
class hkBool {
public:
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
struct hkStringMapOperations {
};

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
struct hkContainerHeapAllocator;

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    struct Elem;

    // src: PC_PDB_2019 0x1417c8ee0
    void insert(unsigned __int64 key, unsigned __int64 val);
    // src: PC_PDB_2019 0x1417c8ad0
    Dummy* findKey(unsigned __int64 key) const;
    // src: PC_PDB_2019 0x1417c8d60
    unsigned __int64 getKey(Dummy* it) const;
    // src: PC_PDB_2019 0x1417c90b0
    hkBool isValid(Dummy* it) const;

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> StringHashMap;

// src: PC_PDB_2019 0x141654ea0
namespace hkString {
char* strDup(const char* src, hkMemoryAllocator& alloc);
}

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(StringHashMap* map, Dummy* it, unsigned __int64 val);

struct Type;

// A string-keyed map: thin typed wrappers over the shared hash map.
struct StringMap {
    Dummy* findKey(const char* key) const { return map.findKey((unsigned __int64)key); }
    hkBool isValid(Dummy* it) const { return map.isValid(it); }
    const char* getKey(Dummy* it) const { return (const char*)map.getKey(it); }
    void setValue(Dummy* it, Type* val) { hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(&map, it, (unsigned __int64)val); }
    void insert(const char* key, Type* val) { map.insert((unsigned __int64)key, (unsigned __int64)val); }

    StringHashMap map;
};

// A string map that owns copies of its keys.
struct StorageStringMap : StringMap {
};

// Sets the value stored under key, copying the key when it is new, and returns the stored key.
const char* hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_insert(StorageStringMap* self, const char* key, Type* val)
{
    Dummy* it = self->findKey(key);
    if (!self->isValid(it))
    {
        key = hkString::strDup(key, *(hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc);
        self->insert(key, val);
    }
    else
    {
        key = self->getKey(it);
        self->setValue(it, val);
    }
    return key;
}
}   // namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_insert
