// Functions of bsplatform/BSEntitlement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdexcept>
#include <intrin.h>
#include <windows.h>
#include <vector>
#include <memory>
#include <stdint.h>
#include <assert.h>
#include <string.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <bitset>
#include <atomic>
#include <chrono>

// @f4 0x1425f6880
namespace ns_std_vector_Reallocate_5 {
// The library's allocation hooks (the unit allocates through these pointers).
extern void* (*bnet_impl_Memory_s_allocator)(size_t stSize);
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* pMem);


// Reasoned layout: a 0x118-byte element with a user copy and no destructor.
struct Element118 {
    Element118(const Element118& other);

    uint8_t data[0x118];
};

// An allocator that routes the vector's storage through the hooks.
template <class T>
struct HookAllocator {
    T* allocate(size_t n) { return static_cast<T*>(bnet_impl_Memory_s_allocator(n * sizeof(T))); }
    void deallocate(T* p, size_t) { bnet_impl_detail_ToValue_ctor_helper_address(p); }
};

// std::_Uninit_move over the elements (the instantiation the original calls; its element type is not known).
Element118* std_Uninit_move_5(Element118* first, Element118* last, Element118* dest, HookAllocator<Element118>& al,
                          Element118* valType, std::_Nonscalar_ptr_iterator_tag tag);

// Reasoned layout: std::vector<Element118, HookAllocator<Element118> > (VS2012).
struct Element118Vector {
    void Reallocate(size_t count);

    Element118* pFirst;  // 00
    Element118* pLast;   // 08
    Element118* pEnd;    // 10
};

// src: inferred 0x1425f6880 (std::vector<Element118>::_Reallocate, VS2012 body)
void Element118Vector::Reallocate(size_t count)
{
    HookAllocator<Element118> al;
    Element118* pNew = al.allocate(count);
    try {
        std::_Nonscalar_ptr_iterator_tag tag;
        std_Uninit_move_5(pFirst, pLast, pNew, al, nullptr, tag);
    } catch (...) {
        al.deallocate(pNew, count);
        throw;
    }

    const size_t size = pLast - pFirst;
    if (pFirst) {
        al.deallocate(pFirst, pEnd - pFirst);
    }
    pEnd = pNew + count;
    pLast = pNew + size;
    pFirst = pNew;
}
}   // namespace ns_std_vector_Reallocate_5

// @f4 0x1425f6940
namespace ns_std_vector_Reallocate_6 {
// Reallocates a vector of pointers to hold exactly the requested capacity, moving the existing elements into the
// new block through the module's allocation hooks (std::vector::_Reallocate shape).

extern "C" void* (*bnet_impl_Memory_s_allocator)(size_t byteCount); // allocation hook
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* block);       // free hook

struct PointerAllocator
{
    void** allocate(size_t count) { return (void**)bnet_impl_Memory_s_allocator(count * sizeof(void*)); }
    void deallocate(void** block, size_t) { bnet_impl_detail_ToValue_ctor_helper_address(block); }
};

struct MoveIteratorTag
{
};

inline MoveIteratorTag PointerCategory(void**, void**)
{
    return MoveIteratorTag();
}

// Uninitialized move of [first, last) into dest; returns the end of the destination range.
void** std_Uninit_move_6(void** first, void** last, void** dest, PointerAllocator& allocator, void** valueType,
                     MoveIteratorTag category);

struct PointerVector
{
    void** first;
    void** last;
    void** end;

    void std_vector_Reallocate_6(size_t newCapacity);
};

void PointerVector::std_vector_Reallocate_6(size_t newCapacity)
{
    PointerAllocator allocator;
    void** newBlock = allocator.allocate(newCapacity);
    try
    {
        std_Uninit_move_6(first, last, newBlock, allocator, (void**)0, PointerCategory(first, newBlock));
    }
    catch (...)
    {
        allocator.deallocate(newBlock, newCapacity);
        throw;
    }
    size_t oldSize = last - first;
    if (first != 0)
        allocator.deallocate(first, end - first);
    end = newBlock + newCapacity;
    last = newBlock + oldSize;
    first = newBlock;
}
}   // namespace ns_std_vector_Reallocate_6

// @f4 0x1425f6a00
namespace ns_std_vector_Reserve_5 {
// Pointer vector: make room for count more elements (std::vector::_Reserve pattern), growing by half.

void std_vector_Reallocate_3(std::vector<void*>* vec, unsigned __int64 newCapacity);

void std_vector_Reserve_5(std::vector<void*>* vec, unsigned __int64 count)
{
    if ((unsigned __int64)(vec->_Myend - vec->_Mylast) < count)
    {
        if (vec->max_size() - vec->size() < count)
            std::_Xlength_error("vector<T> too long");
        unsigned __int64 needed = vec->size() + count;
        unsigned __int64 cap = vec->capacity();
        cap = vec->max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < needed)
            cap = needed;
        std_vector_Reallocate_3(vec, cap);
    }
}
}   // namespace ns_std_vector_Reserve_5

