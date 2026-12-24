// Functions of bsresource/BSResourceMemoryFiles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <windows.h>
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x141b8e020
namespace ns_BSResource_MemoryFileStream_dtor {
extern "C" void* BSResource_MemoryFileStream_vftable;
extern "C" void* BSResource_StreamBase_vftable;
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* vtable;
    uint8_t unk08[8];
    void* unk10;
};

struct RefCounted {
    volatile long refCount;
    uint8_t unk04[0xc];
};

extern "C" void BSResource_MemoryFileStream_dtor(Cls* self)
{
    RefCounted* rbx = static_cast<RefCounted*>(self->unk10);
    self->vtable = &BSResource_MemoryFileStream_vftable;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(rbx) + 0x10);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
            self->vtable = &BSResource_StreamBase_vftable;
            return;
        }
    }
    self->vtable = &BSResource_StreamBase_vftable;
}
}   // namespace ns_BSResource_MemoryFileStream_dtor

// @f4 0x141b8e0b0
namespace ns_BSTSmartPointer_operator_assign_BSResourceMemoryFiles {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" RefCounted** BSTSmartPointer_operator_assign_BSResourceMemoryFiles(RefCounted** self, RefCounted** src)
{
    RefCounted* incoming = *src;
    RefCounted* current = *self;
    if (incoming != current) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *self = incoming;
        if (current != nullptr) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                BSFixedString_dtor(reinterpret_cast<uint8_t*>(current) + 0x10);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, current, false);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSResourceMemoryFiles

// @f4 0x141b8e150
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSResourceMemoryFiles {
void BSTSmartPointer_operator_assign_BSResourceMemoryFiles(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSResourceMemoryFiles(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmartPointer_operator_assign_BSResourceMemoryFiles(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSResourceMemoryFiles

// @f4 0x141b8e170
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSResourceMemoryFiles {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    unsigned char m10; // +0x10
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);

Object* BSTScatterTableEntry_scalar_deleting_dtor_BSResourceMemoryFiles(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m10;
    apArg1->m18 = 0;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->m0) == 0)
        {
            BSFixedString_dtor(&value->m10, apArg2);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSResourceMemoryFiles

// @f4 0x141b8e220
namespace ns_BSResource_MemoryFileBuffer_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* BSResource_MemoryFileBuffer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x10);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSResource_MemoryFileBuffer_scalar_deleting_dtor

// @f4 0x141b8e280
namespace ns_BSResource_MemoryFileLocation_scalar_deleting_dtor {
extern "C" {

extern const void* const BSResource_MemoryFileLocation_vftable[];
extern const void* const BSResource_Location_vftable[];
extern void BSTScatterTableKernel_NoOpFunctor_BSResourceMemoryFiles_address();
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern void (*lambda_b53adc36_operator_call_data)(void* object);

void BSFixedString_dtor(void** field);
void BSTScatterTableBase_KillTable_BSResourceMemoryFiles(void* subobject, void (*callback)(), bool flag);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);

}

struct Object
{
    const void* const* vtable;
    uint8_t unk08;
    uint64_t unk10;
    void* unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

Object* BSResource_MemoryFileLocation_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    object->vtable = BSResource_MemoryFileLocation_vftable;
    BSFixedString_dtor(&object->unk48);
    BSTScatterTableBase_KillTable_BSResourceMemoryFiles(&object->unk18, BSTScatterTableKernel_NoOpFunctor_BSResourceMemoryFiles_address, true);
    object->vtable = BSResource_Location_vftable;
    if (object->unk08)
        lambda_b53adc36_operator_call_data(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSResource_MemoryFileLocation_scalar_deleting_dtor

// @f4 0x141b8e320
namespace ns_BSResource_MemoryFileStream_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSResource {
    class MemoryFileStream;
}

void BSResource_MemoryFileStream_dtor(BSResource::MemoryFileStream* object);  // BSResource::MemoryFileStream's destructor

// src: RTTI (slot 0 of BSResource::MemoryFileStream's vtable, .?AVMemoryFileStream@BSResource@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::MemoryFileStream* object, unsigned int flags)
{
    BSResource_MemoryFileStream_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSResource_MemoryFileStream_scalar_deleting_dtor

// @f4 0x141b8e390
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSResourceMemoryFiles {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSResourceMemoryFiles(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSResourceMemoryFiles

// @f4 0x141b8e410
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSResourceMemoryFiles {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSResourceMemoryFiles(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSResourceMemoryFiles

// @f4 0x141b8e540
namespace ns_BSResource_MemoryFileStream_DoClose {
namespace BSResource {
    class MemoryFileStream;
}

// src: RTTI (slot 2 of BSResource::MemoryFileStream's vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSResource_MemoryFileStream_DoClose(BSResource::MemoryFileStream* object)
{
}
}   // namespace ns_BSResource_MemoryFileStream_DoClose

// @f4 0x141b8e550
namespace ns_BSResource_MemoryFileStream_DoCreateAsync {
template <class T> class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileStream;
class AsyncStream;

// DoCreateAsync is unsupported for this stream or location.
ErrorCode BSResource_MemoryFileStream_DoCreateAsync(const MemoryFileStream*, BSTSmartPointer<AsyncStream>&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_MemoryFileStream_DoCreateAsync

// @f4 0x141b8e560
namespace ns_BSResource_MemoryFileStream_DoGetInfo {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileStream;
class Info;

// DoGetInfo is unsupported for this stream or location.
ErrorCode BSResource_MemoryFileStream_DoGetInfo(MemoryFileStream*, Info&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_MemoryFileStream_DoGetInfo

// @f4 0x141b8e570
namespace ns_BSResource_MemoryFileStream_DoGetName {
void BSFixedString_operator_assign_BSFixedString(void* target, void* source);

struct Inner {
    char unk00[0x10];
    char part[8];  // 10
};

struct Object {
    void* unk00;            // 00
    void* unk08;            // 08
    Inner* inner; // 10
};

// src: reasoned; BSFixedString_operator_assign_BSFixedString into the target from the inner +0x10 part; returns true (a visitor). Name unknown.
bool BSResource_MemoryFileStream_DoGetName(const Object* object, void* target)
{
    BSFixedString_operator_assign_BSFixedString(target, object->inner->part);
    return true;
}
}   // namespace ns_BSResource_MemoryFileStream_DoGetName

// @f4 0x141b8e590
namespace ns_BSResource_MemoryFileStream_DoOpen {
namespace BSResource
{
// src: RTTI
class MemoryFileStream
{
public:
    int32_t DoOpen();

    uint8_t unk00[0x18];
    void*   data; // 0x18
};
}

// Virtual slot 1: detaches the data. Always succeeds (0).
int32_t BSResource::MemoryFileStream::DoOpen()
{
    data = NULL;
    return 0;
}
}   // namespace ns_BSResource_MemoryFileStream_DoOpen

// @f4 0x141b8e5a0
namespace ns_BSResource_MemoryFileStream_DoRead {
struct Buffer
{
    uint8_t unknown000[0x8];
    size_t capacity;
    uint8_t unknown010[0x8];
    uint8_t unknown018[1];
};

struct Object
{
    uint8_t unknown000[0x10];
    Buffer* buffer;
    size_t position;
};

int BSResource_MemoryFileStream_DoRead(Object* object, void* destination, size_t count, size_t* bytesRead)
{
    size_t position = object->position;
    size_t end = position + count;
    Buffer* buffer = object->buffer;
    if (end > buffer->capacity)
        end = buffer->capacity;
    size_t copied = end - position;
    if (copied != 0)
        memcpy_s(destination, copied, &buffer->unknown018[position], copied);
    object->position = end;
    *bytesRead = copied;
    return 0;
}
}   // namespace ns_BSResource_MemoryFileStream_DoRead

// @f4 0x141b8e610
namespace ns_BSResource_MemoryFileStream_DoReadAt {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct BSResource_MemoryFileStream_DoReadAt_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" int BSResource_MemoryFileStream_DoReadAt(BSResource_MemoryFileStream_DoReadAt_Struct* self, void* dest, uint64_t offset, uint64_t count, uint64_t* out)
{
    uint64_t total = offset + count;
    uint8_t* base = reinterpret_cast<uint8_t*>(self->unk10);
    void* destPtr = dest;
    uint64_t limit = *reinterpret_cast<uint64_t*>(base + 8);
    if (total > limit) {
        total = limit;
    }
    uint64_t size = total - count;
    if (size != 0) {
        count += 0x18;
        memcpy_s(destPtr, size, base + count, size);
    }
    *out = size;
    return 0;
}
}   // namespace ns_BSResource_MemoryFileStream_DoReadAt

// @f4 0x141b8e660
namespace ns_BSResource_MemoryFileStream_DoSeek {
// src: RTTI (BSResource::MemoryFileStream). Virtual slot 9 (seek): moves the position relative to the start (0),
// the current position (1) or the end (2) of the memory block, clamped to [0, size]; reports the new position and
// succeeds (0).

namespace BSResource {

struct MemoryBlock
{
    void* data;     // 00
    int64_t size;   // 08
};

// src: RTTI (BSResource::MemoryFileStream)
class MemoryFileStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual uint32_t DoSeek(int64_t offset, uint32_t origin, uint64_t* newPosition);   // slot 9

    char unk08[0x10 - 0x08];
    MemoryBlock* block;   // 10
    int64_t position;              // 18
};

uint32_t MemoryFileStream::DoSeek(int64_t offset, uint32_t origin, uint64_t* newPosition)
{
    int64_t target = position;
    int64_t size = block->size;
    switch (origin) {
    case 0:
        target = offset;
        break;
    case 1:
        target += offset;
        break;
    case 2:
        target = size + offset;
        break;
    }
    if (target < 0)
        target = 0;
    else if (target >= size)
        target = size;
    position = target;
    *newPosition = target;
    return 0;
}

}   // BSResource
}   // namespace ns_BSResource_MemoryFileStream_DoSeek

// @f4 0x141b8e6b0
namespace ns_BSResource_MemoryFileStream_DoWrite {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileStream;

// DoWrite is unsupported for this stream or location.
ErrorCode BSResource_MemoryFileStream_DoWrite(const MemoryFileStream*, const void*, uint64_t, uint64_t&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_MemoryFileStream_DoWrite

// @f4 0x141b8e6c0
namespace ns_BSTHashMapBase_GetAt_BSResourceMemoryFiles {
struct Obj20 {
    uint8_t unk00[0x20];
    void* ptr20;
};

struct Outer08 {
    uint8_t unk00[8];
    Obj20 sub08;
};

extern void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(uint32_t* out, void* a2, uint32_t c, uint32_t zero);
extern uint8_t* BSTScatterTableKernel_GetAt_BSResourceMemoryFiles_2(Obj20* self, void* ptr20, uint32_t val, void* a2);
extern void BSTSmartPointer_operator_assign_BSResourceMemoryFiles(void* a3, void* sub);

bool lookup_and_copy_08(Outer08* self, void* a2, void* a3) {
    Obj20* sub = &self->sub08;
    uint32_t local;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&local, a2, 0xc, 0);
    uint8_t* found = BSTScatterTableKernel_GetAt_BSResourceMemoryFiles_2(sub, sub->ptr20, local, a2);
    bool ok = (found != nullptr);
    if (ok) {
        BSTSmartPointer_operator_assign_BSResourceMemoryFiles(a3, found + 0x10);
    }
    return ok;
}
}   // namespace ns_BSTHashMapBase_GetAt_BSResourceMemoryFiles

// @f4 0x141b8e730
namespace ns_BSTScatterTableKernel_GetAt_BSResourceMemoryFiles_2 {
// 12-byte key: a 64-bit id stored as two dwords, then a 32-bit part.
struct TripleKey {
    uint32_t low;
    uint32_t high;
    uint32_t extra;

    uint64_t GetID() const { return (static_cast<uint64_t>(high) << 32) | low; }
    bool operator==(const TripleKey& other) const { return (GetID() == other.GetID()) & (extra == other.extra); }
};

struct TripleEntry {
    TripleKey key;        // 0x00
    uint32_t unk0C;       // 0x0C
    void* value;          // 0x10
    TripleEntry* next;    // 0x18
};

struct TripleTable {
    uint32_t unk00;
    uint32_t capacity;    // 0x04
    uint32_t free;        // 0x08
    uint32_t unk0C;
    TripleEntry* sentinel; // 0x10
};

TripleEntry* BSTScatterTableKernel_GetAt_BSResourceMemoryFiles_2(TripleTable* table, TripleEntry* entries, uint32_t hash, const TripleKey* key)
{
    TripleEntry* result = 0;
    if (entries) {
        TripleEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSResourceMemoryFiles_2

// @f4 0x141b8e7b0
namespace ns_BSTScatterTableBase_GetAtImpl_BSResourceMemoryFiles {
struct Obj20 {
    uint8_t unk00[0x20];
    void* ptr20;
};

extern void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(uint32_t* out, void* a2, uint32_t c, uint32_t zero);
extern uint8_t* BSTScatterTableKernel_GetAt_BSResourceMemoryFiles_2(Obj20* self, void* ptr20, uint32_t val, void* a2);
extern void BSTSmartPointer_operator_assign_BSResourceMemoryFiles(void* a3, void* sub);

bool lookup_and_copy(Obj20* self, void* a2, void* a3) {
    uint32_t local;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&local, a2, 0xc, 0);
    uint8_t* found = BSTScatterTableKernel_GetAt_BSResourceMemoryFiles_2(self, self->ptr20, local, a2);
    bool ok = (found != nullptr);
    if (ok) {
        BSTSmartPointer_operator_assign_BSResourceMemoryFiles(a3, found + 0x10);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSResourceMemoryFiles

// @f4 0x141b8e820
namespace ns_BSTScatterTableKernel_GetNewEntry_BSResourceMemoryFiles {
// Scatter-table entry: 0x20 bytes, chain link at +0x18.
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    uint64_t unk10;
    ScatterEntry* next;
};

// Scatter-table header: capacity, free count and the last free slot searched.
struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;

    ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSResourceMemoryFiles(ScatterEntry* entries);
};

// Walks backwards from the last free slot to the next unused entry and takes it.
ScatterEntry* ScatterTable::BSTScatterTableKernel_GetNewEntry_BSResourceMemoryFiles(ScatterEntry* entries)
{
    ScatterEntry* result = 0;
    if (free) {
        uint32_t mask = capacity - 1;
        do {
            lastFree = (lastFree - 1) & mask;
            ScatterEntry* entry = &entries[lastFree];
            if (!entry->next)
                result = entry;
        } while (!result);
        --free;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSResourceMemoryFiles

// @f4 0x141b8e870
namespace ns_BSTScatterTableKernel_HashToEntry_BSResourceMemoryFiles {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSResourceMemoryFiles(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSResourceMemoryFiles

// @f4 0x141b8e890
namespace ns_BSTScatterTableKernel_HashToEntry_BSResourceMemoryFiles_2 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSResourceMemoryFiles_2(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSResourceMemoryFiles_2

// @f4 0x141b8e8b0
namespace ns_BSTScatterTableKernel_HashToIndex_BSResourceMemoryFiles {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSResourceMemoryFiles(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSResourceMemoryFiles

// @f4 0x141b8e8c0
namespace ns_BSTScatterTableKernel_InitializeTable_BSResourceMemoryFiles {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void BSTScatterTableKernel_InitializeTable_BSResourceMemoryFiles(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BSResourceMemoryFiles

// @f4 0x141b8e8e0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSResourceMemoryFiles {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSResourceMemoryFiles()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSResourceMemoryFiles

// @f4 0x141b8e8f0
namespace ns_BSResource_MemoryFileBuffer_QData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* BSResource_MemoryFileBuffer_QData(UnkObject* self) {
    return &self->unk18;
}
}   // namespace ns_BSResource_MemoryFileBuffer_QData

// @f4 0x141b8e900
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BSResourceMemoryFiles {
// Returns its argument unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_BSResourceMemoryFiles(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BSResourceMemoryFiles

// @f4 0x141b8e910
namespace ns_BSTScatterTableEntry_QKey_BSResourceMemoryFiles {
void* BSTScatterTableEntry_QKey_BSResourceMemoryFiles(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BSResourceMemoryFiles

// @f4 0x141b8e920
namespace ns_BSResource_MemoryFileBuffer_QName {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSResource_MemoryFileBuffer_QName(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_BSResource_MemoryFileBuffer_QName

// @f4 0x141b8e930
namespace ns_BSResource_MemoryFileBuffer_QSize {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSResource_MemoryFileBuffer_QSize(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSResource_MemoryFileBuffer_QSize

// @f4 0x141b8e940
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSResourceMemoryFiles {
extern char BSTScatterTableKernel_deadbeef_362;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSResourceMemoryFiles() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSResourceMemoryFiles() const
{
    return &BSTScatterTableKernel_deadbeef_362;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSResourceMemoryFiles

// @f4 0x141b8e950
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSResourceMemoryFiles {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSTScatterTableDefaultKVStorage_QValue_BSResourceMemoryFiles(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSResourceMemoryFiles

// @f4 0x141b8e960
namespace ns_BSTScatterTableEntry_QValue_BSResourceMemoryFiles {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSTScatterTableEntry_QValue_BSResourceMemoryFiles(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSResourceMemoryFiles

// @f4 0x141b8e970
namespace ns_BSTScatterTableBase_Rehash_BSResourceMemoryFiles {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSResourceMemoryFiles
{
    unsigned int key[3];
    unsigned int padkey[1];
    void* value[1];
    Entry_BSTScatterTableBase_Rehash_BSResourceMemoryFiles* next;
};

struct Table_BSTScatterTableBase_Rehash_BSResourceMemoryFiles
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSResourceMemoryFiles* entries;
};

void BSTScatterTableKernel_SetAt_BSResourceMemoryFiles_2(Table_BSTScatterTableBase_Rehash_BSResourceMemoryFiles* table, Entry_BSTScatterTableBase_Rehash_BSResourceMemoryFiles* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSResourceMemoryFiles* source);

void BSTScatterTableBase_Rehash_BSResourceMemoryFiles(Table_BSTScatterTableBase_Rehash_BSResourceMemoryFiles* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSResourceMemoryFiles* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSResourceMemoryFiles* entries = (Entry_BSTScatterTableBase_Rehash_BSResourceMemoryFiles*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSResourceMemoryFiles), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BSResourceMemoryFiles* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&hash, e->key, sizeof(e->key), 0);
                BSTScatterTableKernel_SetAt_BSResourceMemoryFiles_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSResourceMemoryFiles

// @f4 0x141b8ea90
namespace ns_BSTSmartPointerIntrusiveRefCount_BSResource_MemoryFileBuffer_Release {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    volatile long refCount;
    uint8_t unk04[0xc];
    uint8_t unk10[0x10];
};

extern "C" void BSTSmartPointerIntrusiveRefCount_BSResource_MemoryFileBuffer_Release(Cls* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        BSFixedString_dtor(self->unk10);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSResource_MemoryFileBuffer_Release

// @f4 0x141b8eae0
namespace ns_BSTHashMapBase_RemoveAt_BSResourceMemoryFiles {
namespace BSResource {

// src: PC_PDB_2019 (BSResource::ID)
class ID {
public:
    uint32_t m_uiFile;    // +0x00
    uint32_t m_uiExt;     // +0x04
    unsigned int uiDir;   // +0x08
};

}

// src: PC_PDB_2019 (BSTSmartPointer<...>)
class BSTSmartPointer {
public:
    void* pPtr;   // +0x00
};

// src: PC_PDB_2019 (BSTDefaultScatterTable)
class BSTDefaultScatterTable {
public:
    uint8_t m_pad000[0x20];
    void* m_pEntry;   // +0x20
};

// src: PC_PDB_2019 0x141b8eae0 (BSTHashMapBase<...>)
class BSTHashMapBase {
public:
    uint8_t m_pad000[8];
    BSTDefaultScatterTable m_table;   // +0x08

    bool RemoveAt(const BSResource::ID& arKey, BSTSmartPointer& arOut);
};

// BSCRC32::GenerateCRC(hash&, data, size, init).  src: traced callee 0x141b10740
extern "C" void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(unsigned int& arHash, const void* apData,
                              unsigned int auiSize, unsigned int auiInit);

// BSTScatterTableKernel::ConditionalRemoveAt(entry, hash, key, functor).
// src: traced callee 0x141b8d570
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_BSResourceMemoryFiles(void* apTable, void* apEntry, unsigned int auiHash,
                              const void* apKey, void* apFunctor);

// src: PC_PDB_2019 (AlwaysMatchExtractValueFunctor)
struct AlwaysMatchExtractValueFunctor {
    BSTSmartPointer* pOut;   // +0x00

    AlwaysMatchExtractValueFunctor(BSTSmartPointer& arOut) : pOut(&arOut) {}
};

// Removes the entry for the id from the map and moves its value into arOut.
//
// The reference local to the scatter table is load-bearing: it makes cl form
// `lea rsi,[rcx+8]` once (the table at this+8) and address everything through
// rsi, instead of using `this` and adding 8 at the call.
bool BSTHashMapBase::RemoveAt(const BSResource::ID& arKey, BSTSmartPointer& arOut)
{
    BSTDefaultScatterTable& rTable = m_table;

    unsigned int uiHash;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(uiHash, &arKey, 12, 0);

    AlwaysMatchExtractValueFunctor functor(arOut);
    return BSTScatterTableKernel_ConditionalRemoveAt_BSResourceMemoryFiles(&rTable, rTable.m_pEntry, uiHash, &arKey, &functor);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BSResourceMemoryFiles

// @f4 0x141b8eb40
namespace ns_BSTScatterTableKernel_RemoveAt_BSResourceMemoryFiles {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BSResourceMemoryFiles(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BSResourceMemoryFiles(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_BSResourceMemoryFiles(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSResourceMemoryFiles

// @f4 0x141b8eb70
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSResourceMemoryFiles {
struct TripleKey
{
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct TripleEntry;

void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(uint32_t& crc, const void* data, uint32_t size, uint32_t seed);

struct TripleScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    TripleEntry* sentinel;
    void* unk18;
    TripleEntry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt_BSResourceMemoryFiles(TripleEntry* table, uint32_t hash, const TripleKey& key, void* const& value);
    bool BSTScatterTableBase_RemoveAtImpl_BSResourceMemoryFiles(const TripleKey& key, void* value);
};

bool TripleScatterTable::BSTScatterTableBase_RemoveAtImpl_BSResourceMemoryFiles(const TripleKey& key, void* value)
{
    uint32_t crc;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(crc, &key, sizeof(TripleKey), 0);
    void* item = value;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSResourceMemoryFiles(entries, crc, key, item);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSResourceMemoryFiles

// @f4 0x141b8ec10
namespace ns_BSTScatterTableKernel_SetAt_BSResourceMemoryFiles_2 {
struct ScatterEntry {
    uint8_t key[12];
    uint8_t val[12];
    ScatterEntry* next;
};

struct ScatterTable;

extern void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(uint32_t* outHash, const void* data, uint32_t len, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    __forceinline ScatterEntry* GetNewEntry(ScatterEntry* entries) {
        ScatterEntry* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry);
};

// src: PC_PDB_2019 0x141b8ec10
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&existingHash, &entry->key, 12, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSResourceMemoryFiles_2

// @f4 0x141b8edb0
namespace ns_BSTScatterTableBase_SetAtImpl_BSResourceMemoryFiles_2 {
// Object layout as used here: a pointer at +0x20 is passed on to the helper.
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

extern void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(uint32_t* result, void* key, uint32_t size, void* extra);
extern void BSTScatterTableBase_Rehash_BSResourceMemoryFiles(Owner* owner);
extern bool BSTScatterTableKernel_SetAt_BSResourceMemoryFiles(Owner* owner, void* link, uint32_t checksum, void* key, void* buffer, void* out);

// Retries the keyed lookup until it succeeds, resetting the owner between attempts.
bool BSTScatterTableBase_SetAtImpl_BSResourceMemoryFiles_2(Owner* owner, void* key, void* buffer) {
    uint32_t checksum;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&checksum, key, 12, 0);
    uint32_t value = checksum;
    uint8_t result;
    bool done = BSTScatterTableKernel_SetAt_BSResourceMemoryFiles(owner, owner->field_20, value, key, buffer, &result);
    while (!done) {
        BSTScatterTableBase_Rehash_BSResourceMemoryFiles(owner);
        done = BSTScatterTableKernel_SetAt_BSResourceMemoryFiles(owner, owner->field_20, value, key, buffer, &result);
    }
    return done;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSResourceMemoryFiles_2
