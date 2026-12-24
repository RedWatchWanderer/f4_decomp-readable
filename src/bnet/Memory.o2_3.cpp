// Functions of bnet/Memory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <utility>
#include <winhttp.h>
#include <memory>

// @f4 0x1425ad2b0
namespace ns_bnet_impl_Memory_PlacementNew {
// A 32-bit value.
struct Value
{
	unsigned int m_value;  // 00

	Value(const Value& a_other) : m_value(a_other.m_value) {}
};

// Constructs a copy of the value in place at the given storage (placement new; nothing for null storage).
Value* bnet_impl_Memory_PlacementNew(void* a_where, const Value& a_value)
{
	return new (a_where) Value(a_value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew

// @f4 0x1425ad2c0
namespace ns_bnet_impl_Memory_PlacementNew_2 {
// A 32-bit value.
struct Value
{
	unsigned int m_value;  // 00

	Value(const Value& a_other) : m_value(a_other.m_value) {}
};

// Constructs a copy of the value in place at the given storage (placement new; nothing for null storage).
Value* bnet_impl_Memory_PlacementNew_2(void* a_where, const Value& a_value)
{
	return new (a_where) Value(a_value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_2

// @f4 0x1425fbb30
namespace ns_bnet_impl_Memory_Deleter_bnet_BaseCallback {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_BaseCallback

// @f4 0x142620cc0
namespace ns_bnet_impl_Memory_Delete_21 {
struct Resource;

void bnet_impl_FixedVector_dtor_15(Resource* resource);

// Imported memory release routine.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

// Releases what the resource holds, then frees the resource itself.
void bnet_impl_Memory_Delete_21(Resource* resource)
{
    if (resource)
    {
        bnet_impl_FixedVector_dtor_15(resource);
        bnet_impl_detail_ToValue_ctor_helper(resource);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_21

// @f4 0x142620cf0
namespace ns_bnet_impl_Memory_Delete_bnet_UgcPagedContentListResult {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct bnet_impl_Memory_Delete_bnet_UgcPagedContentListResult_Struct {
    void* unk00;
    void (*unk08)(void*);
};

extern "C" void bnet_impl_Memory_Delete_bnet_UgcPagedContentListResult(bnet_impl_Memory_Delete_bnet_UgcPagedContentListResult_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void (*callback)(void*) = self->unk08;
    if (callback != nullptr) {
        callback(self->unk00);
    }
    self->unk00 = nullptr;
    reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self);
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_UgcPagedContentListResult

// @f4 0x142620d30
namespace ns_bnet_impl_Memory_Deleter_21 {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_FixedVector_dtor_15(void* apArg1);

void bnet_impl_Memory_Deleter_21(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_impl_FixedVector_dtor_15(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_21

// @f4 0x142620d60
namespace ns_bnet_impl_Memory_Deleter_bnet_UgcPagedContentListResult {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct bnet_impl_Memory_Delete_bnet_UgcPagedContentListResult_Struct {
    void* unk00;
    void (*unk08)(void*);
};

extern "C" void bnet_impl_Memory_Deleter_bnet_UgcPagedContentListResult(bnet_impl_Memory_Delete_bnet_UgcPagedContentListResult_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void (*callback)(void*) = self->unk08;
    if (callback != nullptr) {
        callback(self->unk00);
    }
    self->unk00 = nullptr;
    reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self);
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_UgcPagedContentListResult

// @f4 0x142620da0
namespace ns_bnet_impl_Memory_New_177 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
struct Block {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x1568];
};

// Clears the block's first four pointers.
inline Block* InitBlock(Block* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x12bd00-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block* bnet_impl_Memory_New_158()
{
    void* memory = bnet_impl_Memory_s_allocator(0x12bd00);
    return memory ? InitBlock(static_cast<Block*>(memory)) : 0;
}
}   // namespace ns_bnet_impl_Memory_New_177

// @f4 0x142620de0
namespace ns_bnet_impl_Memory_New_178 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);  // src: reasoned, allocator pointer

// src: reasoned
struct Pair2 {
    void* a; void* b;
    Pair2(Pair2& o) : a(o.a), b(o.b) { o.a = 0; o.b = 0; }
};

// src: reasoned
class Node28 {
public:
    Pair2 head;
    void* v0;
    void* v1;
    void* v2;
    Node28(Pair2& h, void* x, void* y, void* z) : head(h), v0(x), v1(y), v2(z) {}
    static void* operator new(size_t size) throw() { return bnet_impl_Memory_s_allocator(size); }
};

// src: reasoned
Node28* bnet_impl_Memory_New_159(Pair2* h, void** x, void** y, void** z) throw() {
    return new Node28(*h, *x, *y, *z);
}
}   // namespace ns_bnet_impl_Memory_New_178

// @f4 0x142620e60
namespace ns_bnet_impl_Memory_PlacementDelete_bnet_VCCS_AssociatedMedia {
extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper)(uint64_t);

void bnet_impl_Memory_PlacementDelete_bnet_VCCS_AssociatedMedia(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf0);
        if (!(value131 == 0)) {
            bnet_impl_detail_ToValue_ctor_helper(value131);
            *reinterpret_cast<uint64_t*>(arg1 + 0xf0) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0xf8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x100) = static_cast<uint64_t>(0);
        }
        const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        if (!(value591 == 0)) {
            bnet_impl_detail_ToValue_ctor_helper(value591);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
        }
    }
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_bnet_VCCS_AssociatedMedia

// @f4 0x142620ee0
namespace ns_bnet_impl_Memory_PlacementDelete_bnet_MediaImageFile {
struct OwnedBlock
{
    void* data;
    void* unk08;
    void* unk10;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

void bnet_impl_Memory_PlacementDelete_bnet_MediaImageFile(OwnedBlock* block)
{
    if (block != nullptr)
    {
        if (block->data != nullptr)
        {
            bnet_impl_detail_ToValue_ctor_helper(block->data);
            block->data = nullptr;
            block->unk08 = nullptr;
            block->unk10 = nullptr;
        }
    }
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_bnet_MediaImageFile

// @f4 0x142620f10
namespace ns_bnet_impl_Memory_PlacementDelete_bnet_MediaLink {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    void* ptr00;
    void* ptr08;
    void* ptr10;
    uint8_t unk18[0x58];
    void* ptr70;
    void* ptr78;
    void* ptr80;
};

extern "C" void bnet_impl_Memory_PlacementDelete_bnet_MediaLink(Cls* self)
{
    if (self == nullptr) {
        return;
    }
    void* p70 = self->ptr70;
    if (p70 != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(p70);
        self->ptr70 = nullptr;
        self->ptr78 = nullptr;
        self->ptr80 = nullptr;
    }
    void* p00 = self->ptr00;
    if (p00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(p00);
        self->ptr00 = nullptr;
        self->ptr08 = nullptr;
        self->ptr10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_bnet_MediaLink
