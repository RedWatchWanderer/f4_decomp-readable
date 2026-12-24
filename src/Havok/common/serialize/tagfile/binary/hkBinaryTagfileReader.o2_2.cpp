// Functions of Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <cstdint>
#include "BSTArray.h"

// @f4 0x1417e4160
namespace ns_Reader_ForwardReferences_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void Reader_ForwardReferences_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace ns_Reader_ForwardReferences_operator_new

// @f4 0x1417e4190
namespace ns_Reader_ForwardReferences_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void Reader_ForwardReferences_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace ns_Reader_ForwardReferences_operator_delete

// @f4 0x1417e41d0
namespace ns_hkBinaryTagfileReader_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

struct hkReferencedObject {
    uint8_t pad00[0x0a];
    uint16_t m_memSizeAndFlags;
};

class hkBinaryTagfileReader {
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

// src: PC_PDB_2019 0x1417e41d0
void hkBinaryTagfileReader::operator delete(void* p, unsigned __int64 nbytes) {
    hkReferencedObject* obj = static_cast<hkReferencedObject*>(p);
    if (obj->m_memSizeAndFlags != 0xffff) {
        nbytes = obj->m_memSizeAndFlags;
    }
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router->m_heap->blockFree(p, static_cast<int>(nbytes));
}
}   // namespace ns_hkBinaryTagfileReader_operator_delete

// @f4 0x1417e43a0
namespace ns_Reader_ForwardReferences_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void Reader_ForwardReferences_dtor(void* object);

struct TlsContext
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    TlsContext* context;
};

void* Reader_ForwardReferences_scalar_deleting_dtor(void* object, uint32_t flags)
{
    Reader_ForwardReferences_dtor(object);

    if ((flags & 1) != 0 && object != 0)
    {
        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->context->unk10(object, 0x20);
    }

    return object;
}
}   // namespace ns_Reader_ForwardReferences_scalar_deleting_dtor

// @f4 0x1417e43f0
namespace ns_hkBinaryTagfileReader_scalar_deleting_dtor {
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
}   // namespace ns_hkBinaryTagfileReader_scalar_deleting_dtor

// @f4 0x1417e4470
namespace ns_hkArrayBase_char_append_hkBinaryTagfileReader {
// src: PDB 1.10.155
typedef char* CharPtr;

struct hkResult {
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    void _append_1417e4470(hkMemoryAllocator& alloc, const T* t, int numtoinsert);
};

template <>
void hkArrayBase<CharPtr>::_append_1417e4470(hkMemoryAllocator& alloc, const CharPtr* t, int numtoinsert) {
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    CharPtr* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        dst[i] = t[i];
    }
    m_size = newSize;
}
}   // namespace ns_hkArrayBase_char_append_hkBinaryTagfileReader

// @f4 0x1417e4510
namespace ns_hkArrayBase_hkDataObject_MemberHandle_clearAndDeallocate {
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

void hkArrayBase_hkDataObject_MemberHandle_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_hkDataObject_MemberHandle_clearAndDeallocate

// @f4 0x1417e4570
namespace ns_hkArrayBase_hkDataArray_Value_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417e4570)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkDataArray_Value_clearAndDeallocate

// @f4 0x1417e45d0
namespace ns_hkArrayBase_hkDataObject_Value_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417e45d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkDataObject_Value_clearAndDeallocate

// @f4 0x1417e4630
namespace ns_IntReader_fillBuffer {
struct Reader {
    int32_t count;
    uint32_t unk04;
    void* source;
    uint8_t* cursor;
    uint8_t* end;
    uint8_t* base;
    int32_t storedCount;
};
void hkIArchive_readArrayGeneric(void*,float*,int,int);

uint8_t IntReader_fillBuffer(Reader* reader)
{
    int32_t count = reader->count;
    reader->storedCount = count;
    hkIArchive_readArrayGeneric(reader->source, (float*)reader->base, 1, count);
    uint8_t* base = reader->base;
    (&reader->cursor)[0] = base;
    reader->end = base + reader->storedCount;
    uint8_t result = *base;
    reader->cursor = base + 1;
    return result;
}
}   // namespace ns_IntReader_fillBuffer

// @f4 0x1417e4680
namespace ns_hkArrayBase_hkDataArray_Value_pushBack {
// addr: 0x1417e4680
// src: reasoned

struct TwoQwordEntry
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray
{
    TwoQwordEntry* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArrayBase_hkDataArray_Value_pushBack(TwoQwordEntryArray* array, void* lock, const TwoQwordEntry* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x10);

    TwoQwordEntry* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace ns_hkArrayBase_hkDataArray_Value_pushBack

// @f4 0x1417e46e0
namespace ns_hkArrayBase_hkDataObject_Value_pushBack {
// addr: 0x1417e46e0
// src: reasoned from disassembly

struct TwoQwordEntry
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray
{
    TwoQwordEntry* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArrayBase_hkDataObject_Value_pushBack(TwoQwordEntryArray* array, void* lock, const TwoQwordEntry* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x10);

    TwoQwordEntry* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace ns_hkArrayBase_hkDataObject_Value_pushBack
