// Functions of bsplatform/BSBNetAccountManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <cstdint>
#include <vector>
#include <stdint.h>
#include <new>
#include <xutility>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x1425c2640
namespace ns_bnet_impl_detail_FixedString_capacity_BSBNetAccountManager_3 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr5F(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x5f;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_BSBNetAccountManager_3

// @f4 0x1425c2660
namespace ns_bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_capacity {
// Three positions in an array of uint32_t.  src: reasoned name
struct Span {
    uint32_t* first;
    uint32_t* second;
    uint32_t* third;

    int64_t bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_capacity() const;
};

// The count from first to third, or 16 when the span is empty.
int64_t Span::bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_capacity() const
{
    return first != second ? third - first : 16;
}
}   // namespace ns_bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_capacity

// @f4 0x1425c2680
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_capacity {
struct ObjectWithRange {
  const uint32_t *begin;
  void *unk08;
  const uint32_t *end;
};

int64_t std_vector_int_bnet_impl_StdAllocator_int_capacity(const ObjectWithRange *object) {
  return object->end - object->begin;
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_capacity

// @f4 0x1425c2690
namespace ns_bnet_impl_FixedVector_cbegin_BSBNetAccountManager {
struct Entry;

struct EntryBuffer
{
    Entry* begin;
    Entry* end;
    Entry* capacityEnd;
    size_t inlineCount;
    uint8_t inlineStorage[sizeof(void*)];

    Entry* bnet_impl_FixedVector_cbegin_BSBNetAccountManager();
};

Entry* EntryBuffer::bnet_impl_FixedVector_cbegin_BSBNetAccountManager()
{
    Entry* first = begin;
    if (first == end)
        first = reinterpret_cast<Entry*>(inlineStorage);
    return first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_BSBNetAccountManager

// @f4 0x1425c26a0
namespace ns_std_vector_cbegin {
void* std_vector_cbegin(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace ns_std_vector_cbegin

// @f4 0x1425c26b0
namespace ns_bnet_impl_FixedVector_cend_BSBNetAccountManager {
uint64_t bnet_impl_FixedVector_cend_BSBNetAccountManager(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value2 == value3)) {
        return ((value1 * 0x128) + value2);
    }
    return (((value1 * 0x128) + 0x20) + arg1);
}
}   // namespace ns_bnet_impl_FixedVector_cend_BSBNetAccountManager

// @f4 0x1425c26d0
namespace ns_std_vector_cend {
struct PointerStruct {
    void* padding;
    void* data;
};

void* std_vector_cend(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace ns_std_vector_cend

// @f4 0x1425c26e0
namespace ns_bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_clear {
struct Vector;
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(Vector* container); // import: std::_Container_base0::_Orphan_all

// A std::vector-shaped buffer with an extra field at 0x18.
struct Vector
{
    void bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_clear(); // clear

    void* first; // 0x00
    void* last;  // 0x08
    void* end;   // 0x10
    void* unk18; // 0x18
};

void Vector::bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_clear()
{
    if (first != last)
    {
        imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
        last = first;
    }
    unk18 = NULL;
}
}   // namespace ns_bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_clear

// @f4 0x1425c2720
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_clear {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

struct Vector : public std::_Container_base0 {
    void* first;
    void* last;
};

// Clears the vector: orphans its iterators and sets its end to its start.
void std_vector_int_bnet_impl_StdAllocator_int_clear(Vector* vector)
{
    vector->_Orphan_all();
    vector->last = vector->first;
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_clear

// @f4 0x1425c2790
namespace ns_std_allocator_deallocate_BSBNetAccountManager {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSBNetAccountManager(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSBNetAccountManager

// @f4 0x1425c27d0
namespace ns_std_allocator_deallocate_BSBNetAccountManager_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSBNetAccountManager_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSBNetAccountManager_2

// @f4 0x1425c2810
namespace ns_std_allocator_deallocate_BSBNetAccountManager_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSBNetAccountManager_3(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSBNetAccountManager_3

// @f4 0x1425c2850
namespace ns_std_allocator_deallocate_BSBNetAccountManager_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSBNetAccountManager_4(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_deallocate_BSBNetAccountManager_4

// @f4 0x1425c28c0
namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) * 3;
        uint64_t base = self->unk_0x00;
        *dest = base + (offset << 4);
    }

    return dest;
}
}   // namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_end

// @f4 0x1425c28f0
namespace ns_std_vector_end_BSBNetAccountManager {
struct PointerStruct {
    void* padding;
    void* data;
};

void* std_vector_end_BSBNetAccountManager(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace ns_std_vector_end_BSBNetAccountManager

// @f4 0x1425c2900
namespace ns_bnet_UniquePtr_get_BSBNetAccountManager {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get_BSBNetAccountManager(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_UniquePtr_get_BSBNetAccountManager

// @f4 0x1425c2910
namespace ns_bnet_UniquePtr_bnet_impl_Vector_bnet_Entitlements_Item_get {
__int64 bnet_UniquePtr_bnet_impl_Vector_bnet_Entitlements_Item_get(const __int64* value)
{
    return *value;
}
}   // namespace ns_bnet_UniquePtr_bnet_impl_Vector_bnet_Entitlements_Item_get

// @f4 0x1425c2920
namespace ns_bnet_UniquePtr_bnet_AccountLinkingResult_get {
__int64 bnet_UniquePtr_bnet_AccountLinkingResult_get(const __int64* value)
{
    return *value;
}
}   // namespace ns_bnet_UniquePtr_bnet_AccountLinkingResult_get

// @f4 0x1425c2930
namespace ns_bnet_UniquePtr_bnet_AccountResult_get {
__int64 bnet_UniquePtr_bnet_AccountResult_get(const __int64* value)
{
    return *value;
}
}   // namespace ns_bnet_UniquePtr_bnet_AccountResult_get

// @f4 0x1425c2940
namespace ns_bnet_UniquePtr_bnet_ExternalAccountInfo_get {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_bnet_ExternalAccountInfo_get(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_UniquePtr_bnet_ExternalAccountInfo_get

// @f4 0x1425c2950
namespace ns_bnet_UniquePtr_bnet_User_get {
__int64 bnet_UniquePtr_bnet_User_get(const __int64* value)
{
    return *value;
}
}   // namespace ns_bnet_UniquePtr_bnet_User_get

// @f4 0x1425c2960
namespace ns_bnet_impl_detail_FixedString_length_BSBNetAccountManager {
// The block whose pointer field at offset 0x18 this accessor reads.
struct OwnedBlockL {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the pointer stored at offset 0x18 of the block.
void* bnet_impl_detail_FixedString_length_BSBNetAccountManager(OwnedBlockL* self)
{
    return self->unk18;
}
}   // namespace ns_bnet_impl_detail_FixedString_length_BSBNetAccountManager

// @f4 0x1425c2970
namespace ns_bnet_impl_detail_FixedString_length_BSBNetAccountManager_2 {
// The block whose pointer field at offset 0x18 this accessor reads.
struct OwnedBlockM {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the pointer stored at offset 0x18 of the block.
void* bnet_impl_detail_FixedString_length_BSBNetAccountManager_2(OwnedBlockM* self)
{
    return self->unk18;
}
}   // namespace ns_bnet_impl_detail_FixedString_length_BSBNetAccountManager_2

// @f4 0x1425c2980
namespace ns_bnet_impl_detail_FixedString_length_BSBNetAccountManager_3 {
struct PointerView
{
    void *field00;
    void *field08;
    void *field10;
    void *value;
};

void *bnet_impl_detail_FixedString_length_BSBNetAccountManager_3(const PointerView *object)
{
    return object->value;
}
}   // namespace ns_bnet_impl_detail_FixedString_length_BSBNetAccountManager_3

// @f4 0x1425c2990
namespace ns_bnet_impl_StdAllocator_int_max_size {
// Returns the constant.
uint64_t bnet_impl_StdAllocator_int_max_size()
{
    return 0x3fffffffffffffffULL;
}
}   // namespace ns_bnet_impl_StdAllocator_int_max_size

// @f4 0x1425c29a0
namespace ns_std_Wrap_alloc_bnet_impl_StdAllocator_int_max_size {
// Returns the constant.
uint64_t std_Wrap_alloc_bnet_impl_StdAllocator_int_max_size()
{
    return 0x3fffffffffffffffULL;
}
}   // namespace ns_std_Wrap_alloc_bnet_impl_StdAllocator_int_max_size

// @f4 0x1425c29b0
namespace ns_std_allocator_traits_bnet_impl_StdAllocator_int_max_size {
// Returns the constant.
uint64_t std_allocator_traits_bnet_impl_StdAllocator_int_max_size()
{
    return 0x3fffffffffffffffULL;
}
}   // namespace ns_std_allocator_traits_bnet_impl_StdAllocator_int_max_size

// @f4 0x1425c29c0
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_max_size {
// Returns the constant.
uint64_t std_vector_int_bnet_impl_StdAllocator_int_max_size()
{
    return 0x3fffffffffffffffULL;
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_max_size

// @f4 0x1425c29d0
namespace ns_bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_push_back {
extern "C" void bnet_impl_FixedVector_CopyStaticToDynamic_BSBNetAccountManager(void* self, uint64_t count);
extern "C" void std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(void* self, void* value);

struct Cls {
    void* begin;
    void* end;
    uint8_t unk10[8];
    uint64_t count;
    uint8_t unk20[0x1c];
    uint32_t inlineData[1];
};

extern "C" void bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_push_back(Cls* self, uint32_t* value)
{
    void* end = self->end;
    if (self->begin == end) {
        uint64_t next = self->count + 1;
        if (next > 0x10) {
            bnet_impl_FixedVector_CopyStaticToDynamic_BSBNetAccountManager(self, next);
            std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(self, value);
            self->count = (reinterpret_cast<uint8_t*>(self->end) - reinterpret_cast<uint8_t*>(self->begin)) >> 2;
            return;
        }
        uint32_t* slot = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x1c + next * 4);
        if (slot != nullptr) {
            *slot = *value;
        }
        self->count += 1;
        return;
    }
    std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(self, value);
    self->count = (reinterpret_cast<uint8_t*>(self->end) - reinterpret_cast<uint8_t*>(self->begin)) >> 2;
}
}   // namespace ns_bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_push_back

// @f4 0x1425c2a50
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager {
// A std::vector<uint32_t> (VC11 layout: first, last, end).
struct UIntVector {
    uint32_t* first;  // 00
    uint32_t* last;   // 08
    uint32_t* end;    // 10

    void std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager(const uint32_t& value);
};
// vector::_Reserve(count).
void std_vector_int_bnet_impl_StdAllocator_int_Reserve_u_int64(UIntVector* vector, size_t count);

// src: VC11 <vector> - std::vector<uint32_t>::push_back (handles a value that lives inside the vector).
void UIntVector::std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager(const uint32_t& value)
{
    if (&value < last && first <= &value)
    {
        size_t index = &value - first;
        if (last == end)
        {
            std_vector_int_bnet_impl_StdAllocator_int_Reserve_u_int64(this, 1);
        }
        new (last) uint32_t(first[index]);
        ++last;
    }
    else
    {
        if (last == end)
        {
            std_vector_int_bnet_impl_StdAllocator_int_Reserve_u_int64(this, 1);
        }
        new (last) uint32_t(value);
        ++last;
    }
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager

// @f4 0x1425c2ae0
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2 {
// A std::vector<uint32_t> (VC11 layout: first, last, end).
struct UIntVector {
    uint32_t* first;  // 00
    uint32_t* last;   // 08
    uint32_t* end;    // 10

    void std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(const uint32_t& value);
};
// vector::_Reserve(count).
void std_vector_int_bnet_impl_StdAllocator_int_Reserve_u_int64(UIntVector* vector, size_t count);

// src: VC11 <vector> - std::vector<uint32_t>::push_back (handles a value that lives inside the vector).
void UIntVector::std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(const uint32_t& value)
{
    if (&value < last && first <= &value)
    {
        size_t index = &value - first;
        if (last == end)
        {
            std_vector_int_bnet_impl_StdAllocator_int_Reserve_u_int64(this, 1);
        }
        new (last) uint32_t(first[index]);
        ++last;
    }
    else
    {
        if (last == end)
        {
            std_vector_int_bnet_impl_StdAllocator_int_Reserve_u_int64(this, 1);
        }
        new (last) uint32_t(value);
        ++last;
    }
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2

// @f4 0x1425c2b70
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_reserve_BSBNetAccountManager {
struct IndexVector
{
    uint32_t* begin;
    uint32_t* end;
    uint32_t* capacityEnd;
};

void std_vector_int_bnet_impl_StdAllocator_int_Reallocate(IndexVector* vector, size_t capacity);

void std_vector_int_bnet_impl_StdAllocator_int_reserve_BSBNetAccountManager(IndexVector* vector, size_t capacity)
{
    if (static_cast<size_t>(vector->capacityEnd - vector->begin) < capacity) {
        if (capacity > SIZE_MAX / sizeof(*vector->begin))
            std::_Xlength_error("vector<T> too long");
        std_vector_int_bnet_impl_StdAllocator_int_Reallocate(vector, capacity);
    }
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_reserve_BSBNetAccountManager

// @f4 0x1425c2bb0
namespace ns_bnet_UniquePtr_bnet_ExternalAuthInfo_reset {
typedef void (*ReleaseFunction)(void* handle);

// Handle paired with the function that releases it.
struct ManagedHandle
{
    void* handle;
    ReleaseFunction release;  // 0x08

    void bnet_UniquePtr_bnet_ExternalAuthInfo_reset();
};

// Releases the handle (when a release function is set) and clears it.
void ManagedHandle::bnet_UniquePtr_bnet_ExternalAuthInfo_reset()
{
    if (release)
        release(handle);
    handle = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_ExternalAuthInfo_reset

// @f4 0x1425c2bf0
namespace ns_bnet_UniquePtr_bnet_SteamExternalAuthInfo_reset {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_bnet_SteamExternalAuthInfo_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_SteamExternalAuthInfo_reset

// @f4 0x1425c2c30
namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSBNetAccountManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager

// @f4 0x1425c2c70
namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_2 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSBNetAccountManager_2(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_2

// @f4 0x1425c2cb0
namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_3 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSBNetAccountManager_3(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_3

// @f4 0x1425c2cf0
namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_4 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSBNetAccountManager_4(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_4

// @f4 0x1425c2d30
namespace ns_bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_reset {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo_reset

// @f4 0x1425c2d70
namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_5 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSBNetAccountManager_5(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_5

// @f4 0x1425c2db0
namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_6 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSBNetAccountManager_6(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_6

// @f4 0x1425c2df0
namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_7 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSBNetAccountManager_7(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_7

// @f4 0x1425c2e30
namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_8 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSBNetAccountManager_8(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_8

// @f4 0x1425c2e70
namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_9 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSBNetAccountManager_9(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_9

// @f4 0x1425c2eb0
namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_10 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSBNetAccountManager_10(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_10

// @f4 0x1425c2ef0
namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_11 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_reset_BSBNetAccountManager_11(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BSBNetAccountManager_11

// @f4 0x1425c2f30
namespace ns_bnet_UniquePtr_bnet_impl_Vector_bnet_Entitlements_Item_reset {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_bnet_impl_Vector_bnet_Entitlements_Item_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_impl_Vector_bnet_Entitlements_Item_reset

// @f4 0x1425c2f70
namespace ns_bnet_UniquePtr_bnet_AccountLinkingResult_reset {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_bnet_AccountLinkingResult_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_AccountLinkingResult_reset

// @f4 0x1425c2fb0
namespace ns_bnet_UniquePtr_bnet_AccountResult_reset {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_bnet_AccountResult_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_AccountResult_reset

// @f4 0x1425c2ff0
namespace ns_bnet_UniquePtr_bnet_User_reset {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void bnet_UniquePtr_bnet_User_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_User_reset

// @f4 0x142b428e0
namespace ns_init_DEG_10_BSBNetAccountManager {
extern float DEG_1_BSBNetAccountManager;
extern float real_41200000;
extern float DEG_10_BSBNetAccountManager;

void init_DEG_10_BSBNetAccountManager()
{
	DEG_10_BSBNetAccountManager = real_41200000 * DEG_1_BSBNetAccountManager;
}
}   // namespace ns_init_DEG_10_BSBNetAccountManager

// @f4 0x142b42900
namespace ns_init_DEG_120_BSBNetAccountManager {
extern float DEG_1_BSBNetAccountManager;
extern float real_42f00000;
extern float DEG_120_BSBNetAccountManager;

void init_DEG_120_BSBNetAccountManager()
{
	DEG_120_BSBNetAccountManager = real_42f00000 * DEG_1_BSBNetAccountManager;
}
}   // namespace ns_init_DEG_120_BSBNetAccountManager

// @f4 0x142b42920
namespace ns_init_DEG_135_BSBNetAccountManager {
extern float DEG_1_BSBNetAccountManager;
extern float real_43070000;
extern float DEG_135_BSBNetAccountManager;

void init_DEG_135_BSBNetAccountManager()
{
	DEG_135_BSBNetAccountManager = real_43070000 * DEG_1_BSBNetAccountManager;
}
}   // namespace ns_init_DEG_135_BSBNetAccountManager

// @f4 0x142b42940
namespace ns_init_DEG_150_BSBNetAccountManager {
extern float DEG_1_BSBNetAccountManager;
extern float real_43160000;
extern float DEG_150_BSBNetAccountManager;

void init_DEG_150_BSBNetAccountManager()
{
	DEG_150_BSBNetAccountManager = real_43160000 * DEG_1_BSBNetAccountManager;
}
}   // namespace ns_init_DEG_150_BSBNetAccountManager

// @f4 0x142b42960
namespace ns_init_DEG_15_BSBNetAccountManager {
extern float DEG_1_BSBNetAccountManager;
extern float real_41700000;
extern float DEG_15_BSBNetAccountManager;

void init_DEG_15_BSBNetAccountManager()
{
	DEG_15_BSBNetAccountManager = real_41700000 * DEG_1_BSBNetAccountManager;
}
}   // namespace ns_init_DEG_15_BSBNetAccountManager

// @f4 0x142b42980
namespace ns_init_DEG_180_BSBNetAccountManager {
extern float DEG_1_BSBNetAccountManager;
extern float real_43340000;
extern float DEG_180_BSBNetAccountManager;

void init_DEG_180_BSBNetAccountManager()
{
	DEG_180_BSBNetAccountManager = real_43340000 * DEG_1_BSBNetAccountManager;
}
}   // namespace ns_init_DEG_180_BSBNetAccountManager

// @f4 0x142b429a0
namespace ns_init_DEG_1_BSBNetAccountManager {
extern float DEG_TO_RAD_BSBNetAccountManager;
extern float DEG_1_BSBNetAccountManager;

void init_DEG_1_BSBNetAccountManager()
{
    DEG_1_BSBNetAccountManager = DEG_TO_RAD_BSBNetAccountManager;
}
}   // namespace ns_init_DEG_1_BSBNetAccountManager

// @f4 0x142b429c0
namespace ns_init_DEG_270_BSBNetAccountManager {
extern float DEG_1_BSBNetAccountManager;
extern float real_43870000;
extern float DEG_270_BSBNetAccountManager;

void init_DEG_270_BSBNetAccountManager()
{
	DEG_270_BSBNetAccountManager = real_43870000 * DEG_1_BSBNetAccountManager;
}
}   // namespace ns_init_DEG_270_BSBNetAccountManager

// @f4 0x142b429e0
namespace ns_init_DEG_30_BSBNetAccountManager {
extern float DEG_1_BSBNetAccountManager;
extern float real_41f00000;
extern float DEG_30_BSBNetAccountManager;

void init_DEG_30_BSBNetAccountManager()
{
	DEG_30_BSBNetAccountManager = real_41f00000 * DEG_1_BSBNetAccountManager;
}
}   // namespace ns_init_DEG_30_BSBNetAccountManager

// @f4 0x142b42a00
namespace ns_init_DEG_360_BSBNetAccountManager {
extern float DEG_1_BSBNetAccountManager;
extern float real_43b40000;
extern float DEG_360_BSBNetAccountManager;

void init_DEG_360_BSBNetAccountManager()
{
	DEG_360_BSBNetAccountManager = real_43b40000 * DEG_1_BSBNetAccountManager;
}
}   // namespace ns_init_DEG_360_BSBNetAccountManager

// @f4 0x142b42a20
namespace ns_init_DEG_45_BSBNetAccountManager {
extern float DEG_1_BSBNetAccountManager;
extern float real_42340000;
extern float DEG_45_BSBNetAccountManager;

void init_DEG_45_BSBNetAccountManager()
{
	DEG_45_BSBNetAccountManager = real_42340000 * DEG_1_BSBNetAccountManager;
}
}   // namespace ns_init_DEG_45_BSBNetAccountManager

// @f4 0x142b42a40
namespace ns_init_DEG_5_BSBNetAccountManager {
extern float DEG_1_BSBNetAccountManager;
extern float real_40a00000;
extern float DEG_5_BSBNetAccountManager;

void init_DEG_5_BSBNetAccountManager()
{
	DEG_5_BSBNetAccountManager = real_40a00000 * DEG_1_BSBNetAccountManager;
}
}   // namespace ns_init_DEG_5_BSBNetAccountManager

// @f4 0x142b42a60
namespace ns_init_DEG_60_BSBNetAccountManager {
extern float DEG_1_BSBNetAccountManager;
extern float real_42700000;
extern float DEG_60_BSBNetAccountManager;

void init_DEG_60_BSBNetAccountManager()
{
	DEG_60_BSBNetAccountManager = real_42700000 * DEG_1_BSBNetAccountManager;
}
}   // namespace ns_init_DEG_60_BSBNetAccountManager

// @f4 0x142b42a80
namespace ns_init_DEG_75_BSBNetAccountManager {
extern float DEG_1_BSBNetAccountManager;
extern float real_42960000;
extern float DEG_75_BSBNetAccountManager;

void init_DEG_75_BSBNetAccountManager()
{
	DEG_75_BSBNetAccountManager = real_42960000 * DEG_1_BSBNetAccountManager;
}
}   // namespace ns_init_DEG_75_BSBNetAccountManager

// @f4 0x142b42aa0
namespace ns_init_DEG_90_BSBNetAccountManager {
extern float DEG_1_BSBNetAccountManager;
extern float real_42b40000;
extern float DEG_90_BSBNetAccountManager;

void init_DEG_90_BSBNetAccountManager()
{
	DEG_90_BSBNetAccountManager = real_42b40000 * DEG_1_BSBNetAccountManager;
}
}   // namespace ns_init_DEG_90_BSBNetAccountManager