// @f4 0x1425f6a90
namespace ns_std_vector_Reserve_6 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x10];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_4(Vector* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo(const Vector* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0xFFFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x10-byte elements (reallocation by std_vector_Reallocate_4).
void std_vector_Reserve_6(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0xFFFFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_4(vector, GrowTo(vector, size + count));
    }
}
}   // namespace ns_std_vector_Reserve_6

// @f4 0x1425f6b20
namespace ns_std_vector_Reserve_7 {
// std::vector<bnet::BNetErrorResult,bnet::_impl::StdAllocator<bnet::BNetErrorResult>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_BNetErrorResult_bnet_impl_StdAllocator_bnet_BNetErrorResult_Vector {
    // bnet::BNetErrorResult,bnet::_impl::StdAllocator<bnet::BNetErrorResult>: 280 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[280];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to_3(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_5(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_BNetErrorResult_bnet_impl_StdAllocator_bnet_BNetErrorResult_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_5(std_vector_Grow_to_3(size() + count));
    }
}
}   // namespace ns_std_vector_Reserve_7

// @f4 0x1425f6bc0
namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Reserve_u_int64 {
// Pointer vector: make room for count more elements (std::vector::_Reserve pattern), growing by half.

void std_vector_Reallocate_6(std::vector<void*>* vec, unsigned __int64 newCapacity);

void std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Reserve_u_int64(std::vector<void*>* vec, unsigned __int64 count)
{
    if ((unsigned __int64)(vec->_Myend - vec->_Mylast) < count)
    {
        if (vec->max_size() - vec->size() < count)
            std::_Xlength_error("vector<T> too long");
        unsigned __int64 needed = vec->size() + count;
        unsigned __int64 cap = vec->capacity();
        cap = vec->max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < needed)
            cap = needed;
        std_vector_Reallocate_6(vec, cap);
    }
}
}   // namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Reserve_u_int64

// @f4 0x1425f6c50
namespace ns_std_Ptr_base_SECURITY_FUNCTION_TABLE_A_Reset0 {
struct RefCounted {
    void** vtable;
    volatile long refCount;
    volatile long refCount2;
};

struct Holder {
    void* ptr;
    RefCounted* ref;
};

extern "C" void std_Ptr_base_SECURITY_FUNCTION_TABLE_A_Reset0(Holder* self, void* a, RefCounted* b)
{
    RefCounted* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*VFunc)(void*);
            reinterpret_cast<VFunc>(ref->vtable[0])(ref);
            if (_InterlockedDecrement(&ref->refCount2) == 0) {
                reinterpret_cast<VFunc>(ref->vtable[1])(ref);
            }
        }
    }
    self->ref = b;
    self->ptr = a;
}
}   // namespace ns_std_Ptr_base_SECURITY_FUNCTION_TABLE_A_Reset0

// @f4 0x1425f6cd0
namespace ns_std_Ptr_base_HINSTANCE_Reset0 {
struct RefCounted {
    void** vtable;
    volatile long refCount;
    volatile long refCount2;
};

struct Holder {
    void* ptr;
    RefCounted* ref;
};

extern "C" void std_Ptr_base_HINSTANCE_Reset0(Holder* self, void* a, RefCounted* b)
{
    RefCounted* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*VFunc)(void*);
            reinterpret_cast<VFunc>(ref->vtable[0])(ref);
            if (_InterlockedDecrement(&ref->refCount2) == 0) {
                reinterpret_cast<VFunc>(ref->vtable[1])(ref);
            }
        }
    }
    self->ref = b;
    self->ptr = a;
}
}   // namespace ns_std_Ptr_base_HINSTANCE_Reset0

// @f4 0x1425f6d60
namespace ns_std_Ptr_base_HINSTANCE_Reset {
void std_Ptr_base_HINSTANCE_Reset0(void* _This, const void* _Other_ptr, std::_Ref_count_base* _Other_rep);

// Assigns a shared_ptr from another owner and its control block: takes the block over again when it is still live,
// and otherwise either leaves the target untouched or raises bad_weak_ptr.
void std_Ptr_base_HINSTANCE_Reset(void* _This, const void* _Other_ptr, std::_Ref_count_base* _Other_rep, bool _Throw)
{
	if (_Other_rep && _Other_rep->_Incref_nz())
	{
		std_Ptr_base_HINSTANCE_Reset0(_This, _Other_ptr, _Other_rep);
	}
	else if (_Throw)
	{
		throw std::bad_weak_ptr(0);
	}
}
}   // namespace ns_std_Ptr_base_HINSTANCE_Reset

// @f4 0x1425f6e00
namespace ns_std_vector_Tidy_4 {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper_address;

struct Element {
    void* ptr;
    void (*dtor)(void*);
};

struct Container {
    Element* begin;
    Element* end;
    uint64_t unk10;
};

extern "C" void std_vector_Tidy_4(Container* self)
{
    Element* begin = self->begin;
    if (begin != nullptr) {
        Element* end = self->end;
        Element* p = begin;
        while (p != end) {
            if (p != nullptr) {
                void (*dtor)(void*) = p->dtor;
                if (dtor != nullptr) {
                    dtor(p->ptr);
                }
                p->ptr = nullptr;
            }
            ++p;
        }
        void (*freeFn)(void*) = reinterpret_cast<void (*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address);
        freeFn(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->unk10 = 0;
    }
}
}   // namespace ns_std_vector_Tidy_4

// @f4 0x1425f6e80
namespace ns_std_vector_Tidy_5 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_Tidy_5(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_Tidy_5

// @f4 0x1425f6eb0
namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Tidy {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Tidy(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Tidy

// @f4 0x1425f6f50
namespace ns_std_vector_Xlen_3 {
// std_vector_Xlen_3: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_3()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_Xlen_3

// @f4 0x1425f6f70
namespace ns_std_vector_Xlen_4 {
// std_vector_Xlen_4: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_4()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_Xlen_4

// @f4 0x1425f6f90
namespace ns_std_vector_Xlen_5 {
// std_vector_Xlen_5: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_5()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_Xlen_5

// @f4 0x1425f6fb0
namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Xlen {
// std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Xlen

// @f4 0x1426438d0
namespace ns_std_forward_2 {
// Returns its argument unchanged.
void* std_forward_2(void* object)
{
    return object;
}
}   // namespace ns_std_forward_2

// @f4 0x1426438e0
namespace ns_std_forward_3 {
void* std_forward_3(void* value)
{
    return value;
}
}   // namespace ns_std_forward_3

// @f4 0x1426438f0
namespace ns_std_move_bnet_ConnectionInfo_PlatformInfo {
// Returns its argument unchanged.
void* std_move_bnet_ConnectionInfo_PlatformInfo(void* object)
{
    return object;
}
}   // namespace ns_std_move_bnet_ConnectionInfo_PlatformInfo

// @f4 0x142643900
namespace ns_std_move_bnet_ConnectionInfo_Server {
// Returns its argument unchanged.
void* std_move_bnet_ConnectionInfo_Server(void* object)
{
    return object;
}
}   // namespace ns_std_move_bnet_ConnectionInfo_Server

// @f4 0x142643910
namespace ns_std_move_bnet_impl_FixedString_2048_1_1_bnet_impl_StdAllocator_char {
// Returns its argument unchanged.
void* std_move_bnet_impl_FixedString_2048_1_1_bnet_impl_StdAllocator_char(void* object)
{
    return object;
}
}   // namespace ns_std_move_bnet_impl_FixedString_2048_1_1_bnet_impl_StdAllocator_char

// @f4 0x142643920
namespace ns_std_move_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t {
// Returns its argument unchanged.
void* std_move_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t(void* object)
{
    return object;
}
}   // namespace ns_std_move_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t

// @f4 0x142643930
namespace ns_std_move_bnet_NetString_128_1_1 {
// Returns its argument unchanged.
void* std_move_bnet_NetString_128_1_1(void* object)
{
    return object;
}
}   // namespace ns_std_move_bnet_NetString_128_1_1

// @f4 0x14264ac10
namespace ns_std_Ptr_base_bnet_InternalUser_Resetw {
struct CountedObject
{
    virtual void unknown000();
    virtual void unknown008();
    uint8_t unknown010[2];
    long refCount;
};

struct RefHolder
{
    CountedObject* object;
    CountedObject* previous;
};

void std_Ptr_base_bnet_InternalUser_Resetw(RefHolder* holder)
{
    CountedObject* object = holder->previous;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
    holder->previous = NULL;
    holder->object = NULL;
}
}   // namespace ns_std_Ptr_base_bnet_InternalUser_Resetw

// @f4 0x14264ac80
namespace ns_std_weak_ptr_bnet_InternalUser_reset {
struct CountedObject
{
    virtual void unknown000();
    virtual void unknown008();
    uint8_t unknown010[2];
    long refCount;
};

struct RefHolder
{
    CountedObject* object;
    CountedObject* previous;
};

void std_weak_ptr_bnet_InternalUser_reset(RefHolder* holder)
{
    CountedObject* object = holder->previous;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
    holder->previous = NULL;
    holder->object = NULL;
}
}   // namespace ns_std_weak_ptr_bnet_InternalUser_reset

// @f4 0x14264aec0
namespace ns_std_chrono_duration_int64_std_ratio_1_1000000_count {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t std_chrono_duration_int64_std_ratio_1_1000000_count(const Object* object)
{
    return object->value;
}
}   // namespace ns_std_chrono_duration_int64_std_ratio_1_1000000_count
